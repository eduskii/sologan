// SOLOGAN, Solina 03b para Felucca. El empaquetado usa little endian.
#include "notas.h"
static float abs31(float x){return x<0?-x:x;}
static float min31(float x,float y){return x<y?x:y;}
static float max31(float x,float y){return x>y?x:y;}
static inline int value30(const uint8_t *,int,int);
static void unpack31(void){
 unsigned lo=0,hi=0;
 for(unsigned i=0;i<1118;i++){
  wave30 w=rom31.desc[i];
  const uint8_t *p=rom31.samples+w.off;
  w.off=w.bits==8?lo:hi;
  for(int j=-1;j<w.n+2;j++){
   int v=value30(p,w.bits,j<0?w.n-1:j>=w.n?j-w.n:j);
   if(w.bits==8)data30.lo[lo++]=(int8_t)v;
   else data30.hi[hi++]=(int16_t)v;
  }
  data30.desc[i]=w;
 }
}
typedef struct {
 float ring[128],x[2],y[2],c[2],s[2],coeff[3][4],u,v,r,t;
 uint32_t pos,ph[12],fraction[12],blocks;
 float peak,eq1,eq2;
} engine30;
static engine30 e30;

static void init30(void){
 engine30 *e=&e30;memset(e,0,sizeof *e);
 for(int i=0;i<12;i++)e->ph[i]=start30[i];
 unpack31();
 e->x[0]=1;e->c[0]=9.9999999318e-01f;e->s[0]=1.1683020272e-04f;
 e->coeff[0][0]=0.0000000000e+00f;
 e->coeff[0][1]=2.0727000000e+01f;
 e->coeff[1][0]=1.6573869696e+01f;
 e->coeff[1][1]=-9.7471762601e+00f;
 e->coeff[2][0]=-1.6577570701e+01f;
 e->coeff[2][1]=-1.0989105899e+01f;
 e->x[1]=1;e->c[1]=9.9999964669e-01f;e->s[1]=8.4060745910e-04f;
 e->coeff[0][2]=0.0000000000e+00f;
 e->coeff[0][3]=9.1287000000e+00f;
 e->coeff[1][2]=6.4029344114e+00f;
 e->coeff[1][3]=-6.5065808697e+00f;
 e->coeff[2][2]=-6.4184715144e+00f;
 e->coeff[2][3]=-2.6337157718e+00f;
}
static float tap30(engine30 *e,float d){
 int k=(int)d,i=(int)e->pos-k;
 float *b=e->ring,t=d-k,p=t+2,q=t+1,r=t-1,s=t-2,u=t-3,a=p*q,c=s*u;
 return (-q*t*r*c*b[(i+2)&127]+5*p*t*r*c*b[(i+1)&127]-10*a*r*c*b[i&127]
 +10*a*t*c*b[(i-1)&127]-5*a*t*r*u*b[(i-2)&127]+a*t*r*s*b[(i-3)&127])*(1.f/120);
}
static float ensemble30(engine30 *e,float in){
 e->ring[e->pos]=in;
 float sum=0;
 for(int k=0;k<3;k++){
  float *h=e->coeff[k];
  sum+=tap30(e,83.79f+h[0]*e->x[0]+h[1]*e->y[0]+h[2]*e->x[1]+h[3]*e->y[1]);
 }
 e->pos=(e->pos+1)&127;
 for(int j=0;j<2;j++){
  float x=e->x[j],y=e->y[j];
  e->x[j]=x*e->c[j]-y*e->s[j];e->y[j]=x*e->s[j]+y*e->c[j];
  if(!e->pos){
   float k=1.5f-.5f*(e->x[j]*e->x[j]+e->y[j]*e->y[j]);
   e->x[j]*=k;e->y[j]*=k;
  }
 }
 float i=sum*.5f,f=.2051141761f*i+e->u;
 e->u=.2131811894f*i+.9050474523f*f+e->v;
 e->v=.0553913683f*i-.3787341862f*f;
 float y=1.7890049495f*f+e->r;
 e->r=-.5279087495f*f+.0948224324f*y+e->t;
 e->t=.0389445049f*f-.3948631373f*y;
 float z=.9918637530f*y+e->eq1;
 e->eq1=-1.8929908237f*(y-z)+e->eq2;
 e->eq2=.9114121703f*y-.9032759233f*z;
 if(!e->pos && abs31(e->u)+abs31(e->v)+abs31(e->r)+abs31(e->t)+abs31(e->eq1)+abs31(e->eq2)<1e-22f)
  e->u=e->v=e->r=e->t=e->eq1=e->eq2=0;
 return z;
}
static inline int value30(const uint8_t *p,int bits,int j){
 if(bits==8)return (int8_t)p[j];
 p+=3*(j>>1);int v=(j&1)?((p[1]>>4)|(p[2]<<4)):(p[0]|((p[1]&15)<<8));
 return v>=2048?v-4096:v;
}
static float lookup30(unsigned idx,uint32_t ph){
 const wave30 *w=data30.desc+idx;int n=w->n;
 uint32_t x=(ph>>10)*(uint32_t)n;unsigned j=w->off+(x>>22);
 float t=(x&4194303u)*(1.f/4194304);
 float l,y,h,g;
 if(w->bits==8){
  const int8_t *v=data30.lo+j;l=v[0];y=v[1];h=v[2];g=v[3];
 }else{
  const int16_t *v=data30.hi+j;l=v[0];y=v[1];h=v[2];g=v[3];
 }
 return (y+.5f*t*(h-l+t*(2*l-5*y+4*h-g+t*(3*(y-h)+g-l))))*w->scale;
}

