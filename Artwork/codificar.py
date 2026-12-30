import json,collections,itertools
a=json.load(open('tiles.json'))
hist=collections.Counter(p for t in a for p in t['raw'])
pal=[p for p,n in hist.most_common(256)]
def rgb(p):return (p>>11,(p>>5&63)*.5,p&31)
def dist(p,q):return sum((x-y)**2 for x,y in zip(rgb(p),rgb(q)))
mp={p:pal.index(min(pal,key=lambda q:dist(p,q))) for p in hist}
f=open('exp/fuentes/firmware/src/tiles42.h','w')
def array(t,name,seq):
 print('static const '+t+' '+name+'[]={',file=f)
 for i in range(0,len(seq),40):print(','.join(map(str,seq[i:i+40]))+',',file=f)
 print('};',file=f)
array('uint16_t','palette42',[(p>>8)|(p&255)<<8 for p in pal])
raw=[];desc=[]
for i,t in enumerate(a):
 print('#define T42_'+t['id'],i,file=f)
 desc.append('{'+','.join(str(v) for v in (len(raw),t['x'],t['y'],t['w'],t['h']))+'}')
 for p,g in itertools.groupby(map(mp.get,t['raw'])):
  n=len(list(g))
  while n:
   k=min(128,n)
   raw.extend([p] if k==1 and p<128 else [127+k,p])
   n-=k
array('unsigned char','pixels42',raw)
print('static const struct {unsigned off; unsigned char x,y,w,h;} tiles42[]={'+','.join(desc)+'};',file=f)
print(len(raw))
