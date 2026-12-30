// SPDX-License-Identifier: GPL-3.0-only
// SOLOGAN LCD. The DMA reads one band until lcd_sync().
#include "tiles42.h"
static uint16_t band42[240*24];
static int top42;
static unsigned section42=1,env42;
static volatile unsigned mask42=3,wet42=1,att42,rel42=45;
static void tile42(int id,int x,int y){
 int w=tiles42[id].w,h=tiles42[id].h;
 if(y+h<=top42||y>=top42+24)return;
 const unsigned char *p=pixels42+tiles42[id].off;
 int left=0;
 uint16_t col=0;
 int end=h<top42+24-y?h:top42+24-y;
 for(int r=0;r<end;r++){
  int j=0,k=(y+r-top42)*240+x;
  while(j<w){
   if(!left){
    unsigned v=*p++;
    if(v<128){left=1;col=palette42[v];}
    else{left=v-127;col=palette42[*p++];}
   }
   int n=left<w-j?left:w-j;
   if(y+r>=top42)for(int a=0;a<n;a++)band42[k+j+a]=col;
   j+=n;left-=n;
  }
 }
}
static void stamp42(int id){tile42(id,tiles42[id].x,tiles42[id].y);}
static void rect42(int x,int y,int w,int h,uint32_t rgb){
 int a=y>top42?y:top42,b=y+h<top42+24?y+h:top42+24;
 unsigned c=((rgb>>8)&0xf800)|((rgb>>5)&0x7e0)|((rgb>>3)&31);
 c=(c>>8)|(c<<8);
 for(int j=a;j<b;j++)for(int i=0;i<w;i++)band42[(j-top42)*240+x+i]=(uint16_t)c;
}
static void value42(int x,int y,unsigned v,int big){
 int w=big?12:10,id=big?T42_lg0:T42_sm0;
 int len=v==100?3:v>=10?2:1;
 x+=w*len/2;
 while(len--){x-=w;tile42(id+v%10,x,y);v/=10;}
}
#define INK42 0x171410u
static const unsigned hues42[]={0xffce14,0xe42933,0x096eca};
static void badge47(void){
 if(top42!=24)return;
 unsigned state=hold46+2*on46[0]+4*on46[1];
 if(state)stamp42((active39?T42_statusL1:T42_statusS1)+state-1);
}
static void solina42(void){
 badge47();
 stamp42(wet42?T42_mod1:T42_mod0);
 for(int j=0;j<6;j++)stamp42(((mask42>>j)&1?T42_key1:T42_key0)+j);
 for(int j=0;j<3;j++){
  int y=169+j*25;
  unsigned v=j==0?att42:j==1?rel42:bassLevel42;
  int x=111+(v*4+2)/5;
  rect42(x-6,y-10,13,20,INK42);
  rect42(x-5,y-9,11,18,0xbf2032);
  rect42(x-5,y-9,2,18,0xe74252);
  rect42(x+4,y-9,2,18,0x90162a);
  rect42(x,y-8,1,16,INK42);
  value42(213,y-10,v,0);
 }
}
static void curve42(int side){
 if(top42>146||top42+24<=82)return;
 int x=18+111*side,w=x+52,a=5+(times35[side*2]*34+50)/100,r=5+(times35[side*2+1]*34+50)/100;
 int l=x,b=w+r;
 for(int t=0;t<=59;t++){
  int y=144-t;
  int u=x+(a*(t*12+88*t*t/59)+2950)/5900;
  int v=w+(r*((59-t)*18+82*(59-t)*(59-t)/59)+2950)/5900;
  rect42(u,y,v-u,1,side?0x5099d9:0xef6c72);
  rect42(l-1,y,u-l+3,2,INK42);rect42(v-1,y,b-v+3,2,INK42);
  l=u;b=v;
 }
 rect42(x+a,84,w-x-a,3,INK42);
 rect42(x+a-2,83,5,5,INK42);rect42(w-2,83,5,5,INK42);
}
static unsigned base42(void){return section42==0?6:section42==1?0:3;}
static void logan42(void){
 badge47();
 static const int xs[]={22,49,77,104,131,159,186,213};
 stamp42(T42_mode0+mode35);
 if(env42){
  for(int j=0;j<5;j++)stamp42(T42_graph0+j);
  curve42(0);curve42(1);
  stamp42(T42_foot3);
 }else{
  stamp42(T42_tab0+2*section42);
  stamp42(T42_foot0+2*section42);
  for(unsigned i=0;i<8;i++){
   unsigned g=i<2?0:i<5?1:2;
   int x=xs[i],y=146-(int)((level35[(i+6)%8]*3+2)/5);
   rect42(x-11,y-7,22,15,INK42);
   rect42(x-10,y-6,20,12,hues42[g]);
   rect42(x-10,y-6,20,2,g==0?0xffda73:g==1?0xff8083:0x509ce0);
   rect42(x-10,y+3,20,3,g==0?0xb78015:g==1?0xa51023:0x05427c);
   rect42(x-9,y-1,18,2,INK42);
  }
 }
 for(unsigned i=0;i<4;i++){
  int x=37+(111*i+1)/2;
  if(!env42&&!section42&&i==2){rect42(x-5,208,10,2,INK42);continue;}
  unsigned v=env42?times35[i]:i==3?masters42[section42]:level35[base42()+i];
  value42(x,200,v,1);
 }
}