// Mapa físico de 49 teclas, doce plazas compartidas entre cuerdas y metal.
// El selector de graves sigue los contactos, incluso si una voz ha sido desplazada.
enum { POLY30=12 };
typedef struct {
 int note;
 float gate,amp,edge,fall,blend,color,last,correction;
} slot30;
typedef struct {
 slot30 slot[POLY30];
 uint32_t serial,held[49];
 int count,low,wet;
 float bass[20],swell,bassenv,fade,gain,mix[6],goal[6],volume;
 float soft,edgeDecay,bassRise,up,down,quick;
 unsigned tails,steals,recalls,maxused,overflow,packets;
} keys30;
static keys30 m30;
static volatile unsigned bassLevel42=60;
static void setup30(unsigned mask,float attack,float sustain,int wet,float volume){
 keys30 *m=&m30;
 m->wet=wet;m->volume=.088f*volume;
 for(int k=0;k<6;k++)m->goal[k]=(mask&(1u<<k))?(k>=4?bassLevel42/100.f:1.f):0.f;
 if(mask&4)m->goal[3]=0;
 static const float rise[]={4.1433663534e-03f,3.8970890220e-03f,3.6654232018e-03f,3.4475051126e-03f,3.2425216782e-03f,3.0497075909e-03f,2.8683425429e-03f,2.6977486124e-03f,2.5372877983e-03f,2.3863596951e-03f,2.2443992999e-03f,2.1108749449e-03f,1.9852863485e-03f,1.8671627776e-03f,1.7560613168e-03f,1.6515652362e-03f,1.5532824544e-03f,1.4608440899e-03f,1.3739030971e-03f,1.2921329810e-03f,1.2152265871e-03f,1.1428949611e-03f,1.0748662763e-03f,1.0108848224e-03f,9.5071005426e-04f,8.9411569607e-04f,8.4088889802e-04f,7.9082944248e-04f,7.4374899679e-04f,6.9947040994e-04f,6.5782705063e-04f,6.1866218433e-04f,5.8182838695e-04f,5.4718699314e-04f,5.1460757707e-04f,4.8396746396e-04f,4.5515127027e-04f,4.2805047123e-04f,4.0256299385e-04f,3.7859283397e-04f,3.5604969606e-04f,3.3484865419e-04f,3.1490983324e-04f,2.9615810886e-04f,2.7852282527e-04f,2.6193752975e-04f,2.4633972290e-04f,2.3167062371e-04f,2.1787494851e-04f,2.0490070309e-04f,1.9269898716e-04f,1.8122381035e-04f,1.7043191923e-04f,1.6028263450e-04f,1.5073769791e-04f,1.4176112831e-04f,1.3331908610e-04f,1.2537974592e-04f,1.1791317681e-04f,1.1089122946e-04f,1.0428743022e-04f,9.8076881432e-05f,9.2236167600e-05f,8.6743267216e-05f,8.1577469796e-05f,7.6719297856e-05f,7.2150433530e-05f,6.7853649547e-05f,6.3812744325e-05f,6.0012480913e-05f,5.6438529573e-05f,5.3077413779e-05f,4.9916459427e-05f,4.6943747062e-05f,4.4148066960e-05f,4.1518876868e-05f,3.9566794826e-05f,3.7706491578e-05f,3.5933652225e-05f,3.4244164714e-05f,3.2634110306e-05f,3.1099754485e-05f,2.9637538302e-05f,2.8244070121e-05f,2.6916117753e-05f,2.5650600964e-05f,2.4444584330e-05f,2.3295270429e-05f,2.2199993355e-05f,2.1156212536e-05f,2.0161506840e-05f,1.9213568964e-05f,1.8310200077e-05f,1.7449304726e-05f,1.6628885976e-05f,1.5847040773e-05f,1.5101955538e-05f,1.4391901954e-05f,1.3715232963e-05f,1.3070378943e-05f,1.2455844066e-05f};
 static const float decay[]={9.9898015539e-01f,9.9901296324e-01f,9.9904471618e-01f,9.9907544810e-01f,9.9910519181e-01f,9.9913397904e-01f,9.9916184054e-01f,9.9918880605e-01f,9.9921490435e-01f,9.9924016333e-01f,9.9926460994e-01f,9.9928827030e-01f,9.9931116967e-01f,9.9933333252e-01f,9.9935478252e-01f,9.9937554258e-01f,9.9939563489e-01f,9.9941508090e-01f,9.9943390139e-01f,9.9945211648e-01f,9.9946974562e-01f,9.9948680766e-01f,9.9950332083e-01f,9.9951930278e-01f,9.9953477059e-01f,9.9954974079e-01f,9.9956422938e-01f,9.9957825185e-01f,9.9959182319e-01f,9.9960495790e-01f,9.9961767004e-01f,9.9962997318e-01f,9.9964188049e-01f,9.9965340469e-01f,9.9966455811e-01f,9.9967535267e-01f,9.9968579992e-01f,9.9969591102e-01f,9.9970569679e-01f,9.9971516769e-01f,9.9972433385e-01f,9.9973320508e-01f,9.9974179086e-01f,9.9975010037e-01f,9.9975814250e-01f,9.9976592586e-01f,9.9977345876e-01f,9.9978074927e-01f,9.9978780518e-01f,9.9979463404e-01f,9.9980124316e-01f,9.9980763960e-01f,9.9981383021e-01f,9.9981982161e-01f,9.9982562021e-01f,9.9983123221e-01f,9.9983666362e-01f,9.9984192024e-01f,9.9984700770e-01f,9.9985193145e-01f,9.9985669674e-01f,9.9986130869e-01f,9.9986577222e-01f,9.9987009210e-01f,9.9987427297e-01f,9.9987831929e-01f,9.9988223540e-01f,9.9988602548e-01f,9.9988969358e-01f,9.9989324364e-01f,9.9989667946e-01f,9.9990000470e-01f,9.9990322292e-01f,9.9990633758e-01f,9.9990935200e-01f,9.9991226941e-01f,9.9991509293e-01f,9.9991782558e-01f,9.9992047029e-01f,9.9992302988e-01f,9.9992550710e-01f,9.9992790459e-01f,9.9993022493e-01f,9.9993247059e-01f,9.9993464397e-01f,9.9993674741e-01f,9.9993878316e-01f,9.9994075338e-01f,9.9994266020e-01f,9.9994450565e-01f,9.9994629171e-01f,9.9994802028e-01f,9.9994969323e-01f,9.9995131233e-01f,9.9995287932e-01f,9.9995439588e-01f,9.9995586363e-01f,9.9995728415e-01f,9.9995865894e-01f,9.9995998949e-01f,9.9996127722e-01f};
 m->up=rise[(int)(attack*100+.5f)];m->down=decay[(int)(sustain*100+.5f)];
 m->quick=min31(m->down,9.9935233163e-01f);
}
static void reset30(void){
 trimSol50=0;
 init30();memset(&m30,0,sizeof m30);m30.low=-1;
 m30.soft=4.5248791399e-03f;m30.edgeDecay=9.9874103000e-01f;m30.bassRise=1.3337779240e-04f;
 for(int i=0;i<POLY30;i++)m30.slot[i].note=-1;
 setup30(3,0,0,1,.65f);
}
static int find30(int k){
 for(int i=0;i<POLY30;i++)if(m30.slot[i].note==k)return i;
 return -1;
}
static int free30(void){
 int quiet=-1,oldest=-1;float level=10;
 for(int i=0;i<POLY30;i++){
  slot30 *v=&m30.slot[i];int k=v->note;
  if(k<0)return i;
  if(!m30.held[k]){
   float test=v->amp+v->gate;
   if(test<level){level=test;quiet=i;}
  }else if(oldest<0||m30.held[k]<m30.held[m30.slot[oldest].note])oldest=i;
 }
 if(quiet>=0){m30.tails++;return quiet;}
 m30.steals++;return oldest;
}
static void assign30(int i,int k){
 slot30 *v=&m30.slot[i];
 if(v->note!=k){
  float prev=v->last;
  *v=(slot30){.note=k,.correction=prev,.last=prev};
 }
 v->edge=.32f*(1-v->amp);
}
static void key30(int midi,int on){
 int k=midi-36;
 if(k<0||k>=49||!!m30.held[k]==!!on)return;
 int i=find30(k);
 if(on){
  if(!m30.count)m30.swell=i<0?0:m30.slot[i].amp;
  // Every free slot retains its own Sustain until reassignment.
  if(i<0)i=free30();
  m30.held[k]=++m30.serial;m30.count++;assign30(i,k);
 }else{
  m30.held[k]=0;m30.count--;
  if(i>=0){
   slot30 *v=&m30.slot[i];if(v->blend<.001f)v->fall=0;
   if(m30.count>=POLY30){
    int next=-1;
    for(int j=0;j<49;j++)if(m30.held[j]&&find30(j)<0&&(next<0||m30.held[j]>m30.held[next]))next=j;
    if(next>=0){assign30(i,next);m30.recalls++;}
   }
  }
 }
 m30.low=-1;
 for(int j=0;j<20;j++)if(m30.held[j]){m30.low=j;break;}
}
// Touch and external MIDI may own the same pitch. Keep the note assigned
// on key-down until that physical key is released, even after OCT changes.
static volatile int octave32;
static unsigned prev32;
static unsigned char local32[27];
static unsigned owners32[49];
static void source32(int n,int on,unsigned bit){
 gate46(owners32,key30,n,on,bit);
}
static void touch32(void){
 unsigned cur=fm1_in.notes&0x7ffffffu,change=cur^prev32;
 prev32=cur;
 if(!change||kb_boot_hold)return;
 int base=53+12*octave32;
 for(int pass=0;pass<2;pass++)for(int k=0;k<27;k++)if((change&(1u<<k))&&!!(cur&(1u<<k))==pass){
  if(cur&(1u<<k)){
   local32[k]=base+k;
   source32(local32[k],1,2u<<k);
  }else{
   source32(local32[k],0,2u<<k);
   local32[k]=0;
  }
 }
}
static void panic30(void){
 reset46();resetMidi48();
 prev32=fm1_in.notes&0x7ffffffu;
 memset(local32,0,sizeof local32);memset(owners32,0,sizeof owners32);
 for(int i=0;i<POLY30;i++)m30.slot[i]=(slot30){.note=-1};
 memset(m30.held,0,sizeof m30.held);memset(m30.bass,0,sizeof m30.bass);
 m30.count=0;m30.low=-1;m30.swell=m30.bassenv=0;
 memset(e30.ring,0,sizeof e30.ring);
 e30.u=e30.v=e30.r=e30.t=e30.eq1=e30.eq2=0;
}
static void receive30(void){
 input48(owners32,key30,panic30,&m30.packets);
}
static float morph30(unsigned base,uint32_t ph,float color){
 int i=color>=8?8:(int)color;
 float a=lookup30(base+i,ph);
 return a+(color-i)*(lookup30(base+i+1,ph)-a);
}
// Dense chords: evaluate each contributing cycle in contiguous groups of
// sixteen frames. Phase, gate and ensemble continue at the full audio rate.
#define STEP32 16
static float lanes32[12][STEP32],sum32[STEP32],edge32[STEP32];
static uint32_t phases32[12][STEP32];
static void wave32(float *dst,const uint32_t *ph,int shift,int id,float amount){
 if(amount<.00001f)return;
 const wave30 *w=data30.desc+id;
 float scale=w->scale*amount;
 #define RENDER32(table) do { \
 for(int j=0;j<STEP32;j++){ \
 unsigned x=((ph[j]<<shift)>>10)*w->n; \
 unsigned i=w->off+(x>>22); \
 float t=(x&4194303u)*(1.f/4194304); \
 float l=table[i],y=table[i+1],h=table[i+2],g=table[i+3]; \
 dst[j]+=(y+.5f*t*(h-l+t*(2*l-5*y+4*h-g+t*(3*(y-h)+g-l))))*scale; \
 }}while(0)
 if(w->bits==8)RENDER32(data30.lo);else RENDER32(data30.hi);
 #undef RENDER32
}
static void pair32(float *dst,const uint32_t *ph,int shift,int id,float amount){
 if(amount<.00001f)return;
 const wave30 *w=data30.desc+id;
 float scale=w->scale*amount;
 #define RENDER32(table) do { \
 for(int j=0;j<STEP32;j++){ \
 unsigned x=((ph[j]<<shift)>>10)*w->n; \
 unsigned i=w->off+(x>>22); \
 float t=(x&4194303u)*(1.f/4194304); \
 float y=table[i+1],h=table[i+2]; \
 dst[j]+=(y+t*(h-y))*scale; \
 }}while(0)
 if(w->bits==8)RENDER32(data30.lo);else RENDER32(data30.hi);
 #undef RENDER32
}
static inline __attribute__((always_inline)) float readBass42(const wave30 *w,uint32_t ph){
 int n=w->n;
 uint32_t x=(ph>>10)*(uint32_t)n;unsigned j=w->off+(x>>22);
 float t=(x&4194303u)*(1.f/4194304);
 float l,y,h,g;
 if(w->bits==8){
  const int8_t *v=data30.lo+j;l=v[0];y=v[1];h=v[2];g=v[3];
 }else{
  const int16_t *v=data30.hi+j;l=v[0];y=v[1];h=v[2];g=v[3];
 }
 return (y+.5f*t*(h-l+t*(2*l-5*y+4*h-g+t*(3*(y-h)+g-l))))*w->scale;
}

