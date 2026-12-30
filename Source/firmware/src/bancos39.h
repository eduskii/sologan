typedef struct {uint32_t off; uint16_t n; uint8_t bits,pad; float scale;} wave30;
typedef struct {wave30 desc[1118]; uint8_t samples[175540];} bank30;
#include "bank31.h"
#include "banco35.h"
static union {
// Decode once. Pad every cycle with its last sample and first two samples.
struct { wave30 desc[1118]; int8_t lo[144550]; int16_t hi[22956]; }
 data30; int16_t waves35[LOG_COUNT39]; } activeBank39 __attribute__((section(".pool")));

#define data30 activeBank39.data30
#define waves35 activeBank39.waves35
// Fixed 16-sample blocks, signed third differences modulo 2^16.
// Unsigned accumulators allow wraparound. Only called in the main loop.
static void decode39(void){
 const unsigned char *p=packed39;
 uint32_t a=0,b=0,c=0;
 for(unsigned i=0;i<LOG_COUNT39;i+=16){
  unsigned n=*p++,sign=1u<<(n-1),mask=2*sign-1;
  unsigned bits=0,v=0;
  unsigned count=LOG_COUNT39-i<16?LOG_COUNT39-i:16;
  for(unsigned j=0;j<count;j++){
   while(bits<n){v|=(unsigned)*p++<<bits;bits+=8;}
   a+=((v&mask)^sign)-sign;
   b+=a;c+=b;
   waves35[i+j]=(int16_t)c;
   bits-=n;v>>=n;
  }
 }
}
