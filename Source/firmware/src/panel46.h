// SPDX-License-Identifier: GPL-3.0-only
static unsigned rack46,unit46;
static void draw46(unsigned dirty){
 static const char *names[2][4]={{"RATE","COLOR","MIX","DEPTH"},{"MIX","DECAY","TONE","PRE-DLY"}};
 unsigned r=unit46;
 uint16_t bg=active39?0xbdf8:0x18c3,ink=active39?0x1082:0xff76;
 uint16_t accent=r?0x23be:0xc925;
 if(dirty&16){paint42(3);lcd_sync();}
 if(dirty&32)for(int j=2;j<10;j++){
  lcd_sync();top42=j*24;rect42(0,top42,240,24,0x080c08);
  rect42(6,84,227,120,active39?0xb8bcc0:0x181818);
  lcd_blit(0,top42,240,24,band42);
 }
 if(dirty&16)
 for(unsigned k=0;k<2;k++){
  int x=6+k*115;
  uint16_t col=k==r?accent:0x31a6;
  lcd_fill(x,52,112,29,col);
  draw_text_line(x,56,112,&AF_M,k?(on46[k]?"Plate ON":"Plate OFF"):(on46[k]?"Phaser ON":"Phaser OFF"),0xffff,col,1);
 }

 for(unsigned j=0;j<4;j++)if(dirty&(1u<<j)){
  int y=88+j*29;
  unsigned v=param46[r][j];
  char key[]={'K','1'+j,0},num[4]={'0'+v/100,'0'+v/10%10,'0'+v%10,0};
  if(dirty&16){
   draw_text_line(8,y+1,26,&AF_S,key,ink,bg,1);
   draw_text_line(34,y+1,58,&AF_S,names[r][j],ink,bg,1);
  }
  // Compose one complete strip in RAM. The LCD never sees a blank bar.
  cv_begin(96,13,bg);
  cv_rect(3,4,88,5,0x4208);
  int w=(v*88+50)/100;
  if(w)cv_rect(3,4,w,5,accent);
  cv_rect(1+w,0,4,13,ink);
  cv_blit(92,y+3);
  draw_text_line(188,y,43,&AF_M,!r&&j==1?(v?"HI":"LO"):num+(v==100?0:v>=10?1:2),ink,bg,1);
 }
 if(dirty&32)draw_text_line(2,213,236,&AF_S,"SEL Unit   FX On/Off   SAVE   HOME Exit",0xff76,0x0861,1);
 repaint31=0;
}
static unsigned rows49;
static unsigned gesture46(unsigned b,unsigned press,int diag,int *d,unsigned panic){
 static unsigned armed,start,seen;
 unsigned mask=1u<<panel.btn[B_FX],tap=0;
 unsigned status=hold46+2*on46[0]+4*on46[1];
 if(status!=seen){seen=status;if(rack46)rows49|=16;else repaint31=1;}
 if(diag||page44){armed=0;return 0;}
 if(press&mask){armed=1;start=fm1_ms;}
 if(armed){
  if(fm1_ms-start>=800){armed=0;rack46^=1;repaint31=1;}
  else if(!(b&mask)){armed=0;tap=1;}
 }
 if(!rack46)return tap;
 if(press&(1u<<panel.btn[B_HOME])){rack46=0;repaint31=1;return 0;}
 unsigned dirty=rows49;rows49=0;
 if(d[EN_SELECT]){
  unit46^=(unsigned)d[EN_SELECT]&1;dirty=31;
 }
 if(tap){on46[unit46]^=1;seen=hold46+2*on46[0]+4*on46[1];dirty|=16;}
 for(unsigned i=0;i<4;i++){
  int step=d[EN_K1+i];
  if(!step)continue;
  volatile unsigned *v=param46[unit46]+i;
  *v=!unit46&&i==1?(step>0?100:0):trim39(*v,step);
  dirty|=1u<<i;
 }
 if(panic){resetMeter31=1;if(active39)lg_controls31=1u<<31;else controls31|=1u<<31;}
 if(repaint31||dirty)draw46(repaint31?63:dirty);
 return 0;
}
