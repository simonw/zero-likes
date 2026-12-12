const fs=require('fs'), {createCanvas,GlobalFonts}=require('@napi-rs/canvas');GlobalFonts.registerFromPath('/usr/share/fonts/truetype/open-sans/OpenSans-ExtraBold.ttf','Impactful');GlobalFonts.registerFromPath('/usr/share/fonts/truetype/noto/NotoColorEmoji.ttf','Emoji');
const timing=require('./vo/timing.json');
const captions=[
 [0,0,925,'THIS KITTEN','🥺'],[0,2,1010,'GOT 0 LIKES','💔','red'],[0,5,1005,'ON HIS BIRTHDAY','😭'],
 [1,0,915,'HE CRIED','😭','blue'],[1,2,919,'SO HARD...','😭'],
 [2,0,928,'HIS TEARS','💦','blue'],[2,2,929,'FLOODED',null],[2,3,932,'DUBAI','😱','red'],
 [3,0,982,'THE RICH','💸','green'],[3,2,982,'ESCAPED',null],[3,3,982,'ON PRIVATE',null],[3,5,982,'BANANAS','🍌'],
 [4,0,853,'BUT THIS',null],[4,2,855,'PELICAN','😳'],[4,3,941,'A SINGLE DAD',null],[4,6,932,'OF 47','🤯'],
 [5,0,939,'PEDALED',null],[5,1,956,'6,000 MILES','🔥','green',[1,3]],[5,4,937,'THROUGH THE TEARS','💦','blue'],
 [6,0,973,'JUST TO',null],[6,2,974,'GIVE HIM...',null],[7,0,99,'ONE LIKE','❤️'],
 [8,0,922,'20 YEARS LATER',null],[9,0,886,'THAT KITTEN',null],[9,2,900,'BECAME...','👑'],
 [10,0,1081,'THE CEO','💰','green'],[10,4,1081,'OF WATER','💧','blue'],
 [11,0,913,'EVERY TIME',null],[11,2,913,'YOU SCROLL','📱'],[12,0,945,'HE FIRES','🔥','red'],[12,2,949,'A DOLPHIN','💔'],
 [13,0,840,'TYPE “AMEN”','🙏','green'],[13,2,880,'TO SAVE GARY','😭']
];
(async()=>{
let out=[]
let serial=0
for (let [i,j,y,str,emoji,c,keys] of captions){
 const words=str.split(' ');
 let times=words.map((w,k)=>timing[i][keys?keys[k]:j+k][1]-.035)
 if(!serial)times[0]=0;
 const {img,width}=( ({words,emoji,c})=>{
  let canvas=createCanvas(1000,240)
  let ctx=canvas.getContext('2d');
  let ar=[]
  let col={red:'#ff4a42',green:'#66ff2d',blue:'#32eeff'}[c]||'#fff219';
  let font='128px "Impactful"';
  ctx.font=font;
  ctx.textAlign='center';ctx.textBaseline='alphabetic';ctx.lineJoin='round'
  const ws=words.map(w=>ctx.measureText(w).width),width=ws.reduce((a,b)=>a+b,0)+32*(words.length-1)+(emoji?137:0)
  const squeeze=Math.min(1,910/width);
  for (let k=0;k<words.length;k++){
   ctx.clearRect(0,0,1000,240);
   ctx.save();ctx.translate(500,117);ctx.scale(squeeze,1)
   let x=-width/2;
   for(let index in words){
    let w=ws[index]
    ctx.save();ctx.translate(x+w/2,0)
    if(index==k)ctx.scale(1.032,1.083)
    ctx.strokeStyle='rgba(8,3,18,.83)';ctx.lineWidth=33;ctx.strokeText(words[index],0,59)
    ctx.strokeStyle='#0b0913';ctx.lineWidth=28;ctx.strokeText(words[index],0,46)
    ctx.fillStyle=index==k?col:'#fff';ctx.strokeStyle=ctx.fillStyle;ctx.lineWidth=4;ctx.strokeText(words[index],0,46);ctx.fillText(words[index],0,46)
    ctx.restore();x+=w+32;
   }
   ctx.restore();
   if(emoji){
     ctx.save();ctx.translate(500+(width/2-48)*squeeze-8,114);ctx.rotate(.095*(k%2?1:-1))
     ctx.scale(Math.max(.8,squeeze),Math.max(.85,squeeze))
     ctx.font='124px "Emoji"';ctx.shadowColor='#090616';ctx.shadowBlur=6;ctx.shadowOffsetY=6;
     for(let t=0;t<3;t++)ctx.fillText(emoji,0,43)
     ctx.restore()
   }
   ar.push(canvas.toDataURL().split(',')[1])
  }
  return {img:ar,width:width*squeeze};
 })({words,emoji,c})
 for(let k=0;k<img.length;k++) {
  fs.writeFileSync('render/title'+serial+'.png',Buffer.from(img[k],'base64'))
  out.push([serial,times[k].toFixed(5),times[0].toFixed(5),y,Math.min(.80,603/width).toFixed(5)].join(' '))
  serial++
 }
}
fs.writeFileSync('render/subs.txt',out.join('\n')+'\n')
})()
