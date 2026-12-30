// SPDX-License-Identifier: GPL-3.0-only
// Static registration trim after the original ensemble. No envelope
// detector: attack, release, dividers and ensemble drive are independent.
static float trimSol50,trimLog50;
static inline float sol50(unsigned mask){
 switch(mask){
 case 1:case 2:return 1.4962357f; // single viola / violin +3.5 dB
 case 3:return 1.1220185f;        // both +1 dB
 case 9:return 1.1885022f;        // viola and trumpet +1.5 dB
 case 33:return 1.154782f;        // viola with contra +1.25 dB
 default:return 1.f;
 }
}
static const float log50[5]={.8413951f,.8413951f,1.f,.6456542f,1.f};
static inline float ramp50(float *g,float target){
 if(!*g)*g=target;
 *g+=.00226f*(target-*g);
 return *g;
}
