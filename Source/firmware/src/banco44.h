// SPDX-License-Identifier: GPL-3.0-only
// SOLOGAN v1. 0 empty, 1 Solina, 2 Logan. No pointers on flash.
typedef struct { uint8_t kind,mode,v[8],t[4],m[3]; } Patch44;
typedef struct { Patch44 p[16]; } Bank44;
_Static_assert(sizeof(Bank44)==272,"bank ABI");
// SOLOGAN 0.9.4. Keep U01..U16 order and exact integer controls.
static const Patch44 factory44[]={
 {1,18,{1,66,82,24,0,0,0,0},{0,0,0,0},{0,0,0}},
 {1,38,{1,0,29,42,0,0,0,0},{0,0,0,0},{0,0,0}},
 {2,3,{94,72,8,56,95,52,0,32},{12,53,18,62},{68,91,92}},
 {2,1,{56,72,8,56,95,52,0,0},{75,82,95,91},{68,91,92}},
 {1,38,{1,6,40,70,0,0,0,0},{0,0,0,0},{0,0,0}},
 {1,17,{1,50,55,65,0,0,0,0},{0,0,0,0},{0,0,0}},
 {2,1,{94,36,0,47,80,15,0,0},{8,47,15,57},{100,100,96}},
 {2,3,{72,80,21,32,88,65,0,0},{51,76,67,86},{100,88,95}},
 {2,4,{80,49,10,75,60,31,42,38},{0,8,0,10},{77,85,90}},
 {2,2,{0,0,0,77,22,24,45,60},{4,26,0,41},{66,78,100}},
 {1,56,{0,0,24,32,0,0,0,0},{0,0,0,0},{0,0,0}},
 {2,1,{100,0,0,87,39,0,43,38},{0,32,8,38},{47,95,100}},
 {2,0,{74,22,0,93,70,29,79,59},{0,66,6,70},{80,85,98}},
 {2,3,{72,80,21,32,88,65,0,0},{100,87,100,77},{0,88,95}},
 {2,2,{94,36,56,61,35,44,38,42},{8,47,15,57},{61,100,96}},
 {1,20,{1,0,55,68,0,0,0,0},{0,0,0,0},{0,0,0}}
};
static const char *names44[]={
 "Solaris", "Moon Dust", "Stardust", "Voyager",
 "Dark Matter", "Solar Wind", "Sputnik", "Nebula",
 "Cosmos", "Andromeda", "Pulsar", "Supernova",
 "Space Organ", "Telemetry", "Gravity", "Event Horizon"};
