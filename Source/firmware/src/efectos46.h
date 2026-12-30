// SPDX-License-Identifier: GPL-3.0-only
// Global performance controls, not part of the v1 bank.
static volatile unsigned on46[2],param46[2][4]={{29,0,78,80},{28,56,48,25}};
typedef struct {
 float phase,ap[4],feedback,blend,regen,coef,wet,pre,lp,early,damp[2],tank[2],out,anti,hp,decay;
 unsigned pos[19],age;
} State46;
static State46 fx46;
static volatile unsigned tail46;
// Delay storage is not cleared inside the audio interrupt. Until each
// line has been filled once, its previous contents are never read.
static float long46[1531+1601] __attribute__((section(".pool"),aligned(4)));
static float diffuse47[43+67+113+181+239+331];
static float predelay46[1103];
static float short46[149+107+379+277+577+701+811+937+1283+1193];
static inline float line46(float *d,int len,int id,float x,float g){
 unsigned j=fx46.pos[id];float z=fx46.age>=(unsigned)len?d[j]:0;
 float v=x-g*z;d[j]=v;
 fx46.pos[id]=j+1==(unsigned)len?0:j+1;
 return z+g*v;
}
static inline float plate46(float x,float decay,float tone,unsigned pre){
 State46 *s=&fx46;
 s->hp+=.016f*(x-s->hp);x-=s->hp;
 float *p=predelay46;
 unsigned j=s->pos[12];p[j]=x;s->pos[12]=j==1102?0:j+1;
 s->pre+=.0009f*((float)pre-s->pre);
 unsigned delay=(unsigned)s->pre;
 x=s->age<delay?0:p[j>=delay?j-delay:1103+j-delay];
 s->lp+=(.36f+.32f*tone)*(x-s->lp);
 float *d=short46;
 float a=line46(d,149,0,s->lp,.74f);
 a=line46(d+149,107,1,a,.72f);
 a=line46(d+256,379,2,a,.63f);
 a=line46(d+635,277,3,a,.61f);
 // Short, mutually prime diffusers spread the first reflections.
 a=line46(diffuse47,43,13,a,-.68f);
 a=line46(diffuse47+43,67,14,a,.67f);
 a=line46(diffuse47+110,113,15,a,-.62f);
 a=line46(diffuse47+223,181,16,a,.59f);
 float l=line46(d+912,577,4,a+s->tank[1]*decay,-.69f);
 float r=line46(d+1489,701,5,a+s->tank[0]*decay,-.67f);
 float u=line46(long46,1531,6,l,0);
 float v=line46(long46+1531,1601,7,r,0);
 s->damp[0]+=tone*(u-s->damp[0]);s->damp[1]+=tone*(v-s->damp[1]);
 float b=line46(d+2190,811,8,s->damp[0],.54f);
 float c=line46(d+3001,937,9,s->damp[1],.57f);
 s->tank[0]=line46(d+3938,1283,10,b,0);
 s->tank[1]=line46(d+5221,1193,11,c,0);
 if(s->age<2000)s->age++;
 float sum=.29f*(l+r+u-v+b+c+s->tank[0]-s->tank[1]);
 sum=line46(diffuse47+404,239,17,sum,-.59f);
 return line46(diffuse47+643,331,18,sum,.55f);
}
static void process46(int32_t *out,unsigned n){
 State46 *s=&fx46;
 if(clearFx46){memset(s,0,sizeof *s);clearFx46=tail46=0;}
 unsigned ph=on46[0],rv=on46[1];
 if(!ph&&!rv&&!s->blend&&!s->wet)return;
 float rate=param46[0][0]*.01f,depth=param46[0][3]*.01f;
 float color=param46[0][1]?.65f:.12f;
 float mix=ph?param46[0][2]*.01f:0;
 float amount=rv?param46[1][0]*.01f:0;
 float tone=.14f+.0065f*param46[1][2];
 float d=param46[1][1]*.01f;
 float decay=.15f+.69f*d+.26f*d*(1-d);
 unsigned pre=param46[1][3]*11;
 s->phase+=(.055f+4.4f*rate*rate*rate)*n/44100.f;
 if(s->phase>=1)s->phase-=1;
 float t=1-abs31(2*s->phase-1);
 t=t*t*(3-2*t);
 t=.5f+depth*(t-.5f);
 float coeff=.98f-.46f*t*t;
 if(!s->coef){s->coef=coeff;s->pre=pre;}
 s->regen+=.05f*(color-s->regen);s->decay+=.05f*(decay-s->decay);
 // At the notch y = -x/(1+regen). End the knob travel at the
 // null, compensating for the gain applied to the allpass branch.
 mix*=(1.f+s->regen)/(2.f+.52f*s->regen);
 float max46=0;
 for(unsigned i=0;i<n;i++){
  float x=out[2*i];
  if(ph||s->blend){
   s->blend+=.003f*(mix-s->blend);
   s->coef+=.002f*(coeff-s->coef);
   float y=x+s->regen*s->feedback,k=s->coef;
   for(int a=0;a<4;a++){
    float q=s->ap[a]-k*y;s->ap[a]=y+k*q;y=q;
   }
   s->feedback=y;
   x+=s->blend*((1-.48f*s->regen)*y-x);
   // Smooth make-up for the measured insertion loss. Exactly unity at
   // bypass, one factor for both branches, independent of LFO and input.
   x*=1.f+.8f*s->blend*(1.55f-s->blend);
  }
  if(rv||s->wet){
   s->wet+=.002f*(amount-s->wet);
   s->anti+=.59f*(x-s->anti);
   if(!(i&1))s->early=plate46(s->anti,s->decay,tone,pre);
   s->out+=.56f*(s->early-s->out);
   max46=max31(max46,abs31(s->wet*s->out));
   x+=s->wet*(s->out-x);
  }
  int32_t z=(int32_t)min31(32767,max31(-32767,x+(x<0?-.5f:.5f)));
  out[2*i]=out[2*i+1]=z;
 }
 if(max46>6)tail46=64;else if(tail46)tail46--;
 if(!rv&&!s->wet)tail46=0;
 if(!ph&&s->blend<.00001f){s->blend=s->feedback=0;memset(s->ap,0,sizeof s->ap);}
 if(!rv&&s->wet<.00001f){
  tail46=0;s->age=0;s->wet=s->hp=s->lp=s->anti=s->early=s->out=0;
  s->tank[0]=s->tank[1]=s->damp[0]=s->damp[1]=0;
 }
}
