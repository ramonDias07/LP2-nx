#version 460
// banjo-dk ubo=0xe ssbo=0x0 tex=0 texb=0:4:388,1:0:384,2:8:392,3:4:65535,4:0:65535,5:8:65535 txq=0x38
#ifndef SPIRV_CROSS_CONSTANT_ID_990
#define SPIRV_CROSS_CONSTANT_ID_990 0u
#endif
const uint g_ult7e3 = SPIRV_CROSS_CONSTANT_ID_990;
#ifndef SPIRV_CROSS_CONSTANT_ID_977
#define SPIRV_CROSS_CONSTANT_ID_977 0u
#endif
const bool g_vivaKill = SPIRV_CROSS_CONSTANT_ID_977 != 0u;
#ifndef SPIRV_CROSS_CONSTANT_ID_976
#define SPIRV_CROSS_CONSTANT_ID_976 1u
#endif
const bool g_vivaEarly = SPIRV_CROSS_CONSTANT_ID_976 != 0u;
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
layout(binding = 5) uniform sampler2D dk_tex_b5;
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
vec4 _149;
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
vec4 dk_clamp7e3(vec4 c)
{
    c = mix(c, vec4(0.0), isnan(c));
    return vec4(clamp(c.xyz, vec3(0.0), vec3(31.875)), clamp(c.w, 0.0, 1.0));
}