static Bank44 bank44,trial44;
static int side44=-1,locked44=1;
static unsigned seq44;
static unsigned BASE44;
#define MAGIC44 0x474F4C53u
#include "session51.h"
static const Fx51 factoryFx56[]={
 {{0,1},{{29,0,78,80},{23,52,34,16}}},
 {{1,1},{{32,0,78,80},{20,35,48,0}}},
 {{0,0},{{29,0,78,80},{28,56,48,25}}},
 {{0,1},{{29,0,78,80},{28,56,48,25}}},
 {{0,1},{{29,0,78,80},{28,56,48,25}}},
 {{1,0},{{29,0,59,56},{35,56,48,25}}},
 {{1,1},{{29,0,32,80},{21,56,48,25}}},
 {{0,0},{{29,0,78,80},{28,56,48,25}}},
 {{0,1},{{29,0,78,80},{9,34,29,0}}},
 {{0,1},{{29,0,78,80},{11,21,35,1}}},
 {{0,0},{{29,0,78,80},{28,56,48,25}}},
 {{0,0},{{29,0,78,80},{28,56,48,25}}},
 {{1,0},{{29,0,78,80},{28,56,48,25}}},
 {{0,0},{{29,0,78,80},{28,56,48,25}}},
 {{0,0},{{29,0,78,80},{28,56,48,25}}},
 {{0,0},{{29,0,78,80},{28,56,48,25}}}
};
_Static_assert(sizeof(factory44)==16*sizeof(Patch44)&&sizeof(factoryFx56)==16*sizeof(Fx51),"16 factory sounds");
static int valid44(const Patch44 *p){
 if(p->kind>2)return 0;
 if(p->kind==1&&(p->mode>63||(p->mode&12)==12||p->v[0]>1))return 0;
 if(p->kind==2&&p->mode>4)return 0;
 for(unsigned i=2;i<sizeof(*p);i++)if(((const uint8_t*)p)[i]>100)return 0;
 return 1;
}
// Refuse non-blank space unless we own a verified v1 sector.
// 0 erased, 1 verified, -1 foreign, damaged or unreadable.
static int read44(unsigned side,Bank44 *dst,unsigned *seq){
 unsigned off=BASE44+side*4096;
 st_hdr_t h;
 if(st_read(off,&h,sizeof h))return -1;
 if(h.magic==0xffffffffu){
  uint8_t page[256];
  for(unsigned j=0;j<4096;j+=256){
   if(st_read(off+j,page,256))return -1;
   for(int i=0;i<256;i++)if(page[i]!=255)return -1;
  }
  return 0;
 }
 if(h.magic!=MAGIC44||h.type!=1||h.slot!=side||h.len!=sizeof *dst||
    h.hcrc!=st_crc32(&h,28)||st_read(off+256,dst,sizeof *dst)||h.crc!=st_crc32(dst,sizeof *dst))return -1;
 for(int i=0;i<16;i++)if(!valid44(dst->p+i))return -1;
 if(!extra51(off,&h))return -1;
 *seq=h.seq;return 1;
}
// The old pair crosses BTIF. Read old SOLOGAN commits, never program either sector.
// Prefer XDATA0, then unused preset pairs in the application's main store.
static const unsigned pairs53[]={0x95000u,0x93000u,0xDE000u,0xDC000u};
static const char *areas53[]={"A","B","C","D"};
static int area53=-1;
static char chip53[]="Flash ID 000000";
static const char *why53=chip53;
static void chipId53(unsigned id){
 for(int i=0;i<6;i++)chip53[14-i]="0123456789ABCDEF"[(id>>(4*i))&15];
}
static const char *storage53(void){
 if(locked44)return why53;
 static char text[]="Memory A";
 text[7]=areas53[area53][0];return text;
}
static void boot44(void){
 int unused=-1,owner=-1,source=-1;
 for(int k=-1;k<4;k++){
  BASE44=k<0?0xE8000u:pairs53[k];
  int readable=1,used=0;
  for(unsigned i=0;i<2;i++){
   unsigned seq=0;int r=read44(i,&trial44,&seq);
   if(r<0)readable=0;
   if(r==1){
    used=1;
    if(side44<0||(int32_t)(seq-seq44)>0){
     bank44=trial44;side44=i;seq44=seq;ext51=test51;source=k;
    }
   }
  }
  if(k>=0&&readable){
   if(!used&&unused<0)unused=k;
   if(used&&source==k)owner=k;
  }
 }
 if(side44>=0){
  BASE44=source<0?0xE8000u:pairs53[source];
  locked44=0;scan51();
  if(locked44){why53="Journal error";return;}
 }
 area53=source>=0&&source==owner?owner:unused;
 locked44=1;
 if(area53<0){why53="No free pair";return;}
 BASE44=pairs53[area53];
 if(source!=area53){side44=-1;log51=journal54(&ext51);}
 locked44=0;why53="Write failed";
}
static int writeExtra54(unsigned off){
 const uint8_t *src=(const uint8_t*)&next51;
 unsigned len=size54(&next51);
 for(unsigned i=0;i<len;i+=256)
  if(st_prog(off+768+i,src+i,len-i<256?len-i:256))return 1;
 return 0;
}
static int commit54(unsigned slot,const Patch44 *p,const Bank44 *source){
 if(locked44||!flash_ok||area53<0||BASE44!=pairs53[area53]||slot>16||(slot<16&&!valid44(p)))return 0;
 unsigned to=side44==0,off=BASE44+4096*to,s=0;
 locked44=1;
 int r=read44(to,&trial44,&s);
 if(r<0||(r==1&&(side44<0||(int32_t)(s-seq44)>=0)))return 0;
 memcpy(&trial44,source,sizeof bank44);if(slot<16)trial44.p[slot]=*p;
 st_hdr_t h={MAGIC44,1,to,seq44+1,sizeof trial44,st_crc32(&trial44,sizeof trial44),{next51.backup?EXT54:EXT51,st_crc32(&next51,size54(&next51))},0};
 h.hcrc=st_crc32(&h,28);
 const uint8_t *b=(const uint8_t*)&trial44;
 if((r&&st_erase(off))||st_prog(off+256,b,256)||st_prog(off+512,b+256,sizeof trial44-256)||
    writeExtra54(off)||
    st_prog(off,&h,sizeof h)||read44(to,&trial44,&s)!=1||s!=h.seq||
    st_crc32(&trial44,sizeof trial44)!=h.crc||memcmp(&test51,&next51,sizeof next51))return 0;
 memcpy(&bank44,&trial44,sizeof bank44);side44=to;seq44=s;ext51=test51;log51=journal54(&ext51);locked44=0;return 1;
}
static int store44(unsigned slot,const Patch44 *p){return commit54(slot,p,&bank44);}
static const Patch44 *get44(int i){return i<16?factory44+i:bank44.p+i-16;}
static void patch44(Patch44 *p){
 memset(p,0,sizeof *p);p->kind=active39+1;
 if(active39){
  p->mode=mode35;
  for(int j=0;j<8;j++)p->v[j]=level35[j];
  for(int j=0;j<4;j++)p->t[j]=times35[j];
  for(int j=0;j<3;j++)p->m[j]=masters42[j];
 }else{
  p->mode=mask42;p->v[0]=wet42;p->v[1]=att42;p->v[2]=rel42;p->v[3]=bassLevel42;
 }
}
static void apply44(const Patch44 *p){
 if(p->kind==2){
  mode35=p->mode;env42=0;section42=1;lg_controls31=0;
  for(int j=0;j<8;j++)level35[j]=p->v[j];
  for(int j=0;j<4;j++)times35[j]=p->t[j];
  for(int j=0;j<3;j++){masters42[j]=p->m[j];gains42[j]=p->m[j]*.01f;}
 }else{
  mask42=p->mode;wet42=p->v[0];att42=p->v[1];rel42=p->v[2];bassLevel42=p->v[3];
  controls31=mask42|(wet42<<6)|(att42<<7)|(rel42<<14);
 }
}
enum { OFF44,BROWSE44,SAVE44,REPLACE44,DONE44,TOOLS54 };
static int page44,pos44,pending44=-1;
static const char *info44;
static int last49[2]={0,8};
static unsigned title49,titleAt49;
#include "recall51.h"
static void label49(void){
 const char *name=name51(last49[active39]);
 cv_begin(137,23,active39?0xc638:0x18c3);
 const aafont_t *face=text_w(&AF_M,name)<=133?&AF_M:&AF_S;
 cv_text(ink_in(face,name,137),(23-face->h)/2,face,name,active39?0x1082:0xff76);
 cv_blit(10,9);
}
// Skip empty U slots in either direction. A rapid turn queues the
// remaining detents until the ISR completes its short bank transition.
static int quick49(int delta,unsigned *wanted){
 static int steps;
 steps+=delta;
 if(!steps||stage39!=RUN39)return 0;
 int i=last49[active39],dir=steps<0?-1:1;
 while(steps){
  do{i=(i+dir+32)%32;}while(!get44(i)->kind);
  steps-=dir;
 }
 pos44=pending44=i;*wanted=get44(i)->kind-1;
 title49=1;titleAt49=fm1_ms;stage39=DOWN39;return 1;
}
static const char *detail44(const Patch44 *p){
 static const char *modes[]={"ACC.","O","SOLO","ORCH.","ORGAN"};
 
 if(!p->kind)return "Empty slot";
 if(p->kind==2)return modes[p->mode];
 static char regs[24];
 const char *labels[]={"VA ","VN ","HN ","TR ","CE ","CB "};
 unsigned n=0;
 for(unsigned i=0;i<6;i++)if(p->mode&(1u<<i)){
  for(int j=0;j<3;j++)regs[n++]=labels[i][j];
 }
 regs[n++]=p->v[0]?'+':'-';regs[n++]='M';regs[n++]='O';regs[n++]='D';regs[n]=0;
 return regs;
}
static void screen44(void){
 const Patch44 *p=get44(pos44);
 int save=page44==SAVE44||page44==REPLACE44;
 unsigned n=pos44%16+1;
 char code[]={pos44<16?'F':'U','0'+n/10,'0'+n%10,0};
 uint16_t cream=active39?0xbdf8:0x18c3,ink=active39?0x1082:0xff76,accent=page44==REPLACE44?0xfb05:pos44<16?0xfdc4:0x3655;
 for(int i=0;i<10;i++){
  lcd_sync();top42=24*i;stamp42((active39?T42_l0:T42_s0)+i);
  if(i<2){if(active39)logan42();else solina42();}
  else{
   rect42(7,51,226,183,INK42);rect42(9,53,222,179,active39?0xb8bcc0:0x181818);
   rect42(9,53,222,32,accent==0xfb05?0xff602c:pos44<16?0xffba22:0x36c8a8);
   rect42(9,164,222,2,INK42);
  }
  lcd_blit(0,top42,240,24,band42);
 }
 lcd_sync();
 draw_text_line(10,58,220,&AF_M,page44==REPLACE44?"OVERWRITE?":save?(active39?"SAVE LOGAN":"SAVE SOLINA"):pos44<8?"A  /  SOLAR SYSTEM":pos44<16?"B  /  DEEP SPACE":"USER",0x1082,accent,1);
 draw_text_line(10,89,220,&AF_L,code,ink,cream,1);
 if(page44==SAVE44)nameRow51(cream,ink);else draw_text_line(10,124,220,&AF_M,name51(pos44),ink,cream,1);
 draw_text_line(10,146,220,&AF_S,info44?info44:page44==SAVE44?(locked44?storage53():"K1 POSITION    K2 LETTER"):pos44<16?(p->kind==1?"SOLINA":"LOGAN"):detail44(p),ink,cream,1);
 draw_text_line(10,172,220,&AF_S,save?"Turn SEL   Slot    SAVE   Confirm":"Turn SEL   Browse    PLAY   Load",ink,cream,1);
 draw_text_line(10,201,220,&AF_S,save?"Press SEL   Cancel":"SAVE  Store    EDIT  Tools    SEL  Exit",ink,cream,1);
}
#include "memory54.h"
static void menu44(unsigned press,int delta,unsigned *wanted,int dx,int dy){
 if(page44==TOOLS54||((page44==BROWSE44||page44==DONE44)&&(press&(1u<<panel.btn[B_EDIT])))){
  tools54(press,delta);return;
 }
 int save=press&(1u<<panel.btn[B_SAVE]),play=press&(1u<<panel.btn[B_PLAY]);
 if((press&(1u<<panel.btn[B_SEL]))||(page44&&(press&(1u<<panel.btn[B_HOME])))){
  if(page44){page44=0;repaint31=1;return;}
  page44=BROWSE44;info44=0;
 }else if(delta){
  if(page44==REPLACE44)page44=SAVE44;
  if(page44==DONE44)page44=BROWSE44;
  int count=page44==SAVE44?16:32;
  pos44=32-count+(pos44+delta%count+count)%count;info44=0;if(page44==SAVE44)draftStart51();
 }else if(page44==SAVE44&&(dx||dy)){rename51(dx,dy);info44=0;
 }else if(save){
  info44=0;
  if(!page44||page44==BROWSE44||page44==DONE44){
   if(!page44)pos44=last49[active39];
   if(pos44<16){pos44=16;while(pos44<31&&get44(pos44)->kind)pos44++;}
   page44=SAVE44;draftStart51();
  }else if(locked44)info44=storage53();
  else if(page44==SAVE44&&get44(pos44)->kind)page44=REPLACE44;
  else if(voices31||tail46)info44="Wait for silence";
  else{
   Patch44 p;unsigned flags48=irq_save();patch44(&p);prepare51(pos44-16);irq_restore(flags48);
   if(store44(pos44-16,&p)){if(last49[!active39]==pos44)last49[!active39]=active39?0:8;last49[active39]=pos44;info44="Saved";page44=DONE44;}
   else info44="Write failed";
  }
 }else if(play&&page44!=SAVE44&&page44!=REPLACE44){
  if(!get44(pos44)->kind)info44="Empty slot";
  else{
   pending44=pos44;*wanted=get44(pos44)->kind-1;
   page44=0;stage39=DOWN39;return;
  }
 }else if(!repaint31)return;
 screen44();repaint31=0;
}
