#version 460
// banjo-dk ubo=0xe ssbo=0x0 tex=0 texb=0:0:384,1:8:392,2:12:396,3:20:404,4:24:408,5:272:400,6:4:388,7:0:65535,8:8:65535,9:12:65535,10:20:65535,11:24:65535,12:4:65535 txq=0x1f80
#ifndef SPIRV_CROSS_CONSTANT_ID_990
#define SPIRV_CROSS_CONSTANT_ID_990 0u
#endif
const uint g_ult7e3 = SPIRV_CROSS_CONSTANT_ID_990;
#ifndef SPIRV_CROSS_CONSTANT_ID_977
#define SPIRV_CROSS_CONSTANT_ID_977 0u
#endif
const bool g_vivaKill = SPIRV_CROSS_CONSTANT_ID_977 != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_975
#define SPIRV_CROSS_CONSTANT_ID_975 1u
#endif
const bool g_vivaRound = SPIRV_CROSS_CONSTANT_ID_975 != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_950
#define SPIRV_CROSS_CONSTANT_ID_950 0u
#endif
const uint g_sasrtConv0 = SPIRV_CROSS_CONSTANT_ID_950;
const bool g_sasrtConvKnown0 = (g_sasrtConv0 >> 15u) != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_951
#define SPIRV_CROSS_CONSTANT_ID_951 0u
#endif
const uint g_sasrtConv1 = SPIRV_CROSS_CONSTANT_ID_951;
const bool g_sasrtConvKnown1 = (g_sasrtConv1 >> 15u) != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_952
#define SPIRV_CROSS_CONSTANT_ID_952 0u
#endif
const uint g_sasrtConv2 = SPIRV_CROSS_CONSTANT_ID_952;
const bool g_sasrtConvKnown2 = (g_sasrtConv2 >> 15u) != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_953
#define SPIRV_CROSS_CONSTANT_ID_953 0u
#endif
const uint g_sasrtConv3 = SPIRV_CROSS_CONSTANT_ID_953;
const bool g_sasrtConvKnown3 = (g_sasrtConv3 >> 15u) != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_954
#define SPIRV_CROSS_CONSTANT_ID_954 0u
#endif
const uint g_sasrtConv4 = SPIRV_CROSS_CONSTANT_ID_954;
const bool g_sasrtConvKnown4 = (g_sasrtConv4 >> 15u) != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_955
#define SPIRV_CROSS_CONSTANT_ID_955 0u
#endif
const uint g_sasrtConv5 = SPIRV_CROSS_CONSTANT_ID_955;
const bool g_sasrtConvKnown5 = (g_sasrtConv5 >> 15u) != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_956
#define SPIRV_CROSS_CONSTANT_ID_956 0u
#endif
const uint g_sasrtConv6 = SPIRV_CROSS_CONSTANT_ID_956;
const bool g_sasrtConvKnown6 = (g_sasrtConv6 >> 15u) != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_970
#define SPIRV_CROSS_CONSTANT_ID_970 0u
#endif
const uint g_sasrtExp970 = SPIRV_CROSS_CONSTANT_ID_970;
#ifndef SPIRV_CROSS_CONSTANT_ID_926
#define SPIRV_CROSS_CONSTANT_ID_926 0u
#endif
const uint g_sasrtPlainFetch = SPIRV_CROSS_CONSTANT_ID_926;
const bool g_sasrtOneX = (g_sasrtPlainFetch >> 31u) != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_909
#define SPIRV_CROSS_CONSTANT_ID_909 0u
#define DK_EARLY_Z 0
#else
#define DK_EARLY_Z 1
#endif
#if DK_EARLY_Z
layout(early_fragment_tests) in;
#endif
layout(binding = 0) uniform sampler2D dk_tex_b0;
layout(binding = 1) uniform sampler2D dk_tex_b1;
layout(binding = 2) uniform sampler2D dk_tex_b2;
layout(binding = 3) uniform sampler2D dk_tex_b3;
layout(binding = 4) uniform sampler2D dk_tex_b4;
layout(binding = 5) uniform samplerCube dk_tex_b5;
layout(binding = 6) uniform sampler2D dk_tex_b6;
layout(binding = 7) uniform sampler2D dk_tex_b7;
layout(binding = 8) uniform sampler2D dk_tex_b8;
layout(binding = 9) uniform sampler2D dk_tex_b9;
layout(binding = 10) uniform sampler2D dk_tex_b10;
layout(binding = 11) uniform sampler2D dk_tex_b11;
layout(binding = 12) uniform sampler2D dk_tex_b12;
#if defined(GL_EXT_control_flow_attributes)
#extension GL_EXT_control_flow_attributes : require
#define SPIRV_CROSS_FLATTEN [[flatten]]
#define SPIRV_CROSS_BRANCH [[dont_flatten]]
#define SPIRV_CROSS_UNROLL [[unroll]]
#define SPIRV_CROSS_LOOP [[dont_unroll]]
#else
#define SPIRV_CROSS_FLATTEN
#define SPIRV_CROSS_BRANCH
#define SPIRV_CROSS_UNROLL
#define SPIRV_CROSS_LOOP
#endif

#ifndef SPIRV_CROSS_CONSTANT_ID_900
#define SPIRV_CROSS_CONSTANT_ID_900 0u
#endif
const uint g_banjoBlendSkip = SPIRV_CROSS_CONSTANT_ID_900;
#ifndef SPIRV_CROSS_CONSTANT_ID_901
#define SPIRV_CROSS_CONSTANT_ID_901 0u
#endif
const uint g_banjoOutputTrim = SPIRV_CROSS_CONSTANT_ID_901;
#ifndef SPIRV_CROSS_CONSTANT_ID_902
#define SPIRV_CROSS_CONSTANT_ID_902 0u
#endif
const uint g_banjoTrimPoison = SPIRV_CROSS_CONSTANT_ID_902;
#ifndef SPIRV_CROSS_CONSTANT_ID_924
#define SPIRV_CROSS_CONSTANT_ID_924 0u
#endif
const uint g_banjoTargetGamma = SPIRV_CROSS_CONSTANT_ID_924;
#ifndef SPIRV_CROSS_CONSTANT_ID_925
#define SPIRV_CROSS_CONSTANT_ID_925 0u
#endif
const uint g_banjoTargetBias = SPIRV_CROSS_CONSTANT_ID_925;
#ifndef SPIRV_CROSS_CONSTANT_ID_927
#define SPIRV_CROSS_CONSTANT_ID_927 0u
#endif
const uint g_banjoTargetBiasRgb = SPIRV_CROSS_CONSTANT_ID_927;
const bool _143 = (g_banjoBlendSkip == 1u);
const bool _145 = (g_banjoBlendSkip == 2u);
const bool _146 = (g_banjoTargetBiasRgb != 0u);
const bool _147 = (g_banjoTrimPoison != 0u);
float _169;
vec4 _170;

layout(binding = 1, std140) uniform type_ConstantBuffer_RenutUboFloat
{
    vec4 v[256];
} g_UboPixel;

layout(binding = 2, std140) uniform type_ConstantBuffer_RenutUboShared
{
    uvec4 v[97];
} g_UboShared;


layout(location = 0) in vec4 in_var_TEXCOORD0;
layout(location = 1) in vec4 in_var_TEXCOORD1;
layout(location = 2) in vec4 in_var_TEXCOORD2;
layout(location = 3) in vec4 in_var_TEXCOORD3;
layout(location = 4) in vec4 in_var_TEXCOORD4;
layout(location = 5) in vec4 in_var_TEXCOORD5;
layout(location = 0) out vec4 out_var_SV_Target0;

