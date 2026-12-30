const {chromium}=require('playwright'),fs=require('fs'),path=require('path')
;(async()=>{
let browser=await chromium.launch({executablePath:'/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',headless:true,args:['--disable-background-networking']})
try{
let page=await browser.newPage()
const all=[]
for(let i=0;i<2;i++){
 await page.goto('file://'+path.resolve(process.argv[i+2]))
 await page.waitForSelector('body[data-ready="1"]')
 all.push(...await page.evaluate(sol=>{
 const list=[]
 function tile(id,x,y,w,h){
  const pixels=c.getImageData(x,y,w,h).data,raw=[]
  for(let i=0;i<pixels.length;i+=4)raw.push(((pixels[i]>>3)<<11)|((pixels[i+1]>>2)<<5)|(pixels[i+2]>>3))
  list.push({id,x,y,w,h,raw})
 }
 const print=text
 text=(s,...a)=>{if(!/^\d+$/.test(s))print(s,...a)}
 if(sol){
  active.fill(false);wet=false
  faders=eval('('+faders.toString().replace(/  let x=111[^]*?  text\(String/,'  text(String')+')')
  draw()
  for(let y=0;y<240;y+=24)tile('s'+y,0,y,240,24)
  for(const on of [false,true]){
   active.fill(on);wet=on;draw()
   tile('mod'+Number(on),154,12,72,31)
   for(let j=0;j<6;j++)tile('key'+(2*j+Number(on)),13+73*(j>>1),75+35*(j%2),69,34)
  }
 }else{
  cap=()=>{};group=1;mode=0;draw()
  for(let y=0;y<240;y+=24)tile('l'+y,0,y,240,24)
  for(mode=0;mode<5;mode++){draw();tile('mode'+mode,154,12,72,31)}
  for(group=0;group<4;group++){
   env=group===3
   if(env)envelopes=eval('('+envelopes.toString().replace(/ c.fillStyle=col\+'72'[^]*?dot\(w,85,3,black\)/,'')+')')
   draw()
   if(!env)tile('tab'+group,9,54,222,25)
   else for(let j=0;j<5;j++)tile('graph'+j,8,53+24*j,224,24)
   tile('foot'+group,8,179,224,20)
  }
 }
 for(let bits=1;bits<=7;bits++){
  plate(8,7,224,40)
  const label=[bits&1?'HOLD':'',bits&2?'P':'',bits&4?'R':''].filter(Boolean).join('  ')
  print(label,114,43,9.5,880,59,.55)
  tile((sol?'statusS':'statusL')+bits,82,32,64,14)
 }
 for(let d=0;d<10;d++){
  rect(0,0,45,24,sol?'#191a1c':'#b8bfca')
  print(String(d),20,18,sol?15:19,sol?840:850)
  tile((sol?'sm':'lg')+d,sol?15:14,3,sol?10:12,17)
 }
 return list
 },i===0))
}
fs.writeFileSync('tiles.json',JSON.stringify(all))
console.log(all.length,new Set(all.flatMap(a=>a.raw)).size)
}finally{await browser.close()}})()
