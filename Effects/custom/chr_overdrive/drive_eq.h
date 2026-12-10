#ifndef CHR_DRIVE_EQ_H
#define CHR_DRIVE_EQ_H
#include "effect_math.h"
enum { EQ_PEAK,EQ_LO,EQ_HI,EQ_HP };
typedef struct {float b0,b1,b2,a1,a2,z1,z2;unsigned active;} ChrEq;
static inline float chr_lpf(float x,float*z,float a){*z+=a*(x-*z);return *z;}
static inline float chr_pole(float f,float r){return 1-am_expf(-AM_TWO_PI*f/r);}
static inline unsigned chr_cap(unsigned x,unsigned n){return x<n?x:n;}
static inline void chr_eq(ChrEq*f,unsigned type,float hz,float q,float db){
 if(!hz||(type!=EQ_HP&&!db)){f->active=0;f->z1=f->z2=0;return;}
 float w=AM_TWO_PI*hz/AMPERO_SAMPLE_RATE,h=am_sinf(w*.5f),c=1-2*h*h,a=am_sinf(w)/(2*q),A=am_db_to_gain(db*.5f);
 float b0,b1,b2,a0,a1,a2;
 if(type==EQ_HP){b0=1-h*h;b1=-2*b0;b2=b0;a0=1+a;a1=-2*c;a2=1-a;}
 else if(type==EQ_PEAK){b0=1+a*A;b1=-2*c;b2=1-a*A;a0=1+a/A;a1=-2*c;a2=1-a/A;}
 else{float s=type==EQ_LO?1:-1,k=2*am_sqrtf(A)*a;
 b0=A*((A+1)-s*(A-1)*c+k);b1=s*2*A*((A-1)-s*(A+1)*c);b2=A*((A+1)-s*(A-1)*c-k);
 a0=(A+1)+s*(A-1)*c+k;a1=-s*2*((A-1)+s*(A+1)*c);a2=(A+1)+s*(A-1)*c-k;}
 float inv=1/a0;f->b0=b0*inv;f->b1=b1*inv;f->b2=b2*inv;f->a1=a1*inv;f->a2=a2*inv;f->active=1;
}
static inline float chr_eq_tick(ChrEq*f,float x){
 if(!f->active)return x;
 float y=f->b0*x+f->z1;f->z1=f->b1*x-f->a1*y+f->z2;f->z2=f->b2*x-f->a2*y;return y;
}
typedef struct {unsigned cfg,hold;int fade;} ChrSwitch;
static inline float chr_transition(ChrSwitch*s,unsigned wanted,unsigned on){
 if(!on){s->fade=0;return 0;}
 if(s->cfg!=wanted){if(s->fade>0)--s->fade;else return 0;}
 else if(s->hold)--s->hold;else if(s->fade<118)++s->fade;
 float t=s->fade*(1.f/118);return t*t*(3-2*t);
}
#endif
