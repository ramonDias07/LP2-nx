#version 460
// banjo-dk ubo=0xe ssbo=0x0 tex=0 texb=0:4:388,1:0:384,2:8:392,3:16:400,4:276:404,5:12:396,6:4:65535,7:0:65535,8:8:65535,9:16:65535,10:12:65535 txq=0x7c0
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
#ifndef SPIRV_CROSS_CONSTANT_ID_971
#define SPIRV_CROSS_CONSTANT_ID_971 0u
#endif
const uint g_sasrtExp971 = SPIRV_CROSS_CONSTANT_ID_971;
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
layout(binding = 4) uniform samplerCube dk_tex_b4;
layout(binding = 5) uniform sampler2D dk_tex_b5;
layout(binding = 6) uniform sampler2D dk_tex_b6;
layout(binding = 7) uniform sampler2D dk_tex_b7;
layout(binding = 8) uniform sampler2D dk_tex_b8;
layout(binding = 9) uniform sampler2D dk_tex_b9;
layout(binding = 10) uniform sampler2D dk_tex_b10;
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
const bool _120 = (g_banjoBlendSkip == 1u);
const bool _122 = (g_banjoBlendSkip == 2u);
const bool _123 = (g_banjoTargetBiasRgb != 0u);
const bool _124 = (g_banjoTrimPoison != 0u);
float _150;
vec4 _151;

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
    vec2 _178 = (((gl_FragCoord.xy / vec2((g_sasrtOneX ? 1.0 : uintBitsToFloat(g_UboShared.v[83u].z)))) - vec2(0.5)) - vec2(uintBitsToFloat(g_UboShared.v[84u].x), uintBitsToFloat(g_UboShared.v[84u].y))) * vec2(dk_sel(gl_FrontFacing, 1.0, (-1.0)), 1.0);
    uint _194 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].y >> 26u) & 7u);
    vec4 _217 = texture(dk_tex_b0, DK_IN_in_var_TEXCOORD5.zw + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[6u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[6u].xy), textureSize(dk_tex_b6, 0)) : textureSize(dk_tex_b6, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[6u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[6u].xy), textureSize(dk_tex_b6, 0)) : textureSize(dk_tex_b6, 0))))) / vec2(dk_sel((_194 == 1u), 0.666666686534881591796875, (dk_sel((_194 == 2u), 1.5, (dk_sel((_194 == 3u), 2.0, (dk_sel((_194 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_194 == 5u), 4.0, (dk_sel((_194 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_194 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _219 = g_sasrtConvKnown1 ? (g_sasrtConv1 & 15u) : ((g_UboShared.v[24u].y >> 16u) & 15u);
    uint _221 = g_sasrtConvKnown1 ? ((g_sasrtConv1 >> 4u) & 7u) : ((g_UboShared.v[24u].y >> 13u) & 7u);
    int _224 = g_sasrtConvKnown1 ? (int(g_sasrtConv1 << 19u) >> 26) : (int(g_UboShared.v[0u].y << 6u) >> 26);
    bool _231;
    if (!((_219 | _221) != 0u))
    {
        _231 = _224 != 0;
    }
    else
    {
        _231 = true;
    }
    _231 = _231 && ((g_sasrtPlainFetch >> 1u) & 1u) == 0u;
    vec4 _294;
    SPIRV_CROSS_BRANCH
    if (_231)
    {
        float _234 = _217.x;
        float _238 = clamp(_234, 0.0, 1.0);
        bool _239 = _238 >= 0.3764705955982208251953125;
        bool _240 = _238 >= 0.752941191196441650390625;
        bool _242 = _238 >= 0.2509804069995880126953125;
        float _244 = dk_sel(_239, (dk_sel(_240, 0.0078125, 0.00390625)), (dk_sel(_242, 0.001953125, 0.0009765625)));
        float _250 = ((_238 * 261120.0) * _244) + (dk_sel(_239, (dk_sel(_240, (-1024.0), (-256.0))), (dk_sel(_242, (-64.0), 0.0))));
        float _262 = _217.y;
        float _266 = clamp(_262, 0.0, 1.0);
        bool _267 = _266 >= 0.3764705955982208251953125;
        bool _268 = _266 >= 0.752941191196441650390625;
        bool _270 = _266 >= 0.2509804069995880126953125;
        float _272 = dk_sel(_267, (dk_sel(_268, 0.0078125, 0.00390625)), (dk_sel(_270, 0.001953125, 0.0009765625)));
        float _278 = ((_266 * 261120.0) * _272) + (dk_sel(_267, (dk_sel(_268, (-1024.0), (-256.0))), (dk_sel(_270, (-64.0), 0.0))));
        _294 = vec4(dk_sel((((_219 >> 0u) & 1u) != 0u), ((_250 + trunc(_250 * _244)) * 0.000977517105638980865478515625), (dk_sel((((_221 >> 0u) & 1u) != 0u), ((_234 * 2.0) - 1.0), _234))), dk_sel((((_219 >> 1u) & 1u) != 0u), ((_278 + trunc(_278 * _272)) * 0.000977517105638980865478515625), (dk_sel((((_221 >> 1u) & 1u) != 0u), ((_262 * 2.0) - 1.0), _262))), _150, _150) * exp2(float(_224));
    }
    else
    {
        _294 = _217;
    }
    vec4 _295 = vec4(_294.x, _294.y, 0.0, vec4(0.0).w);
    _295.z = abs(_178.x) + 0.5;
    vec2 _312 = (_295.yx * vec2(2.0)) + vec2(-1.0);
    vec4 _313 = vec4(_312.x, _312.y, _295.z, 0.0);
    float _320 = uintBitsToFloat(g_UboShared.v[83u].w);
    float _321 = -_320;
    float _322 = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD1.zxy, DK_IN_in_var_TEXCOORD1.zxy))), _321, _320);
    _313.w = (0.5 + g_UboPixel.v[0u].x) + abs(_178.y);
    float _328 = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD2.zxy, DK_IN_in_var_TEXCOORD2.zxy))), _321, _320);
    float _333 = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD3.zxy, DK_IN_in_var_TEXCOORD3.zxy))), _321, _320);
    vec4 _338;
    _338.y = _322 * DK_IN_in_var_TEXCOORD1.y;
    vec4 _341 = vec4(DK_IN_in_var_TEXCOORD3.z * _333, _328 * DK_IN_in_var_TEXCOORD2.z, _322 * DK_IN_in_var_TEXCOORD1.z, _333);
    vec3 _347 = DK_IN_in_var_TEXCOORD4.xyz + (-g_UboPixel.v[7u].xyz);
    _338.z = _328 * DK_IN_in_var_TEXCOORD2.y;
    vec4 _353;
    _353.y = DK_IN_in_var_TEXCOORD1.x * _322;
    vec3 _354 = _347.zxy;
    _338.x = _333 * DK_IN_in_var_TEXCOORD3.y;
    _353.z = DK_IN_in_var_TEXCOORD2.x * _328;
    _353.x = _333 * DK_IN_in_var_TEXCOORD3.x;
    vec4 _368;
    _368.x = clamp(inversesqrt(abs(dot(_354, _354))), _321, _320);
    vec3 _371 = _347.xyz * _368.xxx;
    bool _375 = g_UboPixel.v[8u].w > 0.0;
    uint _409 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].x >> 26u) & 7u);
    vec4 _432 = texture(dk_tex_b1, (_313.zw * g_UboPixel.v[4u].zw).xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[7u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[7u].xy), textureSize(dk_tex_b7, 0)) : textureSize(dk_tex_b7, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[7u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[7u].xy), textureSize(dk_tex_b7, 0)) : textureSize(dk_tex_b7, 0))))) / vec2(dk_sel((_409 == 1u), 0.666666686534881591796875, (dk_sel((_409 == 2u), 1.5, (dk_sel((_409 == 3u), 2.0, (dk_sel((_409 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_409 == 5u), 4.0, (dk_sel((_409 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_409 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _434 = g_sasrtConvKnown0 ? (g_sasrtConv0 & 15u) : ((g_UboShared.v[24u].x >> 16u) & 15u);
    uint _436 = g_sasrtConvKnown0 ? ((g_sasrtConv0 >> 4u) & 7u) : ((g_UboShared.v[24u].x >> 13u) & 7u);
    int _439 = g_sasrtConvKnown0 ? (int(g_sasrtConv0 << 19u) >> 26) : (int(g_UboShared.v[0u].x << 6u) >> 26);
    bool _446;
    if (!((_434 | _436) != 0u))
    {
        _446 = _439 != 0;
    }
    else
    {
        _446 = true;
    }
    _446 = _446 && ((g_sasrtPlainFetch >> 0u) & 1u) == 0u;
    vec4 _509;
    SPIRV_CROSS_BRANCH
    if (_446)
    {
        float _449 = _432.z;
        float _453 = clamp(_449, 0.0, 1.0);
        bool _454 = _453 >= 0.3764705955982208251953125;
        bool _455 = _453 >= 0.752941191196441650390625;
        bool _457 = _453 >= 0.2509804069995880126953125;
        float _459 = dk_sel(_454, (dk_sel(_455, 0.0078125, 0.00390625)), (dk_sel(_457, 0.001953125, 0.0009765625)));
        float _465 = ((_453 * 261120.0) * _459) + (dk_sel(_454, (dk_sel(_455, (-1024.0), (-256.0))), (dk_sel(_457, (-64.0), 0.0))));
        float _477 = _432.w;
        float _481 = clamp(_477, 0.0, 1.0);
        bool _482 = _481 >= 0.3764705955982208251953125;
        bool _483 = _481 >= 0.752941191196441650390625;
        bool _485 = _481 >= 0.2509804069995880126953125;
        float _487 = dk_sel(_482, (dk_sel(_483, 0.0078125, 0.00390625)), (dk_sel(_485, 0.001953125, 0.0009765625)));
        float _493 = ((_481 * 261120.0) * _487) + (dk_sel(_482, (dk_sel(_483, (-1024.0), (-256.0))), (dk_sel(_485, (-64.0), 0.0))));
        _509 = vec4(_150, _150, dk_sel((((_434 >> 2u) & 1u) != 0u), ((_465 + trunc(_465 * _459)) * 0.000977517105638980865478515625), (dk_sel((((_436 >> 2u) & 1u) != 0u), ((_449 * 2.0) - 1.0), _449))), dk_sel((((_434 >> 3u) & 1u) != 0u), ((_493 + trunc(_493 * _487)) * 0.000977517105638980865478515625), (dk_sel((((_436 >> 3u) & 1u) != 0u), ((_477 * 2.0) - 1.0), _477)))) * exp2(float(_439));
    }
    else
    {
        _509 = _432;
    }
    uint _523 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].z >> 26u) & 7u);
    vec4 _546 = texture(dk_tex_b2, (DK_IN_in_var_TEXCOORD5.zw * g_UboPixel.v[6u].ww).xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[8u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[8u].xy), textureSize(dk_tex_b8, 0)) : textureSize(dk_tex_b8, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[8u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[8u].xy), textureSize(dk_tex_b8, 0)) : textureSize(dk_tex_b8, 0))))) / vec2(dk_sel((_523 == 1u), 0.666666686534881591796875, (dk_sel((_523 == 2u), 1.5, (dk_sel((_523 == 3u), 2.0, (dk_sel((_523 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_523 == 5u), 4.0, (dk_sel((_523 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_523 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _548 = g_sasrtConvKnown2 ? (g_sasrtConv2 & 15u) : ((g_UboShared.v[24u].z >> 16u) & 15u);
    uint _550 = g_sasrtConvKnown2 ? ((g_sasrtConv2 >> 4u) & 7u) : ((g_UboShared.v[24u].z >> 13u) & 7u);
    int _553 = g_sasrtConvKnown2 ? (int(g_sasrtConv2 << 19u) >> 26) : (int(g_UboShared.v[0u].z << 6u) >> 26);
    bool _560;
    if (!((_548 | _550) != 0u))
    {
        _560 = _553 != 0;
    }
    else
    {
        _560 = true;
    }
    _560 = _560 && ((g_sasrtPlainFetch >> 2u) & 1u) == 0u;
    vec4 _623;
    SPIRV_CROSS_BRANCH
    if (_560)
    {
        float _563 = _546.x;
        float _567 = clamp(_563, 0.0, 1.0);
        bool _568 = _567 >= 0.3764705955982208251953125;
        bool _569 = _567 >= 0.752941191196441650390625;
        bool _571 = _567 >= 0.2509804069995880126953125;
        float _573 = dk_sel(_568, (dk_sel(_569, 0.0078125, 0.00390625)), (dk_sel(_571, 0.001953125, 0.0009765625)));
        float _579 = ((_567 * 261120.0) * _573) + (dk_sel(_568, (dk_sel(_569, (-1024.0), (-256.0))), (dk_sel(_571, (-64.0), 0.0))));
        float _591 = _546.y;
        float _595 = clamp(_591, 0.0, 1.0);
        bool _596 = _595 >= 0.3764705955982208251953125;
        bool _597 = _595 >= 0.752941191196441650390625;
        bool _599 = _595 >= 0.2509804069995880126953125;
        float _601 = dk_sel(_596, (dk_sel(_597, 0.0078125, 0.00390625)), (dk_sel(_599, 0.001953125, 0.0009765625)));
        float _607 = ((_595 * 261120.0) * _601) + (dk_sel(_596, (dk_sel(_597, (-1024.0), (-256.0))), (dk_sel(_599, (-64.0), 0.0))));
        _623 = vec4(dk_sel((((_548 >> 0u) & 1u) != 0u), ((_579 + trunc(_579 * _573)) * 0.000977517105638980865478515625), (dk_sel((((_550 >> 0u) & 1u) != 0u), ((_563 * 2.0) - 1.0), _563))), dk_sel((((_548 >> 1u) & 1u) != 0u), ((_607 + trunc(_607 * _601)) * 0.000977517105638980865478515625), (dk_sel((((_550 >> 1u) & 1u) != 0u), ((_591 * 2.0) - 1.0), _591))), _150, _150) * exp2(float(_553));
    }
    else
    {
        _623 = _546;
    }
    vec3 _631 = (-DK_IN_in_var_TEXCOORD4.xyz) + g_UboPixel.v[14u].xyz;
    vec2 _639 = max(_509.zw, g_UboPixel.v[13u].yz);
    vec4 _640 = vec4(_639.x, _639.y, 0.0, 0.0);
    vec3 _641 = _631.zxy;
    vec2 _644 = ((-_313.xy) + mix(mix(DK_IN_in_var_TEXCOORD1.xy, vec2(greaterThan(-abs(DK_IN_in_var_TEXCOORD0.xx), vec2(0.0))), bvec2(_375)).xy, _313.xy, bvec2(!_375)).xy).xy + _313.xy;
    vec4 _645 = vec4(0.0, _644.y, DK_IN_in_var_TEXCOORD1.z, DK_IN_in_var_TEXCOORD1.w);
    _640.z = g_UboPixel.v[14u].w * _639.x;
    vec2 _654 = (((_623.yx * vec2(2.0)) + vec2(-1.0)).xy * g_UboPixel.v[6u].zz) + _644.xy;
    vec4 _655 = vec4(_654.x, _654.y, 0.0, DK_IN_in_var_TEXCOORD4.w);
    _640.w = _639.y * g_UboPixel.v[15u].w;
    float _662 = abs(dot(_641, _641));
    vec2 _666 = max(_640.xz, _640.yw);
    vec4 _667 = vec4(0.0, _666.x, 0.0, _666.y);
    vec2 _668 = _654.yx;
    vec2 _669 = _668 * _668;
    _667.z = _669.x + (-_669.y);
    _667.x = clamp(g_UboPixel.v[17u].y * ((-g_UboPixel.v[17u].x) - (-sqrt(_662))), 0.0, 1.0);
    vec3 _686 = vec3(1.0) - _667.wxz;
    vec4 _687 = vec4(0.0, _686.x, _686.y, _686.z);
    float _688 = _686.y;
    _687.x = _688 * _686.x;
    _655.z = sqrt(abs(_686.z));
    vec4 _699;
    _699.x = dot(_353.zxy, _655.yxz);
    _699.y = dot(_338.zxy, _655.yxz);
    _699.z = dot(_341.yxz, _655.yxz);
    vec3 _712 = g_UboPixel.v[10u].xzy * g_UboPixel.v[10u].www;
    vec4 _713 = vec4(_712.x, _712.y, _712.z, _341.w);
    _645.x = clamp(inversesqrt(abs(dot(_699.zxy, _699.zxy))), _321, _320);
    vec3 _720 = _699.xyz * _645.xxx;
    vec2 _725 = _720.xy * g_UboPixel.v[9u].xx;
    vec4 _726 = vec4(0.0, 0.0, _645.z, _645.w);
    vec4 _730;
    _730.x = clamp(1.0 / g_UboPixel.v[4u].x, _321, _320);
    vec3 _732 = _720.zxy;
    float _733 = dot(_371.zxy, _732);
    _730.y = clamp(1.0 / g_UboPixel.v[4u].y, _321, _320);
    vec2 _739 = _313.zw * _730.xy;
    vec4 _741;
    _741.x = _733 + _733;
    _726.x = _739.x + _725.x;
    _726.y = (-_725.y) + _739.y;
    uint _771 = g_sasrtOneX ? 0u : ((g_UboShared.v[1u].x >> 26u) & 7u);
    vec4 _794 = texture(dk_tex_b3, _726.xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[9u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[9u].xy), textureSize(dk_tex_b9, 0)) : textureSize(dk_tex_b9, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[9u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[9u].xy), textureSize(dk_tex_b9, 0)) : textureSize(dk_tex_b9, 0))))) / vec2(dk_sel((_771 == 1u), 0.666666686534881591796875, (dk_sel((_771 == 2u), 1.5, (dk_sel((_771 == 3u), 2.0, (dk_sel((_771 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_771 == 5u), 4.0, (dk_sel((_771 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_771 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _796 = g_sasrtConvKnown4 ? (g_sasrtConv4 & 15u) : ((g_UboShared.v[25u].x >> 16u) & 15u);
    uint _798 = g_sasrtConvKnown4 ? ((g_sasrtConv4 >> 4u) & 7u) : ((g_UboShared.v[25u].x >> 13u) & 7u);
    int _801 = g_sasrtConvKnown4 ? (int(g_sasrtConv4 << 19u) >> 26) : (int(g_UboShared.v[1u].x << 6u) >> 26);
    bool _808;
    if (!((_796 | _798) != 0u))
    {
        _808 = _801 != 0;
    }
    else
    {
        _808 = true;
    }
    _808 = _808 && ((g_sasrtPlainFetch >> 4u) & 1u) == 0u;
    vec4 _927;
    SPIRV_CROSS_BRANCH
    if (_808)
    {
        float _811 = _794.x;
        float _815 = clamp(_811, 0.0, 1.0);
        bool _816 = _815 >= 0.3764705955982208251953125;
        bool _817 = _815 >= 0.752941191196441650390625;
        bool _819 = _815 >= 0.2509804069995880126953125;
        float _821 = dk_sel(_816, (dk_sel(_817, 0.0078125, 0.00390625)), (dk_sel(_819, 0.001953125, 0.0009765625)));
        float _827 = ((_815 * 261120.0) * _821) + (dk_sel(_816, (dk_sel(_817, (-1024.0), (-256.0))), (dk_sel(_819, (-64.0), 0.0))));
        float _839 = _794.y;
        float _843 = clamp(_839, 0.0, 1.0);
        bool _844 = _843 >= 0.3764705955982208251953125;
        bool _845 = _843 >= 0.752941191196441650390625;
        bool _847 = _843 >= 0.2509804069995880126953125;
        float _849 = dk_sel(_844, (dk_sel(_845, 0.0078125, 0.00390625)), (dk_sel(_847, 0.001953125, 0.0009765625)));
        float _855 = ((_843 * 261120.0) * _849) + (dk_sel(_844, (dk_sel(_845, (-1024.0), (-256.0))), (dk_sel(_847, (-64.0), 0.0))));
        float _867 = _794.z;
        float _871 = clamp(_867, 0.0, 1.0);
        bool _872 = _871 >= 0.3764705955982208251953125;
        bool _873 = _871 >= 0.752941191196441650390625;
        bool _875 = _871 >= 0.2509804069995880126953125;
        float _877 = dk_sel(_872, (dk_sel(_873, 0.0078125, 0.00390625)), (dk_sel(_875, 0.001953125, 0.0009765625)));
        float _883 = ((_871 * 261120.0) * _877) + (dk_sel(_872, (dk_sel(_873, (-1024.0), (-256.0))), (dk_sel(_875, (-64.0), 0.0))));
        float _895 = _794.w;
        float _899 = clamp(_895, 0.0, 1.0);
        bool _900 = _899 >= 0.3764705955982208251953125;
        bool _901 = _899 >= 0.752941191196441650390625;
        bool _903 = _899 >= 0.2509804069995880126953125;
        float _905 = dk_sel(_900, (dk_sel(_901, 0.0078125, 0.00390625)), (dk_sel(_903, 0.001953125, 0.0009765625)));
        float _911 = ((_899 * 261120.0) * _905) + (dk_sel(_900, (dk_sel(_901, (-1024.0), (-256.0))), (dk_sel(_903, (-64.0), 0.0))));
        vec4 _926 = vec4(dk_sel((((_796 >> 0u) & 1u) != 0u), ((_827 + trunc(_827 * _821)) * 0.000977517105638980865478515625), (dk_sel((((_798 >> 0u) & 1u) != 0u), ((_811 * 2.0) - 1.0), _811))), dk_sel((((_796 >> 1u) & 1u) != 0u), ((_855 + trunc(_855 * _849)) * 0.000977517105638980865478515625), (dk_sel((((_798 >> 1u) & 1u) != 0u), ((_839 * 2.0) - 1.0), _839))), dk_sel((((_796 >> 2u) & 1u) != 0u), ((_883 + trunc(_883 * _877)) * 0.000977517105638980865478515625), (dk_sel((((_798 >> 2u) & 1u) != 0u), ((_867 * 2.0) - 1.0), _867))), dk_sel((((_796 >> 3u) & 1u) != 0u), ((_911 + trunc(_911 * _905)) * 0.000977517105638980865478515625), (dk_sel((((_798 >> 3u) & 1u) != 0u), ((_895 * 2.0) - 1.0), _895)))) * exp2(float(_801));
        _927 = _926;
    }
    else
    {
        _927 = _794;
    }
    vec4 _938 = textureLod(dk_tex_b4, (((-_720.xyz) * _741.xxx) + _371.xyz).xyz, g_UboPixel.v[6u].x);
    uint _940 = g_sasrtConvKnown5 ? (g_sasrtConv5 & 15u) : ((g_UboShared.v[25u].y >> 16u) & 15u);
    uint _942 = g_sasrtConvKnown5 ? ((g_sasrtConv5 >> 4u) & 7u) : ((g_UboShared.v[25u].y >> 13u) & 7u);
    int _945 = ((g_sasrtExp971 >> 7u) != 0u) ? (int(g_sasrtExp971 << 26u) >> 26) : (int(g_UboShared.v[17u].y << 6u) >> 26);
    bool _952;
    if (!((_940 | _942) != 0u))
    {
        _952 = _945 != 0;
    }
    else
    {
        _952 = true;
    }
    _952 = _952 && ((g_sasrtPlainFetch >> 5u) & 1u) == 0u;
    vec4 _1071;
    SPIRV_CROSS_BRANCH
    if (_952)
    {
        float _955 = _938.x;
        float _959 = clamp(_955, 0.0, 1.0);
        bool _960 = _959 >= 0.3764705955982208251953125;
        bool _961 = _959 >= 0.752941191196441650390625;
        bool _963 = _959 >= 0.2509804069995880126953125;
        float _965 = dk_sel(_960, (dk_sel(_961, 0.0078125, 0.00390625)), (dk_sel(_963, 0.001953125, 0.0009765625)));
        float _971 = ((_959 * 261120.0) * _965) + (dk_sel(_960, (dk_sel(_961, (-1024.0), (-256.0))), (dk_sel(_963, (-64.0), 0.0))));
        float _983 = _938.y;
        float _987 = clamp(_983, 0.0, 1.0);
        bool _988 = _987 >= 0.3764705955982208251953125;
        bool _989 = _987 >= 0.752941191196441650390625;
        bool _991 = _987 >= 0.2509804069995880126953125;
        float _993 = dk_sel(_988, (dk_sel(_989, 0.0078125, 0.00390625)), (dk_sel(_991, 0.001953125, 0.0009765625)));
        float _999 = ((_987 * 261120.0) * _993) + (dk_sel(_988, (dk_sel(_989, (-1024.0), (-256.0))), (dk_sel(_991, (-64.0), 0.0))));
        float _1011 = _938.z;
        float _1015 = clamp(_1011, 0.0, 1.0);
        bool _1016 = _1015 >= 0.3764705955982208251953125;
        bool _1017 = _1015 >= 0.752941191196441650390625;
        bool _1019 = _1015 >= 0.2509804069995880126953125;
        float _1021 = dk_sel(_1016, (dk_sel(_1017, 0.0078125, 0.00390625)), (dk_sel(_1019, 0.001953125, 0.0009765625)));
        float _1027 = ((_1015 * 261120.0) * _1021) + (dk_sel(_1016, (dk_sel(_1017, (-1024.0), (-256.0))), (dk_sel(_1019, (-64.0), 0.0))));
        float _1039 = _938.w;
        float _1043 = clamp(_1039, 0.0, 1.0);
        bool _1044 = _1043 >= 0.3764705955982208251953125;
        bool _1045 = _1043 >= 0.752941191196441650390625;
        bool _1047 = _1043 >= 0.2509804069995880126953125;
        float _1049 = dk_sel(_1044, (dk_sel(_1045, 0.0078125, 0.00390625)), (dk_sel(_1047, 0.001953125, 0.0009765625)));
        float _1055 = ((_1043 * 261120.0) * _1049) + (dk_sel(_1044, (dk_sel(_1045, (-1024.0), (-256.0))), (dk_sel(_1047, (-64.0), 0.0))));
        vec4 _1070 = vec4(dk_sel((((_940 >> 0u) & 1u) != 0u), ((_971 + trunc(_971 * _965)) * 0.000977517105638980865478515625), (dk_sel((((_942 >> 0u) & 1u) != 0u), ((_955 * 2.0) - 1.0), _955))), dk_sel((((_940 >> 1u) & 1u) != 0u), ((_999 + trunc(_999 * _993)) * 0.000977517105638980865478515625), (dk_sel((((_942 >> 1u) & 1u) != 0u), ((_983 * 2.0) - 1.0), _983))), dk_sel((((_940 >> 2u) & 1u) != 0u), ((_1027 + trunc(_1027 * _1021)) * 0.000977517105638980865478515625), (dk_sel((((_942 >> 2u) & 1u) != 0u), ((_1011 * 2.0) - 1.0), _1011))), dk_sel((((_940 >> 3u) & 1u) != 0u), ((_1055 + trunc(_1055 * _1049)) * 0.000977517105638980865478515625), (dk_sel((((_942 >> 3u) & 1u) != 0u), ((_1039 * 2.0) - 1.0), _1039)))) * exp2(float(_945));
        _1071 = _1070;
    }
    else
    {
        _1071 = _938;
    }
    uint _1085 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].w >> 26u) & 7u);
    vec4 _1108 = texture(dk_tex_b5, DK_IN_in_var_TEXCOORD5.xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[10u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[10u].xy), textureSize(dk_tex_b10, 0)) : textureSize(dk_tex_b10, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[10u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[10u].xy), textureSize(dk_tex_b10, 0)) : textureSize(dk_tex_b10, 0))))) / vec2(dk_sel((_1085 == 1u), 0.666666686534881591796875, (dk_sel((_1085 == 2u), 1.5, (dk_sel((_1085 == 3u), 2.0, (dk_sel((_1085 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_1085 == 5u), 4.0, (dk_sel((_1085 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_1085 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _1110 = g_sasrtConvKnown3 ? (g_sasrtConv3 & 15u) : ((g_UboShared.v[24u].w >> 16u) & 15u);
    uint _1112 = g_sasrtConvKnown3 ? ((g_sasrtConv3 >> 4u) & 7u) : ((g_UboShared.v[24u].w >> 13u) & 7u);
    int _1115 = g_sasrtConvKnown3 ? (int(g_sasrtConv3 << 19u) >> 26) : (int(g_UboShared.v[0u].w << 6u) >> 26);
    bool _1122;
    if (!((_1110 | _1112) != 0u))
    {
        _1122 = _1115 != 0;
    }
    else
    {
        _1122 = true;
    }
    _1122 = _1122 && ((g_sasrtPlainFetch >> 3u) & 1u) == 0u;
    vec4 _1241;
    SPIRV_CROSS_BRANCH
    if (_1122)
    {
        float _1125 = _1108.x;
        float _1129 = clamp(_1125, 0.0, 1.0);
        bool _1130 = _1129 >= 0.3764705955982208251953125;
        bool _1131 = _1129 >= 0.752941191196441650390625;
        bool _1133 = _1129 >= 0.2509804069995880126953125;
        float _1135 = dk_sel(_1130, (dk_sel(_1131, 0.0078125, 0.00390625)), (dk_sel(_1133, 0.001953125, 0.0009765625)));
        float _1141 = ((_1129 * 261120.0) * _1135) + (dk_sel(_1130, (dk_sel(_1131, (-1024.0), (-256.0))), (dk_sel(_1133, (-64.0), 0.0))));
        float _1153 = _1108.y;
        float _1157 = clamp(_1153, 0.0, 1.0);
        bool _1158 = _1157 >= 0.3764705955982208251953125;
        bool _1159 = _1157 >= 0.752941191196441650390625;
        bool _1161 = _1157 >= 0.2509804069995880126953125;
        float _1163 = dk_sel(_1158, (dk_sel(_1159, 0.0078125, 0.00390625)), (dk_sel(_1161, 0.001953125, 0.0009765625)));
        float _1169 = ((_1157 * 261120.0) * _1163) + (dk_sel(_1158, (dk_sel(_1159, (-1024.0), (-256.0))), (dk_sel(_1161, (-64.0), 0.0))));
        float _1181 = _1108.z;
        float _1185 = clamp(_1181, 0.0, 1.0);
        bool _1186 = _1185 >= 0.3764705955982208251953125;
        bool _1187 = _1185 >= 0.752941191196441650390625;
        bool _1189 = _1185 >= 0.2509804069995880126953125;
        float _1191 = dk_sel(_1186, (dk_sel(_1187, 0.0078125, 0.00390625)), (dk_sel(_1189, 0.001953125, 0.0009765625)));
        float _1197 = ((_1185 * 261120.0) * _1191) + (dk_sel(_1186, (dk_sel(_1187, (-1024.0), (-256.0))), (dk_sel(_1189, (-64.0), 0.0))));
        float _1209 = _1108.w;
        float _1213 = clamp(_1209, 0.0, 1.0);
        bool _1214 = _1213 >= 0.3764705955982208251953125;
        bool _1215 = _1213 >= 0.752941191196441650390625;
        bool _1217 = _1213 >= 0.2509804069995880126953125;
        float _1219 = dk_sel(_1214, (dk_sel(_1215, 0.0078125, 0.00390625)), (dk_sel(_1217, 0.001953125, 0.0009765625)));
        float _1225 = ((_1213 * 261120.0) * _1219) + (dk_sel(_1214, (dk_sel(_1215, (-1024.0), (-256.0))), (dk_sel(_1217, (-64.0), 0.0))));
        vec4 _1240 = vec4(dk_sel((((_1110 >> 0u) & 1u) != 0u), ((_1141 + trunc(_1141 * _1135)) * 0.000977517105638980865478515625), (dk_sel((((_1112 >> 0u) & 1u) != 0u), ((_1125 * 2.0) - 1.0), _1125))), dk_sel((((_1110 >> 1u) & 1u) != 0u), ((_1169 + trunc(_1169 * _1163)) * 0.000977517105638980865478515625), (dk_sel((((_1112 >> 1u) & 1u) != 0u), ((_1153 * 2.0) - 1.0), _1153))), dk_sel((((_1110 >> 2u) & 1u) != 0u), ((_1197 + trunc(_1197 * _1191)) * 0.000977517105638980865478515625), (dk_sel((((_1112 >> 2u) & 1u) != 0u), ((_1181 * 2.0) - 1.0), _1181))), dk_sel((((_1110 >> 3u) & 1u) != 0u), ((_1225 + trunc(_1225 * _1219)) * 0.000977517105638980865478515625), (dk_sel((((_1112 >> 3u) & 1u) != 0u), ((_1209 * 2.0) - 1.0), _1209)))) * exp2(float(_1115));
        _1241 = _1240;
    }
    else
    {
        _1241 = _1108;
    }
    float _1245 = 1.0 - g_UboPixel.v[11u].y;
    vec4 _1246;
    _1246.w = _1245;
    vec4 _1248 = _1246.wwww * _1241;
    _713.w = _1248.w + 1.0;
    vec4 _1258 = (_927.xzyw * g_UboPixel.v[11u].yyyy) + _713;
    vec3 _1260 = _1248.xyz;
    _726.x = clamp(inversesqrt(_662), _321, _320);
    vec3 _1275 = _631.xyz * _726.xxx;
    vec4 _1276 = vec4(0.0, _1275.y, _1275.z, _726.w);
    float _1278 = _666.x;
    float _1279 = g_UboPixel.v[12u].w * _1278;
    vec4 _1280;
    _1280.y = _1279;
    vec3 _1290 = _687.xxy * g_UboPixel.v[16u].xyz;
    vec4 _1291 = vec4(_1290.x, _1290.y, _1290.z, 0.0);
    vec4 _1294 = vec4(clamp(1.0 / _1071.w, _321, _320), _1279, g_UboPixel.v[13u].x * _1278, _733);
    _1276.x = max(dot(_732, _1275.zxy), 0.0);
    _1291.w = _688 * _1290.z;
    vec2 _1308 = vec2(1.0) - _1294.wz;
    vec3 _1311 = _1294.xxx * _1071.xyz;
    vec4 _1312 = vec4(_1311.x, _1311.y, _1311.z, 0.0);
    float _1314 = abs(_1308.x);
    float _1315 = _1314 * _1314;
    _1312.w = (_1315 * _1315) * _1314;
    float _1323 = _1258.w;
    vec4 _1327 = _1312 * g_UboPixel.v[5u].wwwy;
    vec4 _1329;
    _1329.w = g_UboPixel.v[18u].y * _1323;
    vec3 _1336 = _1327.xyz * _1308.yyy;
    vec4 _1337 = vec4(0.0, _1336.x, _1336.y, _1336.z);
    _1337.x = 1.0 - clamp(g_UboPixel.v[5u].z + _1327.w, 0.0, 1.0);
    vec3 _1347 = (_1337.xy * _1276.ww).yxx;
    vec3 _1351 = (_1347 * _1337.xzw) + ((_1258.xzy + _1260).xyz * ((_1291.xyw * _1276.xxx) + ((_1280.yyy * (min(DK_IN_in_var_TEXCOORD0.xyz, g_UboPixel.v[12u].xyz).xyz + (-DK_IN_in_var_TEXCOORD0.xyz)).xzy) + DK_IN_in_var_TEXCOORD0.xzy).xzy).xyz).xyz;
    vec4 _1352 = vec4(_1351.x, _1351.y, _1351.z, 0.0);
    vec3 _1363 = ((_927.xzy * g_UboPixel.v[11u].yyy) + ((_1347 * _1337.xwz) + _713.xyz).xyz).xzy + _1260;
    vec4 _1365 = vec4(_1363.x, _1363.y, _1363.z, _1329.w) * g_UboPixel.v[11u].yyyy;
    float _1367 = DK_IN_in_var_TEXCOORD0.w * (_1323 * (g_UboPixel.v[18u].y * g_UboPixel.v[18u].y));
    _1352.w = _1367;
    vec3 _1373 = (_1352.xyz * _1246.www) + _1365.xyz;
    vec4 _1374 = vec4(_1373.x, _1373.y, _1373.z, 0.0);
    _1374.w = (_1367 * _1245) + (_1365.w * DK_IN_in_var_TEXCOORD0.w);
    vec4 _1383 = _1374.xzyw + (-_1352.xzyw);
    float _1385 = _1383.w + _1367;
    float _1394 = uintBitsToFloat(g_UboShared.v[34u].z);
    if (g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1385 < _1394), (dk_sel((DK_ALPHA_FUNC == 2u), (_1385 == _1394), (dk_sel((DK_ALPHA_FUNC == 3u), (_1385 <= _1394), (dk_sel((DK_ALPHA_FUNC == 4u), (_1385 > _1394), (dk_sel((DK_ALPHA_FUNC == 5u), (_1385 != _1394), (dk_sel((DK_ALPHA_FUNC == 6u), (_1385 >= _1394), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1385, _1394)))
        {
            discard;
        }
    }
    uint _186 = g_UboShared.v[0u].y & 67108863u;
    uint _401 = g_UboShared.v[0u].x & 67108863u;
    uint _515 = g_UboShared.v[0u].z & 67108863u;
    uint _763 = g_UboShared.v[1u].x & 67108863u;
    uint _1077 = g_UboShared.v[0u].w & 67108863u;
    vec4 _1386;
    _1386.w = _1385;
    vec3 _1388 = _1352.xyz + _1383.xzy;
    vec4 _1389 = vec4(_1388.x, _1388.y, _1388.z, _1386.w);
    if (!g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1385 < _1394), (dk_sel((DK_ALPHA_FUNC == 2u), (_1385 == _1394), (dk_sel((DK_ALPHA_FUNC == 3u), (_1385 <= _1394), (dk_sel((DK_ALPHA_FUNC == 4u), (_1385 > _1394), (dk_sel((DK_ALPHA_FUNC == 5u), (_1385 != _1394), (dk_sel((DK_ALPHA_FUNC == 6u), (_1385 >= _1394), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1385, _1394)))
        {
            discard;
        }
    }
    bool _1421;
    if (_120)
    {
        _1421 = _1385 <= 0.0;
    }
    else
    {
        _1421 = false;
    }
    bool _1428;
    if (_1421)
    {
        _1428 = !any(isnan(_1388.xyz));
    }
    else
    {
        _1428 = false;
    }
    bool _1437;
    if (!_1428)
    {
        bool _1436;
        if (_122)
        {
            _1436 = all(lessThanEqual(_1389, vec4(0.0)));
        }
        else
        {
            _1436 = false;
        }
        _1437 = _1436;
    }
    else
    {
        _1437 = true;
    }
    if (_1437)
    {
        discard;
    }
    uint _1441 = (g_banjoTargetBias >> 0u) & 63u;
    bool _1442 = _1441 != 0u;
    float _1451;
    if (_1442)
    {
        _1451 = pow(2.0, float(int(_1441 << 26u) >> 26));
    }
    else
    {
        _1451 = 1.0;
    }
    vec4 _1458;
    if (dk_sel(_1442, _123, false))
    {
        vec3 _1456 = _1388.xyz * _1451;
        _1458 = vec4(_1456.x, _1456.y, _1456.z, _1386.w);
    }
    else
    {
        _1458 = _1389;
    }
    vec4 _1481;
    if (((g_banjoTargetGamma >> 0u) & 1u) != 0u)
    {
        vec3 _1466 = clamp(_1458.xyz, vec3(0.0), vec3(1.0)) * 1024.0;
        vec3 _1479 = mix(mix(mix(_1466, (_1466 + vec3(64.0)) * vec3(0.5), greaterThanEqual(_1466, vec3(64.0))), (_1466 + vec3(256.0)) * vec3(0.25), greaterThanEqual(_1466, vec3(128.0))), (_1466 + vec3(1024.0)) * vec3(0.125), greaterThanEqual(_1466, vec3(512.0))) * vec3(0.0039215688593685626983642578125);
        _1481 = vec4(_1479.x, _1479.y, _1479.z, _1458.w);
    }
    else
    {
        _1481 = _1458;
    }
    vec4 _1488;
    if (_1442)
    {
        vec4 _1487 = _1481;
        _1487.w = clamp(_1481.w * _1451, 0.0, 1.0);
        _1488 = _1487;
    }
    else
    {
        _1488 = _1481;
    }
    uint _1490 = (g_banjoOutputTrim >> 0u) & 15u;
    out_var_SV_Target0 = mix(_1488, vec4(dk_sel(_124, 60000.0, 0.0)), bvec4((_1490 & 1u) != 0u, (_1490 & 2u) != 0u, (_1490 & 4u) != 0u, (_1490 & 8u) != 0u));
    if (g_banjoTxq == 2u && g_dkTxqBad)
    {
        out_var_SV_Target0 = vec4(1.0, 0.0, 1.0, 1.0);
    }
    if (((g_ult7e3 >> 0u) & 1u) != 0u) { out_var_SV_Target0 = dk_clamp7e3(out_var_SV_Target0); }
}

