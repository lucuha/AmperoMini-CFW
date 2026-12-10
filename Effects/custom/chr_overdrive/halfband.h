#ifndef CHR_HALFBAND_H
#define CHR_HALFBAND_H
#include "effect_math.h"
typedef struct {float x[17],y[17];} ChrHalfband;
static inline void chr_pair(ChrHalfband*s,unsigned stage,float*a,float*b){
 static const float c[]={.0396983363f,.147330821f,.29526332f,.453889698f,.602540314f,.732574344f,.845200539f,.948256373f,.0527527481f,.195023552f,.391713798f,.614255548f,.859699309f,.0539943464f,.207502484f,.446376294f,.779086471f};
 unsigned start=stage==0?0:stage==1?8:13,n=stage==0?8:stage==1?5:4;
 float branches[2]={*a,*b};
 for(unsigned j=0;j<n;j++){unsigned i=start+j;float x=branches[j&1],y=(x-s->y[i])*c[i]+s->x[i];s->x[i]=x;s->y[i]=y;branches[j&1]=y;}
 *a=branches[0];*b=branches[1];
}
static inline void chr_up(ChrHalfband*s,unsigned r,float x,float f[8]){
 float a=x,b=x,u[4];chr_pair(s,0,&a,&b);u[0]=u[1]=a;u[2]=u[3]=b;
 chr_pair(s,1,u,u+1);chr_pair(s,1,u+2,u+3);
 if(r==4){for(unsigned j=0;j<4;j++)f[j]=u[j];return;}
 for(unsigned j=0;j<4;j++){f[2*j]=f[2*j+1]=u[j];chr_pair(s,2,f+2*j,f+2*j+1);}
}
static inline float chr_reduction(ChrHalfband*s,unsigned stage,float a,float b){chr_pair(s,stage,&b,&a);return .5f*(a+b);}
static inline float chr_down(ChrHalfband*s,unsigned r,const float f[8]){
 float u[4];if(r==8){for(unsigned j=0;j<4;j++)u[j]=chr_reduction(s,2,f[2*j],f[2*j+1]);f=u;}
 float a=chr_reduction(s,1,f[0],f[1]);float b=chr_reduction(s,1,f[2],f[3]);return chr_reduction(s,0,a,b);
}
#endif
