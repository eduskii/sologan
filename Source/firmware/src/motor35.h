// SPDX-License-Identifier: GPL-3.0-only
// SOLOGAN Logan 02. FS nominal 44100, fase Q32 con residuo Q16.


typedef struct {int note; float env;} voice35;
typedef struct {
 voice35 slot[12];unsigned held[49],serial,count;
 int low;uint32_t ph[14],frac[14],w,age;
 float bus[24],level[8],fade[5],ring[256],z[5][2],gain,rise;
 unsigned overflow,packets,steals,recalls;
} state35;
static state35 lg_m30;
static volatile unsigned lg_controls31;
static volatile unsigned level35[8]={0,100,0,0,100,0,0,0},times35[4]={0,30,0,30},mode35;
static int find35(int k){
 for(int i=0;i<12;i++)if(lg_m30.slot[i].note==k)return i;
 return -1;
}
static void lg_key30(int n,int on){
 int k=n-36;if(k<0||k>=49||!!lg_m30.held[k]==!!on)return;
 int i=find35(k);
 if(on){
  lg_m30.held[k]=++lg_m30.serial;lg_m30.count++;
  if(i<0){
   int oldest=0,best=-1;float min=2;
   for(int j=0;j<12;j++){
    int q=lg_m30.slot[j].note;
    if(q<0){best=j;break;}
    if(!lg_m30.held[q]&&lg_m30.slot[j].env<min){best=j;min=lg_m30.slot[j].env;}
    if(lg_m30.held[q]<lg_m30.held[lg_m30.slot[oldest].note])oldest=j;
   }
   if(best<0){best=oldest;lg_m30.steals++;}
   lg_m30.slot[best]=(voice35){k,0};
  }
 }else{
  lg_m30.held[k]=0;lg_m30.count--;
  if(i>=0&&lg_m30.count>=12){
   int r=-1;
   for(int j=0;j<49;j++)if(lg_m30.held[j]&&(r<0||lg_m30.held[j]>lg_m30.held[r])&&find35(j)<0)r=j;
   if(r>=0){lg_m30.slot[i]=(voice35){r,0};lg_m30.recalls++;}
  }
 }
 if(k<24){
  int lo=-1;for(int j=0;j<24;j++)if(lg_m30.held[j]){lo=j;break;}
  if(lo>=0&&lg_m30.low<0){lg_m30.age=0;lg_m30.rise=1;}
  lg_m30.low=lo;
 }
}
// Touch and external MIDI may own the same pitch. Keep the note assigned
// on key-down until that physical key is released, even after OCT changes.

