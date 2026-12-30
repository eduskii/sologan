// SPDX-License-Identifier: GPL-3.0-only
// No flash or LCD access from the audio thread. Bank 44 is read only
// by the foreground. CC values are applied to the live edit buffers.
static void control48(unsigned cc,unsigned v){
 unsigned val=(v*100+63)/127,on=v>=64;
 if(cc>=110&&cc<=119){
  unsigned r=cc>=115,i=cc-110-5*r;
  if(!i){on46[r]=on;return;}
  unsigned next=(!r&&i==2)?on*100:val;
  if(param46[r][i-1]!=next){
   param46[r][i-1]=next;
   dirty48|=1u<<(1+4*r+i-1);
  }
  return;
 }
 if(cc>=21&&cc<=28){
  if(cc<=26){
   unsigned bit=1u<<(cc-21);
   mask42=on?mask42|bit:mask42&~bit;
   if(on&&cc==23)mask42&=~8u;
   if(on&&cc==24)mask42&=~4u;
  }else if(cc==27)wet42=on;
  else bassLevel42=val;
 }else if((cc==72||cc==73)&&!active39){
  if(cc==73)att42=val;else rel42=val;
 }else{
  if(cc==29)mode35=(v*5)>>7;
  else if(cc>=80&&cc<=87)level35[cc-80]=val;
  else if(cc>=16&&cc<=18)masters42[cc-16]=val;
  else if(cc>=102&&cc<=105)times35[cc-102]=val;
  else if(cc==73)times35[0]=times35[2]=val;
  else if(cc==72)times35[1]=times35[3]=val;
  else return;
  if(active39)dirty48|=1;
  return;
 }
 controls31=(controls31&0x80000000u)|mask42|(wet42<<6)|(att42<<7)|(rel42<<14);
 if(!active39)dirty48|=1;
}
#include "globals51.h"
static int program48(unsigned *wanted){
 unsigned req=request48;
 if(!req||stage39!=RUN39)return 0;
 // Do not change the sound beneath a save confirmation.
 if(page44==SAVE44||page44==REPLACE44||page44==TOOLS54){request48=0;return 0;}
 if(req<=32){
  const Patch44 *p=get44(req-1);
  if(!p->kind){request48=0;return 0;}
  pos44=pending44=req-1;*wanted=p->kind-1;
 }else *wanted=req-33;
 page44=0;stage39=DOWN39;return 1;
}
