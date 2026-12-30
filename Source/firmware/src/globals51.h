// SPDX-License-Identifier: GPL-3.0-only
static unsigned midiPage48;
static const char *notice51;
static void channelPage48(void){
 uint16_t bg=active39?0xbdf8:0x18c3,ink=active39?0x1082:0xff76,bar=active39?0x13ba:0xc925;
 char num[]={'0'+edit51.ch/10,'0'+edit51.ch%10,0};
 static const char *labels[]={"SEL   MIDI IN","K1    Startup","K2    FX mode","K3    Recall","K4    Octave"};
 static const char *oct[]={"-2","-1","0","+1"};
 const char *values[]={edit51.ch?num:"OMNI",edit51.last?"Last":"Solaris",edit51.local?"Preset":"Global",edit51.confirm?"Confirm":"Direct",oct[edit51.oct]};
 paint42(3);lcd_sync();
 lcd_fill(0,48,240,192,0);
 lcd_fill(7,53,226,179,bg);
 draw_text_line(7,53,226,&AF_M,"GLOBAL",0xffff,bar,1);
 for(int i=0;i<5;i++){
  draw_text_line(14,79+22*i,126,&AF_S,labels[i],ink,bg,0);
  draw_text_line(141,77+22*i,86,&AF_M,values[i],ink,bg,1);
 }
 draw_text_line(8,192,224,&AF_S,"GLO  Apply     SAVE  Store",ink,bg,1);
 draw_text_line(8,211,224,&AF_S,notice51?notice51:locked44?storage53():"HOME  Cancel",ink,bg,1);
 repaint31=0;
}
static int channelMenu48(unsigned press,int *d,unsigned panic){
 unsigned globalKey=press&(1u<<panel.btn[B_GLO]),save=press&(1u<<panel.btn[B_SAVE]);
 if(!midiPage48){
  if(!globalKey||rack46||page44||stage39!=RUN39)return 0;
  midiPage48=1;edit51=live51;edit51.oct=octave32+2;notice51=0;repaint31=1;
 }else if(press&(1u<<panel.btn[B_HOME])){
  midiPage48=0;repaint31=1;return 1;
 }else if(globalKey||save){
  edit51.index=last49[active39];
  if(!live51.local)capture51(&edit51.fx);
  notice51=0;
  if(save){
   next51=ext51;next51.cfg=edit51;
   if(locked44)notice51=storage53();
   else if(voices31||tail46||fm1_in.notes)notice51="Wait for silence";
   else if((side44<0||memcmp(&edit51,&ext51.cfg,sizeof edit51))&&!store44(16,0))notice51="Write failed";
  }
  repaint31=1;
  if(!notice51){
   unsigned flags=irq_save();
   if(edit51.ch!=channel48){
    channel48=edit51.ch;mi_r=mi_w;request48=0;
    if(active39)lg_controls31=1u<<31;else controls31|=1u<<31;
   }
   if(live51.local!=edit51.local)effects51(edit51.local?patchFx51(edit51.index):&edit51.fx);
   octave32=(int)edit51.oct-2;live51=edit51;temporary51=!save;
   irq_restore(flags);midiPage48=0;return 1;
  }
 }else{
  int delta=d[EN_SELECT];
  if(delta||d[EN_K1]||d[EN_K2]||d[EN_K3]||d[EN_K4]){
   edit51.ch=((int)edit51.ch+delta%17+17)%17;
   if(d[EN_K1])edit51.last=d[EN_K1]>0;
   if(d[EN_K2])edit51.local=d[EN_K2]>0;
   if(d[EN_K3])edit51.confirm=d[EN_K3]>0;
   int o=edit51.oct+d[EN_K4];edit51.oct=o<0?0:o>3?3:o;
   repaint31=1;notice51=0;
  }
 }
 if(panic){resetMeter31=1;if(active39)lg_controls31=1u<<31;else controls31|=1u<<31;}
 if(repaint31)channelPage48();
 return 1;
}
