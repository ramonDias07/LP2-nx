#version 460
// banjo-dk ubo=0xe ssbo=0x0 tex=0 texb=0:0:384,1:8:392,2:12:396,3:20:404,4:4:388,5:272:400,6:0:65535,7:8:65535,8:12:65535,9:20:65535,10:4:65535 txq=0x7c0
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
const bool _122 = (g_banjoBlendSkip == 1u);
const bool _124 = (g_banjoBlendSkip == 2u);
const bool _125 = (g_banjoTargetBiasRgb != 0u);
const bool _126 = (g_banjoTrimPoison != 0u);
vec4 _151;
float _152;
vec4 _153;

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
    vec4 _157 = DK_IN_in_var_TEXCOORD1;
    vec4 _166 = vec4(g_UboPixel.v[255u].x, 0.0, 0.5, -1.0);
    vec2 _184 = (((gl_FragCoord.xy / vec2((g_sasrtOneX ? 1.0 : uintBitsToFloat(g_UboShared.v[83u].z)))) - vec2(0.5)) - vec2(uintBitsToFloat(g_UboShared.v[84u].x), uintBitsToFloat(g_UboShared.v[84u].y))) * vec2(dk_sel(gl_FrontFacing, 1.0, (-1.0)), 1.0);
    vec4 _194;
    _194.y = (g_UboPixel.v[0u].x + 0.5) + abs(_184.y);
    _194.x = 0.5 + abs(_184.x);
    uint _215 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].x >> 26u) & 7u);
    vec4 _238 = texture(dk_tex_b0, (_194.xy * g_UboPixel.v[5u].zw).xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[6u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[6u].xy), textureSize(dk_tex_b6, 0)) : textureSize(dk_tex_b6, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[6u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[6u].xy), textureSize(dk_tex_b6, 0)) : textureSize(dk_tex_b6, 0))))) / vec2(dk_sel((_215 == 1u), 0.666666686534881591796875, (dk_sel((_215 == 2u), 1.5, (dk_sel((_215 == 3u), 2.0, (dk_sel((_215 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_215 == 5u), 4.0, (dk_sel((_215 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_215 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _240 = g_sasrtConvKnown0 ? (g_sasrtConv0 & 15u) : ((g_UboShared.v[24u].x >> 16u) & 15u);
    uint _242 = g_sasrtConvKnown0 ? ((g_sasrtConv0 >> 4u) & 7u) : ((g_UboShared.v[24u].x >> 13u) & 7u);
    int _245 = g_sasrtConvKnown0 ? (int(g_sasrtConv0 << 19u) >> 26) : (int(g_UboShared.v[0u].x << 6u) >> 26);
    bool _252;
    if (!((_240 | _242) != 0u))
    {
        _252 = _245 != 0;
    }
    else
    {
        _252 = true;
    }
    _252 = _252 && ((g_sasrtPlainFetch >> 0u) & 1u) == 0u;
    vec4 _315;
    SPIRV_CROSS_BRANCH
    if (_252)
    {
        float _255 = _238.x;
        float _259 = clamp(_255, 0.0, 1.0);
        bool _260 = _259 >= 0.3764705955982208251953125;
        bool _261 = _259 >= 0.752941191196441650390625;
        bool _263 = _259 >= 0.2509804069995880126953125;
        float _265 = dk_sel(_260, (dk_sel(_261, 0.0078125, 0.00390625)), (dk_sel(_263, 0.001953125, 0.0009765625)));
        float _271 = ((_259 * 261120.0) * _265) + (dk_sel(_260, (dk_sel(_261, (-1024.0), (-256.0))), (dk_sel(_263, (-64.0), 0.0))));
        float _283 = _238.y;
        float _287 = clamp(_283, 0.0, 1.0);
        bool _288 = _287 >= 0.3764705955982208251953125;
        bool _289 = _287 >= 0.752941191196441650390625;
        bool _291 = _287 >= 0.2509804069995880126953125;
        float _293 = dk_sel(_288, (dk_sel(_289, 0.0078125, 0.00390625)), (dk_sel(_291, 0.001953125, 0.0009765625)));
        float _299 = ((_287 * 261120.0) * _293) + (dk_sel(_288, (dk_sel(_289, (-1024.0), (-256.0))), (dk_sel(_291, (-64.0), 0.0))));
        _315 = vec4(dk_sel((((_240 >> 0u) & 1u) != 0u), ((_271 + trunc(_271 * _265)) * 0.000977517105638980865478515625), (dk_sel((((_242 >> 0u) & 1u) != 0u), ((_255 * 2.0) - 1.0), _255))), dk_sel((((_240 >> 1u) & 1u) != 0u), ((_299 + trunc(_299 * _293)) * 0.000977517105638980865478515625), (dk_sel((((_242 >> 1u) & 1u) != 0u), ((_283 * 2.0) - 1.0), _283))), _152, _152) * exp2(float(_245));
    }
    else
    {
        _315 = _238;
    }
    uint _329 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].z >> 26u) & 7u);
    vec4 _352 = texture(dk_tex_b1, DK_IN_in_var_TEXCOORD5.zw + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[7u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[7u].xy), textureSize(dk_tex_b7, 0)) : textureSize(dk_tex_b7, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[7u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[7u].xy), textureSize(dk_tex_b7, 0)) : textureSize(dk_tex_b7, 0))))) / vec2(dk_sel((_329 == 1u), 0.666666686534881591796875, (dk_sel((_329 == 2u), 1.5, (dk_sel((_329 == 3u), 2.0, (dk_sel((_329 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_329 == 5u), 4.0, (dk_sel((_329 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_329 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _354 = g_sasrtConvKnown2 ? (g_sasrtConv2 & 15u) : ((g_UboShared.v[24u].z >> 16u) & 15u);
    uint _356 = g_sasrtConvKnown2 ? ((g_sasrtConv2 >> 4u) & 7u) : ((g_UboShared.v[24u].z >> 13u) & 7u);
    int _359 = g_sasrtConvKnown2 ? (int(g_sasrtConv2 << 19u) >> 26) : (int(g_UboShared.v[0u].z << 6u) >> 26);
    bool _366;
    if (!((_354 | _356) != 0u))
    {
        _366 = _359 != 0;
    }
    else
    {
        _366 = true;
    }
    _366 = _366 && ((g_sasrtPlainFetch >> 2u) & 1u) == 0u;
    vec4 _429;
    SPIRV_CROSS_BRANCH
    if (_366)
    {
        float _369 = _352.x;
        float _373 = clamp(_369, 0.0, 1.0);
        bool _374 = _373 >= 0.3764705955982208251953125;
        bool _375 = _373 >= 0.752941191196441650390625;
        bool _377 = _373 >= 0.2509804069995880126953125;
        float _379 = dk_sel(_374, (dk_sel(_375, 0.0078125, 0.00390625)), (dk_sel(_377, 0.001953125, 0.0009765625)));
        float _385 = ((_373 * 261120.0) * _379) + (dk_sel(_374, (dk_sel(_375, (-1024.0), (-256.0))), (dk_sel(_377, (-64.0), 0.0))));
        float _397 = _352.y;
        float _401 = clamp(_397, 0.0, 1.0);
        bool _402 = _401 >= 0.3764705955982208251953125;
        bool _403 = _401 >= 0.752941191196441650390625;
        bool _405 = _401 >= 0.2509804069995880126953125;
        float _407 = dk_sel(_402, (dk_sel(_403, 0.0078125, 0.00390625)), (dk_sel(_405, 0.001953125, 0.0009765625)));
        float _413 = ((_401 * 261120.0) * _407) + (dk_sel(_402, (dk_sel(_403, (-1024.0), (-256.0))), (dk_sel(_405, (-64.0), 0.0))));
        _429 = vec4(dk_sel((((_354 >> 0u) & 1u) != 0u), ((_385 + trunc(_385 * _379)) * 0.000977517105638980865478515625), (dk_sel((((_356 >> 0u) & 1u) != 0u), ((_369 * 2.0) - 1.0), _369))), dk_sel((((_354 >> 1u) & 1u) != 0u), ((_413 + trunc(_413 * _407)) * 0.000977517105638980865478515625), (dk_sel((((_356 >> 1u) & 1u) != 0u), ((_397 * 2.0) - 1.0), _397))), _152, _152) * exp2(float(_359));
    }
    else
    {
        _429 = _352;
    }
    vec2 _439 = (_429.yx * vec2(2.0)) + _166.ww;
    vec2 _444 = max(_315.xy, g_UboPixel.v[11u].yz);
    vec4 _445 = vec4(_444.x, _444.y, 0.0, 0.0);
    float _450 = uintBitsToFloat(g_UboShared.v[83u].w);
    float _451 = -_450;
    vec4 _453;
    _453.z = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD3.zxy, DK_IN_in_var_TEXCOORD3.zxy))), _451, _450);
    vec3 _459 = DK_IN_in_var_TEXCOORD4.xyz + (-g_UboPixel.v[9u].xyz);
    _445.w = g_UboPixel.v[20u].w * _444.y;
    vec3 _466 = _459.zxy;
    _445.z = g_UboPixel.v[19u].w * _444.x;
    vec3 _476 = _453.zzz * DK_IN_in_var_TEXCOORD3.xyz;
    vec4 _477 = vec4(_476.x, _476.y, _476.z, 0.0);
    _477.w = clamp(inversesqrt(abs(dot(_157.zxy, _157.zxy))), _451, _450);
    vec4 _488 = _157;
    _488.x = clamp(inversesqrt(abs(dot(DK_IN_in_var_TEXCOORD2.zxy, DK_IN_in_var_TEXCOORD2.zxy))), _451, _450);
    float _492 = _439.y;
    vec2 _496 = max(_445.xz, _445.yw);
    vec4 _497 = vec4(0.0, _496.x, _496.y, 0.0);
    float _498 = _439.x;
    float _500 = _496.x;
    float _502 = _500 * g_UboPixel.v[11u].x;
    _497.w = _502;
    _497.x = (_492 * _492) - (_498 * _498);
    vec3 _507 = vec3(1.0) - _497.xwz;
    vec4 _515 = _488;
    _515.x = sqrt(abs(_507.x));
    vec3 _525 = (_477.xyz * _439.xxx) + (((_477.www * _157.xyz).xyz * _515.xxx) + ((_488.xxx * DK_IN_in_var_TEXCOORD2.xyz).xzy * _439.yyy).xzy).xyz;
    vec3 _526 = _525.zxy;
    vec4 _531 = _515;
    _531.z = clamp(inversesqrt(abs(dot(_466, _466))), _451, _450);
    vec3 _534 = _459.xyz * _531.zzz;
    vec4 _538 = _531;
    _538.x = clamp(inversesqrt(abs(dot(_526, _526))), _451, _450);
    vec3 _541 = _525.xyz * _538.xxx;
    vec3 _544 = _541.zxy;
    float _545 = dot(_534.zxy, _544);
    vec4 _553 = _538;
    _553.z = _545 + _545;
    vec3 _558 = _534.xyz;
    uint _576 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].w >> 26u) & 7u);
    vec4 _599 = texture(dk_tex_b2, DK_IN_in_var_TEXCOORD5.zw + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[8u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[8u].xy), textureSize(dk_tex_b8, 0)) : textureSize(dk_tex_b8, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[8u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[8u].xy), textureSize(dk_tex_b8, 0)) : textureSize(dk_tex_b8, 0))))) / vec2(dk_sel((_576 == 1u), 0.666666686534881591796875, (dk_sel((_576 == 2u), 1.5, (dk_sel((_576 == 3u), 2.0, (dk_sel((_576 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_576 == 5u), 4.0, (dk_sel((_576 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_576 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _663 = g_sasrtOneX ? 0u : ((g_UboShared.v[1u].y >> 26u) & 7u);
    vec4 _686 = texture(dk_tex_b3, DK_IN_in_var_TEXCOORD5.zw + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[9u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[9u].xy), textureSize(dk_tex_b9, 0)) : textureSize(dk_tex_b9, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[9u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[9u].xy), textureSize(dk_tex_b9, 0)) : textureSize(dk_tex_b9, 0))))) / vec2(dk_sel((_663 == 1u), 0.666666686534881591796875, (dk_sel((_663 == 2u), 1.5, (dk_sel((_663 == 3u), 2.0, (dk_sel((_663 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_663 == 5u), 4.0, (dk_sel((_663 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_663 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _751 = g_sasrtOneX ? 0u : ((g_UboShared.v[0u].y >> 26u) & 7u);
    vec4 _774 = texture(dk_tex_b4, DK_IN_in_var_TEXCOORD5.xy + (vec2(0.001953125) / ((g_sasrtOneX && g_vivaRound) ? vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[10u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[10u].xy), textureSize(dk_tex_b10, 0)) : textureSize(dk_tex_b10, 0))))) : vec2(uvec2(roundEven(vec2(uvec2(((g_banjoTxq == 1u) ? ivec2(g_UboTexSize.v[10u].xy) : ((g_banjoTxq == 2u) ? dk_txq_check(ivec2(g_UboTexSize.v[10u].xy), textureSize(dk_tex_b10, 0)) : textureSize(dk_tex_b10, 0))))) / vec2(dk_sel((_751 == 1u), 0.666666686534881591796875, (dk_sel((_751 == 2u), 1.5, (dk_sel((_751 == 3u), 2.0, (dk_sel((_751 == 4u), (float(g_UboShared.v[84u].w & 65535u) / 720.0), (dk_sel((_751 == 5u), 4.0, (dk_sel((_751 == 6u), (float(g_UboShared.v[84u].w >> 16u) / 720.0), (dk_sel((_751 == 7u), 1.33333337306976318359375, 1.0))))))))))))))))))));
    uint _776 = g_sasrtConvKnown1 ? (g_sasrtConv1 & 15u) : ((g_UboShared.v[24u].y >> 16u) & 15u);
    uint _778 = g_sasrtConvKnown1 ? ((g_sasrtConv1 >> 4u) & 7u) : ((g_UboShared.v[24u].y >> 13u) & 7u);
    int _781 = g_sasrtConvKnown1 ? (int(g_sasrtConv1 << 19u) >> 26) : (int(g_UboShared.v[0u].y << 6u) >> 26);
    bool _788;
    if (!((_776 | _778) != 0u))
    {
        _788 = _781 != 0;
    }
    else
    {
        _788 = true;
    }
    _788 = _788 && ((g_sasrtPlainFetch >> 1u) & 1u) == 0u;
    vec4 _907;
    SPIRV_CROSS_BRANCH
    if (_788)
    {
        float _791 = _774.x;
        float _795 = clamp(_791, 0.0, 1.0);
        bool _796 = _795 >= 0.3764705955982208251953125;
        bool _797 = _795 >= 0.752941191196441650390625;
        bool _799 = _795 >= 0.2509804069995880126953125;
        float _801 = dk_sel(_796, (dk_sel(_797, 0.0078125, 0.00390625)), (dk_sel(_799, 0.001953125, 0.0009765625)));
        float _807 = ((_795 * 261120.0) * _801) + (dk_sel(_796, (dk_sel(_797, (-1024.0), (-256.0))), (dk_sel(_799, (-64.0), 0.0))));
        float _819 = _774.y;
        float _823 = clamp(_819, 0.0, 1.0);
        bool _824 = _823 >= 0.3764705955982208251953125;
        bool _825 = _823 >= 0.752941191196441650390625;
        bool _827 = _823 >= 0.2509804069995880126953125;
        float _829 = dk_sel(_824, (dk_sel(_825, 0.0078125, 0.00390625)), (dk_sel(_827, 0.001953125, 0.0009765625)));
        float _835 = ((_823 * 261120.0) * _829) + (dk_sel(_824, (dk_sel(_825, (-1024.0), (-256.0))), (dk_sel(_827, (-64.0), 0.0))));
        float _847 = _774.z;
        float _851 = clamp(_847, 0.0, 1.0);
        bool _852 = _851 >= 0.3764705955982208251953125;
        bool _853 = _851 >= 0.752941191196441650390625;
        bool _855 = _851 >= 0.2509804069995880126953125;
        float _857 = dk_sel(_852, (dk_sel(_853, 0.0078125, 0.00390625)), (dk_sel(_855, 0.001953125, 0.0009765625)));
        float _863 = ((_851 * 261120.0) * _857) + (dk_sel(_852, (dk_sel(_853, (-1024.0), (-256.0))), (dk_sel(_855, (-64.0), 0.0))));
        float _875 = _774.w;
        float _879 = clamp(_875, 0.0, 1.0);
        bool _880 = _879 >= 0.3764705955982208251953125;
        bool _881 = _879 >= 0.752941191196441650390625;
        bool _883 = _879 >= 0.2509804069995880126953125;
        float _885 = dk_sel(_880, (dk_sel(_881, 0.0078125, 0.00390625)), (dk_sel(_883, 0.001953125, 0.0009765625)));
        float _891 = ((_879 * 261120.0) * _885) + (dk_sel(_880, (dk_sel(_881, (-1024.0), (-256.0))), (dk_sel(_883, (-64.0), 0.0))));
        vec4 _906 = vec4(dk_sel((((_776 >> 0u) & 1u) != 0u), ((_807 + trunc(_807 * _801)) * 0.000977517105638980865478515625), (dk_sel((((_778 >> 0u) & 1u) != 0u), ((_791 * 2.0) - 1.0), _791))), dk_sel((((_776 >> 1u) & 1u) != 0u), ((_835 + trunc(_835 * _829)) * 0.000977517105638980865478515625), (dk_sel((((_778 >> 1u) & 1u) != 0u), ((_819 * 2.0) - 1.0), _819))), dk_sel((((_776 >> 2u) & 1u) != 0u), ((_863 + trunc(_863 * _857)) * 0.000977517105638980865478515625), (dk_sel((((_778 >> 2u) & 1u) != 0u), ((_847 * 2.0) - 1.0), _847))), dk_sel((((_776 >> 3u) & 1u) != 0u), ((_891 + trunc(_891 * _885)) * 0.000977517105638980865478515625), (dk_sel((((_778 >> 3u) & 1u) != 0u), ((_875 * 2.0) - 1.0), _875)))) * exp2(float(_781));
        _907 = _906;
    }
    else
    {
        _907 = _774;
    }
    vec4 _918 = textureLod(dk_tex_b5, (((-_541.xyz) * _553.zzz) + _558).xyz, g_UboPixel.v[7u].x);
    float _1267 = DK_IN_in_var_TEXCOORD0.w * (g_UboPixel.v[22u].y * (g_UboPixel.v[22u].y * _907.w));
    float _1273 = uintBitsToFloat(g_UboShared.v[34u].z);
    if (g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1267 < _1273), (dk_sel((DK_ALPHA_FUNC == 2u), (_1267 == _1273), (dk_sel((DK_ALPHA_FUNC == 3u), (_1267 <= _1273), (dk_sel((DK_ALPHA_FUNC == 4u), (_1267 > _1273), (dk_sel((DK_ALPHA_FUNC == 5u), (_1267 != _1273), (dk_sel((DK_ALPHA_FUNC == 6u), (_1267 >= _1273), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1267, _1273)))
        {
            discard;
        }
    }
    uint _207 = g_UboShared.v[0u].x & 67108863u;
    uint _321 = g_UboShared.v[0u].z & 67108863u;
    vec4 _508 = vec4(_507.x, _507.y, _507.z, _153.w);
    vec4 _542 = vec4(_541.x, _541.y, _541.z, vec4(0.0).w);
    vec3 _550 = min(DK_IN_in_var_TEXCOORD0.xyz, g_UboPixel.v[10u].xyz);
    vec4 _551 = vec4(_445.x, _550.x, _550.y, _550.z);
    uint _568 = g_UboShared.v[0u].w & 67108863u;
    uint _601 = g_sasrtConvKnown3 ? (g_sasrtConv3 & 15u) : ((g_UboShared.v[24u].w >> 16u) & 15u);
    uint _603 = g_sasrtConvKnown3 ? ((g_sasrtConv3 >> 4u) & 7u) : ((g_UboShared.v[24u].w >> 13u) & 7u);
    int _606 = g_sasrtConvKnown3 ? (int(g_sasrtConv3 << 19u) >> 26) : (int(g_UboShared.v[0u].w << 6u) >> 26);
    bool _613;
    if (!((_601 | _603) != 0u))
    {
        _613 = _606 != 0;
    }
    else
    {
        _613 = true;
    }
    _613 = _613 && ((g_sasrtPlainFetch >> 3u) & 1u) == 0u;
    vec4 _648;
    SPIRV_CROSS_BRANCH
    if (_613)
    {
        float _616 = _599.w;
        float _620 = clamp(_616, 0.0, 1.0);
        bool _621 = _620 >= 0.3764705955982208251953125;
        bool _622 = _620 >= 0.752941191196441650390625;
        bool _624 = _620 >= 0.2509804069995880126953125;
        float _626 = dk_sel(_621, (dk_sel(_622, 0.0078125, 0.00390625)), (dk_sel(_624, 0.001953125, 0.0009765625)));
        float _632 = ((_620 * 261120.0) * _626) + (dk_sel(_621, (dk_sel(_622, (-1024.0), (-256.0))), (dk_sel(_624, (-64.0), 0.0))));
        _648 = vec4(_152, _152, _152, dk_sel((((_601 >> 3u) & 1u) != 0u), ((_632 + trunc(_632 * _626)) * 0.000977517105638980865478515625), (dk_sel((((_603 >> 3u) & 1u) != 0u), ((_616 * 2.0) - 1.0), _616)))) * exp2(float(_606));
    }
    else
    {
        _648 = _599;
    }
    _508.x = _648.w;
    uint _655 = g_UboShared.v[1u].y & 67108863u;
    uint _688 = g_sasrtConvKnown5 ? (g_sasrtConv5 & 15u) : ((g_UboShared.v[25u].y >> 16u) & 15u);
    uint _690 = g_sasrtConvKnown5 ? ((g_sasrtConv5 >> 4u) & 7u) : ((g_UboShared.v[25u].y >> 13u) & 7u);
    int _693 = g_sasrtConvKnown5 ? (int(g_sasrtConv5 << 19u) >> 26) : (int(g_UboShared.v[1u].y << 6u) >> 26);
    bool _700;
    if (!((_688 | _690) != 0u))
    {
        _700 = _693 != 0;
    }
    else
    {
        _700 = true;
    }
    _700 = _700 && ((g_sasrtPlainFetch >> 5u) & 1u) == 0u;
    vec4 _735;
    SPIRV_CROSS_BRANCH
    if (_700)
    {
        float _703 = _686.w;
        float _707 = clamp(_703, 0.0, 1.0);
        bool _708 = _707 >= 0.3764705955982208251953125;
        bool _709 = _707 >= 0.752941191196441650390625;
        bool _711 = _707 >= 0.2509804069995880126953125;
        float _713 = dk_sel(_708, (dk_sel(_709, 0.0078125, 0.00390625)), (dk_sel(_711, 0.001953125, 0.0009765625)));
        float _719 = ((_707 * 261120.0) * _713) + (dk_sel(_708, (dk_sel(_709, (-1024.0), (-256.0))), (dk_sel(_711, (-64.0), 0.0))));
        _735 = vec4(_152, _152, _152, dk_sel((((_688 >> 3u) & 1u) != 0u), ((_719 + trunc(_719 * _713)) * 0.000977517105638980865478515625), (dk_sel((((_690 >> 3u) & 1u) != 0u), ((_703 * 2.0) - 1.0), _703)))) * exp2(float(_693));
    }
    else
    {
        _735 = _686;
    }
    _551.x = _735.w;
    uint _743 = g_UboShared.v[0u].y & 67108863u;
    uint _920 = g_sasrtConvKnown4 ? (g_sasrtConv4 & 15u) : ((g_UboShared.v[25u].x >> 16u) & 15u);
    uint _922 = g_sasrtConvKnown4 ? ((g_sasrtConv4 >> 4u) & 7u) : ((g_UboShared.v[25u].x >> 13u) & 7u);
    int _925 = ((g_sasrtExp970 >> 7u) != 0u) ? (int(g_sasrtExp970 << 26u) >> 26) : (int(g_UboShared.v[17u].x << 6u) >> 26);
    bool _932;
    if (!((_920 | _922) != 0u))
    {
        _932 = _925 != 0;
    }
    else
    {
        _932 = true;
    }
    _932 = _932 && ((g_sasrtPlainFetch >> 4u) & 1u) == 0u;
    vec4 _1051;
    SPIRV_CROSS_BRANCH
    if (_932)
    {
        float _935 = _918.x;
        float _939 = clamp(_935, 0.0, 1.0);
        bool _940 = _939 >= 0.3764705955982208251953125;
        bool _941 = _939 >= 0.752941191196441650390625;
        bool _943 = _939 >= 0.2509804069995880126953125;
        float _945 = dk_sel(_940, (dk_sel(_941, 0.0078125, 0.00390625)), (dk_sel(_943, 0.001953125, 0.0009765625)));
        float _951 = ((_939 * 261120.0) * _945) + (dk_sel(_940, (dk_sel(_941, (-1024.0), (-256.0))), (dk_sel(_943, (-64.0), 0.0))));
        float _963 = _918.y;
        float _967 = clamp(_963, 0.0, 1.0);
        bool _968 = _967 >= 0.3764705955982208251953125;
        bool _969 = _967 >= 0.752941191196441650390625;
        bool _971 = _967 >= 0.2509804069995880126953125;
        float _973 = dk_sel(_968, (dk_sel(_969, 0.0078125, 0.00390625)), (dk_sel(_971, 0.001953125, 0.0009765625)));
        float _979 = ((_967 * 261120.0) * _973) + (dk_sel(_968, (dk_sel(_969, (-1024.0), (-256.0))), (dk_sel(_971, (-64.0), 0.0))));
        float _991 = _918.z;
        float _995 = clamp(_991, 0.0, 1.0);
        bool _996 = _995 >= 0.3764705955982208251953125;
        bool _997 = _995 >= 0.752941191196441650390625;
        bool _999 = _995 >= 0.2509804069995880126953125;
        float _1001 = dk_sel(_996, (dk_sel(_997, 0.0078125, 0.00390625)), (dk_sel(_999, 0.001953125, 0.0009765625)));
        float _1007 = ((_995 * 261120.0) * _1001) + (dk_sel(_996, (dk_sel(_997, (-1024.0), (-256.0))), (dk_sel(_999, (-64.0), 0.0))));
        float _1019 = _918.w;
        float _1023 = clamp(_1019, 0.0, 1.0);
        bool _1024 = _1023 >= 0.3764705955982208251953125;
        bool _1025 = _1023 >= 0.752941191196441650390625;
        bool _1027 = _1023 >= 0.2509804069995880126953125;
        float _1029 = dk_sel(_1024, (dk_sel(_1025, 0.0078125, 0.00390625)), (dk_sel(_1027, 0.001953125, 0.0009765625)));
        float _1035 = ((_1023 * 261120.0) * _1029) + (dk_sel(_1024, (dk_sel(_1025, (-1024.0), (-256.0))), (dk_sel(_1027, (-64.0), 0.0))));
        vec4 _1050 = vec4(dk_sel((((_920 >> 0u) & 1u) != 0u), ((_951 + trunc(_951 * _945)) * 0.000977517105638980865478515625), (dk_sel((((_922 >> 0u) & 1u) != 0u), ((_935 * 2.0) - 1.0), _935))), dk_sel((((_920 >> 1u) & 1u) != 0u), ((_979 + trunc(_979 * _973)) * 0.000977517105638980865478515625), (dk_sel((((_922 >> 1u) & 1u) != 0u), ((_963 * 2.0) - 1.0), _963))), dk_sel((((_920 >> 2u) & 1u) != 0u), ((_1007 + trunc(_1007 * _1001)) * 0.000977517105638980865478515625), (dk_sel((((_922 >> 2u) & 1u) != 0u), ((_991 * 2.0) - 1.0), _991))), dk_sel((((_920 >> 3u) & 1u) != 0u), ((_1035 + trunc(_1035 * _1029)) * 0.000977517105638980865478515625), (dk_sel((((_922 >> 3u) & 1u) != 0u), ((_1019 * 2.0) - 1.0), _1019)))) * exp2(float(_925));
        _1051 = _1050;
    }
    else
    {
        _1051 = _918;
    }
    float _1055 = 2.0 - g_UboPixel.v[21u].w;
    _553.z = clamp(1.0 / _1051.w, _451, _450);
    vec3 _1065 = _553.zzz * _1051.xyz;
    vec3 _1068 = (-_558) + g_UboPixel.v[20u].xyz;
    vec4 _1069 = vec4(0.0, _1068.x, _1068.y, _1068.z);
    vec3 _1071 = _1068.zxy;
    _1069.x = g_UboPixel.v[6u].w * _1065.x;
    vec4 _1081;
    _1081.x = _500 * g_UboPixel.v[10u].w;
    _508.w = clamp(inversesqrt(abs(dot(_1071, _1071))), _451, _450);
    vec4 _1102 = _1069;
    _1102.y = g_UboPixel.v[6u].w * _1065.y;
    vec3 _1105 = _508.zzz * g_UboPixel.v[21u].xyz;
    _1102.z = g_UboPixel.v[6u].w * _1065.z;
    float _1112 = _1105.x;
    vec3 _1114 = _541.yxz;
    float _1119 = _1105.y;
    float _1125 = _1105.z;
    vec4 _1134;
    _1134.x = dot(_544, (_1069.yzw * _508.www).zxy);
    vec4 _1136;
    _1136.x = _1055 * _1112;
    _1134.y = dot(_544, g_UboPixel.v[20u].zxy);
    vec4 _1142 = _541.zzxy * _541.xzyz;
    _1136.y = _1055 * _1119;
    vec3 _1145 = _1142.wzy;
    vec4 _1150;
    _1150.x = dot(_1145, g_UboPixel.v[15u].yxz);
    _1150.y = dot(_1145, g_UboPixel.v[16u].yxz);
    _1136.z = _1055 * _1125;
    float _1158 = _1142.x;
    vec4 _1161;
    _1161.x = _1158 * g_UboPixel.v[15u].w;
    float _1163 = abs(1.0 - _545);
    _542.w = _1163 * _1163;
    vec3 _1167 = _542.xyw * _542.xyw;
    _1161.y = g_UboPixel.v[16u].w * _1158;
    vec2 _1173 = max(_1134.xy, _166.xy);
    vec4 _1174 = vec4(_1173.x, 0.0, _1134.z, _1173.y);
    _1174.y = _1167.x - _1167.y;
    _1161.z = dot(_1142.wzyx, g_UboPixel.v[17u].yxzw);
    vec4 _1209;
    _1209.y = exp2(g_UboPixel.v[6u].x * clamp(log2(abs(_1173.x)), _451, _450));
    vec3 _1217 = (((_1174.yyy * g_UboPixel.v[18u].xyz) + ((_551.xxx * g_UboPixel.v[8u].xzy) + ((_1081.xxx * (_551.yzw + (-DK_IN_in_var_TEXCOORD0.xyz)).xyz) + DK_IN_in_var_TEXCOORD0.xyz).xzy).xzy).xyz + _1161.xyz).zxy + vec4(dot(_1114, g_UboPixel.v[12u].yxz), dot(_1114, g_UboPixel.v[14u].yxz), dot(_1114, g_UboPixel.v[13u].yxz), _502).yxz;
    vec4 _1218 = vec4(0.0, 0.0, 0.0, _1174.w);
    vec4 _1220 = vec4(g_UboPixel.v[21u].w * _1112, g_UboPixel.v[21u].w * _1119, g_UboPixel.v[21u].w * _1125, 1.0 - clamp((g_UboPixel.v[6u].y * (_1167.z * _1163)) + g_UboPixel.v[6u].z, 0.0, 1.0));
    vec2 _1223 = _1217.yz + _1150.xy;
    _1218.z = g_UboPixel.v[14u].w + _1217.x;
    _1218.y = _1223.y + g_UboPixel.v[13u].w;
    _1218.x = g_UboPixel.v[12u].w + _1223.x;
    vec3 _1240 = (_1220.xyz * _1218.www) + _1218.xyz;
    vec4 _1243 = vec4(_1240.x, _1240.y, _1240.z, _1220.w) * _553.wwww;
    vec3 _1264 = ((_1243.xyz * _907.xyz) + ((_1243.www * ((_1136.xyz * _1209.yyy) + (_1102.xyz * _508.yyy).xyz).xyz).xyz * _508.xxx).xyz).xyz * g_UboPixel.v[4u].xxx;
    vec4 _1265 = vec4(_1264.x, _1264.y, _1264.z, 0.0);
    _1265.w = _1267;
    if (!g_vivaKill)
    {
        if (!((g_banjoAlphaFunc != 0u) ? (dk_sel((DK_ALPHA_FUNC == 0u), false, (dk_sel((DK_ALPHA_FUNC == 1u), (_1267 < _1273), (dk_sel((DK_ALPHA_FUNC == 2u), (_1267 == _1273), (dk_sel((DK_ALPHA_FUNC == 3u), (_1267 <= _1273), (dk_sel((DK_ALPHA_FUNC == 4u), (_1267 > _1273), (dk_sel((DK_ALPHA_FUNC == 5u), (_1267 != _1273), (dk_sel((DK_ALPHA_FUNC == 6u), (_1267 >= _1273), true)))))))))))))) : dk_alpha_pass(g_UboShared.v[34u].w, _1267, _1273)))
        {
            discard;
        }
    }
    bool _1300;
    if (_122)
    {
        _1300 = _1267 <= 0.0;
    }
    else
    {
        _1300 = false;
    }
    bool _1307;
    if (_1300)
    {
        _1307 = !any(isnan(_1265.xyz));
    }
    else
    {
        _1307 = false;
    }
    bool _1316;
    if (!_1307)
    {
        bool _1315;
        if (_124)
        {
            _1315 = all(lessThanEqual(_1265, vec4(0.0)));
        }
        else
        {
            _1315 = false;
        }
        _1316 = _1315;
    }
    else
    {
        _1316 = true;
    }
    if (_1316)
    {
        discard;
    }
    uint _1320 = (g_banjoTargetBias >> 0u) & 63u;
    bool _1321 = _1320 != 0u;
    float _1330;
    if (_1321)
    {
        _1330 = pow(2.0, float(int(_1320 << 26u) >> 26));
    }
    else
    {
        _1330 = 1.0;
    }
    vec4 _1337;
    if (dk_sel(_1321, _125, false))
    {
        vec3 _1335 = _1265.xyz * _1330;
        _1337 = vec4(_1335.x, _1335.y, _1335.z, _1265.w);
    }
    else
    {
        _1337 = _1265;
    }
    vec4 _1360;
    if (((g_banjoTargetGamma >> 0u) & 1u) != 0u)
    {
        vec3 _1345 = clamp(_1337.xyz, vec3(0.0), vec3(1.0)) * 1024.0;
        vec3 _1358 = mix(mix(mix(_1345, (_1345 + vec3(64.0)) * vec3(0.5), greaterThanEqual(_1345, vec3(64.0))), (_1345 + vec3(256.0)) * vec3(0.25), greaterThanEqual(_1345, vec3(128.0))), (_1345 + vec3(1024.0)) * vec3(0.125), greaterThanEqual(_1345, vec3(512.0))) * vec3(0.0039215688593685626983642578125);
        _1360 = vec4(_1358.x, _1358.y, _1358.z, _1337.w);
    }
    else
    {
        _1360 = _1337;
    }
    vec4 _1367;
    if (_1321)
    {
        vec4 _1366 = _1360;
        _1366.w = clamp(_1360.w * _1330, 0.0, 1.0);
        _1367 = _1366;
    }
    else
    {
        _1367 = _1360;
    }
    uint _1369 = (g_banjoOutputTrim >> 0u) & 15u;
    out_var_SV_Target0 = mix(_1367, vec4(dk_sel(_126, 60000.0, 0.0)), bvec4((_1369 & 1u) != 0u, (_1369 & 2u) != 0u, (_1369 & 4u) != 0u, (_1369 & 8u) != 0u));
    if (g_banjoTxq == 2u && g_dkTxqBad)
    {
        out_var_SV_Target0 = vec4(1.0, 0.0, 1.0, 1.0);
    }
    if (((g_ult7e3 >> 0u) & 1u) != 0u) { out_var_SV_Target0 = dk_clamp7e3(out_var_SV_Target0); }
}

