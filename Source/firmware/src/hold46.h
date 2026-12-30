// SPDX-License-Identifier: GPL-3.0-only
// Only the audio thread edits note ownership. Touch uses bits 1..27.
#define LATCH46 (1u<<29)
#define PEDAL46 (1u<<30)
#define KEYS46 ((1u<<28)-1)
static volatile unsigned hold46;
static unsigned latched46,pedal46,down46,clearFx46;
static void reset46(void){
 hold46=latched46=pedal46=down46=0;clearFx46=1;
}
typedef void (*Note46)(int,int);
static void release46(unsigned *owner,Note46 key,unsigned bits){
 for(int i=0;i<49;i++)if(owner[i]&bits){
  owner[i]&=~bits;if(!owner[i])key(i+36,0);
 }
}
static void sync46(unsigned *owner,Note46 key){
 if(hold46==latched46)return;
 latched46=hold46;
 if(!latched46)release46(owner,key,LATCH46);
}
static void cc46(unsigned *owner,Note46 key,unsigned val){
 pedal46=val>=64;
 if(!pedal46)release46(owner,key,PEDAL46);
}
static void gate46(unsigned *owner,Note46 key,int n,int on,unsigned bit){
 if(n<36||n>84)return;
 unsigned *o=&owner[n-36];
 if(on){
  if(*o&bit)return;
  if(!down46&&latched46)release46(owner,key,LATCH46);
  unsigned was=*o;
  *o=(*o&KEYS46)|bit;down46++;
  if(!(was&KEYS46)){if(was)key(n,0);key(n,1);}
 }else if(*o&bit){
  *o&=~bit;down46--;
  if(!(*o&KEYS46)){
   if(latched46)*o|=LATCH46;
   if(pedal46)*o|=PEDAL46;
   if(!*o)key(n,0);
  }
 }
}