// Reduce interpolation cost only for large chords. Never skip a voice.
static void group32(unsigned used){
 keys30 *m=&m30;
 float soft=m->soft,rel=1-soft;
 float step=rel*rel;step*=step;step*=step;step*=step;
 float half=1-rel*rel*rel*rel*rel*rel*rel*rel;
 float swell[STEP32],mix[4];
 for(int a=0;a<4;a++)mix[a]=m->mix[a]+half*(m->goal[a]-m->mix[a]);
 for(int i=0;i<STEP32;i++){
  if(m->count)m->swell+=m->up*(1-m->swell);
  swell[i]=m->swell;
  sum32[i]=edge32[i]=0;
 }
 for(int j=0;j<12;j++){
  uint32_t f=e30.fraction[j],p=e30.ph[j],r=rem30[j],d=step30[j];
  for(int i=0;i<STEP32;i++){
   f+=r;p+=d+(f>>16);f&=65535;phases32[j][i]=p;
  }
  e30.ph[j]=p;e30.fraction[j]=f;
 }
 for(int j=0;j<12;j++){
  slot30 *v=&m->slot[j];int k=v->note;
  if(k<0)continue;
  const uint32_t *ph=phases32[k%12];int shift=1+k/12;
  int ix=k<20?24*k:480+22*(k-20);
  float *dst=lanes32[j],amps[STEP32],gate=v->gate,blend=v->blend,fall=v->fall;
  int held=m->held[k]!=0;
  for(int i=0;i<STEP32;i++){
   dst[i]=0;
   if(held)v->amp+=soft*(swell[i]-v->amp);
   else v->amp*=m->down;
   amps[i]=v->amp;
  }
  if(held){
   v->gate+= (1-step)*(1-v->gate);
   v->blend*=step;if(v->blend<.00001f)v->blend=v->fall=0;
   float x=256*amps[7];int idx=x>=256?255:(int)x;
   v->color=color30[idx]+(x-idx)*(color30[idx+1]-color30[idx]);
  }else{
   float r=m->down;
   float g=r*r;g*=g;g*=g;g*=g;v->gate*=g;
   v->fall+=STEP32*(1-r);
   float b=1-3*(1-r);b*=b;b*=b;b*=b;b*=b;v->blend+=(1-b)*(1-v->blend);
   if(v->amp<1e-5f&&v->gate<1e-5f&&abs31(v->correction)<1e-6f){*v=(slot30){.note=-1};continue;}
  }
  blend=(blend+v->blend)*.5f;fall=(fall+v->fall)*.5f;
  float c=v->color,tail=5+min31(4,2.8953f*fall);
  int ci=(int)c,ti=(int)tail;
  for(int a=0;a<2;a++)if(mix[a]>1e-6f){
   int id=ix+a*10;
   float level=mix[a];
   if(blend<.00001f || blend>.999f || c>4.999f){
    // Full-level releases start on wave 5. Interpolate the release
    // colour directly so that twelve simultaneous key-ups stay bounded.
    float pos=blend>.999f?tail:c+blend*(tail-c);
    int ix32=(int)pos;
    float frac=pos-ix32;
    if(frac>.999f)frac=1;
    if(used>=9){
     pair32(dst,ph,shift+a,id+ix32,level*(1-frac));
     if(ix32<9)pair32(dst,ph,shift+a,id+ix32+1,level*frac);
    }else{
     wave32(dst,ph,shift+a,id+ix32,level*(1-frac));
     if(ix32<9)wave32(dst,ph,shift+a,id+ix32+1,level*frac);
    }
   }else{
    pair32(dst,ph,shift+a,id+ci,level*(1-blend)*(1-(c-ci)));
    pair32(dst,ph,shift+a,id+ci+1,level*(1-blend)*(c-ci));
    pair32(dst,ph,shift+a,id+ti,level*blend*(1-(tail-ti)));
    if(ti<9)pair32(dst,ph,shift+a,id+ti+1,level*blend*(tail-ti));
   }
  }
  for(int i=0;i<STEP32;i++){
   dst[i]*=amps[i];v->edge*=m->edgeDecay;edge32[i]+=v->edge*dst[i];
  }
  for(int a=2;a<4;a++)if(mix[a]>1e-6f)wave32(dst,ph,shift,ix+18+a,mix[a]*(gate+v->gate)*.5f);
  for(int i=0;i<STEP32;i++){
   v->correction*=.98f;
   v->last=dst[i]+v->correction;
   sum32[i]+=v->last;
  }
  if(abs31(v->correction)<1e-8f)v->correction=0;
 }
 // Reuse the two descriptors for the whole block of each sounding bass key.
 // Accumulate in the same key order and keep the original per-frame ramps.
 float lo42[STEP32],hi42[STEP32],env42a[STEP32];
 for(int i=0;i<STEP32;i++){
  lo42[i]=(m->mix[4]+=soft*(m->goal[4]-m->mix[4]));
  hi42[i]=(m->mix[5]+=soft*(m->goal[5]-m->mix[5]));
  if(m->low>=0)m->bassenv+=m->bassRise*(1-m->bassenv);else m->bassenv*=m->down;
  env42a[i]=m->bassenv;
 }
 // Mono bass: rapid priority changes can leave up to 19 stale crossfades.
 // Keep the current contact and the three loudest residuals. Ramp discarded
 // contacts down over one group rather than truncating a nonzero sample.
 unsigned keep42=0,count42=0;
 for(int k=0;k<20;k++)if(k!=m->low&&m->bass[k]>=1e-5f)count42++;
 if(count42>3){
  for(int n=0;n<3;n++){
   int pick=-1;float highest=0;
   for(int k=0;k<20;k++)if(k!=m->low&&!(keep42&(1u<<k))&&m->bass[k]>highest){
    highest=m->bass[k];pick=k;
   }
   if(pick>=0)keep42|=1u<<pick;
  }
 }
 for(int k=0;k<20;k++){
  float b=m->bass[k];
  if(b<1e-5f&&k!=m->low){m->bass[k]=0;continue;}
  int shift=k/12;
  const uint32_t *p=phases32[k%12];
  const wave30 *w=data30.desc+k*24+22;
  if(count42>3&&k!=m->low&&!(keep42&(1u<<k))){
   uint32_t ph=p[0]<<shift;
   float x=b*(lo42[0]*readBass42(w,ph*2)+hi42[0]*readBass42(w+1,ph));
   for(int i=0;i<STEP32;i++)sum32[i]+=x*((STEP32-i)*(1.f/STEP32));
   m->bass[k]=0;continue;
  }
  float fall=m->count?m->quick:m->down;
  for(int i=0;i<STEP32;i++){
   if(b<1e-5f&&k!=m->low){b=0;break;}
   if(m->low<0)b*=fall;
   else b+=soft*((k==m->low?env42a[i]:0)-b);
   uint32_t ph=p[i]<<shift;
   sum32[i]+=b*(lo42[i]*readBass42(w,ph*2)+hi42[i]*readBass42(w+1,ph));
  }
  m->bass[k]=b;
 }

}

