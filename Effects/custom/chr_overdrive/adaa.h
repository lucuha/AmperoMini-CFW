#ifndef CHR_ADAA_H
#define CHR_ADAA_H
#include "effect_math.h"
enum {CHR_ATAN,CHR_TANH,CHR_CUBIC,CHR_HARD,CHR_ASYM};
typedef struct {float x,F;unsigned cached;} ChrAdaa;
static inline float chr_log(float w){
 union {float f;uint32_t u;} a={w},b;int e=(int)(a.u>>23)-127;b.u=(a.u&0x7fffffu)|0x3f800000u;float m=b.f;
 if(m>1.41421356f){m*=.5f;++e;}float t=m-1;
 float p=.999999974f+t*(-.49999988f+t*(.333341857f+t*(-.250020724f+t*(.199568306f+t*(-.165624289f+t*(.149523326f+t*(-.143666211f+t*.0872190201f)))))));
 return t*p+e*.693147181f;
}
static inline float chr_exp2(float t){
 t=am_maxf(t,-126);int n=(int)(t-.5f);float f=t-n;
 union {uint32_t u;float f;} b={(uint32_t)(n+127)<<23};
 return b.f*(1+f*(.693147206f+f*(.240226469f+f*(.0555032878f+f*(.00961848902f+f*(.00133999311f+f*.000153457943f))))));
}
static inline float chr_atan(float x){
 float a=am_fabsf(x),r=a>1?1/a:a,z=r*r;
 float p=r*(.999999985f+z*(-.33333074f+z*(.199926282f+z*(-.142036993f+z*(.106411154f+z*(-.0750463495f+z*(.0426951599f+z*(-.016070696f+z*.00285037312f))))))));
 float y=a>1?1.57079633f-p:p;return x<0?-y:y;
}
static inline float chr_tanh(float x){
 float a=am_fabsf(x);
 if(a<.25f){float z=x*x;return x*(1+z*(-.333333333f+z*(.133333333f+z*(-.0539682540f+z*.0218694885f))));}
 float e=chr_exp2(-2.88539008f*a),y=(1-e)/(1+e);return x<0?-y:y;
}
static inline float chr_logcosh(float a){
 if(a<.25f){float z=a*a;return z*(.5f+z*(-.0833333333f+z*(.0222222222f+z*(-.00674603175f+z*.00218694885f))));}
 return a>9?a-.693147181f:a+chr_log(1+chr_exp2(-2.88539008f*a))-.693147181f;
}
static inline float chr_shape(unsigned t,float x){
 float a=am_fabsf(x);
 if(t==CHR_ATAN)return chr_atan(x);
 if(t==CHR_CUBIC)return a>=1?(x<0?-1:1):x*(1.5f-.5f*x*x);
 if(t==CHR_HARD)return am_clampf(x,-1,1);
 if(t==CHR_ASYM&&x<0)return .5f*chr_tanh(2*x);
 return chr_tanh(x);
}
static inline float chr_integral(unsigned t,float x){
 float a=am_fabsf(x),z=x*x;
 if(t==CHR_ATAN){if(a<.1f)return z*(.5f+z*(-.083333333f+z*(.033333333f-z*.01785714f)));return x*chr_atan(x)-.5f*chr_log(1+z);}
 if(t==CHR_CUBIC)return a>=1?a-.375f:z*(.75f-.125f*z);
 if(t==CHR_HARD)return a>=1?a-.5f:.5f*z;
 return t==CHR_ASYM&&x<0?.25f*chr_logcosh(2*a):chr_logcosh(a);
}
static inline float chr_adaa(ChrAdaa*s,unsigned t,float x){
 x=am_clampf(x,-10000,10000);
 float d=x-s->x,a=am_fabsf(x),b=am_fabsf(s->x),y;
 float limit=t==CHR_CUBIC||t==CHR_HARD?1:t==CHR_ASYM&&x<0?4.5f:9;
 if(t!=CHR_ATAN&&a>limit&&b>limit&&(x<0)==(s->x<0)){y=x<0?(t==CHR_ASYM?-.5f:-1):1;s->cached=0;}
 else if(am_fabsf(d)>.01f*am_maxf(1,am_maxf(a,b))){
  if(!s->cached)s->F=chr_integral(t,s->x);
  float f=chr_integral(t,x);y=(f-s->F)/d;s->F=f;s->cached=1;
 }else{y=chr_shape(t,.5f*(x+s->x));s->cached=0;}
 s->x=x;return am_clampf(y,t==CHR_ATAN?-1.57079633f:t==CHR_ASYM?-.5f:-1,t==CHR_ATAN?1.57079633f:1);
}
#endif
