// SPDX-License-Identifier: GPL-3.0-only
// V1 patch bytes stay at +256. The commit header also authenticates
// the optional extension at +768. Each resume record has its own page.
#define EXT51 0x31584C53u
typedef struct {uint8_t on[2],k[2][4];} Fx51;
typedef struct {uint8_t ch,last,local,confirm,oct,index; Fx51 fx;} Config51;
typedef struct {char name[11];uint8_t valid; Fx51 fx;} Slot51;
// Keep the 0.9.2 layout until the first explicit backup.
#define EXT54 0x32584C53u
typedef struct {Config51 cfg; Slot51 u[16]; Bank44 copy; Slot51 names[16]; uint8_t backup;} Extra51;
static unsigned size54(const Extra51 *p){return p->backup?sizeof *p:368;}
static unsigned journal54(const Extra51 *p){return p->backup?1792:1280;}
static int valid44(const Patch44 *p);
_Static_assert(sizeof(Extra51)==993,"extension ABI");
static const Fx51 dry51={{0,0},{{29,0,78,80},{28,56,48,25}}};
static Extra51 ext51,test51,next51;
static Config51 live51,edit51;
static unsigned wanted51,log51;
static void capture51(Fx51 *f){
 for(int i=0;i<2;i++){
  f->on[i]=on46[i];
  for(int j=0;j<4;j++)f->k[i][j]=param46[i][j];
 }
}
static void effects51(const Fx51 *f){
 for(int i=0;i<2;i++){
  on46[i]=f->on[i];
  for(int j=0;j<4;j++)param46[i][j]=f->k[i][j];
 }
}
static int validFx51(const Fx51 *f){
 for(int i=0;i<2;i++){
  if(f->on[i]>1)return 0;
  for(int j=0;j<4;j++)if(f->k[i][j]>100)return 0;
 }
 return 1;
}
static int validConfig51(const Config51 *c){
 return c->ch<=16&&c->last<2&&c->local<2&&c->confirm<2&&c->oct<4&&c->index<32&&validFx51(&c->fx);
}
static int extra51(unsigned off,const st_hdr_t *h){
 memset(&test51,0,sizeof test51);
 if(!h->rsv[0]&&!h->rsv[1]){
  test51.cfg.local=1;test51.cfg.oct=2;test51.cfg.fx=dry51;return 1;
 }
 int backup=h->rsv[0]==EXT54;
 unsigned len=backup?sizeof test51:368;
 if((!backup&&h->rsv[0]!=EXT51)||st_read(off+768,&test51,len)||
    st_crc32(&test51,len)!=h->rsv[1]||test51.backup!=backup||!validConfig51(&test51.cfg))return 0;
 for(int i=0;i<(backup?32:16);i++){
  if(i>=16&&!valid44(&test51.copy.p[i-16]))return 0;
  Slot51 *u=i<16?test51.u+i:test51.names+i-16;
  if(u->valid>1||u->name[10]||!validFx51(&u->fx))return 0;
  for(int j=0;j<10;j++)if(u->name[j]&&(u->name[j]<32||u->name[j]>90))return 0;
 }
 return 1;
}
typedef struct {uint32_t magic,seq;Config51 cfg;uint32_t crc;} Resume51;
static void scan51(void){
 log51=journal54(&ext51);
 if(side44<0||!ext51.cfg.last)return;
 while(log51<4096){
  Resume51 rec;
  if(st_read(BASE44+4096*side44+log51,&rec,sizeof rec)){locked44=1;return;}
  if(rec.magic==0xffffffffu)return;
  if(rec.magic!=EXT51||rec.seq!=seq44||!validConfig51(&rec.cfg)||
     rec.crc!=st_crc32(&rec,sizeof rec-4)){locked44=1;return;}
  ext51.cfg=rec.cfg;log51+=256;
 }
}
