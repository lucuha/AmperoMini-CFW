/* Chlorine two-stage fuzz: native C behavioral translation. */
#include "ampero_effect.h"
#include "../chr_overdrive/halfband.h"
#include "../chr_overdrive/adaa.h"
#include "../chr_overdrive/drive_eq.h"
typedef struct {float g,kc,ks,c2,s2,lo,hi,v,q,l,m,c,r;} Device;
static const Device devs[]={
 {1.2f,.10f,.06f,.09f,.05f,1.5f,150,.08f,.004f,.15f,7000,8,7000},
 {2,.025f,.03f,.02f,.025f,2.2f,300,.25f,.002f,.06f,14000,20,11000}};
typedef struct {float l,r,p,in,loss;} Source;
static const Source src[]={{2.4f,6000,250000,13000,1.f/150000},{4.2f,8500,500000,24000,1.f/150000},{0,600,250000,1e9f,0}};
static ChrHalfband up,down;
static ChrEq load,low,high;
static ChrSwitch sw;
static float cap,miller,coupling,dc,roll,tilt,envelope,x0,F0,h0,b0,c0,s0,gain,volume,wet;
static unsigned valid,started;
static uint16_t last[13];
enum { FUZZ,BIAS,CLEANUP,LEVEL,BASS,TREBLE,TONE,SAG,INPUT,TYPE,RAW,OS,MIX };
static float valve(float x,float h,float c,float s){float d=x-h;return .5f*(am_sqrtf(x*x+c*c)-am_sqrtf(d*d+s*s)+h);}
static float bias_for(float q,float h,float c,float s){
 float x=q-c*c/(4*q);
 for(unsigned j=0;j<6;j++){
  float d=x-h,a=am_sqrtf(x*x+c*c),b=am_sqrtf(d*d+s*s),slope=.5f*(x/a-d/b),err=.5f*(a-b+h)-q;
  if(slope<1e-7f)break;
  x-=err/slope;if(am_fabsf(err)<1e-7f)break;
 }
 return x;
}
static float integral(float x,float h,float c,float s){
 float d=x-h,ax=am_fabsf(x),ad=am_fabsf(d),a=am_sqrtf(x*x+c*c)+ax,b=am_sqrtf(d*d+s*s)+ad;
 float g=x>=h?h*(2*x-h):x>=0?x*x+d*d:h*(h-2*x);
 float p=c*c*chr_log(a/c),q=s*s*chr_log(b/s);
 return .5f*(.5f*(g+(x*c*c*b-d*s*s*a)/(a*b)+(x<0?-p:p)-(d<0?-q:q))+h*x);
}
static float average(float x,float h,float c,float s){
 float d=x-x0,lo=am_minf(x,x0),hi=am_maxf(x,x0),y;
 if(hi < -4*c||(lo>=4*c&&hi<h-4*s)||lo>h+4*s||am_fabsf(d)<=.01f*am_maxf(1,am_maxf(am_fabsf(lo),am_fabsf(hi)))){
  y=valve(.5f*(x+x0),h,c,s);valid=0;
 }else{
  if(!valid)F0=integral(x0,h,c,s);
  float F=integral(x,h,c,s);y=(F-F0)/d;F0=F;valid=1;
 }
 x0=x;return y;
}
static void pickup(unsigned mode,float k0){
 Source s=src[mode];
 float cable=600e-12f,w=am_maxf(.001f,(am_powf(10,2*(1-.6f*k0*k0))-1)/99);
 float u=1/s.p+s.loss,v=1/(s.p*w)+1/s.in+s.loss,rr=s.r+s.p*(1-w),t=AM_PI*2000/AMPERO_SAMPLE_RATE;
 float k=AM_TWO_PI*2000*am_cosf(t)/am_sinf(t);
 float n0=1+s.r*u,n1=(s.l*u+s.r*cable)*k,n2=s.l*cable*k*k;
 float d0=1+rr*v,d1=(s.l*v+rr*cable)*k,inv=1/(d0+d1+n2);
 load.b0=(n0+n1+n2)*inv;load.b1=2*(n0-n2)*inv;load.b2=(n0-n1+n2)*inv;load.a1=2*(d0-n2)*inv;load.a2=(d0-d1+n2)*inv;load.active=1;
}
static void reset(void){
 memset(&up,0,sizeof up);memset(&down,0,sizeof down);
 cap=miller=coupling=0;x0=b0;valid=0;
}
static void init(uint16_t*k,uint16_t*t){
 (void)t;memset(&load,0,sizeof load);memset(&low,0,sizeof low);memset(&high,0,sizeof high);memset(last,255,sizeof last);
 h0=b0=c0=s0=dc=roll=tilt=envelope=volume=wet=gain=0;started=0;reset();
 sw=(ChrSwitch){(k[OS]!=0)*2+(k[TYPE]!=0),0,118};
}
static void process(float*d,uint16_t n,volatile uint16_t*k,uint8_t*b,uint8_t*on,uint16_t*t,uint16_t*e){
 (void)b;(void)t;(void)e;
 unsigned wanted=(k[OS]!=0)*2+(k[TYPE]!=0);
 if(!*on){sw.fade=0;return;}
 if(!sw.fade&&sw.cfg!=wanted){sw.cfg=wanted;reset();sw.hold=926;}
 unsigned r=sw.cfg>=2?4:8;Device v=devs[sw.cfg&1];
 float raw=k[RAW]?0:1;
 if(last[INPUT]!=k[INPUT]||last[CLEANUP]!=k[CLEANUP]||last[RAW]!=k[RAW])pickup(chr_cap(k[INPUT],2),raw*.01f*chr_cap(k[CLEANUP],100));
 if(last[BASS]!=k[BASS]||last[RAW]!=k[RAW])chr_eq(&low,EQ_LO,200,.707f,raw*((int)chr_cap(k[BASS],24)-12));
 if(last[TREBLE]!=k[TREBLE]||last[RAW]!=k[RAW])chr_eq(&high,EQ_HI,1600,.707f,raw*((int)chr_cap(k[TREBLE],24)-12));
 for(unsigned i=0;i<13;i++)last[i]=k[i];
 float sr=AMPERO_SAMPLE_RATE, sf=r*sr, sag=.01f*chr_cap(k[SAG],100),bias=.01f*chr_cap(k[BIAS],100);
 float h=1-.35f*sag,head=h*(1-.45f*sag*am_minf(1,2*envelope)),qmin=.09f*v.c2;
 float q=h*(bias<.5f?qmin*am_powf(.47f/qmin,2*bias):.47f+.86f*(bias-.5f));
 float b1=bias_for(.30f,1,v.kc,v.ks),q1=valve(b1,1,v.kc,v.ks);
 float b2=bias_for(q,h,v.c2,v.s2);
 if(started)b2=b0+(1-am_expf(-(float)(n/2)/(.020f*sr)))*(b2-b0);
 float q2=valve(b2,head,v.c2,v.s2);
 if(head!=h0||b2!=b0||c0!=v.c2||s0!=v.s2){x0+=b2-b0;valid=0;}
 h0=head;b0=b2;c0=v.c2;s0=v.s2;
 float ca=1-am_expf(-1/(v.q*sf)),la=1-am_expf(-1/(v.l*sf)),ma=chr_pole(v.m,sf),pa=chr_pole(v.c,sf);
 float da=chr_pole(30,sr),ra=chr_pole(v.r,sr),ta=chr_pole(800,sr),a=am_smooth_coeff(5);
 float cut=am_db_to_gain(-.5f*raw*((int)chr_cap(k[TONE],20)-10));
 float target=v.lo*am_powf(v.hi/v.lo,.01f*chr_cap(k[FUZZ],100));
 float level=.7f*am_db_to_gain((int)chr_cap(k[LEVEL],60)-40),mix=.01f*chr_cap(k[MIX],100);
 if(!started){gain=target;volume=level;wet=mix;started=1;}
 for(unsigned i=0;i+1<n;i+=2){
  float l=__builtin_isfinite(d[i])?d[i]:0,rr=__builtin_isfinite(d[i+1])?d[i+1]:0,f[8];
  float x=chr_eq_tick(&high,chr_eq_tick(&low,chr_eq_tick(&load,am_clampf(l,-4,4))));
  chr_up(&up,r,x,f);gain+=a*(target-gain);
  for(unsigned j=0;j<r;j++){
   float input=f[j]-cap;cap+=ca*am_maxf(0,input-v.v)-la*cap;
   float first=valve(v.g*input+b1,1,v.kc,v.ks)-q1;
   miller+=ma*(first-miller);coupling+=pa*(miller-coupling);
   f[j]=average(gain*(miller-coupling)+b2,head,v.c2,v.s2)-q2;
  }
  x=chr_down(&down,r,f);x-=chr_lpf(x,&dc,da);
  float mag=am_fabsf(x);envelope+=(mag-envelope)*(mag>envelope?.02f:.0004f);
  x=chr_lpf(x,&roll,ra);float y=chr_lpf(x,&tilt,ta);x=y*cut+(x-y)/cut;
  volume+=a*(level-volume);wet+=a*(mix-wet);x*=volume*chr_transition(&sw,wanted,*on);
  d[i]=l+wet*(x-l);d[i+1]=rr+wet*(x-rr);
 }
}
AMPERO_EFFECT(init,process);
