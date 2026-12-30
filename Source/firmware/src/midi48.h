// SPDX-License-Identifier: GPL-3.0-only
// One synth, two physical MIDI inputs. A note remains down until its
// last port/channel has released it. The original touch bits stay separate.
static volatile unsigned channel48,request48,dirty48;
static uint32_t midiKeys48[49],pedals48;
static void resetMidi48(void){
 memset(midiKeys48,0,sizeof midiKeys48);pedals48=0;
}
static void control48(unsigned cc,unsigned v);
static void input48(unsigned *owners,Note46 key,void (*panic)(void),unsigned *packets){
 sync46(owners,key);
 if(midi_usb_lost){midi_usb_lost=0;panic();}
 if(midi_in_overflow){mi_r=mi_w;midi_in_overflow=0;request48=0;panic();return;}
 // Stop at a program boundary. The foreground owns decompression.
 // Following notes and CCs remain in the original FIFO until load39.
 if(request48||stage39==DOWN39)return;
 unsigned end=mi_w;
 while(mi_r!=end){
  unsigned at=mi_r%MQ,p=midi_in_q[at],port=midi_in_source[at];
  mi_r++;(*packets)++;
  unsigned ch=(p>>8)&15,st=(p>>8)&240,n=(p>>16)&127,v=(p>>24)&127;
  if(channel48&&channel48!=ch+1)continue;
  unsigned bit=1u<<(ch+(port==2?16:0));
  if(st==144||st==128){
   if(n<36||n>84)continue;
   uint32_t *mask=midiKeys48+(n-36),was=*mask;
   if(st==144&&v)*mask|=bit;else *mask&=~bit;
   if(!!was!=!!*mask)gate46(owners,key,n,*mask!=0,1u);
  }else if(st==192&&n<32){request48=n+1;return;}
  else if(st==176){
   if(n==120||n==123){panic();continue;}
   if(n==64){
    if(v>=64)pedals48|=bit;else pedals48&=~bit;
    cc46(owners,key,pedals48?127:0);
   }else if(n==68){hold46=v>=64;sync46(owners,key);}
   else if(n==20){
    if((v>=64)!=active39){request48=33+(v>=64);return;}
   }else control48(n,v);
  }
 }
}
