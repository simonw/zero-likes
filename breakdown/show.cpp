#include <bits/stdc++.h>
#include "money.h"
#if __has_include("tears.h")
#include "tears.h"
#else
namespace tears { void draw(unsigned char*,int,float){} }
#endif
using namespace std;
using B=unsigned char;
const int W=720,H=1280,P=512,Q=1024,NP=P*Q;
const float pi=M_PI;
inline float sq(float x){return x*x;}
inline float sat(float x){return max(0.f,min(1.f,x));}
inline float smooth(float x){x=sat(x);return x*x*(3-2*x);}
inline float fract(float x){return x-floorf(x);}
inline float mixf(float x,float y,float t){return x+t*(y-x);}
inline float randf(int n){return loot::rr(n+433);}
inline int rd(float x){return int(x+.5);}
inline B lim(float x){return (B)min(255.f,max(0.f,x+.5f));}
struct C{
 float r,g,b;
 C operator+(C d) const{return {r+d.r,g+d.g,b+d.b};}
 C operator-(C d) const{return {r-d.r,g-d.g,b-d.b};}
 C operator*(float a) const{return {r*a,g*a,b*a};}
 void write(B *p) const{p[0]=lim(r);p[1]=lim(g);p[2]=lim(b);}
};
inline C get(const B *p){return {float(*p),float(p[1]),float(p[2])};}
inline C mix(C a,C b,float f){return a+(b-a)*f;}
inline C sample(const B*in,float x,float y){
 x=clamp(x,3.f,507.99f); y=clamp(y,2.f,1020.99f);int a=x,b=y;float u=x-a,v=y-b;
 const B*p=in+(a+b*P)*3;
 return mix(mix(get(p),get(p+3),u),mix(get(p+3*P),get(p+3*P+3),u),v);
}
inline void add(B*base,int x,int y,C c,float a){
 if(unsigned(x)<W&&unsigned(y)<H){B*p=base+3*(y*W+x);(get(p)+c*a).write(p);}
}
inline void over(B*base,int x,int y,C c,float a){
 if(unsigned(x)<W&&unsigned(y)<H){B*p=base+3*(y*W+x);mix(get(p),c,sat(a)).write(p);}
}
struct Scene {
 vector<B> near,far,mask; bool flat;
 void load(int s,FILE*pic,FILE*msk){
  near.resize(NP*3);mask.resize(NP); far.resize(NP*3);
  for(int y=0;y<Q;y++){
   fseek(pic,((s/3*Q+y)*3+ s%3)*3*P,SEEK_SET);
   assert(fread(&near[P*y*3],1,P*3,pic)==P*3);
  }
  assert(fread(mask.data(),1,NP,msk)==NP);
  flat=*max_element(mask.begin(),mask.end())==0;
  if(flat)return;
  // The set extends behind the edge of the foreground prop.
  vector<int> root(NP,-1),q;
  for(int i=0;i<NP;i++)if(!mask[i]){
    root[i]=i;
    if(i>P && i<NP-P&& (mask[i+1]||mask[i-1]||mask[i+P]||mask[i-P]))q.push_back(i);
  }
  for(int i=0;i<int(q.size());i++){
   int j=q[i];
   for(int h:{j+1,j-1,j+P,j-P,j+P+1,j+P-1,j-P+1,j-P-1}){
    if(h<0||h>=NP||abs(h%P-j%P)>1||root[h]>=0)continue;
    root[h]=root[j];q.push_back(h);
   }
  }
  for(int j=0;j<NP;j++){
   int x=j%P,y=j/P,k=root[j],u=k%P,v=k/P;
   int a=clamp(rd(u+.78f*(u-x)),2,P-4),b=clamp(rd(v+.78f*(v-y)),1,Q-3);
   int src=mask[b*P+a]?k:b*P+a;
   memcpy(&far[3*j],&near[3*src],3);
  }
  // Soft silhouette mattes.
  vector<B> buf(NP);
  for(int k=0;k<4;k++){
    int w=(s==5||s==16||s==4)?2:4;
    int d=k%2?1:P;
    for(int j=0;j<NP;j++){
     int sum=0;
     for(int m=-w;m<=w;m++)sum+=mask[clamp(j+m*d,0,NP-1)];
     buf[j]=sum/(1+2*w);
    }
    swap(buf,mask);
  }
 }
} scenes[18];
struct Title {int id;float t,group,y,k;vector<B> data;};
vector<Title> caps;
void titles(B*frame,float t){
 int k=0;
 while(k+1<(int)caps.size()&&t>=caps[k+1].t)k++;
 const auto&c=caps[k];float d=t-c.group,tw=t-c.t;
 float scale=c.k*(1+(.105f*sinf(d*30-1.3f)*expf(-d*10))+.048f*expf(-tw*12));
 float o=expf(-9*d);
 float a=.028f*sinf(2.65*c.group)+.025f*o*cosf(23*d);
 float u=cosf(a)/scale,v=sinf(a)/scale;
 float cy=c.y+17*o*cosf(22*d)+3*sinf(t*6);
 for(int y=max(0,(int)cy-150);y<min((int)cy+150,H);y++)for(int x=0;x<W;x++){
   float i=500+u*(x-360)+v*(y-cy),j=120+u*(y-cy)-v*(x-360);
   if(i<0||j<0||i>=999||j>=239)continue;
   int ix=i,iy=j;const B*p=c.data.data()+4*(ix+iy*1000);
   if(!p[3]&&!p[7]&&!p[4003]&&!p[4007])continue;
   float r=i-ix,s=j-iy;
   B*f=frame+(y*W+x)*3;
   float alpha=mixf(mixf(p[3],p[7],r),mixf(p[4003],p[4007],r),s)/255;
   C rgb=mix(mix(get(p),get(p+4),r),mix(get(p+4000),get(p+4004),r),s);
   (get(f)*(1-alpha)+rgb).write(f);
 }
}
// Vertical aerial camera. Position, distance and roll on each cut.
struct Shot {int start,id;float z0,z1,x0,x1,y0,y1,angle,roll;};
Shot edits[]={
{0,0,1.058,1.218,256,266,509,525,-.022,.032},
{29,1,1.14,1.54,277,300,508,568,.043,-.06},
{57,0,1.09,1.275,253,267,557,523,.02,-.021},
{97,2,1.25,1.054,268,256,433,484,-.045,.027},
{150,3,1.30,1.04,270,256,468,510,-.04,.012},
{178,4,1.058,1.56,255,259,520,420,.026,-.072},
{224,5,1.44,1.029,310,250,402,472,.064,-.025},
{300,6,1.075,1.42,255,262,476,348,-.027,.04},
{341,7,1.40,1.041,260,256,417,522,.025,-.012},
{404,8,1.039,1.077,256,268,484,470,-.034,.04},
{456,9,1.23,1.133,232,254,500,559,-.065,.03},
{491,10,1.04,1.09,255,272,487,465,.011,-.015},
{547,11,1.29,1.064,263,256,568,484,.037,-.024},
{600,12,1.05,1.265,256,234,510,532,-.012,.032},
{640,13,1.085,1.31,256,252,477,412,.023,-.025},
{689,14,1.18,1.035,274,263,505,502,.01,.0},
{750,15,1.058,1.398,256,251,489,411,-.026,.038},
{797,16,1.06,1.216,255,257,508,517,.014,-.015},
{840,17,1.095,1.032,256,255,508,552,.019,-.022},
{900,-1}};
struct Cam {
 float x,y,z,r,cs,sn;
 void set(){cs=cosf(r);sn=sinf(r);z*=720.f/498.f;}
 pair<float,float> project(float u,float v)const{return {360+((u-x)*cs-(v-y)*sn)*z,640+((u-x)*sn+(v-y)*cs)*z};}
};
struct Take {
 int s,n;float t,d,q,b,shake,flash; Cam fg,bg;
 Take(int frame){
  n=0;while(edits[n+1].start<=frame)n++;
  Shot a=edits[n];s=a.id;
  t=frame/30.f;d=(frame-a.start)/30.f;q=(frame-a.start+0.5f)/(edits[n+1].start-a.start);b=(edits[n+1].start-frame)/30.f;
  float ease=.53f*q+.47f*(1-powf(1-q,3));
  if(s==5)ease=.52f*q+.48f*smooth((q-.37f)/.22f);
  if(s==14)ease=.37f*q+.63f*smooth((q-.025f)/.42f);
  if(s==17)ease=.7f*q+.3f*smooth((q-.52f)/.23f);
  if(s==15)ease=.58f*q+.42f*smooth((q-.44f)/.13f);
  float x=mixf(a.x0,a.x1,ease),y=mixf(a.y0,a.y1,ease),z=mixf(a.z0,a.z1,ease),r=mixf(a.angle,a.roll,ease);
  float yank=(s==8||s==9||s==3||s==2)?1.f:(s==15?.75f:.15f);
  shake=(.4f+2.f*yank);
  float sx=shake*(.78f*sinf(t*46)+.55f*sinf(23.1*t)+.38f*sinf(82*t));
  float sy=shake*(.7f*sinf(32.1*t)+.56f*cosf(75*t));
  float rx=0,ry=0,rz=0,rr=0;
  switch(s){
   case 0:ry=3.1f*cosf(7.9*t); rx=3.0f*sinf(t*6);rr=.008f*cosf(6*t);break;
   case 1:ry=6*cosf(t*10);rx=5*sinf(8*t);rr=.017f*cosf(t*7);break;
   case 3:ry=16*sinf(8*t);rx=5*cosf(6*t);rr=.035f*cosf(7*t);break;
   case 4:ry=10-25*q;rz=.04*q;break;
   case 5:ry=27-63*q-17*sinf(d*5);rx=14-25*q;rr=.051*sinf(4*d);rz=.003f*q;break;
   case 6:ry=10-24*ease;rr=.02*cosf(3*d);break;
   case 7:ry=6*sinf(12*d);rx=4*cosf(7*d);break;
   case 8:ry=11*cosf(15*d);rx=8*sinf(7.5*d);rr=.047*sinf(7.5*d);rz=.012f*q;break;
   case 10:ry=5*sinf(6*d);rr=.015*sinf(5*d);break;
   case 11:ry=5*cosf(11*d);rr=.016*cosf(5*d);break;
   case 12:ry=12*q;rx=-11*q;rr=.014*cosf(4*d);break;
   case 13:ry=7*cosf(d*3);rr=.024*cosf(d*2);break;
   case 15:ry=-6*cosf(10*t);rz=.096*smooth((d-.7)/.12);break;
   case 16:ry=10*cosf(12*d);rx=7*sinf(6*d);rz=.15*q;rr=.036*sinf(6*d);break;
  }
  float zoom=.037f*expf(-17*d);
  if(s==2||s==8||s==4||s==11||s==15)zoom+=.13f*expf(-21*b);
  x+=sx;y+=sy;z+=zoom;
  fg={x-rx,y-ry,z+rz,r+rr};bg={256+(x-256)*.65f,512+(y-512)*.67f,1.045f+(z-1)*.65f,r*.68f};
  if(s==5)bg={243+q*26,479+q*66,1.16f-.04f*q,r*.8f};
  if(s==8)bg={250+q*12,539-q*75,1.18f-.08f*q,r*.8f};
  if(s==16)bg={256,508,1.08f-.035f*q,r*.75f};
  fg.set();bg.set();
  flash=0;
  for(float hit:{3.22f,4.95f,5.98f,6.17f,7.42f,9.965f,13.44f,16.35f,18.23f,19.94f,21.30f,22.96f,24.96f,26.51f,27.98f})
    flash+=.34f*expf(-21*fabs(t-hit));
 }
};
void line(B*,float,float,float,float,C,float,float);
#include "cycling.h"
void stage(const Take&cut,B*out){
 const auto& a=scenes[cut.s];
 const auto& f=cut.fg; const auto& b=cut.bg;
 vector<B>p=a.near;
 if(cut.s==8||cut.s==9){
   vector<int>acc(p.size(),0);
   for(int k=-2;k<=2;k++){
    auto sub=a.near;pedal(sub,cut.s,cut.d+k*.0034f);
    for(size_t h=0;h<p.size();h++)acc[h]+=sub[h];
   }
   for(size_t h=0;h<p.size();h++)p[h]=acc[h]/5;
 }
 tears::draw(p.data(),cut.s,(cut.n==2?cut.t:cut.d));
 float ff=f.cs/f.z,fg=f.sn/f.z,bf=b.cs/b.z,bg=b.sn/b.z;
 float br=1.f+cut.flash;
 float pulse=cut.s==6||cut.s==4?.1f*powf(max(0.f,cosf(cut.t*17)),5):0;
 for(int j=0;j<H;j++){
  float dy=j-640;
  float x0=f.x+dy*fg,y0=f.y+dy*ff,u0=b.x+dy*bg,v0=b.y+dy*bf;
  for(int i=0;i<W;i++){
   float dx=i-360;
   float x=x0+dx*ff,y=y0-dx*fg;
   C c;
   float q=a.flat?1.f:a.mask[clamp(int(y),0,Q-1)*P+clamp(int(x),0,P-1)]/255.f;
   if(q>.999f)c=sample(p.data(),x,y);
   else {
    float u=u0+dx*bf,v=v0-dx*bg;
    C d=sample(a.far.data(),u,v);
    c=q<.001f?d:mix(d,sample(p.data(),x,y),q);
   }
   float rad=sq(dx/490)+sq(dy/846);
   float grade=(br-.119f*rad+pulse*(1-q));
   c=c*grade+C{154,142,131}*cut.flash;
   c.write(out+3*(j*W+i));
  }
 }
}
void glow(B*out,float x,float y,float rad,C col,float power,int mode=0,float ang=0){
 if(power<.012f||rad<.5f)return;
 float v=sinf(ang)/rad,u=cosf(ang)/rad;
 for(int j=max(0,int(y-rad));j<min(H,int(y+rad+1));j++)for(int i=max(0,int(x-rad));i<min(W,int(x+rad+1));i++){
  float a=(i-x)*u+(j-y)*v,b=(j-y)*u-(i-x)*v;
  float k=sq(a)+sq(b);if(k>=1)continue;
  float alpha=sq(1-k)/(1+11*k);
  if(mode){
   float aa=fabs(a),bb=fabs(b);
   if(mode==1)alpha=4*sq(1-sqrtf(k))*sat(1-min(aa,bb)*(32+100*k))+.9f*sq(alpha);
   if(mode==2)alpha=4*sq(1-aa)*sat(1-bb*140)+.08f*alpha;
   if(mode==3)alpha=.08f*alpha+sq(1-k)*.65f+.28f*sat(1-abs(k-.75f)*22);
  }
  add(out,i,j,col,power*alpha);
 }
}
void spark(B*out, const Cam&cam,float u,float v,float r,float t,float power,C col={255,235,181}){
 auto [x,y]=cam.project(u,v);
 glow(out,x,y,.86*r,col,.35*power);
 glow(out,x,y,r,col,1.7*power,1,.23f+.88*t);
}
void line(B*out,float x,float y,float u,float v,C c,float a,float w){
 float dx=u-x,dy=v-y,l=sqrtf(sq(dx)+sq(dy));
 if(l<.1f||!isfinite(l))return;
 float ux=dx/l,uy=dy/l;
 if(abs(uy)>abs(ux)){
  for(int j=max(0,int(min(y,v)-w));j<=min(H-1,int(max(y,v)+w));j++){
   float q=(j-y)/dy;float cx=(x+q*dx);
   if(q>1||q<0)continue;
   for(int i=max(0,int(cx-2*w-1));i<min(W,int(cx+2*w+2));i++){
    float b=sat(w+.5f-abs((i-cx)*uy));
    add(out,i,j,c,b*a*(1-.84*q));
   }
  }
 }else{
  for(int i=max(0,int(min(x,u)-w));i<=min(W-1,int(max(x,u)+w));i++){
   float q=(i-x)/dx;float cy=y+q*dy;
   if(q>1||q<0)continue;
   for(int j=max(0,int(cy-2*w-1));j<min(H,int(cy+2*w+2));j++){
    float b=sat(w+.5f-abs((j-cy)*ux));
    add(out,i,j,c,b*a*(1-.84*q));
   }
  }
 }
}
void rain(B*out,const Take&a){
 int s=a.s;float t=a.t;
 bool shower=(s>=2&&s<=4)||s==6||s==8||s==9;
 if(shower){
  for(int i=0;i<500;i++){
   float z=.25f+randf(i*4)*1.55f;
   float x=fract(randf(i*4+1)-t*.31f/z)*1000-120;
   float y=fract(randf(i*4+2)+t*.91f/z)*1540-100;
   float len=(17+randf(i*4+3)*21)/z;
   float power=(s==2||s==8||s==9?.082f:.17f)/z;
   line(out,x,y,x+len*.25,y-len,{164,226,255},power,.50f/z);
  }
 }
 if(s==3||s==4||s==8||s==9||s==12){
  for(int i=0;i<680;i++){
    float life=.32f+randf(i*9+1)*.68f;
    float v=fract(randf(i*9)+t/life);
    float k=v*life;
    float dz=1.24f+randf(i*9+7)*1.0f-(1.32f+randf(i*9+6)*.71f)*k;
    if(dz<=.20f)continue;
    float side=i%2?1:-1;
    float xi=(s==8?120:s==9?-101:s==12?-70:0)+(randf(i*9+3)-.5f)*420;
    float yi=(s==4?110:s==9?298:s==12?287:444)+randf(i*9+2)*180;
    float vx=side*(randf(i*9+4)*681+240),vy=-(500+randf(i*9+5)*1460);
    float x=360+(xi+vx*k)/dz,y=640+(yi+vy*k+1750*sq(k))/dz;
    float size=(1+randf(i*9+8)*3.3f)/dz;
    float alpha=(1-v)*.88f*(s==4?.42f:1.f);
    line(out,x,y,x-vx*.014f/dz,y-(vy+3500*k)*.014f/dz,{200,243,255},alpha,size*.55f);
    if(i%5==1)glow(out,x,y,size*2.7,{195,235,255},alpha);
  }
 }
 if(s==5||s==8||s==9||s==4){
  for(int i=0;i<130;i++){
   float angle=randf(i)*pi*2;
   float z=fract(randf(i+500)+t*(1+randf(i+250)));
   float l=460+420*sq(z),len=(.2+randf(i+150))*230;
   float x=360+l*cosf(angle),y=522+.97f*l*sinf(angle);
   line(out,x,y,x+len*cosf(angle),y+len*sinf(angle),{227,244,255},(s==9?.31f:.17f)*sin(pi*z),randf(i+150)*2.1f+.33f);
  }
 }
}
void flare(B*out,const Cam&cam,float u,float v,float k,C col={255,163,62}){
 auto [x,y]=cam.project(u,v);
 glow(out,x,y,128,col,1.26*k);
 glow(out,x,y,341,col,.24*k,2);
 for(int i=1;i<=4;i++){
  float d=.56f+i*.36f;
  glow(out,360+(x-360)*(1-d),640+(y-640)*(1-d),16+randf(i)*56,col,(.19+randf(i)*.09)*k,3);
 }
}
void atmosphere(B*out,const Take&a){
 const int s=a.s;float t=a.t,d=a.d;const auto&cam=a.fg;
 C hot={255,187,57},cream={255,238,207},ice={169,235,255};
 if(s==0){
  float k=.81f+.18f*sinf(t*27)+.08f*sinf(51*t);
  auto [x,y]=cam.project(311,658);
  glow(out,x+4*sinf(32*t),y,102,hot,k*.77f);glow(out,x+2*sinf(26*t),y-9,35,cream,k);
  spark(out,cam,194,455,38,t,max(.05f,sinf(t*9)));
  spark(out,cam,354,437,31,t,max(.05f,cosf(t*8)));
 }
 if(s==4)flare(out,a.bg,311,170,.67f+.25f*sinf(10*d));
 if(s==5){
  for(auto [x,y]:{pair<float,float>{45,629},{369,648}}){
   float powr=.91f+.17f*sinf(45*t)+.13f*cosf(97*t);
   flare(out,cam,x,y,powr);
   auto [u,v]=cam.project(x,y);
   for(int k=0;k<240;k++){
    float age=fract(randf(k)+d*(3.8+randf(k+311)));
    float dist=age*(158+164*randf(k+1234));
    float dx=dist*(-.89f+randf(k+99)*.29f),dy=dist*(.49f+randf(k+327)*.35f);
    line(out,u+dx,v+dy,u+dx*1.28f,v+dy*1.28f,{255,125,15},sq(1-age)*.9f,1.3+randf(k)*2);
   }
  }
  spark(out,cam,258,257,64,t,powf(sat(sinf(5*d)),5));
 }
 if(s==6){
  flare(out,a.bg,364,28,1+.5*sinf(d*5));
  spark(out,cam,219,229,59,t,sq(sat(sinf(d*4))),ice);
 }
 if(s==8)flare(out,cam,355,473,1.22f+.22f*sinf(12*t));
 if(s==10)flare(out,a.bg,368,310,.91f+.27f*cosf(6*d));
 if(s==11){
  flare(out,cam,377,598,.7f+.55f*cosf(5*d));
  spark(out,cam,158,351,36,t,sat(sinf(7*d)));
 }
 if(s==12)flare(out,cam,227,731,.9);
 if(s==13){
  spark(out,cam,322,219,99,t,sq(sat(sinf(d*6.5))));
  spark(out,cam,209,252,69,t,sat(cosf(d*6.6)));
  spark(out,cam,275,627,110,t,sq(sat(sinf(d*4))));
  flare(out,cam,131,126,.55f+.32f*cosf(9*d));
 }
 if(s==14){
  spark(out,cam,301,730,83,t,sat(sinf(d*6)));
  spark(out,cam,247,255,56,t,sat(cosf(d*6)));
  flare(out,cam,205+210*d,563,.66f*sq(sat(sinf(2*d))));
 }
 if(s==15)spark(out,cam,142,574,101,t,sq(sat(sinf(d*6))));
 if(s==17)spark(out,cam,154,261,62,t,sq(sat(sinf(d*5))));
 if(s==1||s==2||s==9)return;
 // dust drifting in and out of focus
 for(int i=0;i<100;i++){
  float life=fract(randf(i*5)+t*.22f);
  float z=.62f+(1-life)*1.6f;
  float x=360+((randf(i*5+1)-.5f)*1550+70*sinf(t*1.7f+i))/z;
  float y=640+((randf(i*5+2)-.5f)*2360-444*life)/z;
  if(abs(x-360)<210&&abs(y-540)<310)continue;
  float k=sin(pi*life)*sq(.5f+.5f*sinf(i+7*t));
  C c=(s==6||s==4||s==8)?ice:hot;
  if(i%5==0)spark(out,Cam{360,640,1,0,1,0},x,y,21+randf(i+8)*46,t,k*.61,c);
  else glow(out,x,y,(3.f+randf(i*5+4)*19)/z,c,k*.76f,3);
 }
}
void clickbait(B*out,const Take&a){
 if(a.s==1){
  auto [x,y]=a.fg.project(302,637);
  float r=a.fg.z*(106+4*cos(18*a.t)),h=.58f*r;
  float d=a.d;
  for(int j=max(0,int(y-h-46));j<min(H,int(y+h+46));j++)for(int i=max(0,int(x-r-45));i<min(W,int(x+r+46));i++){
   float u=(i-x)/r, v=(j-y-(i-x)*.12f)/h;
   if(fract((atan2f(v,u)+pi)/6.283f+.29)>d*5.75)continue;
   float w=fabsf(sqrtf(u*u+v*v)-1)*h;
   over(out,i,j,{15,6,7},.78f*sat(11-w));
   over(out,i,j,{255,242,239},sat(9-w));
   over(out,i,j,{255,12,28},sat(6-w));
  }
  float dx=x-46+12*sinf(16*d),dy=y-h-16+14*sinf(16*d);
  float f=.77f+.24f*smooth(d*10);
  for(int j=max(0,int(dy-332));j<min(H,int(dy+22));j++)for(int i=max(0,int(dx-295));i<min(W,int(dx+42));i++){
   float u=(i-dx)*.76f-(j-dy)*.65f,v=(dx-i)*.65f+(dy-j)*.76f;
   float distance=min(max(abs(u)-v*.60f,max(-v,v-143*f)),max(abs(u)-31*f,max(104*f-v,v-303*f)));
   if(distance<15){
    over(out,i,j,{20,2,6},.82f*sat(13-distance));
    over(out,i,j,{255,255,255},sat(9-distance));
    over(out,i,j,{255,15,21},sat(1-distance));
   }
  }
 }
 if(a.s==11){
  for(int i=0;i<52;i++){
   float t=a.d-.54f*randf(i*10);
   if(t<0)continue;
   float angle=randf(i*10+1)*2*pi;
   float vx=sin(angle)*(500+randf(i*10+2)*680),vy=cos(angle)*1016-640;
   float z=1.8f-(randf(i*10+3)+.2f)*t;
   if(z<.23f)continue;
   float x=360+(vx*t)/z,y=873+(vy*t+354*t*t)/z;
   float g=smooth(t/.15f)*smooth((1.72-t)/.34f);
   if(t<.28f||(fabs(x-360)<212&&y<1064))continue;
   float r=(22+29*randf(i*10+4))*g/z;
   if(x<-r||x>W+r||y<-r||y>H+r||r<=2)continue;
   float alpha=.67f*sin(6*t+i);
   float u=cosf(alpha)/r,v=sinf(alpha)/r,k=.4f+.6f*abs(cosf(t*3+i));
   glow(out,x,y,r*1.6,{255,60,55},.6);
   for(int j=max(0,int(y-1.35*r));j<min(H,int(y+1.35*r+1));j++)for(int h=max(0,int(x-1.35*r));h<min(W,int(x+1.35*r+1));h++){
    float xx=((h-x)*u+(j-y)*v)/k,yy=((j-y)*u-(h-x)*v);
    float dist=yy<-.1f?hypotf(fabsf(xx)-.444f,yy+.25f)-.498f:(fabsf(xx)+.9f*yy-.828f)*.75f;
    if(dist<.15f){
     C c={249,20,50};if(i%3==0)c={255,163,6};
     c=c*(1-.38f*yy)+C{255,246,216}*powf(sat(1-2*(sq(xx+.57f)+sq((yy+.52f)*1.8f))),10);
     over(out,h,j,{255,228,197},sat((.058f-dist)*r));
     over(out,h,j,c,sat(-dist*r));
    }
   }
  }
 }
}
void post(B*rgb,const Take&a){
 float e=(a.s==4||a.s==5||a.s==0||a.s==6||a.s==12||a.s==15||a.s==9||a.s==2||a.s==8||a.s==11)?1:.45;
 float value=e*(expf(-18*a.b)*.27f+expf(-23*a.d)*.095f);
 if(a.n==0||a.s==17)value=0;
 if(value<.008)return;
 vector<B>tmp(rgb,rgb+W*H*3);
 #pragma GCC ivdep
 for(int i=0;i<W*H;i++){
  int x=i%W,y=i/W;
  int f=0,g=0,h=0;
  for(int j=0;j<9;j++){
   int q=rd(x+(360-x)*j*value*.125f),p=rd(y+(531-y)*j*value*.125f);
   B *v=tmp.data()+3*(q+p*W);
   f+=v[0];g+=v[1];h+=v[2];
  }
  rgb[3*i]=f/9;rgb[3*i+1]=g/9;rgb[3*i+2]=h/9;
 }
}
void render(int frame,B*out){
 Take a(frame);
 stage(a,out);
 if(a.s==8||a.s==9)spokes(out,a);
 rain(out,a);
 loot::draw(out,a.s,a.d);
 atmosphere(out,a);
 clickbait(out,a);
 post(out,a);
 titles(out,a.t);
}
#include "breakdown/panels.cpp"
int main(int argc,char**argv){
 FILE*pic=fopen("render/photos.rgb","rb"),*msk=fopen("render/blocking.bin","rb");
 if(!pic||!msk)return 1;
 for(int i=0;i<18;i++)scenes[i].load(i,pic,msk);
 scenes[3].flat=true;
 #pragma omp parallel for
 for(int s=5;s<=16;s++){
   if(s==9||s==11||s==14||s==15)continue;
   auto&sc=scenes[s];
   vector<B> copy=sc.far;
   for(int k=0;k<4;k++){
    vector<B> tmp=sc.far;
    int w=s==8?13:s==5?11:6;
    for(int y=0;y<Q;y++)for(int x=0;x<P;x++){
      C sum{};
      for(int u=-w;u<=w;u++){
        int i=clamp(x+(k%2?u:0),0,P-1),j=clamp(y+(k%2?0:u),0,Q-1);
        sum=sum+get(&tmp[3*(i+j*P)]);
      }
      (sum*(1.f/(2*w+1))).write(&sc.far[3*(x+y*P)]);
    }
   }
   for(int i=0;i<NP;i++){
    int x=i%P,y=i/P;
    float l=.25f;
    if(s==5)l=curve(y,117,231)*curve(y,794,637);
    if(s==6||s==7||s==10||s==12||s==16||s==13)l=.73f;
    C col=get(&sc.far[3*i]);
    if(s==8){
      l=curve(y,0,98)*curve(y,900,730);
      float v=curve(y,570,145)*curve(x,490,367);
      col=mix(col,sample(scenes[4].near.data(),x*.85f,3+y*.33f),v*.9f);
    }
    mix(get(&copy[3*i]),col,l).write(&sc.far[3*i]);
   }
 }
 FILE* txt=fopen("render/text.rgba","rb");ifstream sub("render/subs.txt");
 Title c;
 while(sub>>c.id>>c.t>>c.group>>c.y>>c.k){
   c.data.resize(1000*240*4);
   assert(fread(c.data.data(),1,1000*240*4,txt)==1000*240*4);
   caps.push_back(move(c));
 }

 for(int idx=0;idx<6;idx++){
    auto& bg=backgrounds[idx];bg.resize(NPX);
    FILE*fp=fopen(("breakdown/h"+to_string(idx)+".rgb").c_str(),"rb");
    assert(fread(bg.data(),1,NPX,fp)==NPX); fclose(fp);
 }
 vector<pair<int,int>> jobs;
 for(int idx=0;idx<6;idx++){
  int ix=0;while(edits[ix].id!=choice[idx])ix++;
  int l=edits[ix].start,r=edits[ix+1].start;
  if(argc>1)jobs.push_back({idx,(l+r)/2});
  else for(int j=l;j<r;j++)jobs.push_back({idx,j});
 }
 const int K=14;
 vector<vector<B>> results(K,vector<B>(NPX));
 for(int k=0;k<jobs.size();k+=K){
  int m=min(K,int(jobs.size())-k);
  #pragma omp parallel for schedule(dynamic,1)
  for(int n=0;n<m;n++)compose(jobs[k+n].first,jobs[k+n].second,results[n].data());
  for(int n=0;n<m;n++)fwrite(results[n].data(),1,NPX,stdout);
 }
}
