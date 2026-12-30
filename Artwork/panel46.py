from pathlib import Path
import sys
for sol,src in enumerate([sys.argv[2],sys.argv[1]]):
 s=Path(src).read_text()
 def sub(a,b,v):
  global s
  s=s[:s.index(a)]+v+'\n'+s[s.index(b,s.index(a)):]
 sub('function plate(', 'function logo()',"""function plate(x,y,w,h){
 rect(x,y,w,h,'#4c4840');rect(x+1,y+1,w-2,h-2,'#191a1c')
}""" if sol else """function plate(x,y,w,h){
 rect(x,y,w,h,'#181b20')
 let g=c.createLinearGradient(0,y,0,y+h)
 g.addColorStop(0,'#e1e4ea');g.addColorStop(.4,'#c1c6d0');g.addColorStop(1,'#a8aeb9')
 rect(x+1,y+1,w-2,h-2,g);rect(x+1,y+1,w-2,1,'#f5f7fb')
}""")
 s=s.replace("c.drawImage(grain,0,0);badge()", "rect(0,0,240,240,'#0c0d0f');badge()")
 s=s.replace('#edddbb','#c1c6d0').replace('#b39871','#696c72')
 if sol:
  s=s.replace('#171410','#ffefaf').replace("colors=['#ffba22','#ff602c','#36bfae']","colors=['#ba2033','#ba2033','#ba2033']")
  sub(' round(155,13',' text(wet?',""" round(155,13,70,29,3,'#0a0a0a')
 round(156,14,68,25,2,wet?'#c42032':'#98172a')
 rect(157,14,66,1,wet?'#ff7376':'#994050')""")
  sub(' round(x,y+1,w+1','function panel()',""" round(x,y+1,w,32,3,'#08080a')
 let a=y+(on?4:1)
 round(x+1,y+1,w-2,30,2,'#6a0d1b')
 round(x+1,a,w-2,26,2,on?'#c41f32':'#ac192e')
 rect(x+3,a,w-6,1,on?'#ed4656':'#df394b')
 text(names[i].toUpperCase(),x+34,a+14,i==5?10:12,840,61,.05)
 round(x+22,a+17,24,6,3,on?'#ff4328':'#450915')
 round(x+23,a+18,22,4,2,on?'#ff4424':'#28090f')
 if(on)rect(x+25,a+19,18,2,'#ffede0')
}""")
  for a,b in zip(['#bba47d','#705737','#836c50','#fff7dd','#211b13'],['#444348','#dac994','#98895d','#656564','#070809']):s=s.replace(a,b)
 else:
  for a,b in zip(['#ffba22','#ff602c','#36bfae','#eadab7','#ff8134','#bf3d0c','#ffbc74','#57432d','#896f50','#7f6947','#fffae5','#352619'],['#ffca12','#e4363d','#1074c7','#c8ced6','#e1e5eb','#666e78','#ffffff','#383c45','#6c727c','#54555a','#f7f8ff','#17191c']):s=s.replace(a,b)
  s=s.replace('870,w-5,.25','870,sel&&j?"#ffffff":black,w-5,.25').replace('860,95,.5','860,"#ffffff",95,.5')
 Path('Solina.html' if sol else 'Logan.html').write_text(s)