static unsigned lg_prev32;
static unsigned char lg_local32[27];
static unsigned lg_owners32[49];
static void lg_source32(int n,int on,unsigned bit){
 gate46(lg_owners32,lg_key30,n,on,bit);
}
static void lg_touch32(void){
 unsigned cur=fm1_in.notes&0x7ffffffu,change=cur^lg_prev32;
 lg_prev32=cur;
 if(!change||kb_boot_hold)return;
 int base=53+12*octave32;
 for(int pass=0;pass<2;pass++)for(int k=0;k<27;k++)if((change&(1u<<k))&&!!(cur&(1u<<k))==pass){
  if(cur&(1u<<k)){
   lg_local32[k]=base+k;
   lg_source32(lg_local32[k],1,2u<<k);
  }else{
   lg_source32(lg_local32[k],0,2u<<k);
   lg_local32[k]=0;
  }
 }
}
static void lg_panic30(void){
 reset46();resetMidi48();
 lg_prev32=fm1_in.notes&0x7ffffffu;
 memset(lg_local32,0,sizeof lg_local32);memset(lg_owners32,0,sizeof lg_owners32);
 for(int i=0;i<12;i++)lg_m30.slot[i]=(voice35){-1,0};
 memset(lg_m30.held,0,sizeof lg_m30.held);memset(lg_m30.bus,0,sizeof lg_m30.bus);
 memset(lg_m30.ring,0,sizeof lg_m30.ring);memset(lg_m30.z,0,sizeof lg_m30.z);
 lg_m30.count=0;lg_m30.low=-1;
}
static void lg_reset30(void){
 trimLog50=0;
 decode39();memset(&lg_m30,0,sizeof lg_m30);
 memcpy(lg_m30.ph,starts35,sizeof starts35);lg_panic30();
 lg_m30.level[1]=lg_m30.level[4]=lg_m30.fade[0]=1;
}
static void lg_receive30(void){
 input48(lg_owners32,lg_key30,lg_panic30,&lg_m30.packets);
}
static inline float sin35(uint32_t p){
 unsigned j=p>>21;
 return sine35[j]+(sine35[j+1]-sine35[j])*((p&2097151u)*(1.f/2097152));
}
static inline __attribute__((always_inline)) float osc35(unsigned id,uint32_t p){
 uint32_t x=(p>>11)*desc35[id].n;
 const int16_t *q=waves35+desc35[id].off+(x>>21);
 return (q[0]+(q[1]-q[0])*((x&2097151u)*(1.f/2097152)))*desc35[id].scale;
}
static inline float delay35(float ms){
 float x=256+lg_m30.w-ms*44.1f;int i=(int)x;
 float t=x-i,*b=lg_m30.ring,a=b[(i-1)&255],c=b[i&255],d=b[(i+1)&255],e=b[(i+2)&255];
 return c+.5f*t*(d-a+t*(2*a-5*c+4*d-e+t*(3*(c-d)+e-a)));
}
static float ensemble35(float sum,float *f){
 float z=0;
 uint32_t slow=lg_m30.ph[12],fast=lg_m30.ph[13];
 lg_m30.ring[lg_m30.w]=sum;
 if(f[2]>1e-5f){
  // P10/P22. Angles relative to cosine phase of the two measured components.
  uint32_t a=slow-0x40000000u,b=fast-0x40000000u;
  float ms=3+.822f*sin35(slow)+.295f*sin35(fast)
    +.0458f*sin35(2*a+0xdc95e078u)
    +.0255f*sin35(a+b+0xc62d2b32u)+.025f*sin35(b-a+0xc96f9958u)
    +.008f*sin35(3*a+0x9e1e2c8bu)+.0062f*sin35(2*b+0xec116bacu);
  z+=f[2]*.74f*delay35(ms);
 }
 float fastGain=1.19f*f[1]+1.225f*f[3],organ=1.19f*f[4];
 if(fastGain+organ>1e-5f)for(int j=0;j<3;j++){
  uint32_t off=offsets35[2+j];
  float dt=3+(j?tap35[j-1]:0)+tap35[4]*sin35(slow+off);
  float weight=(j?tap35[j+1]:1)/(1+tap35[2]+tap35[3]);
  if(fastGain>1e-5f)z+=weight*fastGain*delay35(dt+tap35[5]*sin35(fast+off));
  if(organ>1e-5f)z+=weight*organ*delay35(dt);
 }
 lg_m30.w=(lg_m30.w+1)&255;z*=PRE35;
 for(int i=0;i<5;i++){
  const float *b=flt35[i];float *s=lg_m30.z[i];
  float y=b[0]*z+s[0];s[0]=b[1]*z-b[3]*y+s[1];s[1]=b[2]*z-b[4]*y;z=y;
 }
 return z+f[0]*sum;
}
static inline float curve35(int j,int i,int q,float t,int c){
 float a=curves35[j][i][c];return a+t*(curves35[j][q][c]-a);
}
// Fixed CTL block. Advance all phase residues once per block for the keys.
_Static_assert(CTL==32,"Logan block size");
static volatile unsigned masters42[3]={100,100,100};
static float gains42[3]={1,1,1},frames42[3][CTL];
static float mix35[CTL],levels35[CTL][8],fades35[CTL][5];
static void bassline35(unsigned n){
 float hit[CTL],bass[CTL],rise[CTL];
 for(unsigned u=0;u<n;u++){
 float *l=levels35[u],o=fades35[u][3];
 float x=(lg_m30.age+u)*(10.18f/44100)-.043f*10.18f;
 if(x<0)x=0;
 int i=(int)x;
 hit[u]=(l[6]*(1+.18f*o))*(i>=13?0:1.36f*(hit35[i]+(x-i)*(hit35[i+1]-hit35[i])));
 bass[u]=l[7]; // Full Bass fader range in every mode, including ORCH.
 rise[u]=1+.028f*lg_m30.rise;
 lg_m30.rise*=.999905522f;
 }
 float x=(lg_m30.age+15.5f)*(40.f/44100)-2;
 int i;

if(x<0)x=0;if(x>72)x=72;
 i=(int)x;int q=i<72?i+1:i;float t=x-i;
 for(int k=0;k<24;k++){
  float g=lg_m30.bus[k];if(g<1e-5f&&lg_m30.low!=k)continue;

  uint32_t p=lg_m30.ph[k%12],step=steps35[k%12];
  float target=lg_m30.low==k,rate=lg_m30.low<0?.0016289565f:.009049758f;
   int j=k<12?0:k<22?1:2;
   float d=j==0?k*(1.f/12):j==1?(k-12)*.1f:k-22;
   float a=curve35(j,i,q,t,0),b=curve35(j,i,q,t,1);
   a+=d*(curve35(j+1,i,q,t,0)-a);b+=d*(curve35(j+1,i,q,t,1)-b);

  a*=bass35[k];b*=bass35[k];
  for(unsigned u=0;u<n;u++){
   p+=step;uint32_t r=p<<(k/12);
   g+=(target-g)*rate;
   float v=hit[u]*osc35(147+k,r);
   if(bass[u]>1e-6f)v+=bass[u]*(rise[u]*osc35(171+k,r)+a*sin35(r)+b*sin35(r+0x40000000u));
   mix35[u]+=(g*frames42[0][u])*v;
  }
  lg_m30.bus[k]=g;
 }
 if(lg_m30.age<441000)lg_m30.age+=n;
}
static void lg_solo_mix30(int32_t *out,uint32_t n){
 if(lg_controls31>>31){mi_r=mi_w;lg_panic30();lg_controls31=0;}
 lg_receive30();lg_touch32();
 float goal[8],up[2],dn[2],*l=lg_m30.level;
 for(int j=0;j<8;j++)goal[j]=level35[j]*.01f;
 for(int j=0;j<2;j++){up[j]=up35[j][times35[j*2]];dn[j]=down35[j][times35[j*2+1]];}
 int mode=mode35;float vol=song.master_q12*(1.6f/4096);
 const float sm=.00452487914f;
 for(int k=0;k<3;k++){
  float target=masters42[k]*.01f,a=gains42[k];
  for(unsigned u=0;u<n;u++){a+=sm*(target-a);frames42[k][u]=a;}
  gains42[k]=a;
 }
 for(unsigned i=0;i<n;i++){
  mix35[i]=0;
  for(int j=0;j<8;j++)levels35[i][j]=(l[j]+=sm*(goal[j]-l[j]));
  for(int j=0;j<5;j++)fades35[i][j]=(lg_m30.fade[j]+=sm*((j==mode?1:0)-lg_m30.fade[j]));
 }
 bassline35(n);
 for(int j=0;j<12;j++){
  voice35 *v=lg_m30.slot+j;int k=v->note;if(k<0)continue;
  int side=k>=24,h=3*side;
  uint32_t phase=lg_m30.ph[k%12],step=steps35[k%12];
  unsigned held=lg_m30.held[k];
  float env=v->env;
  for(unsigned i=0;i<n;i++){
   float *l=levels35[i],o=fades35[i][3];
   if(held)env+=up[side]*(1-env);
   else {env*=dn[side];if(env<1e-5f){v->note=-1;break;}}
   phase+=step;
   uint32_t p=phase<<(1+k/12),mp=2*p+offsets35[0];
   float dry=(l[h]>1e-6f||o>1e-6f)?osc35(k,p):0;
   float normal=dry*l[h];
   if(l[h+1]>1e-6f){
    float mid=osc35(49+k,mp);
    if(side&&env<.9f)mid+=(mid-va35[k]*sin35(mp))*(.9f-env)*.074f;
    normal+=mid*l[h+1];
   }
   if(l[h+2]>1e-6f)normal+=osc35(98+k,4*p+offsets35[1])*l[h+2];
   float section=o>1e-6f?osc35(195+k,p)+.09f*(normal-dry):0;
   mix35[i]+=(env*frames42[1+side][i])*(normal*(1-o)+o*section);

  }
  v->env=env;
 }
 for(int j=0;j<12;j++){
  uint32_t r=lg_m30.frac[j]+n*rem35[j];
  lg_m30.ph[j]+=steps35[j]*n+(r>>16);lg_m30.frac[j]=r&65535;
 }
 for(unsigned i=0;i<n;i++){
  for(int j=12;j<14;j++){
   uint32_t r=lg_m30.frac[j]+rem35[j];
   lg_m30.ph[j]+=steps35[j]+(r>>16);lg_m30.frac[j]=r&65535;
  }
  lg_m30.gain+=sm*(vol-lg_m30.gain);
  float y=ensemble35(mix35[i],fades35[i])*lg_m30.gain*ramp50(&trimLog50,log50[mode]);
  if(y>.98f)y=.98f;if(y<-.98f)y=-.98f;
  out[2*i]=out[2*i+1]=(int32_t)(y*32767+(y<0?-.5f:.5f));
 }
}
