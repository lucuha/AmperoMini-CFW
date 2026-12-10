// Freestanding ARM/host float helpers for the pitch effect.
#pragma once
#include "ampero_effect.h"
#include <stdbool.h>

#define DECL_ORDERED(type, suffix) \
    static inline type min_##suffix(type a,type b) { return a<b?a:b; } \
    static inline type max_##suffix(type a,type b) { return a>b?a:b; }
DECL_ORDERED(float, f)
DECL_ORDERED(int, i)
DECL_ORDERED(unsigned, u)
DECL_ORDERED(int16_t, i16)
#undef DECL_ORDERED
#define min(a,b) _Generic((a),float:min_f,unsigned:min_u,int16_t:min_i16,default:min_i)(a,b)
#define max(a,b) _Generic((a),float:max_f,unsigned:max_u,int16_t:max_i16,default:max_i)(a,b)

static inline uint32_t as_bits(float f) { union {float f; uint32_t u;} v={.f=f};return v.u; }
static inline float from_bits(uint32_t u) { union {float f; uint32_t u;} v={.u=u};return v.f; }
static inline float chr_fabs(float x) { return __builtin_fabsf(x); }
static inline float chr_sqrt(float x) { return __builtin_sqrtf(x); }
static inline float chr_floor(float x) {
    const float i=(float)(int)x;
    return i>x?i-1.f:i;
}
// Range reduce to +/- pi/2; polynomial through x^13.
static const float pi=3.14159265358979323846f;
static __attribute__((noinline)) float chr_sin(float a) {
    a-=2.f*pi*chr_floor((a+pi)/(2.f*pi));
    if(a>.5f*pi)a=pi-a;
    if(a<-.5f*pi)a=-pi-a;
    const float x=a*a;
    return a*(1.f+x*(-.166666666667f+x*(.008333333333f+x*(-.0001984126984f
          +x*(.00000275573192f+x*(-.0000000250521084f+x*.0000000001605904f))))));
}
static inline float chr_cos(float a) { return chr_sin(a+.5f*pi); }
static inline float chr_tan(float a) { return chr_sin(a)/chr_cos(a); }
static __attribute__((noinline)) float chr_exp2(float a) {
    if(a < -126.f)return 0.f;
    if(a > 127.f)a=127.f;
    const float i=chr_floor(a), f=a-i;
    const float p=1.f+f*(.69314718056f+f*(.24022650696f+f*(.05550410866f
         +f*(.0096181291076f+f*(.0013333558146f+f*(.0001540353039f+f*.0000152527338f))))));
    const uint32_t exponent=(uint32_t)((int)i+127)<<23;
    return p*from_bits(exponent);
}
static inline float chr_exp(float a) { return chr_exp2(a*1.44269504088896f); }
static __attribute__((noinline)) float chr_log2(float a) {
    const uint32_t u=as_bits(a);
    float m=from_bits((u&0x007fffffu)|0x3f800000u);
    float e=(float)((int)((u>>23)&255)-127);
    if(m>1.41421356237f) {m*=.5f;e+=1.f;}
    const float s=(m-1.f)/(m+1.f), x=s*s;
    return e+s*(2.88539008178f+x*(.96179669393f+x*(.57707801636f+x*.41219858311f)));
}
static inline float chr_pow(float a,float e) { return chr_exp2(e*chr_log2(a)); }

static inline bool chr_finite(float x) { return (as_bits(x)&0x7fffffffu)<0x7f800000u; }
static inline bool below(float x,float limit) { return (as_bits(x)&0x7fffffffu)<as_bits(limit); }
static inline float clampFinite(float x,float lo,float hi,float other) {
    return chr_finite(x)?max(lo,min(hi,x)):other;
}