static float sample30(int dense,int frame){
 keys30 *m=&m30;float soft=m->soft;
 if(!dense){
 if(m->count)m->swell+=m->up*(1-m->swell);
 for(int j=0;j<12;j++){
  uint32_t rem=e30.fraction[j]+rem30[j];
  e30.ph[j]+=step30[j]+(rem>>16);e30.fraction[j]=rem&65535;
 }
 }
 for(int j=0;j<(dense?4:6);j++)m->mix[j]+=soft*(m->goal[j]-m->mix[j]);
 m->gain+=soft*(m->volume-m->gain);
 if(!dense){if(m->low>=0)m->bassenv+=m->bassRise*(1-m->bassenv);else m->bassenv*=m->down;}
 float sum=dense?sum32[frame]:0,edge=dense?edge32[frame]:0;
 if(!dense)for(int j=0;j<POLY30;j++){
  slot30 *v=&m->slot[j];int k=v->note;
  if(k<0)continue;
  if(m->held[k]){
   v->gate+=soft*(1-v->gate);v->amp+=soft*(m->swell-v->amp);
   v->blend*=1-soft;if(v->blend<.00001f)v->blend=v->fall=0;
   if(v->amp>.00001f){
    float a=256*v->amp;
    unsigned idx=a>=256?255:(unsigned)a;
    v->color=color30[idx]+(a-idx)*(color30[idx+1]-color30[idx]);
   }
  }else{
   float r=m->down;
   v->amp*=r;v->gate*=r;v->fall+=1-r;
   v->blend+=(1-r)*3*(1-v->blend);
   if(v->amp<1e-5f&&v->gate<1e-5f&&abs31(v->correction)<1e-6f){*v=(slot30){.note=-1};continue;}
  }
  v->edge*=m->edgeDecay;
  uint32_t ph=e30.ph[k%12]<<(1+k/12);
  int ix=k<20?24*k:480+22*(k-20);
  float bus=0;
  if(v->amp>1e-5f)for(int a=0;a<2;a++)if(m->mix[a]>1e-6f){
   int id=ix+a*10;uint32_t p=ph<<a;
   float z=morph30(id,p,v->color);
   if(v->blend>1e-5f)z+=v->blend*(morph30(id,p,5+min31(4,2.8953f*v->fall))-z);
   bus+=m->mix[a]*z;
  }
  bus*=v->amp;edge+=v->edge*bus;
  for(int h=2;h<4;h++)if(m->mix[h]>1e-6f)bus+=v->gate*m->mix[h]*lookup30(ix+18+h,ph);
  v->correction*=.98f;if(abs31(v->correction)<1e-8f)v->correction=0;v->last=bus+v->correction;sum+=v->last;
 }
 if(!dense)for(int k=0;k<20;k++){
  float b=m->bass[k];
  if(b<1e-5f&&k!=m->low){m->bass[k]=0;continue;}
  if(m->low<0)b*=m->count?m->quick:m->down;
  else b+=soft*((k==m->low?m->bassenv:0)-b);
  m->bass[k]=b;
  uint32_t ph=(dense?phases32[k%12][frame]:e30.ph[k%12])<<(k/12);
  sum+=b*(m->mix[4]*lookup30(k*24+22,ph*2)+m->mix[5]*lookup30(k*24+23,ph));
 }
 float wet=ensemble30(&e30,(sum-edge)*m->gain),dry=sum*m->gain;
 m->fade=min31(1,max31(0,m->fade+(m->wet?1.f:-1.f)/794));
 return dry+(wet-dry)*m->fade;
}
static volatile uint32_t controls31=3|64|(45<<14);
static void solo_mix30(int32_t *out,uint32_t n){
 e30.blocks++;
 uint32_t cfg=controls31;
 float target50=sol50(cfg&63);
 if(cfg>>31){mi_r=mi_w;panic30();controls31=cfg&0x7fffffffu;}
 setup30(cfg&63,((cfg>>7)&127)*.01f,((cfg>>14)&127)*.01f,cfg&64,song.master_q12*(1.f/4096));
 receive30();touch32();
 unsigned used=0;for(int i=0;i<POLY30;i++)used+=m30.slot[i].note>=0;
 if(used>m30.maxused)m30.maxused=used;
 for(unsigned i=0;i<n;i++){
  int f=i%STEP32;if(used>=3&&!f)group32(used);
  float x=sample30(used>=3,f)*ramp50(&trimSol50,target50);x=min31(1,max31(-1,x));
  if(abs31(x)>e30.peak)e30.peak=abs31(x);
  out[2*i]=out[2*i+1]=(int32_t)(x*32767.f+(x<0?-.5f:.5f));
 }
}
