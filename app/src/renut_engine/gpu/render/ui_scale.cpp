// banjo-nx (2026-10-21, internal resolution, the user's request: 648p handheld, 900p docked, the HUD at the display's
// resolution; sa2-nx and Peggle 2 switch their resolution by the console's mode too).
//
// An emulator trace of a gameplay frame: the 3D scene into a 1280x720 target, depth of field into a second one, the bloom
// chain, the final composite (pixel shader 981A6A58F2ABFA42) into that second target, then the HUD over it (alpha-blended
// quads without the depth or stencil test) and its resolve to the front buffer. Every target of the frame is drawn at the
// internal resolution (surfaces.cpp, LatchResolutionScaleLocked; the post-processing buffers and shadow maps keep the
// console's sizes); right after the composite and SMAA (render/smaa.cpp) one full-screen pass scales the composite's
// target into its UI target at the display's resolution (shaders/host/ui_upscale_ps.hlsl: bilinear, one sample a pixel,
// the user's choice in every config; ui_upscale_bicubic_ps.hlsl with banjo_renut_upscale_filter 1), and the rest of the
// frame's lookups of that target answer the UI target
// (RedirectToUiSurfaceLocked): the HUD, its clears and the resolve to the front buffer, which the present shows as it is.
// Recorded like render/smaa.cpp: the utility layout, its bindless tables and push block.
#include "renut_engine/gpu/render/ui_scale.h"

#include <algorithm>
#include <memory>
#include <unordered_map>

#include <plume_render_interface.h>

#include "renut_engine/gpu/backend/backend.h"
#include "renut_engine/gpu/backend/gpu_profile.h"
#include "renut_engine/gpu/backend/video.h"
#include "renut_engine/gpu/banjo_renut_tuning.h"
#include "renut_engine/gpu/log.h"
#include "renut_engine/gpu/render/surfaces.h"

#include "host_shaders/smaa_vs.spirv.h"
#include "host_shaders/ui_depth_upscale_ps.spirv.h"
#include "host_shaders/ui_upscale_bicubic_ps.spirv.h"
#include "host_shaders/ui_upscale_cas_ps.spirv.h"
#include "host_shaders/ui_upscale_fsr_ps.spirv.h"
#include "host_shaders/ui_upscale_rcas_ps.spirv.h"
#include "host_shaders/ui_upscale_ps.spirv.h"
#if defined(PLUME_DEKO3D)
#include "host_shaders/smaa_vs.deko3d.h"
#include "host_shaders/ui_depth_upscale_ps.deko3d.h"
#include "host_shaders/ui_upscale_bicubic_ps.deko3d.h"
#include "host_shaders/ui_upscale_cas_ps.deko3d.h"
#include "host_shaders/ui_upscale_fsr_ps.deko3d.h"
#include "host_shaders/ui_upscale_rcas_ps.deko3d.h"
#include "host_shaders/ui_upscale_ps.deko3d.h"
#endif
#if defined(_WIN32)
#include "host_shaders/smaa_vs.dxil.h"
#include "host_shaders/ui_depth_upscale_ps.dxil.h"
#include "host_shaders/ui_upscale_bicubic_ps.dxil.h"
#include "host_shaders/ui_upscale_cas_ps.dxil.h"
#include "host_shaders/ui_upscale_fsr_ps.dxil.h"
#include "host_shaders/ui_upscale_rcas_ps.dxil.h"
#include "host_shaders/ui_upscale_ps.dxil.h"
#endif