static void paint42(unsigned dirty){
 for(int i=0;i<10;i++)if(dirty&(1u<<i)){
  lcd_sync();top42=24*i;
  stamp42((active39?T42_l0:T42_s0)+i);
  if(active39)logan42();else solina42();
  lcd_blit(0,top42,240,24,band42);
 }

}
#include "banco44.h"
#include "panel46.h"
#include "control48.h"
static void display31(void){
 static unsigned old,last,octPending,changed,diag,saveFx56;
 static const char *octLabel[]={"OCT -2","OCT -1","OCT 0","OCT +1"};
 unsigned b=fm1_in.buttons,press=b&~old,oct=b&3u;old=b;
 int algo=panel_enc(EN_ALGO);
 if(algo&&title49){title49=0;repaint31=1;}
 if(algo&&!midiPage48&&!page44&&pending44<0){wanted51=algo>0;changed=fm1_ms;}
 if(stage39==LOAD39){
  if(pending44>=0){last49[wanted51]=pending44;recall51(pending44);pending44=-1;}
  load39(wanted51);repaint31=1;}
 if(program48(&wanted51)){title49=saveFx56=0;return;}
 if(stage39==RUN39&&wanted51!=active39&&fm1_ms-changed>=75)stage39=DOWN39;
 if(oct)octPending|=oct;
 else if(octPending){
  if(octPending==1&&octave32>-2)octave32--;
  if(octPending==2&&octave32<1)octave32++;
  octPending=0;repaint31=1;
 }
 int d[NE]={0};
 for(int j=0;j<NE;j++)if(j!=EN_ALGO)d[j]=panel_enc(j);
 // HOME backs out of an editor. On the playing panel it silences both notes and tails.
 unsigned back52=page44||midiPage48||rack46||(active39&&env42&&!diag);
 unsigned panic=!back52&&(press&(1u<<panel.btn[B_HOME]));
 if(pending44>=0||request48)return;
 static unsigned shown48;
 if(dirty48&&fm1_ms-shown48>=80){
  unsigned flags=irq_save(),d48=dirty48;dirty48=0;irq_restore(flags);
  shown48=fm1_ms;
  if(!diag&&!page44&&!midiPage48){
   if(rack46)rows49|=(d48>>(1+4*unit46))&15u;
   if(d48&1){if(rack46)rows49|=16;else repaint31=1;}
  }
 }
 if(title49&&(press||diag||rack46||page44||midiPage48||fm1_ms-titleAt49>=1100)){
  title49=0;repaint31=1;
 }
 static unsigned armed52,start52;
 if(!diag&&channelMenu48(press,d,panic)){armed52=0;return;}
 // REC is a tap on release. Long press is consumed before HOLD can fire.
 unsigned rec=1u<<panel.btn[B_REC];
 if(page44||panic)armed52=0;
 else if(press&rec){
  if(diag){diag=0;repaint31=1;armed52=0;}
  else{armed52=1;start52=fm1_ms;}
 }
 if(armed52){
  if(fm1_ms-start52>=800u){
   armed52=0;
   if(!rack46){diag=1;repaint31=1;}
  }else if(!(b&rec)){
   armed52=0;hold46^=1;repaint31=1;
  }
 }

 if(rack46&&(press&(1u<<panel.btn[B_SAVE]))&&stage39==RUN39){
  rack46=0;saveFx56=1;armed52=0;wanted51=active39;
  menu44(1u<<panel.btn[B_SAVE],0,&wanted51,0,0);
  return;
 }
 unsigned wasRack=rack46;
 unsigned fx=gesture46(b,press,diag,d,panic);
 if(rack46||wasRack)return;
 static unsigned sel51,at51;
 unsigned key51=1u<<panel.btn[B_SEL];
 if(!(b&key51)||page44!=BROWSE44)sel51=0;
 if(!diag&&!page44&&stage39==RUN39){
  if(press&key51){sel51=1;at51=fm1_ms;}
  else if(live51.confirm&&d[EN_PRESET]){
   pos44=last49[active39];page44=BROWSE44;info44=0;repaint31=1;
  }
 }
 if(sel51&&fm1_ms-at51>=800&&page44==BROWSE44&&stage39==RUN39){
  page44=sel51=0;pending44=pos44=last49[active39];wanted51=active39;
  title49=1;titleAt49=fm1_ms;stage39=DOWN39;return;
 }
 if(page44||(!diag&&(press&(key51|(1u<<panel.btn[B_SAVE])))&&stage39==RUN39)){
  wanted51=active39;
  menu44(press,d[EN_SELECT]+d[EN_PRESET],&wanted51,d[EN_K1],d[EN_K2]);
  if(saveFx56){
   if(!page44){if(pending44<0)rack46=1;repaint31=1;saveFx56=0;}
   else if(page44!=SAVE44&&page44!=REPLACE44&&page44!=DONE44)saveFx56=0;
  }
  return;
 }
 if(panic)resetMeter31=1;
 unsigned dirty=0;
 if(!diag&&!panic&&!wasRack&&quick49(d[EN_PRESET],&wanted51))return;
 if(active39){
  if(!diag&&(press&(1u<<panel.btn[B_ENV]))){env42^=1;dirty|=0x3fc;}
  if(!diag&&(press&(1u<<panel.btn[B_HOME]))){env42=0;dirty|=0x3fc;}
  if(fx){
   mode35=((int)mode35+1)%5;dirty|=3;
  }
  if(!env42&&d[EN_SELECT]){
   section42=((int)section42+d[EN_SELECT]%3+3)%3;dirty|=0x38c;
  }
  for(unsigned j=0;j<4;j++)if(d[EN_K1+j]){
   if(!env42&&!section42&&j==2)continue;
   volatile unsigned *v=env42?times35+j:j==3?masters42+section42:level35+base42()+j;
   *v=trim39(*v,d[EN_K1+j]);
   dirty|=0x300;
   if(env42||j<3)dirty|=0x78;
  }
  if(panic)lg_controls31=1u<<31;
 }else{
  // Patch/MIDI bits are column-major. Physical rows: ENV LFO EDIT / ARP SEQ PLAY.
  static const uint8_t tabs52[6]={B_ENV,B_ARP,B_LFO,B_SEQ,B_EDIT,B_PLAY};
  for(unsigned i=0;!diag&&i<6;i++)if(press&(1u<<panel.btn[tabs52[i]])){
   mask42^=1u<<i;
   if(i==2&&(mask42&4))mask42&=~8u;
   if(i==3&&(mask42&8))mask42&=~4u;
   dirty|=0x38;
  }
  if(fx){wet42^=1;dirty|=3;}
  if(d[EN_K1]||d[EN_K2]||d[EN_K3]){
   att42=trim39(att42,d[EN_K1]);rel42=trim39(rel42,d[EN_K2]);
   bassLevel42=trim39(bassLevel42,d[EN_K3]);dirty|=0x3c0;
  }
  if(dirty||panic)controls31=mask42|(wet42<<6)|(att42<<7)|(rel42<<14)|((panic?1u:0u)<<31);
 }
 if(diag){
  if(!repaint31&&fm1_ms-last<200)return;
  last=fm1_ms;
  if(repaint31){
   lcd_fill(0,0,240,240,T_BG);
   draw_text_line(0,12,240,&AF_M,active39?"LOGAN   1.0.2":"SOLINA   1.0.2",T_THEME,T_BG,1);
   draw_text_line(0,47,240,&AF_S,octLabel[octave32+2],T_THEME,T_BG,1);
   draw_text_line(0,205,240,&AF_S,"HOME  RESET     REC  BACK",T_THEME,T_BG,1);
  }
  field31(0,158,240,"CUT ",cuts43);
  field31(0,83,120,"VOX ",voices31);field31(120,83,120,"CPU % ",(felucca_dbg.cpu_q8*100+128)>>8);
  field31(0,124,120,"US ",peak31);field31(120,124,120,"LATE ",felucca_dbg.late);
 }else if(dirty||repaint31){
  paint42(repaint31?1023:dirty);

  if(title49)label49();
 }
 repaint31=0;
}
