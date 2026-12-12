const {createCanvas,GlobalFonts}=require('@napi-rs/canvas'),fs=require('fs')
GlobalFonts.registerFromPath('/usr/share/fonts/truetype/artifacts/inter/Inter_700Bold.ttf','BB')
GlobalFonts.registerFromPath('/usr/share/fonts/truetype/artifacts/inter/Inter_400Regular.ttf','RR')
const cases=[
['The banana jet','Moving cutout','Patched background','The city slides behind the jet. Notice how little of the patched area makes it into the final shot.'],
['The flood','Water height map','Refracted light','The still already has tears. The moving water bends the pixels underneath it and adds highlights.'],
['The cyclist','Moving cutout','Patched background','The pelican rocks from side to side. Storm clouds from the flood shot fill in the sky behind him.'],
['The pedals','Animated feet','Camera and spokes','The feet follow elliptical paths. Five samples taken a few milliseconds apart give each frame motion blur.'],
['The yacht','Foreground mask','Coin layer','Some coins are baked into the still. The moving ones have ridged edges and a dollar sign drawn in code.'],
['Gary','Water height map','Refracted light','The face stays still. Falling tears, a slow camera move and the timing of the captions do the acting.']
]
const W=1440,H=864, bg='#0f1319', bright='#f8f6f2', teal='#68e3c8', gray='#a9b3c0'
let canvas=createCanvas(W,H),ctx=canvas.getContext('2d')
function tt(x,y,str,font,col,align='left',max=1390){
 ctx.fillStyle=col;ctx.font=font;ctx.textAlign=align;ctx.fillText(str,x,y,max)
}
function rule(x,y,w,h,col){ctx.fillStyle=col;ctx.fillRect(x,y,w,h)}
for (let i=0;i<cases.length;i++){
 let [name,a,b,note]=cases[i]
 rule(0,0,W,H,bg)
 tt(42,41,'ZERO LIKES     /     ANIMATION BREAKDOWN','bold 19px "DejaVu Sans"',teal)
 tt(41,98,name,'bold 46px "DejaVu Sans"',bright)
 tt(1395,42,'0.5×  SPEED','bold 19px "DejaVu Sans Mono"',gray,'right')
 tt(1395,95,'0'+(i+1)+'  /  06','bold 26px "DejaVu Sans Mono"',bright,'right')
 const lbl=['Source still',a,b,'Final frame']
 for (let k=0;k<4;k++){
  let l=42+344*k
  rule(l,122,324,2,'#313943')
  tt(l,162,lbl[k],'bold 25px "DejaVu Sans"',k===3?teal:bright,'left',322)
  rule(l,182,324,576,'#191f28')
 }
 tt(42,815,note,'25px "DejaVu Sans"','#dae1e7','left',1350)
 let data=ctx.getImageData(0,0,W,H).data,buff=Buffer.alloc(W*H*3)
 for(let k=0;k<W*H;k++){buff[k*3]=data[k*4];buff[k*3+1]=data[k*4+1];buff[k*3+2]=data[k*4+2]}
 fs.writeFileSync('breakdown/h'+i+'.rgb',buff)
}
