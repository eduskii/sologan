// SPDX-License-Identifier: GPL-3.0-only
// Only completed, validated commits change the live bank.
enum {DELETE54,BACKUP54,RESTORE54,RESET54,CLEAR101};
static int count54(const Bank44 *bank){
 int n=0;for(int i=0;i<16;i++)if(bank->p[i].kind)n++;return n;
}
static const char *blocked54(int op){
 if(locked44)return storage53();
 if(op==DELETE54){
  if(pos44<16)return "Factory protected";
  if(!get44(pos44)->kind)return "Empty slot";
 }
 if((op==BACKUP54||op==CLEAR101)&&!count54(&bank44))return "No user presets";
 if(op==RESTORE54&&!ext51.backup)return "No backup";
 return 0;
}
static const char *execute54(int op){
 const char *why=blocked54(op);
 if(why)return why;
 if(stage39!=RUN39||voices31||tail46||fm1_in.notes||mi_r!=mi_w||request48)return "Wait for silence";
 next51=ext51;
 Patch44 blank={0};
 unsigned slot=16;
 const Bank44 *src=&bank44;
 if(op==DELETE54){
  slot=pos44-16;
  memset(&next51.u[slot],0,sizeof(Slot51));
  if(next51.cfg.index==pos44)next51.cfg.index=get44(pos44)->kind==2?8:0;
 }else if(op==CLEAR101){
  // Clear the active slots in one verified commit. Preserve the internal backup.
  static const Bank44 empty101={0};
  src=&empty101;
  memset(next51.u,0,sizeof next51.u);
  if(next51.cfg.index>=16)next51.cfg.index=active39?8:0;
 }else if(op==BACKUP54){
  next51.copy=bank44;next51.backup=1;
  memcpy(next51.names,ext51.u,sizeof next51.names);
 }else if(op==RESTORE54){
  src=&ext51.copy;
  memcpy(next51.u,ext51.names,sizeof next51.u);
  int i=next51.cfg.index;
  if(i>=16&&!src->p[i-16].kind)next51.cfg.index=0;
 }else{
  memset(&next51.cfg,0,sizeof next51.cfg);
  next51.cfg.local=1;next51.cfg.oct=2;next51.cfg.fx=dry51;
 }
 if(!commit54(slot,&blank,src))return "Write failed";
 if(op==RESET54){
  unsigned f=irq_save();
  live51=ext51.cfg;temporary51=0;channel48=0;octave32=0;
  mi_r=mi_w;request48=0;effects51(&dry51);
  if(active39)lg_controls31=1u<<31;else controls31|=1u<<31;
  irq_restore(f);
 }
 for(int j=0;j<2;j++)if(get44(last49[j])->kind!=j+1)last49[j]=j*8;
 static const char *done[]={"Preset deleted","Backup saved","Bank restored","GLOBAL reset","USER cleared"};
 return done[op];
}
static void tools54(unsigned press,int delta){
 static int op,armed;
 static const char *message;
 static const char *title[]={"Delete preset","Back up bank","Restore bank","Reset GLOBAL","Clear USER bank"};
 static const char *warning[]={"Remove this slot?","Replace backup?","Replace all 16 slots?","Reset settings and FX?","Delete U01-U16?"};
 if(page44!=TOOLS54){
  page44=TOOLS54;op=armed=0;message=0;
 }else if(press&((1u<<panel.btn[B_SEL])|(1u<<panel.btn[B_HOME]))){
  armed=0;page44=BROWSE44;info44=0;screen44();return;
 }else if(delta){
  op=(op+5+delta%5)%5;armed=0;message=0;
 }else if(press&(1u<<panel.btn[B_SAVE])){
  message=blocked54(op);armed=!message;
 }else if(armed&&(press&(1u<<panel.btn[B_PLAY]))){
  armed=0;message=execute54(op);
 }else if(!repaint31)return;
 uint16_t bg=active39?0xbdf8:0x18c3,ink=active39?0x1082:0xff76;
 uint16_t accent=armed?0xb124:active39?0x13ba:0x3655;
 paint42(3);lcd_sync();
 lcd_fill(0,48,240,192,0);lcd_fill(7,53,226,179,bg);
 draw_text_line(7,53,226,&AF_M,armed?"CONFIRM":"MEMORY",0xffff,accent,1);
 draw_text_line(8,83,224,&AF_M,title[op],ink,bg,1);
 int n=pos44%16+1;
 char target[24]={pos44<16?'F':'U','0'+n/10,'0'+n%10,' ',' '};
 const char *name=name51(pos44);
 for(int j=0;j<17&&name[j];j++)target[j+5]=name[j];
 int size=count54(op==RESTORE54?&ext51.copy:&bank44);
 char total[]={'0'+size/10,'0'+size%10,' ','s','a','v','e','d',' ','p','r','e','s','e','t','s',0};
 draw_text_line(8,110,224,&AF_M,op==DELETE54?target:op==RESET54?"Keep user bank":total,ink,bg,1);
 const char *reason=blocked54(op);
 const char *hint=op==BACKUP54&&!ext51.backup?"Create backup?":warning[op];
 draw_text_line(8,142,224,&AF_S,message?message:reason?reason:armed?hint:"Turn SEL to choose",ink,bg,1);
 draw_text_line(8,176,224,&AF_S,armed?"PLAY   Confirm":reason?"":"SAVE   Review",ink,bg,1);
 draw_text_line(8,202,224,&AF_S,armed?"HOME / SEL   Cancel":"HOME / SEL   Back",ink,bg,1);
 repaint31=0;
}
