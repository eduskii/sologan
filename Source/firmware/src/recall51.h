// SPDX-License-Identifier: GPL-3.0-only
static const char *name51(int i){
 if(i<16)return names44[i];
 if(!get44(i)->kind)return "Empty";
 if(ext51.u[i-16].name[0])return ext51.u[i-16].name;
 return get44(i)->kind==1?"Solina":"Logan";
}
static const Fx51 *patchFx51(int i){
 if(i<16)return factoryFx56+i;
 return ext51.u[i-16].valid?&ext51.u[i-16].fx:&dry51;
}
static void recall51(int i){
 apply44(get44(i));
 if(live51.local)effects51(patchFx51(i));
}
static void start51(void){
 live51=ext51.cfg;channel48=live51.ch;octave32=(int)live51.oct-2;
 unsigned i=live51.last?live51.index:0;
 if(!get44(i)->kind)i=0;
 apply44(factory44);apply44(factory44+8);
 pos44=i;wanted51=get44(i)->kind-1;last49[wanted51]=i;
 effects51(&live51.fx);recall51(i);
 if(wanted51)load39(1);else reset30();
}
static void snapshot51(Config51 *c){
 c->index=last49[active39];c->oct=octave32+2;
 if(!live51.local)capture51(&c->fx);
}
static unsigned temporary51;
static void resume51(void){
 static unsigned last,quiet;static Config51 prev;
 if(temporary51||locked44||!ext51.cfg.last||!live51.last||side44<0)return;
 if(voices31||tail46||stage39!=RUN39||page44||fm1_in.notes||request48||mi_r!=mi_w){quiet=fm1_ms;return;}
 if(fm1_ms-last<250)return;
 last=fm1_ms;
 Config51 c=ext51.cfg;snapshot51(&c);
 if(memcmp(&prev,&c,sizeof c)){prev=c;quiet=last;return;}
 if(!memcmp(&c,&ext51.cfg,sizeof c)||last-quiet<5000)return;
 if(log51==4096){
  next51=ext51;next51.cfg=c;
  store44(16,0);return;
 }
 unsigned off=BASE44+side44*4096+log51;
 Resume51 rec={EXT51,seq44,c,0},check;
 rec.crc=st_crc32(&rec,sizeof rec-4);
 uint8_t page[256];
 if(st_read(off,page,256)){locked44=1;return;}
 for(unsigned i=0;i<256;i++)if(page[i]!=255){locked44=1;return;}
 if(st_prog(off,&rec,sizeof rec)||st_read(off,&check,sizeof check)||memcmp(&rec,&check,sizeof rec)){
  locked44=1;return;
 }
 log51+=256;ext51.cfg=c;
}
static char draft51[11];
static int cursor51;
static const char abc51[]=" ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-./";
static void draftStart51(void){
 cursor51=0;memset(draft51,' ',10);draft51[10]=0;
 const char *s=ext51.u[pos44-16].name;
 for(int i=0;i<10&&s[i];i++)draft51[i]=s[i];
}
static void rename51(int dx,int dy){
 cursor51=(cursor51+dx%10+10)%10;
 if(!dy)return;
 int n=sizeof abc51-1,i=0;
 while(i<n&&abc51[i]!=draft51[cursor51])i++;
 draft51[cursor51]=abc51[(i+dy%n+n)%n];
}
static void nameRow51(uint16_t bg,uint16_t ink){
 cv_begin(220,22,bg);
 for(int i=0;i<10;i++){
  char ch[]={draft51[i],0};
  int x=10+i*20;
  if(i==cursor51){
   cv_rect(x,0,19,22,0);
   cv_text_in(x,1,19,&AF_M,ch,0xffff,0);
   // Solid white strokes, including the thin parts of the selected glyph.
   for(int r=1;r<21;r++)for(int k=x+1;k<x+18;k++){
    uint16_t *pixel=cv_px+r*220+k;
    *pixel=(swap16(*pixel)&0x07e0)>=0x0280?0xffff:0;
   }
   if(ch[0]==' ')cv_rect(x+4,18,11,2,0xffff);
  }else cv_text_in(x,1,19,&AF_M,ch,ink,bg);
 }
 cv_blit(10,122);
}
static void prepare51(int slot){
 next51=ext51;
 Slot51 *u=next51.u+slot;
 memcpy(u->name,draft51,11);
 for(int i=9;i>=0&&u->name[i]==' ';i--)u->name[i]=0;
 u->valid=1;capture51(&u->fx);
 if(!temporary51&&next51.cfg.last){snapshot51(&next51.cfg);next51.cfg.index=slot+16;}
}