#ifndef SPIRV_CROSS_CONSTANT_ID_903
#define SPIRV_CROSS_CONSTANT_ID_903 0u
#endif
const uint g_banjoAlphaFunc = SPIRV_CROSS_CONSTANT_ID_903;
#define DK_ALPHA_FUNC ((g_banjoAlphaFunc != 0u) ? (g_banjoAlphaFunc - 1u) : g_UboShared.v[34u].w)
#ifndef SPIRV_CROSS_CONSTANT_ID_906
#define SPIRV_CROSS_CONSTANT_ID_906 0u
#endif
const uint g_banjoPsZeroIn = SPIRV_CROSS_CONSTANT_ID_906;
#define DK_IN_in_var_TEXCOORD0 (((g_banjoPsZeroIn & 1u) != 0u) ? vec4(0.0) : in_var_TEXCOORD0)
#define DK_IN_in_var_TEXCOORD1 (((g_banjoPsZeroIn & 2u) != 0u) ? vec4(0.0) : in_var_TEXCOORD1)
#define DK_IN_in_var_TEXCOORD2 (((g_banjoPsZeroIn & 4u) != 0u) ? vec4(0.0) : in_var_TEXCOORD2)
#define DK_IN_in_var_TEXCOORD3 (((g_banjoPsZeroIn & 8u) != 0u) ? vec4(0.0) : in_var_TEXCOORD3)
#define DK_IN_in_var_TEXCOORD4 (((g_banjoPsZeroIn & 16u) != 0u) ? vec4(0.0) : in_var_TEXCOORD4)
#define DK_IN_in_var_TEXCOORD5 (((g_banjoPsZeroIn & 32u) != 0u) ? vec4(0.0) : in_var_TEXCOORD5)
float dk_sel(bool c, float a, float b) { return mix(b, a, c); }
vec2 dk_sel(bool c, vec2 a, vec2 b) { return mix(b, a, bvec2(c)); }
vec3 dk_sel(bool c, vec3 a, vec3 b) { return mix(b, a, bvec3(c)); }
vec4 dk_sel(bool c, vec4 a, vec4 b) { return mix(b, a, bvec4(c)); }
int dk_sel(bool c, int a, int b) { return mix(b, a, c); }
ivec2 dk_sel(bool c, ivec2 a, ivec2 b) { return mix(b, a, bvec2(c)); }
ivec3 dk_sel(bool c, ivec3 a, ivec3 b) { return mix(b, a, bvec3(c)); }
ivec4 dk_sel(bool c, ivec4 a, ivec4 b) { return mix(b, a, bvec4(c)); }
uint dk_sel(bool c, uint a, uint b) { return mix(b, a, c); }
uvec2 dk_sel(bool c, uvec2 a, uvec2 b) { return mix(b, a, bvec2(c)); }
uvec3 dk_sel(bool c, uvec3 a, uvec3 b) { return mix(b, a, bvec3(c)); }
uvec4 dk_sel(bool c, uvec4 a, uvec4 b) { return mix(b, a, bvec4(c)); }
bool dk_sel(bool c, bool a, bool b) { return mix(b, a, c); }
bvec2 dk_sel(bool c, bvec2 a, bvec2 b) { return mix(b, a, bvec2(c)); }
bvec3 dk_sel(bool c, bvec3 a, bvec3 b) { return mix(b, a, bvec3(c)); }
bvec4 dk_sel(bool c, bvec4 a, bvec4 b) { return mix(b, a, bvec4(c)); }
bool dk_alpha_pass(uint f, float a, float r)
{
    // D3D compare functions are a mask: 1 less, 2 equal, 4 greater (0 never, 7 always); with a NaN only
    // not-equal (5) and always (7) pass.
    uint m = mix(mix(mix(5u, 2u, a == r), 4u, a > r), 1u, a < r);
    return mix((f & m) != 0u, (f & 5u) == 5u, m == 5u);
}
#ifndef SPIRV_CROSS_CONSTANT_ID_908
#define SPIRV_CROSS_CONSTANT_ID_908 1u
#endif
const uint g_banjoTxq = SPIRV_CROSS_CONSTANT_ID_908;
layout(binding = 3, std140) uniform type_DkTexSize
{
    uvec4 v[64];
} g_UboTexSize;
bool g_dkTxqBad = false;
ivec2 dk_txq_check(ivec2 c, ivec2 q) { g_dkTxqBad = g_dkTxqBad || any(notEqual(c, q)); return q; }
ivec3 dk_txq_check(ivec3 c, ivec3 q) { g_dkTxqBad = g_dkTxqBad || any(notEqual(c, q)); return q; }
#ifndef SPIRV_CROSS_CONSTANT_ID_914
#define SPIRV_CROSS_CONSTANT_ID_914 0u
#endif
const uint g_banjoVsKillAnd = SPIRV_CROSS_CONSTANT_ID_914;
 layout(location = 30) in float dk_kill_v;
vec4 dk_clamp7e3(vec4 c)
{
    c = mix(c, vec4(0.0), isnan(c));
    return vec4(clamp(c.xyz, vec3(0.0), vec3(31.875)), clamp(c.w, 0.0, 1.0));
}

