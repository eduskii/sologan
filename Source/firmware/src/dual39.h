// SPDX-License-Identifier: GPL-3.0-only
#include "bancos39.h"
#include "hold46.h"
enum { RUN39, DOWN39, LOAD39, UP39, RAMP39=256 };
static volatile unsigned active39,stage39;
#include "midi48.h"
#include "balance50.h"
#include "motor31.h"
#include "motor35.h"
#include "efectos46.h"
// One CPU. Only the ISR may acknowledge silence. The foreground owns
// the union during LOAD. No bank reads until it publishes the new engine.
static unsigned ramp39;
static void mix39(int32_t *out,uint32_t n){
 unsigned stage=stage39;
 if(stage==LOAD39){memset(out,0,2*n*sizeof(*out));return;}
 if(active39)lg_solo_mix30(out,n);else solo_mix30(out,n);
 process46(out,n);
 if(stage==RUN39)return;
 for(unsigned i=0;i<n;i++){
  unsigned g=stage==DOWN39?RAMP39-1-ramp39:ramp39+1;
  out[2*i]=out[2*i+1]=(out[2*i]*(int)g)/RAMP39;
  ramp39++;
 }
 if(ramp39==RAMP39){ramp39=0;if(stage==DOWN39&&!request48)mi_r=mi_w;stage39=stage==DOWN39?LOAD39:RUN39;}
}
static void load39(unsigned target){
 if(target){
  lg_reset30();
  for(unsigned j=0;j<8;j++)lg_m30.level[j]=level35[j]*.01f;
  for(unsigned j=0;j<5;j++)lg_m30.fade[j]=j==mode35;
 }else{reset30();panic30();}
 unsigned flags=irq_save();

 active39=target;request48=0;
 stage39=UP39;
 irq_restore(flags);
}