namespace renut::gpu {
// render/draw.cpp (banjo-nx 2026-11-24): a resolve left in the target's image, settled as at a whole clear.
void HandOverBeforeWholeWriteLocked(HostSurface *surface);
namespace {

struct UiScalePass {
  bool failed = false;  // a shader could not be made: the HUD stays at the internal resolution
  std::unique_ptr<plume::RenderShader> vs, ps[5];  // bilinear, bicubic, CAS, FSR1 EASU (banjo_renut_upscale_filter), FSR1 RCAS
  std::unordered_map<uint32_t, std::unique_ptr<plume::RenderPipeline>> pipelines;  // by the target's format and filter
  // The UI target's framebuffer, for the surface and generation it was made for.
  const HostSurface *target = nullptr;
  uint64_t target_generation = 0;
  std::unique_ptr<plume::RenderFramebuffer> framebuffer;
  // The depth pass (UiDepthAfterCompositeLocked): its shader, pipelines by the depth format, framebuffer.
  std::unique_ptr<plume::RenderShader> depth_ps;
  std::unordered_map<uint32_t, std::unique_ptr<plume::RenderPipeline>> depth_pipelines;
  const HostSurface *depth_target = nullptr;
  uint64_t depth_generation = 0;
  std::unique_ptr<plume::RenderFramebuffer> depth_framebuffer;
  bool depth_failed = false;
  // lp2-nx (2026-12-14): FSR1's intermediate image (EASU's output at the display's size, RCAS's input), as the SDK
  // presenter of xmow-nx/lp3-nx chains them. Made at the first FSR1 frame, given back when another filter is chosen.
  std::unique_ptr<plume::RenderTexture> mid;
  std::unique_ptr<plume::RenderTextureView> mid_view;
  std::unique_ptr<plume::RenderFramebuffer> mid_framebuffer;
  uint32_t mid_slot = kInvalidDescriptor, mid_width = 0, mid_height = 0;
  plume::RenderFormat mid_format = plume::RenderFormat::UNKNOWN;
  plume::RenderTextureLayout mid_layout = plume::RenderTextureLayout::UNKNOWN;
};
UiScalePass g_pass;

plume::RenderPipeline *Pipeline(VideoState &s, plume::RenderFormat format, uint32_t filter) {
  UiScalePass &p = g_pass;
  if (!p.vs) {
    p.vs = CreateHostShader(s.device.get(), RENUT_HOST_SHADER(smaa_vs), "smaa_vs");
    p.ps[0] = CreateHostShader(s.device.get(), RENUT_HOST_SHADER(ui_upscale_ps), "ui_upscale_ps");
    p.ps[1] = CreateHostShader(s.device.get(), RENUT_HOST_SHADER(ui_upscale_bicubic_ps), "ui_upscale_bicubic_ps");
    // lp2-nx (2026-12-14): CAS and FSR1 (EASU), one pass each like the others
    p.ps[2] = CreateHostShader(s.device.get(), RENUT_HOST_SHADER(ui_upscale_cas_ps), "ui_upscale_cas_ps");
    p.ps[3] = CreateHostShader(s.device.get(), RENUT_HOST_SHADER(ui_upscale_fsr_ps), "ui_upscale_fsr_ps");
    p.ps[4] = CreateHostShader(s.device.get(), RENUT_HOST_SHADER(ui_upscale_rcas_ps), "ui_upscale_rcas_ps");
    if (!p.vs || !p.ps[0] || !p.ps[1] || !p.ps[2] || !p.ps[3] || !p.ps[4]) {
      p.failed = true;
      RGPU_WARN("[renut] the upscale's shaders could not be made: the HUD stays at the internal resolution");
      return nullptr;
    }
  }
  auto &pipeline = p.pipelines[uint32_t(format) << 3 | filter];
  if (!pipeline) {
    plume::RenderGraphicsPipelineDesc desc;
    desc.pipelineLayout = s.utility_layout.get();
    desc.vertexShader = p.vs.get();
    desc.pixelShader = p.ps[filter].get();
    desc.primitiveTopology = plume::RenderPrimitiveTopology::TRIANGLE_LIST;
    desc.cullMode = plume::RenderCullMode::NONE;
    desc.renderTargetCount = 1;
    desc.renderTargetFormat[0] = format;
    desc.renderTargetBlend[0] = plume::RenderBlendDesc::Copy();
    desc.depthTargetFormat = plume::RenderFormat::UNKNOWN;
    pipeline = s.device->createGraphicsPipeline(desc);
    if (!pipeline) {
      p.failed = true;
      RGPU_WARN("[renut] the upscale's pipeline could not be made: the HUD stays at the internal resolution");
      return nullptr;
    }
    pipeline->setName("renut UI upscale");
  }
  return pipeline.get();
}

void ReleaseFsrIntermediateLocked() {
  UiScalePass &p = g_pass;
  if (p.mid_slot != kInvalidDescriptor)
    Video::FreeTextureSlotLocked(p.mid_slot);
  p.mid_slot = kInvalidDescriptor;
  if (p.mid_framebuffer)
    Video::RetireLocked(std::move(p.mid_framebuffer));
  if (p.mid_view)
    Video::RetireLocked(std::move(p.mid_view));
  if (p.mid)
    Video::RetireLocked(std::move(p.mid));
  p.mid_width = p.mid_height = 0;
  p.mid_layout = plume::RenderTextureLayout::UNKNOWN;
}

// lp2-nx (2026-12-14): FSR1's intermediate image at this size and format, made once (a 1280x720 RGBA8 image: 3.5 MB).
bool FsrIntermediateLocked(VideoState &s, uint32_t width, uint32_t height, plume::RenderFormat format) {
  UiScalePass &p = g_pass;
  if (p.mid && p.mid_width == width && p.mid_height == height && p.mid_format == format)
    return true;
  ReleaseFsrIntermediateLocked();
  p.mid = s.device->createTexture(plume::RenderTextureDesc::ColorTarget(width, height, format));
  if (!TextureCreated(p.mid.get())) {
    p.mid.reset();
    return false;
  }
  p.mid->setName("renut FSR1 intermediate");
  p.mid_view = p.mid->createTextureView(plume::RenderTextureViewDesc::Texture2D(format));
  const plume::RenderTexture *colors[1] = {p.mid.get()};
  p.mid_framebuffer = s.device->createFramebuffer(plume::RenderFramebufferDesc(colors, 1, nullptr));
  p.mid_slot = p.mid_view ? Video::AllocateTextureSlotLocked() : kInvalidDescriptor;
  if (!p.mid_view || !p.mid_framebuffer || p.mid_slot == kInvalidDescriptor) {
    ReleaseFsrIntermediateLocked();
    return false;
  }
  Video::SetTextureSlotLocked(p.mid_slot, p.mid.get(), p.mid_view.get());
  p.mid_width = width;
  p.mid_height = height;
  p.mid_format = format;
  p.mid_layout = plume::RenderTextureLayout::UNKNOWN;
  return true;
}

plume::RenderPipeline *DepthPipeline(VideoState &s, plume::RenderFormat format) {
  UiScalePass &p = g_pass;
  if (!p.depth_ps) {
    if (!p.vs)
      p.vs = CreateHostShader(s.device.get(), RENUT_HOST_SHADER(smaa_vs), "smaa_vs");
    p.depth_ps = CreateHostShader(s.device.get(), RENUT_HOST_SHADER(ui_depth_upscale_ps), "ui_depth_upscale_ps");
    if (!p.vs || !p.depth_ps) {
      p.depth_failed = true;
      RGPU_WARN("[renut] the UI depth pass's shaders could not be made");
      return nullptr;
    }
  }
  auto &pipeline = p.depth_pipelines[uint32_t(format)];
  if (!pipeline) {
    plume::RenderGraphicsPipelineDesc desc;
    desc.pipelineLayout = s.utility_layout.get();
    desc.vertexShader = p.vs.get();
    desc.pixelShader = p.depth_ps.get();
    desc.primitiveTopology = plume::RenderPrimitiveTopology::TRIANGLE_LIST;
    desc.cullMode = plume::RenderCullMode::NONE;
    desc.renderTargetCount = 0;
    desc.depthTargetFormat = format;
    desc.depthEnabled = true;
    desc.depthWriteEnabled = true;
    desc.depthFunction = plume::RenderComparisonFunction::ALWAYS;
    pipeline = s.device->createGraphicsPipeline(desc);
    if (!pipeline) {
      p.depth_failed = true;
      RGPU_WARN("[renut] the UI depth pass's pipeline could not be made");
      return nullptr;
    }
    pipeline->setName("renut UI depth upscale");
  }
  return pipeline.get();
}

}  // namespace

HostSurface *UiDepthAfterCompositeLocked(HostSurface *depth) {
  VideoState &s = State();
  UiScalePass &p = g_pass;
  if (p.depth_failed || !UiRedirectedLocked() || !depth || !depth->depth || !depth->texture ||
      depth->samples != plume::RenderSampleCount::COUNT_1 || depth->scale == UiScale() || !s.command_list)
    return nullptr;
  plume::RenderPipeline *pipeline = DepthPipeline(s, depth->format);
  if (!pipeline)
    return nullptr;
  HostSurface *ui = UiDepthSurfaceLocked(depth);
  const uint32_t source_slot = SurfaceSampleSlotLocked(depth);
  if (!ui || source_slot == kInvalidDescriptor)
    return nullptr;
  if (p.depth_target != ui || p.depth_generation != ui->generation || !p.depth_framebuffer) {
    p.depth_framebuffer = s.device->createFramebuffer(plume::RenderFramebufferDesc(nullptr, 0, ui->texture.get()));
    p.depth_target = ui;
    p.depth_generation = ui->generation;
    if (!p.depth_framebuffer)
      return nullptr;
  }
  static const uint32_t kLabel = gpu_profile::Label("UI depth upscale");
  gpu_profile::Mark(s, kLabel);
  plume::RenderCommandList *cmd = s.command_list;
  plume::RenderTextureBarrier barriers[2];
  uint32_t count = 0;
  if (depth->layout != plume::RenderTextureLayout::SHADER_READ) {
    barriers[count++] = plume::RenderTextureBarrier(depth->texture.get(), plume::RenderTextureLayout::SHADER_READ);
    depth->layout = plume::RenderTextureLayout::SHADER_READ;
  }
  if (ui->layout != plume::RenderTextureLayout::DEPTH_WRITE) {
    barriers[count++] = plume::RenderTextureBarrier(ui->texture.get(), plume::RenderTextureLayout::DEPTH_WRITE);
    ui->layout = plume::RenderTextureLayout::DEPTH_WRITE;
  }
  if (count)
    cmd->barriers(plume::RenderBarrierStage::GRAPHICS, nullptr, 0, barriers, count);
  const uint32_t source_width = depth->scale.Size(depth->width);
  const uint32_t source_height = depth->scale.Size(depth->height);
  const uint32_t width = ui->scale.Size(ui->width);
  const uint32_t height = ui->scale.Size(ui->height);
  UtilityPush push{};
  push.scale[0] = 1.0f / float(source_width);
  push.scale[1] = 1.0f / float(source_height);
  push.translate[0] = float(source_width);
  push.translate[1] = float(source_height);
  push.texture_index = source_slot;
  push.sampler_index = kPointClampSamplerSlot;
  cmd->setGraphicsPipelineLayout(s.utility_layout.get());
  cmd->setGraphicsDescriptorSet(s.texture_set.get(), 0);
  cmd->setGraphicsDescriptorSet(s.sampler_set.get(), 1);
  cmd->setFramebuffer(p.depth_framebuffer.get());
  // The stencil is not the scene's (a shader cannot write it): 0, as cleared.
  if (plume::RenderFormatIsStencil(ui->format))
    cmd->clearDepthStencil(false, true, 0.0f, 0);
  cmd->setViewports(plume::RenderViewport(0.0f, 0.0f, float(width), float(height)));
  cmd->setScissors(plume::RenderRect(0, 0, int32_t(width), int32_t(height)));
  cmd->setPipeline(pipeline);
  cmd->setGraphicsPushConstants(0, &push, 0, sizeof(push));
  cmd->drawInstanced(3, 1, 0, 0);
  ++ui->writes;
  ui->write_seq = ++g_surface_write_seq;  // blur-nx (2026-11-18): written whole now (as the colour pass below)
  RedirectDepthToUiLocked();
  banjo::renut_gpu::CountUiDepth(true);
  return ui;
}

bool UiScaleAfterCompositeLocked(HostSurface *surface) {
  NoteCompositeLocked();
  VideoState &s = State();
  if (g_pass.failed || !surface || surface->depth || !surface->texture ||
      surface->samples != plume::RenderSampleCount::COUNT_1 || surface->scale == UiScale() || UiRedirectedLocked() ||
      !s.command_list) {
    if (surface && surface->scale == UiScale())
      banjo::renut_gpu::CountUiUpscale(false);
    return false;
  }
  const uint32_t filter = uint32_t(std::clamp(banjo::renut_gpu::UpscaleFilter(), 0, 4));  // lp2-nx: + CAS, FSR1, OFF
  // lp2-nx t57 (the xmow-nx standard: UPSCALER OFF = 4): the bilinear pass's shader with the point sampler
  const bool nearest = filter == 4;
  plume::RenderPipeline *pipeline = Pipeline(s, surface->format, nearest ? 0u : filter);
  if (!pipeline)
    return false;
  HostSurface *ui = UiSurfaceLocked(surface);
  const uint32_t source_slot = SurfaceSampleSlotLocked(surface);
  if (!ui || source_slot == kInvalidDescriptor)
    return false;
  // banjo-nx (2026-11-24, banjo_renut_ui_scale_handover): the pass writes every pixel of the UI target, so a resolve
  // left in its image (the front buffer) takes that image first, as at a whole clear. Before the framebuffer's check:
  // the target then has another image (and generation).
  HandOverBeforeWholeWriteLocked(ui);
  UiScalePass &p = g_pass;
  if (p.target != ui || p.target_generation != ui->generation || !p.framebuffer) {
    const plume::RenderTexture *colors[1] = {ui->texture.get()};
    p.framebuffer = s.device->createFramebuffer(plume::RenderFramebufferDesc(colors, 1, nullptr));
    p.target = ui;
    p.target_generation = ui->generation;
    if (!p.framebuffer)
      return false;
  }
  const uint32_t source_width = surface->scale.Size(surface->width);
  const uint32_t source_height = surface->scale.Size(surface->height);
  const uint32_t width = ui->scale.Size(ui->width);
  const uint32_t height = ui->scale.Size(ui->height);
  // lp2-nx (2026-12-14): FSR1 = EASU into the intermediate image, then RCAS from it into the UI target (the presenter's
  // order, sharpness reduction 0.2 stops). Without the intermediate image (memory) this frame stays EASU alone.
  plume::RenderPipeline *rcas = nullptr;
  if (filter == 3) {
    rcas = Pipeline(s, surface->format, 4);
    if (rcas && !FsrIntermediateLocked(s, width, height, surface->format))
      rcas = nullptr;
  } else if (p.mid) {
    ReleaseFsrIntermediateLocked();
  }
  static const uint32_t kLabel = gpu_profile::Label("UI upscale");
  gpu_profile::Mark(s, kLabel);
  plume::RenderCommandList *cmd = s.command_list;
  // One barrier for both (plume's deko3d back end merges a call's transitions). The UI target is not cleared: the pass
  // writes every pixel, without blending and with the whole write mask (a partial one would read the target back).
  plume::RenderTextureBarrier barriers[3];
  uint32_t count = 0;
  if (surface->layout != plume::RenderTextureLayout::SHADER_READ) {
    barriers[count++] = plume::RenderTextureBarrier(surface->texture.get(), plume::RenderTextureLayout::SHADER_READ);
    surface->layout = plume::RenderTextureLayout::SHADER_READ;
  }
  plume::RenderTexture *first_target = rcas ? p.mid.get() : ui->texture.get();
  plume::RenderTextureLayout &first_layout = rcas ? p.mid_layout : ui->layout;
  if (first_layout != plume::RenderTextureLayout::COLOR_WRITE) {
    barriers[count++] = plume::RenderTextureBarrier(first_target, plume::RenderTextureLayout::COLOR_WRITE);
    first_layout = plume::RenderTextureLayout::COLOR_WRITE;
  }
  if (count)
    cmd->barriers(plume::RenderBarrierStage::GRAPHICS, nullptr, 0, barriers, count);

  UtilityPush push{};
  push.scale[0] = 1.0f / float(source_width);
  push.scale[1] = 1.0f / float(source_height);
  push.translate[0] = float(source_width);
  push.translate[1] = float(source_height);
  push.texture_index = source_slot;
  push.sampler_index = nearest ? kPointClampSamplerSlot : kLinearClampSamplerSlot;  // lp2-nx t57: OFF
  push.param0 = float(banjo::renut_gpu::UpscaleSharpness()) / 100.0f;  // lp2-nx: CAS sharpness (0..1)
  cmd->setGraphicsPipelineLayout(s.utility_layout.get());
  cmd->setGraphicsDescriptorSet(s.texture_set.get(), 0);
  cmd->setGraphicsDescriptorSet(s.sampler_set.get(), 1);
  cmd->setFramebuffer(rcas ? p.mid_framebuffer.get() : p.framebuffer.get());
  cmd->setViewports(plume::RenderViewport(0.0f, 0.0f, float(width), float(height)));
  cmd->setScissors(plume::RenderRect(0, 0, int32_t(width), int32_t(height)));
  cmd->setPipeline(pipeline);
  cmd->setGraphicsPushConstants(0, &push, 0, sizeof(push));
  cmd->drawInstanced(3, 1, 0, 0);
  if (rcas) {
    // RCAS at 1:1: reads the intermediate image whole, writes every pixel of the UI target.
    count = 0;
    barriers[count++] = plume::RenderTextureBarrier(p.mid.get(), plume::RenderTextureLayout::SHADER_READ);
    p.mid_layout = plume::RenderTextureLayout::SHADER_READ;
    if (ui->layout != plume::RenderTextureLayout::COLOR_WRITE) {
      barriers[count++] = plume::RenderTextureBarrier(ui->texture.get(), plume::RenderTextureLayout::COLOR_WRITE);
      ui->layout = plume::RenderTextureLayout::COLOR_WRITE;
    }
    cmd->barriers(plume::RenderBarrierStage::GRAPHICS, nullptr, 0, barriers, count);
    UtilityPush sharpen{};
    sharpen.scale[0] = 1.0f / float(width);
    sharpen.scale[1] = 1.0f / float(height);
    sharpen.translate[0] = float(width);
    sharpen.translate[1] = float(height);
    sharpen.texture_index = p.mid_slot;
    sharpen.sampler_index = kLinearClampSamplerSlot;
    sharpen.param0 = 0.87055056f;  // exp2(-0.2): the presenter's present_fsr_sharpness_reduction default
    cmd->setFramebuffer(p.framebuffer.get());
    cmd->setViewports(plume::RenderViewport(0.0f, 0.0f, float(width), float(height)));
    cmd->setScissors(plume::RenderRect(0, 0, int32_t(width), int32_t(height)));
    cmd->setPipeline(rcas);
    cmd->setGraphicsPushConstants(0, &sharpen, 0, sizeof(sharpen));
    cmd->drawInstanced(3, 1, 0, 0);
  }

  ++ui->writes;  // banjo_renut_resolve_skip: the target changed
  // blur-nx (2026-11-18, the band at the top of the race at any internal height but the display's): the pass writes the
  // whole UI target, so it is written now, after every other view of its EDRAM. Without this its write_seq stayed at the
  // last frame's HUD, and the HUD's first blended draw (InheritEdramBeforeDrawLocked, blur_renut_edram_inherit) took the
  // post-processing buffers drawn over the same tiles earlier in the frame (1024x512, 512x256, 320x180 at base 000; at
  // the console's scale, as the UI target is in handheld mode) over its top rows. On the console the composite is the
  // newest write there. At the display's height no UI target is used, so 720 showed nothing.
  ui->write_seq = ++g_surface_write_seq;
  g_blur_color_write_last = ui->write_seq;
  ui->blur_inherit_checked = g_blur_color_write_last;
  RedirectToUiSurfaceLocked();
  banjo::renut_gpu::CountUiUpscale(true);
  return true;
}

}  // namespace renut::gpu
