#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include <cstring>
namespace tears {
constexpr int W=512,H=1024;
using byte=unsigned char;
inline float sq(float x){return x*x;}
inline float sat(float x){return x<0?0:(x>1?1:x);}
inline float smooth(float x){x=sat(x);return x*x*(3-2*x);}
inline float randf(uint32_t n){n*=0x6C8E9CF5u;n^=n>>15;n*=0x21f0aaadu;n^=n>>15;n*=0x735a2d97u;n^=n>>15;return (n>>8)/16777216.f;}
inline float frac(float x){return x-floorf(x);}
inline byte ton(float x){return byte(std::max(0.f,std::min(255.f,x+.5f)));}
struct Point {float x,y,z;};
struct Fluid {
 byte* dst;
 int shot;
 float t;
 bool jet;
 std::vector<byte> back;
 std::vector<float> field;
 Fluid(byte* rgb,int s,float time) :dst(rgb),shot(s),t(time),jet(s==2||s==3),back(rgb,rgb+3*W*H),field(W*H,0.f) {}
 // Density and surface normals of a coherent stream, built from overlapping soft particles.
 void blob(float x,float y,float r,float height,float fy=1) {
  int x1=std::max(0,int(x-r)),x2=std::min(W-1,int(x+r));
  int y1=std::max(0,int(y-r*fy)),y2=std::min(H-1,int(y+r*fy));
  float ir=1/r,ih=ir/fy;
  for(int j=y1;j<=y2;++j) {
   float* p=field.data()+j*W;
   float row=1-sq((j-y)*ih);
   for(int i=x1;i<=x2;++i){
    float h=std::max(0.f,row-sq((i-x)*ir));p[i]+=h*h*height;
   }
  }
 }
 void glint(float x,float y,float r,float bright){
  if(bright<.025f)return;
  for(int j=std::max(0,int(y-r));j<=std::min(H-1,int(y+r));j++)
   for(int i=std::max(0,int(x-r));i<=std::min(W-1,int(x+r));i++){
    float u=(x-i)/r, v=(y-j)/r, rr=sq(u)+sq(v);
    if(rr>=1) continue;
    float d=bright*(1-rr)*(.8f/(1+55*rr)+1.35f/(1+680*std::min(sq(u+.2f*v),sq(v-.2f*u))));
    byte *p=dst+(j*W+i)*3;
    p[0]=ton(p[0]+218*d);p[1]=ton(p[1]+227*d);p[2]=ton(p[2]+255*d);
   }
 }
 Point path(int d,float age) const{
  bool left=d<0;
  switch(shot){
   case 0:return { (left?176.f:401.f)+d*((left?18:23)*(1-expf(-17*age))-6*age), (left?518.f:497.f)+age*(12+1040*age),1+.12f*age };
   case 11:return {(left?150.f:393.f)+d*(44*(1-expf(-12*age))+2*age), (left?378.f:373.f)+age*(9+970*age),1+.16f*age };
   case 17:return {left?162-57*(1-expf(-7*age))-18*age:420+3*sinf(7*age), (left?320.f:412.f)+age*(26+858*age),1+.23f*age};
   case 2:{
    float z=1/(1-.48f*age);
    return {(left?148.f:382.f)+d*(89*(1-expf(-6.8f*age))+30*age)*z,354+age*(-30+1210*age)*z,z};
   }
   default:{
    float z=1/(1-.27f*age);
    return {(left?235.f:327.f)+d*age*287*z,(left?446.f:438.f)+age*(-18+894*age)*z,z};
   }
  }
 }
 void flow(int d){
   bool wide=shot==3;
   int layers=jet?12:4;
   for(int k=0;k<layers;k++){
    int id=99*d+k;
    float size=jet?(wide?21.f:34.f):(shot==17?10.f:7.f);
    float r0=size*(k==0?1.3f:(.21f+.31f*randf(id+57)));
    float phase=randf(id+102)*6.283f, center=k==0?0:(2*randf(id+213)-1);
    float vel=.92f+.21f*randf(id+19);
    float lifetime=jet?.8f:(shot==17?(d==1?.21f:.39f):.285f);
    float age=0;
    while(age<lifetime) {
     Point p=path(d,age);
     float ta=t*vel-age+phase;
     float part=.57f*sinf(32*ta)+.24f*sinf(75*ta+phase)+.21f*cosf(119*ta);
     float turb=.53f*sinf(25*ta+phase)+.22f*sinf(74*ta)+.19f*sinf(109*ta);
     float sz=size*p.z*(jet?.76f+1.18f*age:.8f-.5f*age);
     float x=p.x+sz*(center+(k==0?.25f:.52f)*turb);
     float y=p.y+sz*(.125f*part+.14f*center);
     float end=jet?1.f:smooth((lifetime-age)/.13f);
     float r=std::max(1.2f,r0*sz/size*(1+.47f*part)*end);
     // Energy-conserving sample density along accelerating paths.
     float speed=std::max(128.f,(jet?530.f:180.f)+age*2370);
     float step=std::min(.008f,r*.45f/speed);
     float amp=(k==0?.65f:.52f)*smooth(age/.069f)*end*(step*speed/r);
     if(amp>0)blob(x,y,r,amp);
     age+=step;
    }
   }
 }
 void beads(int d){
   int number=jet?160:(shot==17?7:6);
   for(int k=0;k<number;k++){
    int id=7919*d+13*k;
    float a=randf(id+7),b=randf(id+8),c=randf(id+3);
    float cycle=jet?1.3f+randf(id)*.8f:1.17f;
    float age=frac(t/cycle+(jet?b:(k+.42f*a+(d>0?.49f:0))/number))*cycle;
    if(age>1.04f)continue;
    Point p=path(d,age);
    float x=p.x, y=p.y;
    float rad, bright=1;
    if(jet){
      float s=shot==3?.61f:1.f;
      // Breakaway spray, parallax increasing as the droplets fly towards the camera.
      float z=1/(1-age*(.12f+.68f*c));
      x+=(2*a-1)*s*(14+221*age)*z;
      y+=s*age*(-366+520*randf(id+4))*z;
      rad=s*(1.35f+8*sq(randf(id+2)))*z;
      bright=smooth((age-.04f)/.12f);
    } else {
      x+=(2*a-1)*age*15;
      rad=(shot==17?11:8)*(.48f+c)*p.z;
      bright=smooth((age-.04f)/.10f);
    }
    if(shot==17 && d<0)bright*=smooth((798-y)/62);
    if(bright==0 || x<-rad || x>W+rad || y>H+rad*3 || y<-rad)continue;
    float stretch=jet?1.13f+age*1.5f:1.24f+.30f*sinf(t*11+a*3);
    blob(x,y,rad*1.30f,.84f*bright,stretch);
    if(rad>3.5f)blob(x,y-rad*stretch*.85f,rad*.59f,.48f*bright,1.99f*stretch);
   }
 }
 void spray(){
   // Smaller drops gather under the whiskers, then detach towards the lens.
   if(shot==2 || shot==3) {
     float factor=shot==2?1.f:.48f;
     for(int i=0;i<48;i++){
       float age=frac(.68f*t+randf(987+i))*1.47058f;
       if(age>.72f)continue;
       float z=1/(1-age*(.42f+.36f*randf(557+i)));
       float rx=2*randf(124+i)-1;
       float x=(shot==2?261.f:286.f)+factor*(rx*158+(randf(612+i)-.5f)*age*176)*z;
       float y=(shot==2?587.f:535.f)+factor*(54*randf(106+i)+age*(44+1030*age)*z);
       float r=(2.f+7*sq(randf(142+i)))*z*factor*smooth(age/.103f);
       if(r<1 || y>1050)continue;
       blob(x,y,r*1.38f,.86f,1.4f);
       blob(x,y-1.1f*r,r*.61f,.6f,2.07f);
     }
   }
   if(shot==17)for(int i=0;i<4;i++){
    float age=frac(.787f*t+(i+.31f*randf(35+i))*.25f)*1.27f;
    float x=78-32*(1-expf(-10*age))+.7f*age,y=350+age*(38+889*age);
    float rad=(5.3f+3*randf(i+122))*smooth(age/.199f);
    if(y>1050||rad<1)continue;
    blob(x,y,rad,.86f,1.43f);
    blob(x,y-rad*1.33f,rad*.5f,.49f,1.97f);
   }
 }
 void shade(){
  for(int j=226;j<H-1;j++){
   for(int i=1;i<W-1;i++){
    int idx=j*W+i;
    const float *f=field.data()+idx;
    float h=f[0]; if(h<.033f) continue;
    float coverage=smooth((h-.033f)/.127f);
    float nx=(f[-1]-f[1])*4.6f, ny=(f[-W]-f[W])*4.6f;
    float nz=1/sqrtf(1+nx*nx+ny*ny);
    nx*=nz;ny*=nz;
    float rim=sq(1-std::min(1.f,h/.28f));
    float refl=.19f+.44f*rim+.45f*(1-nz);
    float lens=(jet?24.f:23.f)*sat(1.7f*h);
    float xx=std::max(0.f,std::min(W-1.01f,i-lens*nx));
    float yy=std::max(0.f,std::min(H-1.01f,j-lens*ny));
    int ix=int(xx),iy=int(yy);float dx=xx-ix,dy=yy-iy;
    const byte *q=back.data()+(ix+iy*W)*3;
    // Two glossy light strips, warm sky on one side and cold on the other.
    float key=1/(1+73*(sq(nx+.37f)+sq(ny+.53f)));
    float kick=1/(1+47*(sq(nx-.34f)+sq(ny-.55f)));
    float window=1/(1+176*sq(ny+.32f+.23f*nx));
    float cold=1/(1+160*sq(nx+.61f+.06f*ny));
    float caustic=1/(1+160*sq(ny-.63f+.19f*nx));
    float white=304*key+412*kick+84*window+89*cold+168*rim+124*caustic+109*sq(1-nz);
    byte *p=dst+idx*3;
    for(int k=0;k<3;k++){
      float base=(1-dy)*((1-dx)*q[k]+dx*q[k+3])+dy*((1-dx)*q[k+3*W]+dx*q[k+3*W+3]);
      float env=(k==0?26:k==1?99:198)+(k==2?0:32)*ny;
      float water=(1-refl)*base*(jet?.74f:.85f)+refl*env+white*(k==0?.82f:k==1?.97f:1.13f);
      p[k]=ton(p[k]+coverage*(.87f*water-.865f*p[k]));
    }
   }
  }
 }
 void sparkles(int d){
  for(int k=0;k<(jet?14:3);k++){
    int seed=k*496+d*1102;
    float u=randf(seed);
    float phase=frac(t*1.21f+randf(seed+1));
    float intensity=sq(sat(1-fabsf(phase-.5f)*6.5f));
    Point p=path(d,.14f+(phase-.5f)*.4f+u*(jet?.48f:.36f));
    if(jet)p.x+=26*(2*randf(seed+2)-1);
    glint(p.x,p.y,8+21*randf(seed+3),intensity);
  }
 }
 void run(){for(int d: {-1,1}){flow(d);beads(d);}spray();shade();sparkles(-1);sparkles(1);}
};
inline void draw(unsigned char* rgb,int shot,float elapsed) {
 if(!(shot==0||shot==2||shot==3||shot==11||shot==17))return;
 constexpr int bytes=W*H*3;
 // Short shutter stops small, fast droplets from strobing between frames.
 Fluid sim(rgb,shot,elapsed);
 std::vector<byte> prev(bytes),next(bytes);
 for(int q=-1;q<=1;q++){
  sim.t=elapsed+q*.0038f;
  sim.dst=(q==0?rgb:(q<0?prev.data():next.data()));
  if(q!=0)std::memcpy(sim.dst,sim.back.data(),bytes);
  std::fill(sim.field.begin(),sim.field.end(),0.f);
  sim.run();
 }
 for(int i=226*W*3;i<bytes;i++)rgb[i]=byte((prev[i]+2*rgb[i]+next[i]+2)>>2);
}
}