void main()
{
    if (g_banjoVsKillAnd != 0u)
    {
        if (dk_kill_v >= 0.9999)
        {
            discard;
        }
    }
    vec4 _183 = vec4(3.0, g_UboPixel.v[254u].y, -1.0, 0.0);
    vec4 _187 = vec4(-1.5, g_UboPixel.v[255u].y, 1.5, 1.0);
    vec2 _205 = (((gl_FragCoord.xy / vec2((g_sasrtOneX ? 1.0 : uintBitsToFloat(g_UboShared.v[83u].z)))) - vec2(0.5)) - vec2(uintBitsToFloat(g_UboShared.v[84u].x), uintBitsToFloat(g_UboShared.v[84u].y))) * vec2(dk_sel(gl_FrontFacing, 1.0, (-1.0)), 1.0);
    vec4 _215;
    _215.y = (g_UboPixel.v[0u].x + 0.5) + abs(_205.y);
    _215.x = 0.5 + abs(_205.x);
    uint _243 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].x >> 26u) & 7u);
    vec4 _266 = texture(dk_tex_b0, (_215.xy * g_UboPixel.v[5u].zw).xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[7u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[7u].xy), textureSize(dk_tex_b7, 0)) : textureSize(dk_tex_b7, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[7u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[7u].xy), textureSize(dk_tex_b7, 0)) : textureSize(dk_tex_b7, 0))))) / vec2(dk_sel((_243 == 1u), 0.666666686534881591796875, (dk_sel((_243 == 2u), 1.5, (dk_sel((_243 == 3u), 2.0, (dk_sel((_243 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_243 == 5u), 4.0, (dk_sel((_243 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_243 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _268 = g_sasrtConvKnown0 ? (g_sasrtConv0 & 15u) : ((g_UboShared.v[24u].x >> 16u) & 15u);
    uint _270 = g_sasrtConvKnown0 ? ((g_sasrtConv0 >> 4u) & 7u) : ((g_UboShared.v[24u].x >> 13u) & 7u);
    int _273 = g_sasrtConvKnown0 ? (int(g_sasrtConv0 << 19u) >> 26) : (int(g_UboShared.v[0u].x << 6u) >> 26);
    bool _280;
    if (!((_268 | _270) != 0u))
    {
        _280 = _273 != 0;
    }
    else
    {
        _280 = true;
    }
    _280 = _280 && ((g_sasrtPlainFetch >> 0u) & 1u) == 0u;
    vec4 _315;
    SPIRV_CROSS_BRANCH
    if (_280)
    {
        float _283 = _266.z;
        float _287 = clamp(_283, 0.0, 1.0);
        bool _288 = _287 >= 0.3764705955982208251953125;
        bool _289 = _287 >= 0.752941191196441650390625;
        bool _291 = _287 >= 0.2509804069995880126953125;
        float _293 = dk_sel(_288, (dk_sel(_289, 0.0078125, 0.00390625)), (dk_sel(_291, 0.001953125, 0.0009765625)));
        float _299 = ((_287 * 261120.0) * _293) + (dk_sel(_288, (dk_sel(_289, (-1024.0), (-256.0))), (dk_sel(_291, (-64.0), 0.0))));
        _315 = vec4(_169, _169, dk_sel((((_268 >> 2u) & 1u) != 0u), ((_299 + trunc(_299 * _293)) * 0.000977517105638980865478515625), (dk_sel((((_270 >> 2u) & 1u) != 0u), ((_283 * 2.0) - 1.0), _283))), _169) * exp2(float(_273));
    }
    else
    {
        _315 = _266;
    }
    vec4 _317;
    _317.y = _315.z;
    uint _331 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].z >> 26u) & 7u);
    vec4 _354 = texture(dk_tex_b1, DK_IN_in_var_TEXCOORD5.zw + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[8u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[8u].xy), textureSize(dk_tex_b8, 0)) : textureSize(dk_tex_b8, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[8u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[8u].xy), textureSize(dk_tex_b8, 0)) : textureSize(dk_tex_b8, 0))))) / vec2(dk_sel((_331 == 1u), 0.666666686534881591796875, (dk_sel((_331 == 2u), 1.5, (dk_sel((_331 == 3u), 2.0, (dk_sel((_331 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_331 == 5u), 4.0, (dk_sel((_331 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_331 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _356 = g_sasrtConvKnown2 ? (g_sasrtConv2 & 15u) : ((g_UboShared.v[24u].z >> 16u) & 15u);
    uint _358 = g_sasrtConvKnown2 ? ((g_sasrtConv2 >> 4u) & 7u) : ((g_UboShared.v[24u].z >> 13u) & 7u);
    int _361 = g_sasrtConvKnown2 ? (int(g_sasrtConv2 << 19u) >> 26) : (int(g_UboShared.v[0u].z << 6u) >> 26);
    bool _368;
    if (!((_356 | _358) != 0u))
    {
        _368 = _361 != 0;
    }
    else
    {
        _368 = true;
    }
    _368 = _368 && ((g_sasrtPlainFetch >> 2u) & 1u) == 0u;
    vec4 _431;
    SPIRV_CROSS_BRANCH
    if (_368)
    {
        float _371 = _354.x;
        float _375 = clamp(_371, 0.0, 1.0);
        bool _376 = _375 >= 0.3764705955982208251953125;
        bool _377 = _375 >= 0.752941191196441650390625;
        bool _379 = _375 >= 0.2509804069995880126953125;
        float _381 = dk_sel(_376, (dk_sel(_377, 0.0078125, 0.00390625)), (dk_sel(_379, 0.001953125, 0.0009765625)));
        float _387 = ((_375 * 261120.0) * _381) + (dk_sel(_376, (dk_sel(_377, (-1024.0), (-256.0))), (dk_sel(_379, (-64.0), 0.0))));
        float _399 = _354.y;
        float _403 = clamp(_399, 0.0, 1.0);
        bool _404 = _403 >= 0.3764705955982208251953125;
        bool _405 = _403 >= 0.752941191196441650390625;
        bool _407 = _403 >= 0.2509804069995880126953125;
        float _409 = dk_sel(_404, (dk_sel(_405, 0.0078125, 0.00390625)), (dk_sel(_407, 0.001953125, 0.0009765625)));
        float _415 = ((_403 * 261120.0) * _409) + (dk_sel(_404, (dk_sel(_405, (-1024.0), (-256.0))), (dk_sel(_407, (-64.0), 0.0))));
        _431 = vec4(dk_sel((((_356 >> 0u) & 1u) != 0u), ((_387 + trunc(_387 * _381)) * 0.000977517105638980865478515625), (dk_sel((((_358 >> 0u) & 1u) != 0u), ((_371 * 2.0) - 1.0), _371))), dk_sel((((_356 >> 1u) & 1u) != 0u), ((_415 + trunc(_415 * _409)) * 0.000977517105638980865478515625), (dk_sel((((_358 >> 1u) & 1u) != 0u), ((_399 * 2.0) - 1.0), _399))), _169, _169) * exp2(float(_361));
    }
    else
    {
        _431 = _354;
    }
    vec3 _439 = DK_IN_in_var_TEXCOORD4.xyz + (-g_UboPixel.v[9u].xyz);
    vec4 _440 = vec4(_439.x, _439.y, _439.z, 0.0);
    vec2 _455 = _431.yx + _431.yx;
    vec4 _456 = vec4(_455.x, _455.y, 0.0, vec4(0.0).w);
    float _457 = max(_315.z, 0.0);
    _317.x = _457;
    float _463 = uintBitsToFloat(g_UboShared.v[83u].w);
    float _464 = -_463;
    _456.z = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD2.zxy, DK_IN_in_var_TEXCOORD2.zxy))), _464, _463);
    vec3 _474 = _439.zxy;
    float _475 = dot(_474, _474);
    _440.w = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD3.zxy, DK_IN_in_var_TEXCOORD3.zxy))), _464, _463);
    vec4 _486;
    _486.x = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD1.zxy, DK_IN_in_var_TEXCOORD1.zxy))), _464, _463);
    vec3 _489 = _486.xxx * DK_IN_in_var_TEXCOORD1.xyz;
    vec4 _490 = vec4(_489.x, 0.0, _489.y, _489.z);
    float _491 = abs(_475);
    vec4 _494;
    _494.x = clamp(inversesqrt(_491), _464, _463);
    vec4 _501 = (DK_IN_in_var_TEXCOORD4.xxxx * g_UboPixel.v[26u].wyxz) + ((DK_IN_in_var_TEXCOORD4.yyyy * g_UboPixel.v[27u].wzxy) + ((DK_IN_in_var_TEXCOORD4.zzzz * g_UboPixel.v[28u].wyxz) + g_UboPixel.v[29u].wyxz).xwzy).xwzy;
    vec2 _506 = max(_317.yx, g_UboPixel.v[11u].yy);
    vec4 _507 = vec4(0.0, _506.y, DK_IN_in_var_TEXCOORD1.z, DK_IN_in_var_TEXCOORD1.w);
    float _510 = clamp(1.0 / _501.x, _464, _463);
    float _518 = _506.x;
    vec4 _520;
    _520.y = g_UboPixel.v[19u].w * _518;
    vec3 _523 = _440.zxy * _494.xxx;
    _520.x = g_UboPixel.v[33u].w * _518;
    vec3 _532 = _501.wyz * vec4(_457, _315.z, _510, _475).zzz;
    _520.z = g_UboPixel.v[30u].w * _518;
    vec3 _538 = _523.xyz;
    float _542 = dot(_538, g_UboPixel.v[40u].zxy);
    _490.y = _542;
    float _544 = _532.y;
    vec4 _546 = _456;
    _546.z = _544 + _544;
    vec3 _548 = _183.www;
    vec3 _549 = max(_520.zxy, _548);
    vec4 _550 = vec4(0.0, _549.x, _549.y, _549.z);
    float _551 = _532.z;
    _546.w = _551 + _551;
    vec4 _556 = _546.zxwy + _183.zzzz;
    vec2 _557 = _556.wy;
    vec2 _558 = _557 * _557;
    _550.x = _558.x - _558.y;
    vec4 _570 = (-_550.xywz) + _187.wwww;
    _507.x = sqrt(abs(_570.x));
    vec3 _587 = ((_440.www * DK_IN_in_var_TEXCOORD3.xyz).xyz * _556.yyy) + ((_490.xzw * _507.xxx) + ((_456.zzz * DK_IN_in_var_TEXCOORD2.xyz).xzy * _556.www).xzy).xyz;
    vec3 _588 = _587.zxy;
    vec4 _599 = _507;
    _599.x = clamp(inversesqrt(abs(dot(_588, _588))), _464, _463);
    vec3 _602 = _587.xyz * _599.xxx;
    vec3 _606 = _602.zxy;
    float _607 = dot(_538, _606);
    vec4 _615;
    _615.x = _607 + _607;
    uint _688 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].w >> 26u) & 7u);
    vec4 _711 = texture(dk_tex_b2, DK_IN_in_var_TEXCOORD5.zw + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[9u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[9u].xy), textureSize(dk_tex_b9, 0)) : textureSize(dk_tex_b9, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[9u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[9u].xy), textureSize(dk_tex_b9, 0)) : textureSize(dk_tex_b9, 0))))) / vec2(dk_sel((_688 == 1u), 0.666666686534881591796875, (dk_sel((_688 == 2u), 1.5, (dk_sel((_688 == 3u), 2.0, (dk_sel((_688 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_688 == 5u), 4.0, (dk_sel((_688 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_688 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _775 = g_sasrtOneX ? 0u : ((g_UboShared.v[1u].y >> 26u) & 7u);
    vec4 _798 = texture(dk_tex_b3, _532.zy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[10u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[10u].xy), textureSize(dk_tex_b10, 0)) : textureSize(dk_tex_b10, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[10u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[10u].xy), textureSize(dk_tex_b10, 0)) : textureSize(dk_tex_b10, 0))))) / vec2(dk_sel((_775 == 1u), 0.666666686534881591796875, (dk_sel((_775 == 2u), 1.5, (dk_sel((_775 == 3u), 2.0, (dk_sel((_775 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_775 == 5u), 4.0, (dk_sel((_775 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_775 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _916 = g_sasrtOneX ? 0u : ((g_UboShared.v[1u].z >> 26u) & 7u);
    vec4 _939 = texture(dk_tex_b4, DK_IN_in_var_TEXCOORD5.zw + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[11u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[11u].xy), textureSize(dk_tex_b11, 0)) : textureSize(dk_tex_b11, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[11u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[11u].xy), textureSize(dk_tex_b11, 0)) : textureSize(dk_tex_b11, 0))))) / vec2(dk_sel((_916 == 1u), 0.666666686534881591796875, (dk_sel((_916 == 2u), 1.5, (dk_sel((_916 == 3u), 2.0, (dk_sel((_916 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_916 == 5u), 4.0, (dk_sel((_916 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_916 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    vec4 _1001 = textureLod(dk_tex_b5, (((-_602.xyz) * _615.xxx) + _523.yzx).xyz, g_UboPixel.v[7u].x);
    uint _1148 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].y >> 26u) & 7u);
    vec4 _1171 = texture(dk_tex_b6, DK_IN_in_var_TEXCOORD5.xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[12u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[12u].xy), textureSize(dk_tex_b12, 0)) : textureSize(dk_tex_b12, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[12u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[12u].xy), textureSize(dk_tex_b12, 0)) : textureSize(dk_tex_b12, 0))))) / vec2(dk_sel((_1148 == 1u), 0.666666686534881591796875, (dk_sel((_1148 == 2u), 1.5, (dk_sel((_1148 == 3u), 2.0, (dk_sel((_1148 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_1148 == 5u), 4.0, (dk_sel((_1148 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_1148 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _1173 = g_sasrtConvKnown1 ? (g_sasrtConv1 & 15u) : ((g_UboShared.v[24u].y >> 16u) & 15u);
    uint _1175 = g_sasrtConvKnown1 ? ((g_sasrtConv1 >> 4u) & 7u) : ((g_UboShared.v[24u].y >> 13u) & 7u);
    int _1178 = g_sasrtConvKnown1 ? (int(g_sasrtConv1 << 19u) >> 26) : (int(g_UboShared.v[0u].y << 6u) >> 26);
    bool _1185;
    if (!((_1173 | _1175) != 0u))
    {
        _1185 = _1178 != 0;
    }
    else
    {
        _1185 = true;
    }
    _1185 = _1185 && ((g_sasrtPlainFetch >> 1u) & 1u) == 0u;
    vec4 _1304;
    SPIRV_CROSS_BRANCH
    if (_1185)
    {
        float _1188 = _1171.x;
        float _1192 = clamp(_1188, 0.0, 1.0);
        bool _1193 = _1192 >= 0.3764705955982208251953125;
        bool _1194 = _1192 >= 0.752941191196441650390625;
        bool _1196 = _1192 >= 0.2509804069995880126953125;
        float _1198 = dk_sel(_1193, (dk_sel(_1194, 0.0078125, 0.00390625)), (dk_sel(_1196, 0.001953125, 0.0009765625)));
        float _1204 = ((_1192 * 261120.0) * _1198) + (dk_sel(_1193, (dk_sel(_1194, (-1024.0), (-256.0))), (dk_sel(_1196, (-64.0), 0.0))));
        float _1216 = _1171.y;
        float _1220 = clamp(_1216, 0.0, 1.0);
        bool _1221 = _1220 >= 0.3764705955982208251953125;
        bool _1222 = _1220 >= 0.752941191196441650390625;
        bool _1224 = _1220 >= 0.2509804069995880126953125;
        float _1226 = dk_sel(_1221, (dk_sel(_1222, 0.0078125, 0.00390625)), (dk_sel(_1224, 0.001953125, 0.0009765625)));
        float _1232 = ((_1220 * 261120.0) * _1226) + (dk_sel(_1221, (dk_sel(_1222, (-1024.0), (-256.0))), (dk_sel(_1224, (-64.0), 0.0))));
        float _1244 = _1171.z;
        float _1248 = clamp(_1244, 0.0, 1.0);
        bool _1249 = _1248 >= 0.3764705955982208251953125;
        bool _1250 = _1248 >= 0.752941191196441650390625;
        bool _1252 = _1248 >= 0.2509804069995880126953125;
        float _1254 = dk_sel(_1249, (dk_sel(_1250, 0.0078125, 0.00390625)), (dk_sel(_1252, 0.001953125, 0.0009765625)));
        float _1260 = ((_1248 * 261120.0) * _1254) + (dk_sel(_1249, (dk_sel(_1250, (-1024.0), (-256.0))), (dk_sel(_1252, (-64.0), 0.0))));
        float _1272 = _1171.w;
        float _1276 = clamp(_1272, 0.0, 1.0);
        bool _1277 = _1276 >= 0.3764705955982208251953125;
        bool _1278 = _1276 >= 0.752941191196441650390625;
        bool _1280 = _1276 >= 0.2509804069995880126953125;
        float _1282 = dk_sel(_1277, (dk_sel(_1278, 0.0078125, 0.00390625)), (dk_sel(_1280, 0.001953125, 0.0009765625)));
        float _1288 = ((_1276 * 261120.0) * _1282) + (dk_sel(_1277, (dk_sel(_1278, (-1024.0), (-256.0))), (dk_sel(_1280, (-64.0), 0.0))));
        vec4 _1303 = vec4(dk_sel((((_1173 >> 0u) & 1u) != 0u), ((_1204 + trunc(_1204 * _1198)) * 0.000977517105638980865478515625), (dk_sel((((_1175 >> 0u) & 1u) != 0u), ((_1188 * 2.0) - 1.0), _1188))), dk_sel((((_1173 >> 1u) & 1u) != 0u), ((_1232 + trunc(_1232 * _1226)) * 0.000977517105638980865478515625), (dk_sel((((_1175 >> 1u) & 1u) != 0u), ((_1216 * 2.0) - 1.0), _1216))), dk_sel((((_1173 >> 2u) & 1u) != 0u), ((_1260 + trunc(_1260 * _1254)) * 0.000977517105638980865478515625), (dk_sel((((_1175 >> 2u) & 1u) != 0u), ((_1244 * 2.0) - 1.0), _1244))), dk_sel((((_1173 >> 3u) & 1u) != 0u), ((_1288 + trunc(_1288 * _1282)) * 0.000977517105638980865478515625), (dk_sel((((_1175 >> 3u) & 1u) != 0u), ((_1272 * 2.0) - 1.0), _1272)))) * exp2(float(_1178));
        _1304 = _1303;
    }
    else
    {
        _1304 = _1171;
    }
    float _1314 = g_UboPixel.v[36u].y * _1304.w;
    float _1315 = _1314 * g_UboPixel.v[36u].y;
    float _1322 = _1315 * DK_IN_in_var_TEXCOORD0.w;
    float _1781 = uintBitsToFloat(g_UboShared.v[34u].z);
    if (g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1322 < _1781), (dk_sel((DK_ALPHA_FUNC == 2u), (_1322 == _1781), (dk_sel((DK_ALPHA_FUNC == 3u), (_1322 <= _1781), (dk_sel((DK_ALPHA_FUNC == 4u), (_1322 > _1781), (dk_sel((DK_ALPHA_FUNC == 5u), (_1322 != _1781), (dk_sel((DK_ALPHA_FUNC == 6u), (_1322 >= _1781), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1322, _1781)))
        {
            discard;
        }
    }
    uint _235 = g_UboShared.v[0u].x & 67108863u;
    uint _323 = g_UboShared.v[0u].z & 67108863u;
    vec4 _524 = vec4(_523.x, _523.y, _523.z, _494.w);
    vec4 _595;
    _595.x = _532.x + (-1.0);
    vec4 _608;
    _608.z = _607;
    _608.w = g_UboPixel.v[43u].w * clamp(g_UboPixel.v[42u].y * ((-g_UboPixel.v[42u].x) - (-DK_IN_in_var_TEXCOORD4.y)), 0.0, 1.0);
    vec2 _627 = _187.ww;
    vec2 _628 = (-_608.zw) + _627;
    vec4 _631 = _556;
    _631.y = clamp(1.0 / (g_UboPixel.v[25u].w + (-1.0)), _464, _463);
    vec2 _636 = abs(_631.xz) + (-g_UboPixel.v[25u].xx);
    float _639 = abs(_628.x);
    float _640 = _639 * _639;
    vec4 _644 = _631;
    _644.z = clamp(1.0 / (g_UboPixel.v[25u].y - g_UboPixel.v[25u].x), _464, _463);
    vec3 _648 = clamp(vec4(_595.x, _636.x, _595.z, _636.y).ywx * _644.zzy, vec3(0.0), vec3(1.0));
    vec4 _649 = vec4(0.0, _648.x, _648.y, _648.z);
    float _651 = _640 * _640;
    float _654 = clamp((clamp(1.0 / g_UboPixel.v[25u].z, _464, _463) * _510) * _501.w, 0.0, 1.0);
    _649.x = _654;
    vec4 _659 = (-_649.wxyz) + _183.xxxx;
    float _662 = _659.y + (-_654);
    vec4 _663 = _490;
    _663.w = _662;
    float _664 = _654 * _654;
    _663.x = _664;
    vec2 _668 = _663.xy * _663.wy;
    uint _680 = g_UboShared.v[0u].w & 67108863u;
    uint _713 = g_sasrtConvKnown3 ? (g_sasrtConv3 & 15u) : ((g_UboShared.v[24u].w >> 16u) & 15u);
    uint _715 = g_sasrtConvKnown3 ? ((g_sasrtConv3 >> 4u) & 7u) : ((g_UboShared.v[24u].w >> 13u) & 7u);
    int _718 = g_sasrtConvKnown3 ? (int(g_sasrtConv3 << 19u) >> 26) : (int(g_UboShared.v[0u].w << 6u) >> 26);
    bool _725;
    if (!((_713 | _715) != 0u))
    {
        _725 = _718 != 0;
    }
    else
    {
        _725 = true;
    }
    _725 = _725 && ((g_sasrtPlainFetch >> 3u) & 1u) == 0u;
    vec4 _760;
    SPIRV_CROSS_BRANCH
    if (_725)
    {
        float _728 = _711.w;
        float _732 = clamp(_728, 0.0, 1.0);
        bool _733 = _732 >= 0.3764705955982208251953125;
        bool _734 = _732 >= 0.752941191196441650390625;
        bool _736 = _732 >= 0.2509804069995880126953125;
        float _738 = dk_sel(_733, (dk_sel(_734, 0.0078125, 0.00390625)), (dk_sel(_736, 0.001953125, 0.0009765625)));
        float _744 = ((_732 * 261120.0) * _738) + (dk_sel(_733, (dk_sel(_734, (-1024.0), (-256.0))), (dk_sel(_736, (-64.0), 0.0))));
        _760 = vec4(_169, _169, _169, dk_sel((((_713 >> 3u) & 1u) != 0u), ((_744 + trunc(_744 * _738)) * 0.000977517105638980865478515625), (dk_sel((((_715 >> 3u) & 1u) != 0u), ((_728 * 2.0) - 1.0), _728)))) * exp2(float(_718));
    }
    else
    {
        _760 = _711;
    }
    uint _767 = g_UboShared.v[1u].y & 67108863u;
    uint _800 = g_sasrtConvKnown5 ? (g_sasrtConv5 & 15u) : ((g_UboShared.v[25u].y >> 16u) & 15u);
    uint _802 = g_sasrtConvKnown5 ? ((g_sasrtConv5 >> 4u) & 7u) : ((g_UboShared.v[25u].y >> 13u) & 7u);
    int _805 = g_sasrtConvKnown5 ? (int(g_sasrtConv5 << 19u) >> 26) : (int(g_UboShared.v[1u].y << 6u) >> 26);
    bool _812;
    if (!((_800 | _802) != 0u))
    {
        _812 = _805 != 0;
    }
    else
    {
        _812 = true;
    }
    _812 = _812 && ((g_sasrtPlainFetch >> 5u) & 1u) == 0u;
    vec4 _903;
    SPIRV_CROSS_BRANCH
    if (_812)
    {
        float _815 = _798.x;
        float _819 = clamp(_815, 0.0, 1.0);
        bool _820 = _819 >= 0.3764705955982208251953125;
        bool _821 = _819 >= 0.752941191196441650390625;
        bool _823 = _819 >= 0.2509804069995880126953125;
        float _825 = dk_sel(_820, (dk_sel(_821, 0.0078125, 0.00390625)), (dk_sel(_823, 0.001953125, 0.0009765625)));
        float _831 = ((_819 * 261120.0) * _825) + (dk_sel(_820, (dk_sel(_821, (-1024.0), (-256.0))), (dk_sel(_823, (-64.0), 0.0))));
        float _843 = _798.y;
        float _847 = clamp(_843, 0.0, 1.0);
        bool _848 = _847 >= 0.3764705955982208251953125;
        bool _849 = _847 >= 0.752941191196441650390625;
        bool _851 = _847 >= 0.2509804069995880126953125;
        float _853 = dk_sel(_848, (dk_sel(_849, 0.0078125, 0.00390625)), (dk_sel(_851, 0.001953125, 0.0009765625)));
        float _859 = ((_847 * 261120.0) * _853) + (dk_sel(_848, (dk_sel(_849, (-1024.0), (-256.0))), (dk_sel(_851, (-64.0), 0.0))));
        float _871 = _798.z;
        float _875 = clamp(_871, 0.0, 1.0);
        bool _876 = _875 >= 0.3764705955982208251953125;
        bool _877 = _875 >= 0.752941191196441650390625;
        bool _879 = _875 >= 0.2509804069995880126953125;
        float _881 = dk_sel(_876, (dk_sel(_877, 0.0078125, 0.00390625)), (dk_sel(_879, 0.001953125, 0.0009765625)));
        float _887 = ((_875 * 261120.0) * _881) + (dk_sel(_876, (dk_sel(_877, (-1024.0), (-256.0))), (dk_sel(_879, (-64.0), 0.0))));
        _903 = vec4(dk_sel((((_800 >> 0u) & 1u) != 0u), ((_831 + trunc(_831 * _825)) * 0.000977517105638980865478515625), (dk_sel((((_802 >> 0u) & 1u) != 0u), ((_815 * 2.0) - 1.0), _815))), dk_sel((((_800 >> 1u) & 1u) != 0u), ((_859 + trunc(_859 * _853)) * 0.000977517105638980865478515625), (dk_sel((((_802 >> 1u) & 1u) != 0u), ((_843 * 2.0) - 1.0), _843))), dk_sel((((_800 >> 2u) & 1u) != 0u), ((_887 + trunc(_887 * _881)) * 0.000977517105638980865478515625), (dk_sel((((_802 >> 2u) & 1u) != 0u), ((_871 * 2.0) - 1.0), _871))), _169) * exp2(float(_805));
    }
    else
    {
        _903 = _798;
    }
    uint _908 = g_UboShared.v[1u].z & 67108863u;
    uint _941 = g_sasrtConvKnown6 ? (g_sasrtConv6 & 15u) : ((g_UboShared.v[25u].z >> 16u) & 15u);
    uint _943 = g_sasrtConvKnown6 ? ((g_sasrtConv6 >> 4u) & 7u) : ((g_UboShared.v[25u].z >> 13u) & 7u);
    int _946 = g_sasrtConvKnown6 ? (int(g_sasrtConv6 << 19u) >> 26) : (int(g_UboShared.v[1u].z << 6u) >> 26);
    bool _953;
    if (!((_941 | _943) != 0u))
    {
        _953 = _946 != 0;
    }
    else
    {
        _953 = true;
    }
    _953 = _953 && ((g_sasrtPlainFetch >> 6u) & 1u) == 0u;
    vec4 _988;
    SPIRV_CROSS_BRANCH
    if (_953)
    {
        float _956 = _939.w;
        float _960 = clamp(_956, 0.0, 1.0);
        bool _961 = _960 >= 0.3764705955982208251953125;
        bool _962 = _960 >= 0.752941191196441650390625;
        bool _964 = _960 >= 0.2509804069995880126953125;
        float _966 = dk_sel(_961, (dk_sel(_962, 0.0078125, 0.00390625)), (dk_sel(_964, 0.001953125, 0.0009765625)));
        float _972 = ((_960 * 261120.0) * _966) + (dk_sel(_961, (dk_sel(_962, (-1024.0), (-256.0))), (dk_sel(_964, (-64.0), 0.0))));
        _988 = vec4(_169, _169, _169, dk_sel((((_941 >> 3u) & 1u) != 0u), ((_972 + trunc(_972 * _966)) * 0.000977517105638980865478515625), (dk_sel((((_943 >> 3u) & 1u) != 0u), ((_956 * 2.0) - 1.0), _956)))) * exp2(float(_946));
    }
    else
    {
        _988 = _939;
    }
    _524.w = _988.w;
    uint _1003 = g_sasrtConvKnown4 ? (g_sasrtConv4 & 15u) : ((g_UboShared.v[25u].x >> 16u) & 15u);
    uint _1005 = g_sasrtConvKnown4 ? ((g_sasrtConv4 >> 4u) & 7u) : ((g_UboShared.v[25u].x >> 13u) & 7u);
    int _1008 = ((g_sasrtExp970 >> 7u) != 0u) ? (int(g_sasrtExp970 << 26u) >> 26) : (int(g_UboShared.v[17u].x << 6u) >> 26);
    bool _1015;
    if (!((_1003 | _1005) != 0u))
    {
        _1015 = _1008 != 0;
    }
    else
    {
        _1015 = true;
    }
    _1015 = _1015 && ((g_sasrtPlainFetch >> 4u) & 1u) == 0u;
    vec4 _1134;
    SPIRV_CROSS_BRANCH
    if (_1015)
    {
        float _1018 = _1001.x;
        float _1022 = clamp(_1018, 0.0, 1.0);
        bool _1023 = _1022 >= 0.3764705955982208251953125;
        bool _1024 = _1022 >= 0.752941191196441650390625;
        bool _1026 = _1022 >= 0.2509804069995880126953125;
        float _1028 = dk_sel(_1023, (dk_sel(_1024, 0.0078125, 0.00390625)), (dk_sel(_1026, 0.001953125, 0.0009765625)));
        float _1034 = ((_1022 * 261120.0) * _1028) + (dk_sel(_1023, (dk_sel(_1024, (-1024.0), (-256.0))), (dk_sel(_1026, (-64.0), 0.0))));
        float _1046 = _1001.y;
        float _1050 = clamp(_1046, 0.0, 1.0);
        bool _1051 = _1050 >= 0.3764705955982208251953125;
        bool _1052 = _1050 >= 0.752941191196441650390625;
        bool _1054 = _1050 >= 0.2509804069995880126953125;
        float _1056 = dk_sel(_1051, (dk_sel(_1052, 0.0078125, 0.00390625)), (dk_sel(_1054, 0.001953125, 0.0009765625)));
        float _1062 = ((_1050 * 261120.0) * _1056) + (dk_sel(_1051, (dk_sel(_1052, (-1024.0), (-256.0))), (dk_sel(_1054, (-64.0), 0.0))));
        float _1074 = _1001.z;
        float _1078 = clamp(_1074, 0.0, 1.0);
        bool _1079 = _1078 >= 0.3764705955982208251953125;
        bool _1080 = _1078 >= 0.752941191196441650390625;
        bool _1082 = _1078 >= 0.2509804069995880126953125;
        float _1084 = dk_sel(_1079, (dk_sel(_1080, 0.0078125, 0.00390625)), (dk_sel(_1082, 0.001953125, 0.0009765625)));
        float _1090 = ((_1078 * 261120.0) * _1084) + (dk_sel(_1079, (dk_sel(_1080, (-1024.0), (-256.0))), (dk_sel(_1082, (-64.0), 0.0))));
        float _1102 = _1001.w;
        float _1106 = clamp(_1102, 0.0, 1.0);
        bool _1107 = _1106 >= 0.3764705955982208251953125;
        bool _1108 = _1106 >= 0.752941191196441650390625;
        bool _1110 = _1106 >= 0.2509804069995880126953125;
        float _1112 = dk_sel(_1107, (dk_sel(_1108, 0.0078125, 0.00390625)), (dk_sel(_1110, 0.001953125, 0.0009765625)));
        float _1118 = ((_1106 * 261120.0) * _1112) + (dk_sel(_1107, (dk_sel(_1108, (-1024.0), (-256.0))), (dk_sel(_1110, (-64.0), 0.0))));
        vec4 _1133 = vec4(dk_sel((((_1003 >> 0u) & 1u) != 0u), ((_1034 + trunc(_1034 * _1028)) * 0.000977517105638980865478515625), (dk_sel((((_1005 >> 0u) & 1u) != 0u), ((_1018 * 2.0) - 1.0), _1018))), dk_sel((((_1003 >> 1u) & 1u) != 0u), ((_1062 + trunc(_1062 * _1056)) * 0.000977517105638980865478515625), (dk_sel((((_1005 >> 1u) & 1u) != 0u), ((_1046 * 2.0) - 1.0), _1046))), dk_sel((((_1003 >> 2u) & 1u) != 0u), ((_1090 + trunc(_1090 * _1084)) * 0.000977517105638980865478515625), (dk_sel((((_1005 >> 2u) & 1u) != 0u), ((_1074 * 2.0) - 1.0), _1074))), dk_sel((((_1003 >> 3u) & 1u) != 0u), ((_1118 + trunc(_1118 * _1112)) * 0.000977517105638980865478515625), (dk_sel((((_1005 >> 3u) & 1u) != 0u), ((_1102 * 2.0) - 1.0), _1102)))) * exp2(float(_1008));
        _1134 = _1133;
    }
    else
    {
        _1134 = _1001;
    }
    uint _1140 = g_UboShared.v[0u].y & 67108863u;
    vec4 _1309;
    _1309.w = g_UboPixel.v[37u].x * g_UboPixel.v[255u].y;
    vec4 _1316 = vec4(_651, 0.0, _1315, _760.w);
    _1316.y = clamp(1.0 / _1134.w, _464, _463);
    vec4 _1323;
    _1323.w = _1322;
    vec3 _1337 = _1316.yyy * _1134.xyz;
    vec4 _1338 = vec4(_1337.x, _1337.y, _1337.z, 0.0);
    vec4 _1340 = vec4(0.0, 0.0, 2.0 - g_UboPixel.v[32u].w, _662);
    vec3 _1342 = -_524.xzy;
    vec3 _1346 = _1342 + g_UboPixel.v[31u].zyx;
    float _1348 = _506.y;
    vec4 _1350;
    _1350.w = g_UboPixel.v[10u].w * _1348;
    vec3 _1354 = _1342 + g_UboPixel.v[20u].zyx;
    vec4 _1360;
    _1360.x = g_UboPixel.v[23u].x - _523.y;
    vec3 _1364 = _1342 + g_UboPixel.v[34u].zyx;
    _1360.y = g_UboPixel.v[23u].y - _523.z;
    vec3 _1375 = _1364.xzy;
    _1360.z = g_UboPixel.v[23u].z - _523.x;
    float _1382 = dot(_1360.zxy, _1360.zxy);
    _1340.y = sqrt(_491);
    vec3 _1396 = _1354.xzy;
    vec4 _1401;
    _1401.z = clamp(inversesqrt(abs(_1382)), _464, _463);
    vec3 _1402 = _1346.xzy;
    float _1406 = clamp(inversesqrt(abs(dot(_1396, _1396))), _464, _463);
    vec4 _1413;
    _1413.x = clamp(inversesqrt(abs(dot(_1402, _1402))), _464, _463);
    vec4 _1420;
    _1420.x = clamp(inversesqrt(abs(dot(_1375, _1375))), _464, _463);
    _1340.x = clamp(log2(abs((_542 * g_UboPixel.v[37u].w) + g_UboPixel.v[38u].w)), _464, _463);
    vec2 _1430 = _1340.yx * _187.yx;
    vec2 _1434 = _1430.xx * g_UboPixel.v[37u].yz;
    vec4 _1436;
    _1436.x = _1406 * _1354.x;
    vec3 _1439 = _570.yyy * g_UboPixel.v[32u].xyz;
    vec4 _1445 = vec4(_1439.x, _1439.y, _1439.z, _1309.w).xzyw * _1340.zzzy;
    vec4 _1448 = vec4(0.0, exp2(_1434.x), exp2(_1434.y), _988.w);
    _1448.x = exp2(_1445.w);
    vec3 _1464 = _187.www;
    _1436.y = _1406 * _1354.y;
    _1436.z = _1406 * _1354.z;
    vec4 _1482;
    _1482.x = dot(_606, g_UboPixel.v[20u].zxy);
    _1482.y = dot(_606, g_UboPixel.v[23u].zxy);
    vec3 _1486 = _602.yxz;
    vec4 _1491;
    _1491.x = dot(_1486, g_UboPixel.v[12u].yxz);
    _1491.y = dot(_1486, g_UboPixel.v[14u].yxz);
    _1491.z = dot(_1486, g_UboPixel.v[13u].yxz);
    vec4 _1504 = _602.xzyz * _602.xzzx;
    vec3 _1505 = _1504.zyw;
    float _1515 = _602.y;
    float _1516 = _602.x * _1515;
    vec4 _1523 = vec4(g_UboPixel.v[15u].x * _1516, dot(_1505, g_UboPixel.v[15u].yzw), dot(_1505, g_UboPixel.v[16u].yzw), dot(_1505, g_UboPixel.v[17u].yzw));
    vec4 _1528;
    _1528.z = ((-_1515) * _1515) + _1504.x;
    vec4 _1541 = _1523;
    _1541.y = g_UboPixel.v[16u].x * _1516;
    vec3 _1544 = (((_1528.zzz * g_UboPixel.v[18u].xyz) + ((_524.www * g_UboPixel.v[8u].xzy) + ((_1350.www * (min(DK_IN_in_var_TEXCOORD0.xyz, g_UboPixel.v[10u].xyz).xyz + (-DK_IN_in_var_TEXCOORD0.xyz)).xyz) + DK_IN_in_var_TEXCOORD0.xyz).xzy).xzy).xyz + _1523.yzw).xzy + _1491.xyz;
    _1541.z = g_UboPixel.v[17u].x * _1516;
    vec3 _1550 = _1544.xzy + _1541.xyz;
    vec4 _1553 = _1316;
    _1553.y = g_UboPixel.v[11u].x * _1348;
    _1482.z = dot(_606, g_UboPixel.v[31u].zxy);
    vec4 _1560;
    _1560.x = g_UboPixel.v[12u].w + _1550.x;
    vec3 _1562 = max(_1482.zyx, _548);
    vec4 _1563 = vec4(_1562.x, _1562.y, 0.0, _1562.z);
    _1560.z = g_UboPixel.v[14u].w + _1550.z;
    vec4 _1570 = max(vec4(dot(_606, (_1364.xyz * _1420.xxx).xzy), dot(_606, (_1346.xyz * _1413.xxx).xzy), dot(_606, (_1360.xyz * _1401.zzz).zxy), dot(_606, _1436.xzy)).wzxy, _183.yyyy);
    _1560.y = g_UboPixel.v[13u].w + _1550.y;
    _1338.w = _651 * _639;
    vec4 _1579;
    _1579.x = exp2(_1430.y);
    vec4 _1588 = _1338 * g_UboPixel.v[6u].wwwy;
    _1553.x = clamp(_1588.w + g_UboPixel.v[6u].z, 0.0, 1.0);
    vec2 _1604 = (-_1553.xy) + _627;
    float _1609 = _1604.x;
    _1579.z = _1609 * DK_IN_in_var_TEXCOORD1.w;
    vec3 _1624 = _649.yzw * _649.yzw;
    vec4 _1625 = vec4(0.0, _1624.x, _1624.y, _1624.z);
    vec3 _1630 = _570.www * g_UboPixel.v[35u].xyz;
    vec4 _1631 = vec4(_1630.x, _1630.y, _1630.z, 0.0);
    vec3 _1636 = _570.zzz * g_UboPixel.v[21u].xzy;
    vec4 _1637 = vec4(_1636.x, _1636.y, _1636.z, 0.0);
    vec3 _1638 = (((_1448.xyz + _183.zzz).xyz * g_UboPixel.v[41u].www) + _1464).xzy;
    vec3 _1640 = (-_1638) + _1464;
    vec3 _1641 = _628.yyy;
    vec3 _1642 = _1638 * _1641;
    vec4 _1643 = vec4(_1642.x, _1642.y, _1642.z, 0.0);
    vec4 _1646 = vec4(clamp(log2(abs(_1570.x)), _464, _463), clamp(log2(abs(_1570.y)), _464, _463), clamp(log2(abs(_1570.w)), _464, _463), clamp(log2(abs(_1570.z)), _464, _463)).xzwy * g_UboPixel.v[6u].xxxx;
    vec3 _1650 = _659.xzw + (-_649.wyz);
    vec4 _1651 = vec4(0.0, _1650.x, _1650.y, _1650.z);
    _1637.w = (_668.x * _1624.z) * _1650.x;
    _1625.x = exp2(_1646.x);
    vec3 _1665 = ((vec4(vec2(0.0).x, vec2(0.0).y, _668.x, _668.y).xyw + _187.zzw).zzz * g_UboPixel.v[38u].xzy) + (_1579.xxx * g_UboPixel.v[39u].xyz).xzy;
    vec4 _1666 = vec4(0.0, 0.0, _1665.z, _1553.w);
    vec4 _1669 = _1637.zyxw * _1625.xxxy;
    _1631.w = (_1669.w * _1650.y) * _1624.y;
    _1651.x = exp2(_1646.z);
    vec4 _1681 = _1631.xzyw * _1651.xxxw;
    _1643.w = exp2(_1646.y);
    _1563.z = exp2(_1646.w);
    vec3 _1696 = ((_1681.www * g_UboPixel.v[24u].xyz).xzy * _903.xzy).xzy;
    vec3 _1709 = (_1637.xzy * _1563.www) + ((_1696 * _1563.yyy) + (((_1439.xyz * g_UboPixel.v[32u].www).xyz * _1562.xxx) + _1560.xyz).xyz).xyz;
    vec4 _1710 = vec4(_1709.x, _1709.y, _1709.z, 0.0);
    vec3 _1718 = ((_1445.xyz * _1643.www) + ((_1696 * _1563.zzz) + _1669.zxy).xzy).xzy + _1681.xzy;
    _1710.w = (_1588.x * _1604.y) + _1718.x;
    vec2 _1733 = _1579.zz * ((_1588.yz * _1604.yy) + _1718.yz).xy;
    vec4 _1734 = vec4(0.0, _1733.x, _1733.y, _170.w);
    _1666.x = _1640.x * _1665.x;
    vec4 _1739 = _1710 * _599.wwww;
    _1734.x = _1739.w * _1609;
    _1666.y = _1640.y * _1665.y;
    vec4 _1761 = _1666;
    _1761.z = _1640.z * _1665.z;
    vec3 _1775 = ((_1761.xyz * _1641) + ((_608.www * g_UboPixel.v[43u].xyz) + (_1643.xzy * ((_1739.xyz * _1304.xyz) + (_1734.xyz * _1666.www).xyz).xyz).xyz).xzy).xzy * g_UboPixel.v[4u].xxx;
    vec4 _1776 = vec4(_1775.x, _1775.y, _1775.z, _1323.w);
    if (!g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1322 < _1781), (dk_sel((DK_ALPHA_FUNC == 2u), (_1322 == _1781), (dk_sel((DK_ALPHA_FUNC == 3u), (_1322 <= _1781), (dk_sel((DK_ALPHA_FUNC == 4u), (_1322 > _1781), (dk_sel((DK_ALPHA_FUNC == 5u), (_1322 != _1781), (dk_sel((DK_ALPHA_FUNC == 6u), (_1322 >= _1781), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1322, _1781)))
        {
            discard;
        }
    }
    bool _1808;
    if (_143)
    {
        _1808 = _1322 <= 0.0;
    }
    else
    {
        _1808 = false;
    }
    bool _1815;
    if (_1808)
    {
        _1815 = !any(isnan(_1775.xyz));
    }
    else
    {
        _1815 = false;
    }
    bool _1824;
    if (!_1815)
    {
        bool _1823;
        if (_145)
        {
            _1823 = all(lessThanEqual(_1776, vec4(0.0)));
        }
        else
        {
            _1823 = false;
        }
        _1824 = _1823;
    }
    else
    {
        _1824 = true;
    }
    if (_1824)
    {
        discard;
    }
    uint _1828 = (g_banjoTargetBias >> 0u) & 63u;
    bool _1829 = _1828 != 0u;
    float _1838;
    if (_1829)
    {
        _1838 = pow(2.0, float(int(_1828 << 26u) >> 26));
    }
    else
    {
        _1838 = 1.0;
    }
    vec4 _1845;
    if (dk_sel(_1829, _146, false))
    {
        vec3 _1843 = _1775.xyz * _1838;
        _1845 = vec4(_1843.x, _1843.y, _1843.z, _1323.w);
    }
    else
    {
        _1845 = _1776;
    }
    vec4 _1868;
    if (((g_banjoTargetGamma >> 0u) & 1u) != 0u)
    {
        vec3 _1853 = clamp(_1845.xyz, vec3(0.0), vec3(1.0)) * 1024.0;
        vec3 _1866 = mix(mix(mix(_1853, (_1853 + vec3(64.0)) * vec3(0.5), greaterThanEqual(_1853, vec3(64.0))), (_1853 + vec3(256.0)) * vec3(0.25), greaterThanEqual(_1853, vec3(128.0))), (_1853 + vec3(1024.0)) * vec3(0.125), greaterThanEqual(_1853, vec3(512.0))) * vec3(0.0039215688593685626983642578125);
        _1868 = vec4(_1866.x, _1866.y, _1866.z, _1845.w);
    }
    else
    {
        _1868 = _1845;
    }
    vec4 _1875;
    if (_1829)
    {
        vec4 _1874 = _1868;
        _1874.w = clamp(_1868.w * _1838, 0.0, 1.0);
        _1875 = _1874;
    }
    else
    {
        _1875 = _1868;
    }
    uint _1877 = (g_banjoOutputTrim >> 0u) & 15u;
    out_var_SV_Target0 = mix(_1875, vec4(dk_sel(_147, 60000.0, 0.0)), bvec4((_1877 & 1u) != 0u, (_1877 & 2u) != 0u, (_1877 & 4u) != 0u, (_1877 & 8u) != 0u));
    if (g_banjoTxq == 2u && g_dkTxqBad)
    {
        out_var_SV_Target0 = vec4(1.0, 0.0, 1.0, 1.0);
    }
    if (((g_ult7e3 >> 0u) & 1u) != 0u) { out_var_SV_Target0 = dk_clamp7e3(out_var_SV_Target0); }
}

