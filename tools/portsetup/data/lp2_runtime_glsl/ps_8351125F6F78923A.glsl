#version 460
// banjo-dk ubo=0xe ssbo=0x0 tex=0 texb=0:12:396,1:8:392,2:0:384,3:272:400,4:4:388,5:12:65535,6:8:65535,7:0:65535,8:4:65535 txq=0x1e0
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
layout(binding = 3) uniform samplerCube dk_tex_b3;
layout(binding = 4) uniform sampler2D dk_tex_b4;
layout(binding = 5) uniform sampler2D dk_tex_b5;
layout(binding = 6) uniform sampler2D dk_tex_b6;
layout(binding = 7) uniform sampler2D dk_tex_b7;
layout(binding = 8) uniform sampler2D dk_tex_b8;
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
const bool _130 = (g_banjoBlendSkip == 1u);
const bool _132 = (g_banjoBlendSkip == 2u);
const bool _133 = (g_banjoTargetBiasRgb != 0u);
const bool _134 = (g_banjoTrimPoison != 0u);
vec4 _158;
float _159;
vec4 _160;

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
    vec4 _164 = DK_IN_in_var_TEXCOORD1;
    vec4 _173 = vec4(0.5, g_UboPixel.v[254u].y, 2.0, 0.0);
    vec2 _191 = (((gl_FragCoord.xy / vec2((g_sasrtOneX ? 1.0 : uintBitsToFloat(g_UboShared.v[83u].z)))) - vec2(0.5)) - vec2(uintBitsToFloat(g_UboShared.v[84u].x), uintBitsToFloat(g_UboShared.v[84u].y))) * vec2(dk_sel(gl_FrontFacing, 1.0, (-1.0)), 1.0);
    vec4 _206;
    _206.y = (g_UboPixel.v[0u].x + 0.5) + abs(_191.y);
    _206.x = 0.5 + abs(_191.x);
    uint _227 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].w >> 26u) & 7u);
    vec4 _250 = texture(dk_tex_b0, (DK_IN_in_var_TEXCOORD5.zw * g_UboPixel.v[7u].ww).xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[5u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[5u].xy), textureSize(dk_tex_b5, 0)) : textureSize(dk_tex_b5, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[5u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[5u].xy), textureSize(dk_tex_b5, 0)) : textureSize(dk_tex_b5, 0))))) / vec2(dk_sel((_227 == 1u), 0.666666686534881591796875, (dk_sel((_227 == 2u), 1.5, (dk_sel((_227 == 3u), 2.0, (dk_sel((_227 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_227 == 5u), 4.0, (dk_sel((_227 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_227 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _252 = g_sasrtConvKnown3 ? (g_sasrtConv3 & 15u) : ((g_UboShared.v[24u].w >> 16u) & 15u);
    uint _254 = g_sasrtConvKnown3 ? ((g_sasrtConv3 >> 4u) & 7u) : ((g_UboShared.v[24u].w >> 13u) & 7u);
    int _257 = g_sasrtConvKnown3 ? (int(g_sasrtConv3 << 19u) >> 26) : (int(g_UboShared.v[0u].w << 6u) >> 26);
    bool _264;
    if (!((_252 | _254) != 0u))
    {
        _264 = _257 != 0;
    }
    else
    {
        _264 = true;
    }
    _264 = _264 && ((g_sasrtPlainFetch >> 3u) & 1u) == 0u;
    vec4 _327;
    SPIRV_CROSS_BRANCH
    if (_264)
    {
        float _267 = _250.x;
        float _271 = clamp(_267, 0.0, 1.0);
        bool _272 = _271 >= 0.3764705955982208251953125;
        bool _273 = _271 >= 0.752941191196441650390625;
        bool _275 = _271 >= 0.2509804069995880126953125;
        float _277 = dk_sel(_272, (dk_sel(_273, 0.0078125, 0.00390625)), (dk_sel(_275, 0.001953125, 0.0009765625)));
        float _283 = ((_271 * 261120.0) * _277) + (dk_sel(_272, (dk_sel(_273, (-1024.0), (-256.0))), (dk_sel(_275, (-64.0), 0.0))));
        float _295 = _250.y;
        float _299 = clamp(_295, 0.0, 1.0);
        bool _300 = _299 >= 0.3764705955982208251953125;
        bool _301 = _299 >= 0.752941191196441650390625;
        bool _303 = _299 >= 0.2509804069995880126953125;
        float _305 = dk_sel(_300, (dk_sel(_301, 0.0078125, 0.00390625)), (dk_sel(_303, 0.001953125, 0.0009765625)));
        float _311 = ((_299 * 261120.0) * _305) + (dk_sel(_300, (dk_sel(_301, (-1024.0), (-256.0))), (dk_sel(_303, (-64.0), 0.0))));
        _327 = vec4(dk_sel((((_252 >> 0u) & 1u) != 0u), ((_283 + trunc(_283 * _277)) * 0.000977517105638980865478515625), (dk_sel((((_254 >> 0u) & 1u) != 0u), ((_267 * 2.0) - 1.0), _267))), dk_sel((((_252 >> 1u) & 1u) != 0u), ((_311 + trunc(_311 * _305)) * 0.000977517105638980865478515625), (dk_sel((((_254 >> 1u) & 1u) != 0u), ((_295 * 2.0) - 1.0), _295))), _159, _159) * exp2(float(_257));
    }
    else
    {
        _327 = _250;
    }
    uint _340 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].z >> 26u) & 7u);
    vec4 _363 = texture(dk_tex_b1, DK_IN_in_var_TEXCOORD5.zw + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[6u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[6u].xy), textureSize(dk_tex_b6, 0)) : textureSize(dk_tex_b6, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[6u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[6u].xy), textureSize(dk_tex_b6, 0)) : textureSize(dk_tex_b6, 0))))) / vec2(dk_sel((_340 == 1u), 0.666666686534881591796875, (dk_sel((_340 == 2u), 1.5, (dk_sel((_340 == 3u), 2.0, (dk_sel((_340 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_340 == 5u), 4.0, (dk_sel((_340 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_340 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _365 = g_sasrtConvKnown2 ? (g_sasrtConv2 & 15u) : ((g_UboShared.v[24u].z >> 16u) & 15u);
    uint _367 = g_sasrtConvKnown2 ? ((g_sasrtConv2 >> 4u) & 7u) : ((g_UboShared.v[24u].z >> 13u) & 7u);
    int _370 = g_sasrtConvKnown2 ? (int(g_sasrtConv2 << 19u) >> 26) : (int(g_UboShared.v[0u].z << 6u) >> 26);
    bool _377;
    if (!((_365 | _367) != 0u))
    {
        _377 = _370 != 0;
    }
    else
    {
        _377 = true;
    }
    _377 = _377 && ((g_sasrtPlainFetch >> 2u) & 1u) == 0u;
    vec4 _440;
    SPIRV_CROSS_BRANCH
    if (_377)
    {
        float _380 = _363.x;
        float _384 = clamp(_380, 0.0, 1.0);
        bool _385 = _384 >= 0.3764705955982208251953125;
        bool _386 = _384 >= 0.752941191196441650390625;
        bool _388 = _384 >= 0.2509804069995880126953125;
        float _390 = dk_sel(_385, (dk_sel(_386, 0.0078125, 0.00390625)), (dk_sel(_388, 0.001953125, 0.0009765625)));
        float _396 = ((_384 * 261120.0) * _390) + (dk_sel(_385, (dk_sel(_386, (-1024.0), (-256.0))), (dk_sel(_388, (-64.0), 0.0))));
        float _408 = _363.y;
        float _412 = clamp(_408, 0.0, 1.0);
        bool _413 = _412 >= 0.3764705955982208251953125;
        bool _414 = _412 >= 0.752941191196441650390625;
        bool _416 = _412 >= 0.2509804069995880126953125;
        float _418 = dk_sel(_413, (dk_sel(_414, 0.0078125, 0.00390625)), (dk_sel(_416, 0.001953125, 0.0009765625)));
        float _424 = ((_412 * 261120.0) * _418) + (dk_sel(_413, (dk_sel(_414, (-1024.0), (-256.0))), (dk_sel(_416, (-64.0), 0.0))));
        _440 = vec4(dk_sel((((_365 >> 0u) & 1u) != 0u), ((_396 + trunc(_396 * _390)) * 0.000977517105638980865478515625), (dk_sel((((_367 >> 0u) & 1u) != 0u), ((_380 * 2.0) - 1.0), _380))), dk_sel((((_365 >> 1u) & 1u) != 0u), ((_424 + trunc(_424 * _418)) * 0.000977517105638980865478515625), (dk_sel((((_367 >> 1u) & 1u) != 0u), ((_408 * 2.0) - 1.0), _408))), _159, _159) * exp2(float(_370));
    }
    else
    {
        _440 = _363;
    }
    uint _455 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].x >> 26u) & 7u);
    vec4 _478 = texture(dk_tex_b2, (_206.xy * g_UboPixel.v[5u].zw).xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[7u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[7u].xy), textureSize(dk_tex_b7, 0)) : textureSize(dk_tex_b7, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[7u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[7u].xy), textureSize(dk_tex_b7, 0)) : textureSize(dk_tex_b7, 0))))) / vec2(dk_sel((_455 == 1u), 0.666666686534881591796875, (dk_sel((_455 == 2u), 1.5, (dk_sel((_455 == 3u), 2.0, (dk_sel((_455 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_455 == 5u), 4.0, (dk_sel((_455 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_455 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _480 = g_sasrtConvKnown0 ? (g_sasrtConv0 & 15u) : ((g_UboShared.v[24u].x >> 16u) & 15u);
    uint _482 = g_sasrtConvKnown0 ? ((g_sasrtConv0 >> 4u) & 7u) : ((g_UboShared.v[24u].x >> 13u) & 7u);
    int _485 = g_sasrtConvKnown0 ? (int(g_sasrtConv0 << 19u) >> 26) : (int(g_UboShared.v[0u].x << 6u) >> 26);
    bool _492;
    if (!((_480 | _482) != 0u))
    {
        _492 = _485 != 0;
    }
    else
    {
        _492 = true;
    }
    _492 = _492 && ((g_sasrtPlainFetch >> 0u) & 1u) == 0u;
    vec4 _555;
    SPIRV_CROSS_BRANCH
    if (_492)
    {
        float _495 = _478.z;
        float _499 = clamp(_495, 0.0, 1.0);
        bool _500 = _499 >= 0.3764705955982208251953125;
        bool _501 = _499 >= 0.752941191196441650390625;
        bool _503 = _499 >= 0.2509804069995880126953125;
        float _505 = dk_sel(_500, (dk_sel(_501, 0.0078125, 0.00390625)), (dk_sel(_503, 0.001953125, 0.0009765625)));
        float _511 = ((_499 * 261120.0) * _505) + (dk_sel(_500, (dk_sel(_501, (-1024.0), (-256.0))), (dk_sel(_503, (-64.0), 0.0))));
        float _523 = _478.w;
        float _527 = clamp(_523, 0.0, 1.0);
        bool _528 = _527 >= 0.3764705955982208251953125;
        bool _529 = _527 >= 0.752941191196441650390625;
        bool _531 = _527 >= 0.2509804069995880126953125;
        float _533 = dk_sel(_528, (dk_sel(_529, 0.0078125, 0.00390625)), (dk_sel(_531, 0.001953125, 0.0009765625)));
        float _539 = ((_527 * 261120.0) * _533) + (dk_sel(_528, (dk_sel(_529, (-1024.0), (-256.0))), (dk_sel(_531, (-64.0), 0.0))));
        _555 = vec4(_159, _159, dk_sel((((_480 >> 2u) & 1u) != 0u), ((_511 + trunc(_511 * _505)) * 0.000977517105638980865478515625), (dk_sel((((_482 >> 2u) & 1u) != 0u), ((_495 * 2.0) - 1.0), _495))), dk_sel((((_480 >> 3u) & 1u) != 0u), ((_539 + trunc(_539 * _533)) * 0.000977517105638980865478515625), (dk_sel((((_482 >> 3u) & 1u) != 0u), ((_523 * 2.0) - 1.0), _523)))) * exp2(float(_485));
    }
    else
    {
        _555 = _478;
    }
    vec2 _566 = max(_555.zw, g_UboPixel.v[10u].yz);
    float _571 = uintBitsToFloat(g_UboShared.v[83u].w);
    float _572 = -_571;
    vec4 _574;
    _574.x = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD3.zxy, DK_IN_in_var_TEXCOORD3.zxy))), _572, _571);
    float _584 = _566.y;
    vec3 _586 = (DK_IN_in_var_TEXCOORD4.xyz + (-g_UboPixel.v[8u].xyz)).zxy;
    float _591 = _566.x;
    vec4 _599;
    _599.x = clamp(inversesqrt(abs(dot(_164.zxy, _164.zxy))), _572, _571);
    vec4 _606 = _164;
    _606.x = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD2.zxy, DK_IN_in_var_TEXCOORD2.zxy))), _572, _571);
    vec4 _610 = (vec4(_327.x, _327.y, _440.x, _440.y).yxwz * _173.zzzz) + vec4(-1.0);
    vec2 _615 = (_610.xy * g_UboPixel.v[7u].zz) + _610.zw;
    vec2 _621 = _615.yx;
    vec2 _622 = _621 * _621;
    float _623 = max(_591, _584);
    vec4 _626;
    _626.y = _623 * g_UboPixel.v[10u].x;
    _626.x = _622.x - _622.y;
    vec2 _632 = vec2(1.0) - _626.xy;
    vec4 _639;
    _639.x = sqrt(abs(_632.x));
    vec3 _644 = ((_599.xxx * _164.xyz).xyz * _639.xxx) + ((_606.xxx * DK_IN_in_var_TEXCOORD2.xyz).xzy * _615.yyy).xzy;
    vec4 _645 = vec4(_644.x, 0.0, _644.z, _606.w);
    vec3 _650 = ((_574.xxx * DK_IN_in_var_TEXCOORD3.xyz).xyz * _615.xxx) + _644.xyz;
    vec3 _651 = _650.zxy;
    _645.y = clamp(inversesqrt(abs(dot(_586, _586))), _572, _571);
    vec3 _658 = _586 * _645.yyy;
    vec4 _662 = _645;
    _662.x = clamp(inversesqrt(abs(dot(_651, _651))), _572, _571);
    vec3 _665 = _650.xyz * _662.xxx;
    vec3 _668 = _665.zxy;
    float _669 = dot(_658.xyz, _668);
    vec4 _675 = _662;
    _675.x = _669 + _669;
    vec4 _694 = textureLod(dk_tex_b3, (((-_665.xyz) * _675.xxx) + _658.yzx).xyz, g_UboPixel.v[7u].x);
    uint _841 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].y >> 26u) & 7u);
    vec4 _864 = texture(dk_tex_b4, DK_IN_in_var_TEXCOORD5.xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[8u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[8u].xy), textureSize(dk_tex_b8, 0)) : textureSize(dk_tex_b8, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[8u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[8u].xy), textureSize(dk_tex_b8, 0)) : textureSize(dk_tex_b8, 0))))) / vec2(dk_sel((_841 == 1u), 0.666666686534881591796875, (dk_sel((_841 == 2u), 1.5, (dk_sel((_841 == 3u), 2.0, (dk_sel((_841 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_841 == 5u), 4.0, (dk_sel((_841 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_841 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _866 = g_sasrtConvKnown1 ? (g_sasrtConv1 & 15u) : ((g_UboShared.v[24u].y >> 16u) & 15u);
    uint _868 = g_sasrtConvKnown1 ? ((g_sasrtConv1 >> 4u) & 7u) : ((g_UboShared.v[24u].y >> 13u) & 7u);
    int _871 = g_sasrtConvKnown1 ? (int(g_sasrtConv1 << 19u) >> 26) : (int(g_UboShared.v[0u].y << 6u) >> 26);
    bool _878;
    if (!((_866 | _868) != 0u))
    {
        _878 = _871 != 0;
    }
    else
    {
        _878 = true;
    }
    _878 = _878 && ((g_sasrtPlainFetch >> 1u) & 1u) == 0u;
    vec4 _997;
    SPIRV_CROSS_BRANCH
    if (_878)
    {
        float _881 = _864.x;
        float _885 = clamp(_881, 0.0, 1.0);
        bool _886 = _885 >= 0.3764705955982208251953125;
        bool _887 = _885 >= 0.752941191196441650390625;
        bool _889 = _885 >= 0.2509804069995880126953125;
        float _891 = dk_sel(_886, (dk_sel(_887, 0.0078125, 0.00390625)), (dk_sel(_889, 0.001953125, 0.0009765625)));
        float _897 = ((_885 * 261120.0) * _891) + (dk_sel(_886, (dk_sel(_887, (-1024.0), (-256.0))), (dk_sel(_889, (-64.0), 0.0))));
        float _909 = _864.y;
        float _913 = clamp(_909, 0.0, 1.0);
        bool _914 = _913 >= 0.3764705955982208251953125;
        bool _915 = _913 >= 0.752941191196441650390625;
        bool _917 = _913 >= 0.2509804069995880126953125;
        float _919 = dk_sel(_914, (dk_sel(_915, 0.0078125, 0.00390625)), (dk_sel(_917, 0.001953125, 0.0009765625)));
        float _925 = ((_913 * 261120.0) * _919) + (dk_sel(_914, (dk_sel(_915, (-1024.0), (-256.0))), (dk_sel(_917, (-64.0), 0.0))));
        float _937 = _864.z;
        float _941 = clamp(_937, 0.0, 1.0);
        bool _942 = _941 >= 0.3764705955982208251953125;
        bool _943 = _941 >= 0.752941191196441650390625;
        bool _945 = _941 >= 0.2509804069995880126953125;
        float _947 = dk_sel(_942, (dk_sel(_943, 0.0078125, 0.00390625)), (dk_sel(_945, 0.001953125, 0.0009765625)));
        float _953 = ((_941 * 261120.0) * _947) + (dk_sel(_942, (dk_sel(_943, (-1024.0), (-256.0))), (dk_sel(_945, (-64.0), 0.0))));
        float _965 = _864.w;
        float _969 = clamp(_965, 0.0, 1.0);
        bool _970 = _969 >= 0.3764705955982208251953125;
        bool _971 = _969 >= 0.752941191196441650390625;
        bool _973 = _969 >= 0.2509804069995880126953125;
        float _975 = dk_sel(_970, (dk_sel(_971, 0.0078125, 0.00390625)), (dk_sel(_973, 0.001953125, 0.0009765625)));
        float _981 = ((_969 * 261120.0) * _975) + (dk_sel(_970, (dk_sel(_971, (-1024.0), (-256.0))), (dk_sel(_973, (-64.0), 0.0))));
        vec4 _996 = vec4(dk_sel((((_866 >> 0u) & 1u) != 0u), ((_897 + trunc(_897 * _891)) * 0.000977517105638980865478515625), (dk_sel((((_868 >> 0u) & 1u) != 0u), ((_881 * 2.0) - 1.0), _881))), dk_sel((((_866 >> 1u) & 1u) != 0u), ((_925 + trunc(_925 * _919)) * 0.000977517105638980865478515625), (dk_sel((((_868 >> 1u) & 1u) != 0u), ((_909 * 2.0) - 1.0), _909))), dk_sel((((_866 >> 2u) & 1u) != 0u), ((_953 + trunc(_953 * _947)) * 0.000977517105638980865478515625), (dk_sel((((_868 >> 2u) & 1u) != 0u), ((_937 * 2.0) - 1.0), _937))), dk_sel((((_866 >> 3u) & 1u) != 0u), ((_981 + trunc(_981 * _975)) * 0.000977517105638980865478515625), (dk_sel((((_868 >> 3u) & 1u) != 0u), ((_965 * 2.0) - 1.0), _965)))) * exp2(float(_871));
        _997 = _996;
    }
    else
    {
        _997 = _864;
    }
    float _1417 = DK_IN_in_var_TEXCOORD0.w * (g_UboPixel.v[31u].y * (_997.w * g_UboPixel.v[31u].y));
    float _1423 = uintBitsToFloat(g_UboShared.v[34u].z);
    if (g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1417 < _1423), (dk_sel((DK_ALPHA_FUNC == 2u), (_1417 == _1423), (dk_sel((DK_ALPHA_FUNC == 3u), (_1417 <= _1423), (dk_sel((DK_ALPHA_FUNC == 4u), (_1417 > _1423), (dk_sel((DK_ALPHA_FUNC == 5u), (_1417 != _1423), (dk_sel((DK_ALPHA_FUNC == 6u), (_1417 >= _1423), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1417, _1423)))
        {
            discard;
        }
    }
    uint _219 = g_UboShared.v[0u].w & 67108863u;
    uint _332 = g_UboShared.v[0u].z & 67108863u;
    uint _447 = g_UboShared.v[0u].x & 67108863u;
    vec4 _620;
    _620.x = max(g_UboPixel.v[21u].w * _591, g_UboPixel.v[22u].w * _584);
    vec4 _666 = vec4(vec4(0.0).x, _665.x, _665.y, _665.z);
    float _673 = 2.0 - g_UboPixel.v[26u].w;
    uint _696 = g_sasrtConvKnown4 ? (g_sasrtConv4 & 15u) : ((g_UboShared.v[25u].x >> 16u) & 15u);
    uint _698 = g_sasrtConvKnown4 ? ((g_sasrtConv4 >> 4u) & 7u) : ((g_UboShared.v[25u].x >> 13u) & 7u);
    int _701 = ((g_sasrtExp970 >> 7u) != 0u) ? (int(g_sasrtExp970 << 26u) >> 26) : (int(g_UboShared.v[17u].x << 6u) >> 26);
    bool _708;
    if (!((_696 | _698) != 0u))
    {
        _708 = _701 != 0;
    }
    else
    {
        _708 = true;
    }
    _708 = _708 && ((g_sasrtPlainFetch >> 4u) & 1u) == 0u;
    vec4 _827;
    SPIRV_CROSS_BRANCH
    if (_708)
    {
        float _711 = _694.x;
        float _715 = clamp(_711, 0.0, 1.0);
        bool _716 = _715 >= 0.3764705955982208251953125;
        bool _717 = _715 >= 0.752941191196441650390625;
        bool _719 = _715 >= 0.2509804069995880126953125;
        float _721 = dk_sel(_716, (dk_sel(_717, 0.0078125, 0.00390625)), (dk_sel(_719, 0.001953125, 0.0009765625)));
        float _727 = ((_715 * 261120.0) * _721) + (dk_sel(_716, (dk_sel(_717, (-1024.0), (-256.0))), (dk_sel(_719, (-64.0), 0.0))));
        float _739 = _694.y;
        float _743 = clamp(_739, 0.0, 1.0);
        bool _744 = _743 >= 0.3764705955982208251953125;
        bool _745 = _743 >= 0.752941191196441650390625;
        bool _747 = _743 >= 0.2509804069995880126953125;
        float _749 = dk_sel(_744, (dk_sel(_745, 0.0078125, 0.00390625)), (dk_sel(_747, 0.001953125, 0.0009765625)));
        float _755 = ((_743 * 261120.0) * _749) + (dk_sel(_744, (dk_sel(_745, (-1024.0), (-256.0))), (dk_sel(_747, (-64.0), 0.0))));
        float _767 = _694.z;
        float _771 = clamp(_767, 0.0, 1.0);
        bool _772 = _771 >= 0.3764705955982208251953125;
        bool _773 = _771 >= 0.752941191196441650390625;
        bool _775 = _771 >= 0.2509804069995880126953125;
        float _777 = dk_sel(_772, (dk_sel(_773, 0.0078125, 0.00390625)), (dk_sel(_775, 0.001953125, 0.0009765625)));
        float _783 = ((_771 * 261120.0) * _777) + (dk_sel(_772, (dk_sel(_773, (-1024.0), (-256.0))), (dk_sel(_775, (-64.0), 0.0))));
        float _795 = _694.w;
        float _799 = clamp(_795, 0.0, 1.0);
        bool _800 = _799 >= 0.3764705955982208251953125;
        bool _801 = _799 >= 0.752941191196441650390625;
        bool _803 = _799 >= 0.2509804069995880126953125;
        float _805 = dk_sel(_800, (dk_sel(_801, 0.0078125, 0.00390625)), (dk_sel(_803, 0.001953125, 0.0009765625)));
        float _811 = ((_799 * 261120.0) * _805) + (dk_sel(_800, (dk_sel(_801, (-1024.0), (-256.0))), (dk_sel(_803, (-64.0), 0.0))));
        vec4 _826 = vec4(dk_sel((((_696 >> 0u) & 1u) != 0u), ((_727 + trunc(_727 * _721)) * 0.000977517105638980865478515625), (dk_sel((((_698 >> 0u) & 1u) != 0u), ((_711 * 2.0) - 1.0), _711))), dk_sel((((_696 >> 1u) & 1u) != 0u), ((_755 + trunc(_755 * _749)) * 0.000977517105638980865478515625), (dk_sel((((_698 >> 1u) & 1u) != 0u), ((_739 * 2.0) - 1.0), _739))), dk_sel((((_696 >> 2u) & 1u) != 0u), ((_783 + trunc(_783 * _777)) * 0.000977517105638980865478515625), (dk_sel((((_698 >> 2u) & 1u) != 0u), ((_767 * 2.0) - 1.0), _767))), dk_sel((((_696 >> 3u) & 1u) != 0u), ((_811 + trunc(_811 * _805)) * 0.000977517105638980865478515625), (dk_sel((((_698 >> 3u) & 1u) != 0u), ((_795 * 2.0) - 1.0), _795)))) * exp2(float(_701));
        _827 = _826;
    }
    else
    {
        _827 = _694;
    }
    uint _833 = g_UboShared.v[0u].y & 67108863u;
    vec4 _1002;
    _1002.z = 2.0 - g_UboPixel.v[23u].w;
    vec4 _1015;
    _1015.y = _591 * g_UboPixel.v[18u].w;
    vec4 _1017;
    _1017.z = 2.0 - g_UboPixel.v[20u].w;
    _1015.z = _591 * g_UboPixel.v[24u].w;
    _675.z = clamp(1.0 / _827.w, _572, _571);
    vec3 _1031 = (-DK_IN_in_var_TEXCOORD4.xyz) + g_UboPixel.v[27u].xyz;
    _1017.y = g_UboPixel.v[25u].w * _584;
    vec3 _1041 = min(DK_IN_in_var_TEXCOORD0.xyz, g_UboPixel.v[9u].xyz);
    vec4 _1042 = vec4(0.0, 0.0, _1002.z, _1041.z);
    _1017.x = g_UboPixel.v[19u].w * _584;
    vec3 _1053 = _1031.zxy;
    float _1062 = abs(dot(_1053, _1053));
    vec3 _1068 = (_675.zzz * _827.xyz).xzy * g_UboPixel.v[6u].www;
    _1042.y = max(g_UboPixel.v[27u].w * _591, g_UboPixel.v[28u].w * _584);
    _1042.x = clamp(inversesqrt(_1062), _572, _571);
    vec3 _1082 = _1031.zyx * _1042.xxx;
    vec4 _1083 = vec4(0.0, _1082.x, _1082.y, _1082.z);
    vec4 _1087 = _1042;
    _1087.x = clamp(g_UboPixel.v[30u].y * ((-g_UboPixel.v[30u].x) - (-sqrt(_1062))), 0.0, 1.0);
    vec3 _1091 = (-_658.xzy) + g_UboPixel.v[25u].zyx;
    float _1093 = _658.y;
    _1015.x = g_UboPixel.v[22u].x - _1093;
    vec2 _1098 = max(_1015.zy, _1017.yx);
    float _1101 = _658.z;
    vec4 _1103 = _1015;
    _1103.y = g_UboPixel.v[22u].y - _1101;
    vec3 _1104 = _1091.xzy;
    float _1107 = _658.x;
    _1103.z = g_UboPixel.v[22u].z - _1107;
    vec4 _1114;
    _1114.x = g_UboPixel.v[19u].z - _1107;
    _1087.w = _623 * g_UboPixel.v[9u].w;
    _1114.y = g_UboPixel.v[19u].y - _1101;
    vec2 _1126 = vec2(1.0) - _1087.xy;
    vec4 _1127 = vec4(0.0, _1126.x, _1126.y, 0.0);
    _1114.z = g_UboPixel.v[19u].x - _1093;
    vec3 _1132 = vec3(1.0) - vec4(_620.x, _620.y, _1098.x, _1098.y).wxz;
    _1127.x = _1126.x * _1126.y;
    float _1140 = _1132.z;
    float _1141 = g_UboPixel.v[26u].x * _1140;
    vec4 _1142;
    _1142.x = _1141;
    vec3 _1145 = _1132.xxx * g_UboPixel.v[20u].xyz;
    float _1147 = g_UboPixel.v[26u].y * _1140;
    _1142.y = _1147;
    vec3 _1151 = _1132.yyy * g_UboPixel.v[23u].xyz;
    vec4 _1155;
    _1155.y = clamp(inversesqrt(abs(dot(_1114.xzy, _1114.xzy))), _572, _571);
    vec4 _1162;
    _1162.y = clamp(inversesqrt(abs(dot(_1103.zxy, _1103.zxy))), _572, _571);
    vec3 _1165 = _1103.xyz * _1162.yyy;
    vec4 _1166 = vec4(0.0, _1165.x, _1165.y, _1165.z);
    vec4 _1170;
    _1170.y = clamp(inversesqrt(abs(dot(_1104, _1104))), _572, _571);
    float _1175 = g_UboPixel.v[26u].z * _1140;
    _1142.z = _1175;
    vec4 _1182 = _1017;
    _1182.x = g_UboPixel.v[23u].w * _1151.x;
    _1182.y = g_UboPixel.v[23u].w * _1151.y;
    vec4 _1194 = _1182;
    _1194.z = g_UboPixel.v[23u].w * _1151.z;
    vec4 _1201;
    _1201.x = _673 * _1141;
    vec3 _1204 = _665.yxz;
    _1201.y = _673 * _1175;
    _1201.z = _673 * _1147;
    _1166.x = dot(_668, (_1091.xyz * _1170.yyy).xzy);
    _1166.y = dot(_668, _1166.wyz);
    float _1228 = _632.y;
    _1083.x = _1228 * _1068.x;
    _1166.z = dot(_668, (_1114.xyz * _1155.yyy).xzy);
    vec4 _1238 = _1083;
    _1238.y = _1228 * _1068.z;
    vec4 _1241 = _665.zzxy * _665.xzyz;
    float _1243 = _1241.x;
    vec4 _1248;
    _1248.y = _1243 * g_UboPixel.v[15u].w;
    _1238.z = _1228 * _1068.y;
    vec3 _1251 = _1241.wzy;
    _1248.z = dot(_1241.wzyx, g_UboPixel.v[16u].yxzw);
    _1248.x = g_UboPixel.v[14u].w * _1243;
    float _1265 = max(dot(_668, _1083.ywz), 0.0);
    _1127.w = _1265;
    float _1267 = 1.0 - _669;
    vec4 _1268 = vec4(dot(_1204, g_UboPixel.v[11u].yxz), dot(_1204, g_UboPixel.v[13u].yxz), dot(_1204, g_UboPixel.v[12u].yxz), 0.0);
    vec3 _1271 = max(_1166.zxy, _173.yyy);
    float _1272 = abs(_1267);
    _666.x = _1272 * _1272;
    vec3 _1285 = _666.xyz * _666.xyz;
    vec3 _1292 = (_1127.xxz * g_UboPixel.v[29u].xyz).xyz * _1127.wwy;
    vec4 _1293 = vec4(_1292.x, _1292.y, _1292.z, 0.0);
    vec4 _1297;
    _1297.x = _1285.y - _1285.z;
    vec4 _1314 = vec4(clamp(log2(abs(_1271.x)), _572, _571), clamp(log2(abs(_1271.z)), _572, _571), clamp(log2(abs(_1271.y)), _572, _571), _1285.x * _1272).yxwz * g_UboPixel.v[6u].xxyx;
    _1293.w = _1265 * _1292.z;
    _1268.w = exp2(_1314.y);
    vec3 _1330 = (((_1297.xxx * g_UboPixel.v[17u].xzy) + ((_1087.www * (_1041.xyz + (-DK_IN_in_var_TEXCOORD0.xyz)).xyz) + DK_IN_in_var_TEXCOORD0.xyz).xzy).xzy + _1248.xyz).zxy + _1268.yxz;
    vec4 _1331 = vec4(0.0, _1330.y, _1330.z, _1268.w);
    vec4 _1334;
    _1334.x = exp2(_1314.w);
    vec4 _1337 = vec4(dot(_668, g_UboPixel.v[25u].zxy), dot(_668, g_UboPixel.v[22u].zxy), dot(_1251, g_UboPixel.v[14u].yxz), dot(_1251, g_UboPixel.v[15u].yxz));
    vec4 _1341;
    _1341.z = g_UboPixel.v[13u].w + _1330.x;
    vec2 _1349 = _1330.yz + _1337.zw;
    _1331.x = exp2(_1314.x);
    _1337.z = dot(_666.wyz, g_UboPixel.v[19u].zxy);
    _1341.y = g_UboPixel.v[12u].w + _1349.y;
    vec3 _1362 = max(_1337.zxy, vec3(0.0));
    _1341.x = g_UboPixel.v[11u].w + _1349.x;
    vec3 _1379 = _1341.xyz + _1293.xyw;
    vec4 _1380 = vec4(_1379.x, _1379.y, _1379.z, 0.0);
    _1380.w = 1.0 - clamp(_1314.z + g_UboPixel.v[6u].z, 0.0, 1.0);
    vec3 _1397 = ((_1145.xyz * g_UboPixel.v[20u].www).xyz * _1362.xxx) + ((_1194.xyz * _1362.zzz) + (((_1142.xyz * g_UboPixel.v[26u].www).xyz * _1362.yyy) + _1380.xyz).xyz).xyz;
    vec4 _1400 = vec4(_1397.x, _1397.y, _1397.z, _1380.w) * _675.wwww;
    vec3 _1414 = ((_1400.xyz * _997.xyz) + (_1400.www * (((_1145.xzy * _1182.zzz).xyz * _1331.www) + (((_1151.xzy * _1087.zzz).xzy * _1331.xxx) + ((_1201.xyz * _1334.xxx) + _1238.xzy).xzy).xzy).xzy).xyz).xyz * g_UboPixel.v[4u].xxx;
    vec4 _1415 = vec4(_1414.x, _1414.y, _1414.z, 0.0);
    _1415.w = _1417;
    if (!g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1417 < _1423), (dk_sel((DK_ALPHA_FUNC == 2u), (_1417 == _1423), (dk_sel((DK_ALPHA_FUNC == 3u), (_1417 <= _1423), (dk_sel((DK_ALPHA_FUNC == 4u), (_1417 > _1423), (dk_sel((DK_ALPHA_FUNC == 5u), (_1417 != _1423), (dk_sel((DK_ALPHA_FUNC == 6u), (_1417 >= _1423), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1417, _1423)))
        {
            discard;
        }
    }
    bool _1450;
    if (_130)
    {
        _1450 = _1417 <= 0.0;
    }
    else
    {
        _1450 = false;
    }
    bool _1457;
    if (_1450)
    {
        _1457 = !any(isnan(_1415.xyz));
    }
    else
    {
        _1457 = false;
    }
    bool _1466;
    if (!_1457)
    {
        bool _1465;
        if (_132)
        {
            _1465 = all(lessThanEqual(_1415, vec4(0.0)));
        }
        else
        {
            _1465 = false;
        }
        _1466 = _1465;
    }
    else
    {
        _1466 = true;
    }
    if (_1466)
    {
        discard;
    }
    uint _1470 = (g_banjoTargetBias >> 0u) & 63u;
    bool _1471 = _1470 != 0u;
    float _1480;
    if (_1471)
    {
        _1480 = pow(2.0, float(int(_1470 << 26u) >> 26));
    }
    else
    {
        _1480 = 1.0;
    }
    vec4 _1487;
    if (dk_sel(_1471, _133, false))
    {
        vec3 _1485 = _1415.xyz * _1480;
        _1487 = vec4(_1485.x, _1485.y, _1485.z, _1415.w);
    }
    else
    {
        _1487 = _1415;
    }
    vec4 _1510;
    if (((g_banjoTargetGamma >> 0u) & 1u) != 0u)
    {
        vec3 _1495 = clamp(_1487.xyz, vec3(0.0), vec3(1.0)) * 1024.0;
        vec3 _1508 = mix(mix(mix(_1495, (_1495 + vec3(64.0)) * vec3(0.5), greaterThanEqual(_1495, vec3(64.0))), (_1495 + vec3(256.0)) * vec3(0.25), greaterThanEqual(_1495, vec3(128.0))), (_1495 + vec3(1024.0)) * vec3(0.125), greaterThanEqual(_1495, vec3(512.0))) * vec3(0.0039215688593685626983642578125);
        _1510 = vec4(_1508.x, _1508.y, _1508.z, _1487.w);
    }
    else
    {
        _1510 = _1487;
    }
    vec4 _1517;
    if (_1471)
    {
        vec4 _1516 = _1510;
        _1516.w = clamp(_1510.w * _1480, 0.0, 1.0);
        _1517 = _1516;
    }
    else
    {
        _1517 = _1510;
    }
    uint _1519 = (g_banjoOutputTrim >> 0u) & 15u;
    out_var_SV_Target0 = mix(_1517, vec4(dk_sel(_134, 60000.0, 0.0)), bvec4((_1519 & 1u) != 0u, (_1519 & 2u) != 0u, (_1519 & 4u) != 0u, (_1519 & 8u) != 0u));
    if (g_banjoTxq == 2u && g_dkTxqBad)
    {
        out_var_SV_Target0 = vec4(1.0, 0.0, 1.0, 1.0);
    }
    if (((g_ult7e3 >> 0u) & 1u) != 0u) { out_var_SV_Target0 = dk_clamp7e3(out_var_SV_Target0); }
}