void main()
{    vec2 _178 = (((gl_FragCoord.xy / vec2((g_sasrtOneX ? 1.0 : uintBitsToFloat(g_UboShared.v[83u].z)))) - vec2(0.5)) - vec2(uintBitsToFloat(g_UboShared.v[84u].x), uintBitsToFloat(g_UboShared.v[84u].y))) * vec2(dk_sel(gl_FrontFacing, 1.0, (-1.0)), 1.0);
    if (DK_ALPHA_FUNC != 7u && g_vivaEarly)
    {
        uint _193 = g_UboShared.v[0u].y & 67108863u;
        uint _201 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].y >> 26u) & 7u);
        vec4 _224 = texture(dk_tex_b0, vec2(DK_IN_in_var_TEXCOORD5.xy) + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[3u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[3u].xy), textureSize(dk_tex_b3, 0)) : textureSize(dk_tex_b3, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[3u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[3u].xy), textureSize(dk_tex_b3, 0)) : textureSize(dk_tex_b3, 0))))) / vec2(dk_sel((_201 == 1u), 0.666666686534881591796875, (dk_sel((_201 == 2u), 1.5, (dk_sel((_201 == 3u), 2.0, (dk_sel((_201 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_201 == 5u), 4.0, (dk_sel((_201 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_201 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
        uint _226 = g_sasrtConvKnown1 ? (g_sasrtConv1 & 15u) : ((g_UboShared.v[24u].y >> 16u) & 15u);
        uint _228 = g_sasrtConvKnown1 ? ((g_sasrtConv1 >> 4u) & 7u) : ((g_UboShared.v[24u].y >> 13u) & 7u);
        int _231 = g_sasrtConvKnown1 ? (int(g_sasrtConv1 << 19u) >> 26) : (int(g_UboShared.v[0u].y << 6u) >> 26);
        bool _238;
        if (!((_226 | _228) != 0u))
        {
            _238 = _231 != 0;
        }
        else
        {
            _238 = true;
        }
    _238 = _238 && ((g_sasrtPlainFetch >> 1u) & 1u) == 0u;
        vec4 _273;
        SPIRV_CROSS_BRANCH
        if (_238)
        {
            float _241 = _224.w;
            float _245 = clamp(_241, 0.0, 1.0);
            bool _246 = _245 >= 0.3764705955982208251953125;
            bool _247 = _245 >= 0.752941191196441650390625;
            bool _249 = _245 >= 0.2509804069995880126953125;
            float _251 = dk_sel(_246, (dk_sel(_247, 0.0078125, 0.00390625)), (dk_sel(_249, 0.001953125, 0.0009765625)));
            float _257 = ((_245 * 261120.0) * _251) + (dk_sel(_246, (dk_sel(_247, (-1024.0), (-256.0))), (dk_sel(_249, (-64.0), 0.0))));
            _273 = vec4(_150, _150, _150, dk_sel((((_226 >> 3u) & 1u) != 0u), ((_257 + trunc(_257 * _251)) * 0.000977517105638980865478515625), (dk_sel((((_228 >> 3u) & 1u) != 0u), ((_241 * 2.0) - 1.0), _241)))) * exp2(float(_231));
        }
        else
        {
            _273 = _224;
        }
        float _281 = DK_IN_in_var_TEXCOORD0.w * ((_273.w * g_UboPixel.v[23u].y) * g_UboPixel.v[23u].y);
        float _284 = uintBitsToFloat(g_UboShared.v[34u].z);
        float _289 = ((abs(_281) + abs(_284)) * 0.000244140625) + 1.0000000031710768509710513471353e-30;
        float _292 = _281 - _289;
        float _301 = _281 + _289;
        float _311 = float(dk_sel((DK_ALPHA_FUNC == 0u), true, (dk_sel((DK_ALPHA_FUNC == 1u), (_292 >= _284), (dk_sel((DK_ALPHA_FUNC == 2u), (abs(_281 - _284) > _289), (dk_sel((DK_ALPHA_FUNC == 3u), (_292 > _284), (dk_sel((DK_ALPHA_FUNC == 4u), (_301 <= _284), (dk_sel((DK_ALPHA_FUNC == 6u), (_301 < _284), false))))))))))));
        float _312 = dFdxFine(_311);
        float _316 = float((_311 == 1.0) && (_312 == 0.0));
        float _317 = dFdyFine(_316);
        bool _322;
        if (_316 == 1.0)
        {
            _322 = _317 == 0.0;
        }
        else
        {
            _322 = false;
        }
        if (_322)
        {
            discard;
        }
    }
    vec4 _332;
    _332.y = (g_UboPixel.v[0u].x + 0.5) + abs(_178.y);
    _332.x = 0.5 + abs(_178.x);
    uint _353 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].x >> 26u) & 7u);
    vec4 _376 = texture(dk_tex_b1, (_332.xy * g_UboPixel.v[5u].zw).xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[4u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[4u].xy), textureSize(dk_tex_b4, 0)) : textureSize(dk_tex_b4, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[4u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[4u].xy), textureSize(dk_tex_b4, 0)) : textureSize(dk_tex_b4, 0))))) / vec2(dk_sel((_353 == 1u), 0.666666686534881591796875, (dk_sel((_353 == 2u), 1.5, (dk_sel((_353 == 3u), 2.0, (dk_sel((_353 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_353 == 5u), 4.0, (dk_sel((_353 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_353 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _467 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].y >> 26u) & 7u);
    vec4 _490 = texture(dk_tex_b0, DK_IN_in_var_TEXCOORD5.xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[3u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[3u].xy), textureSize(dk_tex_b3, 0)) : textureSize(dk_tex_b3, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[3u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[3u].xy), textureSize(dk_tex_b3, 0)) : textureSize(dk_tex_b3, 0))))) / vec2(dk_sel((_467 == 1u), 0.666666686534881591796875, (dk_sel((_467 == 2u), 1.5, (dk_sel((_467 == 3u), 2.0, (dk_sel((_467 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_467 == 5u), 4.0, (dk_sel((_467 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_467 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _492 = g_sasrtConvKnown1 ? (g_sasrtConv1 & 15u) : ((g_UboShared.v[24u].y >> 16u) & 15u);
    uint _494 = g_sasrtConvKnown1 ? ((g_sasrtConv1 >> 4u) & 7u) : ((g_UboShared.v[24u].y >> 13u) & 7u);
    int _497 = g_sasrtConvKnown1 ? (int(g_sasrtConv1 << 19u) >> 26) : (int(g_UboShared.v[0u].y << 6u) >> 26);
    bool _504;
    if (!((_492 | _494) != 0u))
    {
        _504 = _497 != 0;
    }
    else
    {
        _504 = true;
    }
    _504 = _504 && ((g_sasrtPlainFetch >> 1u) & 1u) == 0u;
    vec4 _623;
    SPIRV_CROSS_BRANCH
    if (_504)
    {
        float _507 = _490.x;
        float _511 = clamp(_507, 0.0, 1.0);
        bool _512 = _511 >= 0.3764705955982208251953125;
        bool _513 = _511 >= 0.752941191196441650390625;
        bool _515 = _511 >= 0.2509804069995880126953125;
        float _517 = dk_sel(_512, (dk_sel(_513, 0.0078125, 0.00390625)), (dk_sel(_515, 0.001953125, 0.0009765625)));
        float _523 = ((_511 * 261120.0) * _517) + (dk_sel(_512, (dk_sel(_513, (-1024.0), (-256.0))), (dk_sel(_515, (-64.0), 0.0))));
        float _535 = _490.y;
        float _539 = clamp(_535, 0.0, 1.0);
        bool _540 = _539 >= 0.3764705955982208251953125;
        bool _541 = _539 >= 0.752941191196441650390625;
        bool _543 = _539 >= 0.2509804069995880126953125;
        float _545 = dk_sel(_540, (dk_sel(_541, 0.0078125, 0.00390625)), (dk_sel(_543, 0.001953125, 0.0009765625)));
        float _551 = ((_539 * 261120.0) * _545) + (dk_sel(_540, (dk_sel(_541, (-1024.0), (-256.0))), (dk_sel(_543, (-64.0), 0.0))));
        float _563 = _490.z;
        float _567 = clamp(_563, 0.0, 1.0);
        bool _568 = _567 >= 0.3764705955982208251953125;
        bool _569 = _567 >= 0.752941191196441650390625;
        bool _571 = _567 >= 0.2509804069995880126953125;
        float _573 = dk_sel(_568, (dk_sel(_569, 0.0078125, 0.00390625)), (dk_sel(_571, 0.001953125, 0.0009765625)));
        float _579 = ((_567 * 261120.0) * _573) + (dk_sel(_568, (dk_sel(_569, (-1024.0), (-256.0))), (dk_sel(_571, (-64.0), 0.0))));
        float _591 = _490.w;
        float _595 = clamp(_591, 0.0, 1.0);
        bool _596 = _595 >= 0.3764705955982208251953125;
        bool _597 = _595 >= 0.752941191196441650390625;
        bool _599 = _595 >= 0.2509804069995880126953125;
        float _601 = dk_sel(_596, (dk_sel(_597, 0.0078125, 0.00390625)), (dk_sel(_599, 0.001953125, 0.0009765625)));
        float _607 = ((_595 * 261120.0) * _601) + (dk_sel(_596, (dk_sel(_597, (-1024.0), (-256.0))), (dk_sel(_599, (-64.0), 0.0))));
        vec4 _622 = vec4(dk_sel((((_492 >> 0u) & 1u) != 0u), ((_523 + trunc(_523 * _517)) * 0.000977517105638980865478515625), (dk_sel((((_494 >> 0u) & 1u) != 0u), ((_507 * 2.0) - 1.0), _507))), dk_sel((((_492 >> 1u) & 1u) != 0u), ((_551 + trunc(_551 * _545)) * 0.000977517105638980865478515625), (dk_sel((((_494 >> 1u) & 1u) != 0u), ((_535 * 2.0) - 1.0), _535))), dk_sel((((_492 >> 2u) & 1u) != 0u), ((_579 + trunc(_579 * _573)) * 0.000977517105638980865478515625), (dk_sel((((_494 >> 2u) & 1u) != 0u), ((_563 * 2.0) - 1.0), _563))), dk_sel((((_492 >> 3u) & 1u) != 0u), ((_607 + trunc(_607 * _601)) * 0.000977517105638980865478515625), (dk_sel((((_494 >> 3u) & 1u) != 0u), ((_591 * 2.0) - 1.0), _591)))) * exp2(float(_497));
        _623 = _622;
    }
    else
    {
        _623 = _490;
    }
    uint _637 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].z >> 26u) & 7u);
    vec4 _660 = texture(dk_tex_b2, DK_IN_in_var_TEXCOORD5.zw + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[5u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[5u].xy), textureSize(dk_tex_b5, 0)) : textureSize(dk_tex_b5, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[5u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[5u].xy), textureSize(dk_tex_b5, 0)) : textureSize(dk_tex_b5, 0))))) / vec2(dk_sel((_637 == 1u), 0.666666686534881591796875, (dk_sel((_637 == 2u), 1.5, (dk_sel((_637 == 3u), 2.0, (dk_sel((_637 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_637 == 5u), 4.0, (dk_sel((_637 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_637 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    float _1076 = DK_IN_in_var_TEXCOORD0.w * ((_623.w * g_UboPixel.v[23u].y) * g_UboPixel.v[23u].y);
    float _1080 = uintBitsToFloat(g_UboShared.v[34u].z);
    if (g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1076 < _1080), (dk_sel((DK_ALPHA_FUNC == 2u), (_1076 == _1080), (dk_sel((DK_ALPHA_FUNC == 3u), (_1076 <= _1080), (dk_sel((DK_ALPHA_FUNC == 4u), (_1076 > _1080), (dk_sel((DK_ALPHA_FUNC == 5u), (_1076 != _1080), (dk_sel((DK_ALPHA_FUNC == 6u), (_1076 >= _1080), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1076, _1080)))
        {
            discard;
        }
    }

    vec4 _155 = DK_IN_in_var_TEXCOORD1;
    uint _345 = g_UboShared.v[0u].x & 67108863u;
    uint _378 = g_sasrtConvKnown0 ? (g_sasrtConv0 & 15u) : ((g_UboShared.v[24u].x >> 16u) & 15u);
    uint _380 = g_sasrtConvKnown0 ? ((g_sasrtConv0 >> 4u) & 7u) : ((g_UboShared.v[24u].x >> 13u) & 7u);
    int _383 = g_sasrtConvKnown0 ? (int(g_sasrtConv0 << 19u) >> 26) : (int(g_UboShared.v[0u].x << 6u) >> 26);
    bool _390;
    if (!((_378 | _380) != 0u))
    {
        _390 = _383 != 0;
    }
    else
    {
        _390 = true;
    }
    _390 = _390 && ((g_sasrtPlainFetch >> 0u) & 1u) == 0u;
    vec4 _453;
    SPIRV_CROSS_BRANCH
    if (_390)
    {
        float _393 = _376.z;
        float _397 = clamp(_393, 0.0, 1.0);
        bool _398 = _397 >= 0.3764705955982208251953125;
        bool _399 = _397 >= 0.752941191196441650390625;
        bool _401 = _397 >= 0.2509804069995880126953125;
        float _403 = dk_sel(_398, (dk_sel(_399, 0.0078125, 0.00390625)), (dk_sel(_401, 0.001953125, 0.0009765625)));
        float _409 = ((_397 * 261120.0) * _403) + (dk_sel(_398, (dk_sel(_399, (-1024.0), (-256.0))), (dk_sel(_401, (-64.0), 0.0))));
        float _421 = _376.w;
        float _425 = clamp(_421, 0.0, 1.0);
        bool _426 = _425 >= 0.3764705955982208251953125;
        bool _427 = _425 >= 0.752941191196441650390625;
        bool _429 = _425 >= 0.2509804069995880126953125;
        float _431 = dk_sel(_426, (dk_sel(_427, 0.0078125, 0.00390625)), (dk_sel(_429, 0.001953125, 0.0009765625)));
        float _437 = ((_425 * 261120.0) * _431) + (dk_sel(_426, (dk_sel(_427, (-1024.0), (-256.0))), (dk_sel(_429, (-64.0), 0.0))));
        _453 = vec4(_150, _150, dk_sel((((_378 >> 2u) & 1u) != 0u), ((_409 + trunc(_409 * _403)) * 0.000977517105638980865478515625), (dk_sel((((_380 >> 2u) & 1u) != 0u), ((_393 * 2.0) - 1.0), _393))), dk_sel((((_378 >> 3u) & 1u) != 0u), ((_437 + trunc(_437 * _431)) * 0.000977517105638980865478515625), (dk_sel((((_380 >> 3u) & 1u) != 0u), ((_421 * 2.0) - 1.0), _421)))) * exp2(float(_383));
    }
    else
    {
        _453 = _376;
    }
    uint _459 = g_UboShared.v[0u].y & 67108863u;
    uint _629 = g_UboShared.v[0u].z & 67108863u;
    uint _662 = g_sasrtConvKnown2 ? (g_sasrtConv2 & 15u) : ((g_UboShared.v[24u].z >> 16u) & 15u);
    uint _664 = g_sasrtConvKnown2 ? ((g_sasrtConv2 >> 4u) & 7u) : ((g_UboShared.v[24u].z >> 13u) & 7u);
    int _667 = g_sasrtConvKnown2 ? (int(g_sasrtConv2 << 19u) >> 26) : (int(g_UboShared.v[0u].z << 6u) >> 26);
    bool _674;
    if (!((_662 | _664) != 0u))
    {
        _674 = _667 != 0;
    }
    else
    {
        _674 = true;
    }
    _674 = _674 && ((g_sasrtPlainFetch >> 2u) & 1u) == 0u;
    vec4 _737;
    SPIRV_CROSS_BRANCH
    if (_674)
    {
        float _677 = _660.x;
        float _681 = clamp(_677, 0.0, 1.0);
        bool _682 = _681 >= 0.3764705955982208251953125;
        bool _683 = _681 >= 0.752941191196441650390625;
        bool _685 = _681 >= 0.2509804069995880126953125;
        float _687 = dk_sel(_682, (dk_sel(_683, 0.0078125, 0.00390625)), (dk_sel(_685, 0.001953125, 0.0009765625)));
        float _693 = ((_681 * 261120.0) * _687) + (dk_sel(_682, (dk_sel(_683, (-1024.0), (-256.0))), (dk_sel(_685, (-64.0), 0.0))));
        float _705 = _660.y;
        float _709 = clamp(_705, 0.0, 1.0);
        bool _710 = _709 >= 0.3764705955982208251953125;
        bool _711 = _709 >= 0.752941191196441650390625;
        bool _713 = _709 >= 0.2509804069995880126953125;
        float _715 = dk_sel(_710, (dk_sel(_711, 0.0078125, 0.00390625)), (dk_sel(_713, 0.001953125, 0.0009765625)));
        float _721 = ((_709 * 261120.0) * _715) + (dk_sel(_710, (dk_sel(_711, (-1024.0), (-256.0))), (dk_sel(_713, (-64.0), 0.0))));
        _737 = vec4(dk_sel((((_662 >> 0u) & 1u) != 0u), ((_693 + trunc(_693 * _687)) * 0.000977517105638980865478515625), (dk_sel((((_664 >> 0u) & 1u) != 0u), ((_677 * 2.0) - 1.0), _677))), dk_sel((((_662 >> 1u) & 1u) != 0u), ((_721 + trunc(_721 * _715)) * 0.000977517105638980865478515625), (dk_sel((((_664 >> 1u) & 1u) != 0u), ((_705 * 2.0) - 1.0), _705))), _150, _150) * exp2(float(_667));
    }
    else
    {
        _737 = _660;
    }
    vec2 _747 = (_737.xy * vec2(2.0)) + vec2(-1.0);
    vec4 _748 = vec4(_747.x, 0.0, 0.0, _747.y);
    float _758 = uintBitsToFloat(g_UboShared.v[83u].w);
    float _759 = -_758;
    vec2 _765 = max(_453.wz, g_UboPixel.v[7u].zy);
    vec4 _766 = vec4(_765.x, _765.y, 0.0, 0.0);
    float _770 = _765.x;
    _766.w = _770 * g_UboPixel.v[16u].w;
    vec3 _780 = -DK_IN_in_var_TEXCOORD4.xyz;
    vec3 _784 = _780 + g_UboPixel.v[11u].xyz;
    float _788 = _765.y;
    _766.z = g_UboPixel.v[15u].w * _788;
    vec3 _792 = _780 + g_UboPixel.v[15u].xyz;
    vec3 _800 = _780 + g_UboPixel.v[19u].xyz;
    float _813 = g_UboPixel.v[12u].w * _770;
    vec4 _814 = vec4(clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD2.zxy, DK_IN_in_var_TEXCOORD2.zxy))), _759, _758), clamp(inversesqrt(abs(dot(_155.zxy, _155.zxy))), _759, _758), clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD3.zxy, DK_IN_in_var_TEXCOORD3.zxy))), _759, _758), _813);
    vec3 _821 = _800.zxy;
    vec3 _827 = _792.zxy;
    float _832 = abs(dot(_827, _827));
    vec2 _834 = _747.xy;
    vec2 _835 = _834 * _834;
    float _836 = abs(dot(_821, _821));
    vec3 _838 = _784.zxy;
    _748.z = _835.x - _835.y;
    vec4 _863;
    _863.z = max(g_UboPixel.v[19u].w * _788, g_UboPixel.v[20u].w * _770);
    _748.y = max(g_UboPixel.v[8u].w * _788, g_UboPixel.v[9u].w * _770);
    vec4 _868;
    _868.x = clamp(inversesqrt(_832), _759, _758);
    vec4 _874;
    _874.x = clamp(inversesqrt(_836), _759, _758);
    float _878 = abs(dot(_838, _838));
    vec4 _881;
    _881.x = clamp(inversesqrt(_878), _759, _758);
    vec4 _886;
    _886.x = max(g_UboPixel.v[11u].w * _788, _813);
    vec3 _887 = (_784.xyz * _881.xxx).zxy;
    vec4 _894;
    _894.x = clamp(g_UboPixel.v[18u].y * ((-g_UboPixel.v[18u].x) - (-sqrt(_832))), 0.0, 1.0);
    vec2 _897 = max(_766.yz, _766.xw);
    _894.y = clamp(g_UboPixel.v[22u].y * ((-g_UboPixel.v[22u].x) - (-sqrt(_836))), 0.0, 1.0);
    vec2 _904 = vec2(1.0) - _748.zy;
    vec4 _915;
    _915.y = (-g_UboPixel.v[14u].z) - (-dot(_887, -g_UboPixel.v[12u].zxy));
    vec2 _917 = vec2(1.0) - _894.xy;
    vec4 _918 = vec4(0.0, _917.x, _917.y, 0.0);
    _915.z = (-g_UboPixel.v[14u].x) - (-sqrt(_878));
    vec2 _925 = vec2(1.0) - vec4(_897.x, _897.y, _863.z, _863.w).yz;
    float _929 = _904.y;
    vec4 _931;
    _931.x = g_UboPixel.v[10u].x * _929;
    vec2 _935 = clamp(_915.yz * g_UboPixel.v[14u].wy, vec2(0.0), vec2(1.0));
    _931.y = g_UboPixel.v[10u].y * _929;
    vec2 _942 = _917.xy * _925.xy;
    vec4 _946 = _155;
    _946.y = sqrt(abs(_904.x));
    vec3 _956 = ((_814.zzz * DK_IN_in_var_TEXCOORD3.zxy).xyz * _748.www) + (((_814.yyy * _155.zxy).xyz * _946.yyy) + ((_814.xxx * DK_IN_in_var_TEXCOORD2.zxy).xzy * _748.xxx).xzy).xyz;
    vec2 _958 = vec2(1.0) - vec4(_886.x, _935.x, _935.y, _886.w).xz;
    _931.z = g_UboPixel.v[10u].z * _929;
    vec3 _964 = _931.xyz * g_UboPixel.v[10u].www;
    vec4 _965 = vec4(_964.x, _964.y, _964.z, 0.0);
    float _966 = _942.y;
    vec3 _967 = _956.xyz;
    vec4 _973;
    _973.x = g_UboPixel.v[21u].x * _966;
    _965.w = _935.x * _958.y;
    vec4 _981 = _946;
    _981.y = clamp(inversesqrt(abs(dot(_967, _967))), _759, _758);
    _973.y = g_UboPixel.v[21u].y * _966;
    vec3 _988 = (_956.xzy * _981.yyy).xzy;
    _918.x = dot(_988, (_800.zyx * _874.xxx).xzy);
    _973.z = g_UboPixel.v[21u].z * _925.y;
    _918.w = dot(_988, (_792.zyx * _868.xxx).xzy);
    float _999 = _942.x;
    vec4 _1009 = vec4(g_UboPixel.v[17u].x * _999, g_UboPixel.v[17u].y * _999, dot(_988, g_UboPixel.v[9u].zxy), dot(_988, _887));
    vec2 _1011 = max(_1009.zw, vec2(0.0));
    vec2 _1017 = max(_918.xw, vec2(0.0));
    vec3 _1021 = _973.xyz * vec4(_1017.x, _918.y, _918.z, _1017.y).xxz;
    vec4 _1022 = vec4(_1021.x, _1021.y, _1021.z, 0.0);
    vec4 _1025 = _1009;
    _1025.w = _917.x * (g_UboPixel.v[17u].z * _925.x);
    vec4 _1028 = _965.xzyw * vec4(_1011.x, _1011.y, _958.x, _958.y).xxxz;
    _1022.w = _1017.x * _1021.z;
    vec3 _1052 = (((_1025.xyw * _1017.yyy) + (((_1028.www * g_UboPixel.v[13u].xzy).xyz * _1011.yyy) + _1028.xyz).xzy).xyz + _1022.xyw).xzy + DK_IN_in_var_TEXCOORD0.xzy;
    vec4 _1053 = vec4(_1052.x, _1052.y, _1052.z, 0.0);
    _1053.w = g_UboPixel.v[6u].w * _897.x;
    vec3 _1073 = ((((_1053.www * (min(DK_IN_in_var_TEXCOORD0.xyz, g_UboPixel.v[6u].xyz).xzy + (-DK_IN_in_var_TEXCOORD0.xzy)).xzy) + _1053.xzy).xyz * _981.www).xyz * _623.xyz).xyz * g_UboPixel.v[4u].xxx;
    vec4 _1074 = vec4(_1073.x, _1073.y, _1073.z, 0.0);
    _1074.w = _1076;
    if (!g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1076 < _1080), (dk_sel((DK_ALPHA_FUNC == 2u), (_1076 == _1080), (dk_sel((DK_ALPHA_FUNC == 3u), (_1076 <= _1080), (dk_sel((DK_ALPHA_FUNC == 4u), (_1076 > _1080), (dk_sel((DK_ALPHA_FUNC == 5u), (_1076 != _1080), (dk_sel((DK_ALPHA_FUNC == 6u), (_1076 >= _1080), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1076, _1080)))
        {
            discard;
        }
    }
    bool _1107;
    if (_120)
    {
        _1107 = _1076 <= 0.0;
    }
    else
    {
        _1107 = false;
    }
    bool _1114;
    if (_1107)
    {
        _1114 = !any(isnan(_1074.xyz));
    }
    else
    {
        _1114 = false;
    }
    bool _1123;
    if (!_1114)
    {
        bool _1122;
        if (_122)
        {
            _1122 = all(lessThanEqual(_1074, vec4(0.0)));
        }
        else
        {
            _1122 = false;
        }
        _1123 = _1122;
    }
    else
    {
        _1123 = true;
    }
    if (_1123)
    {
        discard;
    }
    uint _1127 = (g_banjoTargetBias >> 0u) & 63u;
    bool _1128 = _1127 != 0u;
    float _1137;
    if (_1128)
    {
        _1137 = pow(2.0, float(int(_1127 << 26u) >> 26));
    }
    else
    {
        _1137 = 1.0;
    }
    vec4 _1144;
    if (dk_sel(_1128, _123, false))
    {
        vec3 _1142 = _1074.xyz * _1137;
        _1144 = vec4(_1142.x, _1142.y, _1142.z, _1074.w);
    }
    else
    {
        _1144 = _1074;
    }
    vec4 _1167;
    if (((g_banjoTargetGamma >> 0u) & 1u) != 0u)
    {
        vec3 _1152 = clamp(_1144.xyz, vec3(0.0), vec3(1.0)) * 1024.0;
        vec3 _1165 = mix(mix(mix(_1152, (_1152 + vec3(64.0)) * vec3(0.5), greaterThanEqual(_1152, vec3(64.0))), (_1152 + vec3(256.0)) * vec3(0.25), greaterThanEqual(_1152, vec3(128.0))), (_1152 + vec3(1024.0)) * vec3(0.125), greaterThanEqual(_1152, vec3(512.0))) * vec3(0.0039215688593685626983642578125);
        _1167 = vec4(_1165.x, _1165.y, _1165.z, _1144.w);
    }
    else
    {
        _1167 = _1144;
    }
    vec4 _1174;
    if (_1128)
    {
        vec4 _1173 = _1167;
        _1173.w = clamp(_1167.w * _1137, 0.0, 1.0);
        _1174 = _1173;
    }
    else
    {
        _1174 = _1167;
    }
    uint _1176 = (g_banjoOutputTrim >> 0u) & 15u;
    out_var_SV_Target0 = mix(_1174, vec4(dk_sel(_124, 60000.0, 0.0)), bvec4((_1176 & 1u) != 0u, (_1176 & 2u) != 0u, (_1176 & 4u) != 0u, (_1176 & 8u) != 0u));
    if (g_banjoTxq == 2u && g_dkTxqBad)
    {
        out_var_SV_Target0 = vec4(1.0, 0.0, 1.0, 1.0);
    }
    if (((g_ult7e3 >> 0u) & 1u) != 0u) { out_var_SV_Target0 = dk_clamp7e3(out_var_SV_Target0); }
}

