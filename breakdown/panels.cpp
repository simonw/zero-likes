const int DW=1440,DH=864,NPX=DW*DH*3;
int choice[6]={5,2,8,9,12,17};
vector<B> backgrounds[6];
inline C decPixel(B*p,int width, int height,float xx,float yy) {
 xx=clamp(xx,0.f,width-1.01f); yy=clamp(yy,0.f,height-1.01f);
 int ux=xx,uy=yy;B*q=p+3*(ux+width*uy);float dx=xx-ux,dy=yy-uy;
 return mix(mix(get(q),get(q+3),dx),mix(get(q+3*width),get(q+3*width+3),dx),dy);
}
inline void putpanel(B*dst,int col,B*src,int ww,int hh){
 int w=ww==P?288:324, h=576,le=42+344*col+(324-w)/2,top=182;
 float f=ww/float(w);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   float x=(i+.5f)*f-.5f,y=(j+.5f)*f-.5f;
   C color={};
   for(float a:{-.25f,.25f})for(float b:{-.25f,.25f})color=color+decPixel(src,ww,hh,x+a*f,y+b*f);
   (color*.25f).write(dst+3*((j+top)*DW+le+i));
 }
}
void compose(int idx,int frame,B*dst){
 Take take(frame); int s=take.s;
 memcpy(dst,backgrounds[idx].data(),NPX);
 auto& src=scenes[s];
 vector<B> final(W*H*3), fig=src.near,aux(W*H*3);
 render(frame,final.data());
 putpanel(dst,0,src.near.data(),P,Q);putpanel(dst,3,final.data(),W,H);
 if(s==8||s==5){
  if(s==8)pedal(fig,s,take.d);
  auto& f=take.fg;auto& b=take.bg;
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    float dy=(j-640),dx=(i-360);
    float x=f.x+(dx*f.cs+dy*f.sn)/f.z,y=f.y+(dy*f.cs-dx*f.sn)/f.z;
    float r=src.mask[clamp(int(y),0,Q-1)*P+clamp(int(x),0,P-1)]/255.f;
    float u=b.x+(dx*b.cs+dy*b.sn)/b.z,v=b.y+(dy*b.cs-dx*b.sn)/b.z;
    C bg=sample(src.far.data(),u,v);
    bg.write(aux.data()+3*(i+j*W));
    C tile=((i/40+j/40)%2?C{40,49,60}:C{51,61,74});
    mix(tile,sample(fig.data(),x,y),r).write(final.data()+3*(i+j*W));
  }
  putpanel(dst,1,final.data(),W,H);putpanel(dst,2,aux.data(),W,H);
 }else if(s==2||s==17){
  tears::Fluid water(fig.data(),s,take.d);
  water.run();
  for(int j=0;j<NP;j++){
   float h=water.field[j];float p=s==2?h/(.95f+h):1-expf(-2.f*h);
   C c=mix(C{12,23,38},C{50,186,204},p)+C{186,72,42}*smooth((p-.48f)/.5f);
   c.write(&aux[3*j]);
  }
  tears::draw((fig=src.near).data(),s,take.d);
  putpanel(dst,1,aux.data(),P,Q);putpanel(dst,2,fig.data(),P,Q);
 }else if(s==9){
  pedal(fig,s,take.d);
  stage(take,aux.data());spokes(aux.data(),take);
  putpanel(dst,1,fig.data(),P,Q);putpanel(dst,2,aux.data(),W,H);
 }else{
  for(int i=0;i<NP;i++)memset(fig.data()+3*i,src.mask[i],3);
  for(int i=0;i<W*H;i++)C{17,28,43}.write(&aux[3*i]);
  loot::draw(aux.data(),s,take.d);
  putpanel(dst,1,fig.data(),P,Q);putpanel(dst,2,aux.data(),W,H);
 }
 for(int j=0;j<5;j++)for(int i=0;i<rd(1356*take.q);i++)C{104,227,200}.write(dst+3*((DH-5+j)*DW+i+42));
}
