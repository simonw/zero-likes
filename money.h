#pragma once
#include <cmath>
#include <algorithm>
#include <cstdint>
namespace loot {
using u8=unsigned char;
inline float mx(float a,float b){return a>b?a:b;}
inline float mn(float a,float b){return a<b?a:b;}
inline float sat(float a){return mn(1,mx(0,a));}
inline float frac(float x){return x-floorf(x);}
inline float sq(float x){return x*x;}
inline float rr(int n){uint32_t h=n*0x27d4eb2dU;h=(h^(h>>16))*0x7feb352dU;h=(h^(h>>15))*0x846ca68bU;return (h>>8)/16777216.f;}
inline void over(u8* p,float r,float g,float b,float a){
 p[0]+=a*(mn(r,255)-p[0]);p[1]+=a*(mn(g,255)-p[1]);p[2]+=a*(mn(b,255)-p[2]);
}
inline float dollar(float x,float y){
 float box=mx(fabsf(y)-.61f,fabsf(x)-.043f);
 if(y<0){x=-x;y=-y;}
 float c=mx(fabsf(sqrtf(sq(x*0.74f)+sq(y-.207f))-.205f)-.074f, -x-.045f);
 float d=mx(fabsf(x)-.294f, fabsf(y-.418f)-.072f);
 float e=mx(fabsf(x)-.10f, y-.071f);
 float f=mx(fabsf(y-.318f)-.08f,fabsf(x+.263f)-.067f);
 float t=mx(fabsf(y-.403f)-.063f,fabsf(x+.196f)-.067f);
 if(y<.225f){float g=mx(fabsf(sqrtf(sq(x*.74f)+sq(y+.207f))-.205f)-.074f,x+.015f);c=mn(c,g);}
 return mn(box,mn(c,mn(f,mn(t,mn(d,e)))));
}
struct Note{
 float p[128][320];
 Note(){
  for(int j=0;j<128;j++)for(int i=0;i<320;i++){
   float x=(i-159.5f)/64,y=(j-63.5f)/64,a=fabsf(x),b=fabsf(y);
   float edge=mn(2.5f-a,1-b);
   float k=.035f+.09f*rr(i+j*320);
   if(edge>.083f)k=.69f;
   if(edge>.13f)k=.1f;
   if(edge>.16f)k=.74f;
   if(edge>.235f){
     k=.27f+.105f*sinf(y*91+x*21+4*sinf(x*15))+.11f*sinf(y*82-x*26-5*sinf(x*19));
     if(b>.55f&&a<1.46f) k=.65f+.26f*sinf(60*x)+.05f*sinf(38*y);
     if(fabsf(b-.44f)<.035f && a<1.45f)k=.74f*rr(i/3);
     float px=x-1.3f,py=y-.06f;
     if(sq(px)+sq(py)<.085f+.01f*sinf(14*atan2f(py,px))) k=.54f+.23f*cosf(45*sqrtf(px*px+py*py));
     if(a<1.45f&&x<0&&b<.32f)k=dollar((x+1.25f)*2.2f,y*2.2f)<0?.85f:.15f;
   }
   float z=sqrtf(sq(x*1.44f)+sq(y));
   if(z<.86f)k=.08f;
   if(z<.817f)k=.81f;
   if(z<.76f)k=.49f+.23f*cosf(z*86);
   if(z<.685f){
    k=.77f+.15f*sinf(x*124);
    if(sq((x+.06f)*3.47f)+sq((y+.19f)*2.48f)<1 || sq(x-.061f)+sq(y+.26f)<.078f || (mx(.205f-y,a-y*.7f)<0) ) k=.1f+.14f*cosf((x+2*y)*44);
    if(sq((x+.07f)/.205f)+sq((y+.11f)/.29f)<1){ k=.32f+.18f*cosf(64*y+sin(16*x))+.43f*sat((x+.12f)*8);
     if(fabsf(y+.19f)<.035f || fabsf(y-.014f)<.022f)k=.84f; }
    if(y>.18f&&fabsf(x+.09f)>.28f-.47f*y)k=.82f+.17f*sinf(63*(x-y));
   }
   if(a>1.51f&&a<2.33f&&b<.8f){
    float h=sqrtf(sq((a-1.91f)*1.67f)+sq((b-.51f)*1.32f));
    k=h<.52f?.83f+.13f*sinf(73*h):.3f;
    if(b<.21f)k=.51f+.27f*cosf((a-1.91f)*92+cosf(y*55)*2);
    float dn=fabsf(b-.51f);
    if(h<.37f) k=.85f;
    if(dn<.129f&&(fabsf(a-1.73f)<.043f||fabsf(sqrtf(sq(1.64f*(a-1.89f))+sq(dn))-.097f)<.041f||fabsf(sqrtf(sq(1.64f*(a-2.073f))+sq(dn))-.097f)<.041f))k=.01f;
   }
   p[j][i]=k;
  }
 }
 float sample(float u,float v) const{
  float fx=sat(.5f+.5f*u)*318,fy=sat(.5f+.5f*v)*126;
  int x=fx,y=fy;float a=fx-x,b=fy-y;
  return (1-b)*((1-a)*p[y][x]+a*p[y][x+1])+b*((1-a)*p[y+1][x]+a*p[y+1][x+1]);
 }
};
inline void bill(u8* rgb,float x,float y,float r,float angle,float phase,float alpha){
 static const Note note;
 float sx=cosf(angle),sy=sinf(angle),tilt=cosf(phase),bend=sinf(phase),is=1.f/r;
 float w=.4f*(.08f+.92f*fabsf(tilt));
 int bx=int(r*(fabsf(sx)+fabsf(sy)*.63f))+2,by=int(r*(fabsf(sy)+fabsf(sx)*.63f))+2;
 for(int j=std::max(0,int(y)-by);j<=std::min(1279,int(y)+by);j++)for(int i=std::max(0,int(x)-bx);i<=std::min(719,int(x)+bx);i++){
  float a=i-x,b=j-y,u=(a*sx+b*sy)*is;
  if(fabsf(u)>1+is)continue;
  float p=phase*1.4f+u*4.2f;
  float q=(b*sx-a*sy)*is-(.105f+.063f*bend)*sinf(p)-.045f*u*u;
  float ww=w*(1+.14f*u*bend);
  float cov=alpha*sat(.5f+r*mn(1-fabsf(u),ww-fabsf(q))); if(cov<=0)continue;
  float v=q/ww;
  float c=note.sample(u,v);
  if(r<85)c=.55f*c+.225f*(note.sample(u-.38f*is,v-.76f*is)+note.sample(u+.38f*is,v+.76f*is));
  float light=.77f+.15f*tilt+.26f*cosf(p)+.18f*sq(cosf(p));
  float rim=sat(1-r*mn(1-fabsf(u),ww-fabsf(q))*.6f),glow=25*rim+12*sq(cosf(p));
  over(rgb+3*(i+720*j),(251-226*c)*light+glow,(252-177*c)*light+glow,(214-166*c)*light+glow*.7f,cov);
 }
}
inline void coin(u8* rgb,float x,float y,float r,float angle,float phase,float alpha){
 float co=cosf(angle),si=sinf(angle),yaw=sinf(phase),face=cosf(phase),sk=face<0?-yaw:yaw;
 float z=mx(.002f,fabsf(face)),off=sk*.098f,inv=1/r;
 float sun=.5f+.5f*cosf(phase*2.f-.3f+angle);
 float roll=.42f*sinf(phase*.4f),cr=cosf(roll),sr=sinf(roll);
 int extent=int(r*1.025f)+2;
 for(int j=std::max(0,(int)y-extent);j<=std::min(1279,(int)y+extent);j++)for(int i=std::max(0,(int)x-extent);i<=std::min(719,(int)x+extent);i++){
   float a=i-x,b=j-y;
   float u=(a*co+b*si)*inv,v=(b*co-a*si)*inv;
   float h=sqrtf(mx(0,1-v*v));
   float d=mn(1-fabsf(v),h*z+fabsf(off)-fabsf(u));
   float cov=alpha*sat(.5f+d*r);
   if(cov<=0)continue;
   float m=(u-off)/z;
   float L=0;
   if(fabsf(m)>h){
    float k=sk>=0?-1.f:1.f;
    float N=(k*h*co*z-v*si)*(-.53f)+(v*co+k*h*z*si)*(-.63f)+h*fabsf(sk)*.57f;
    float rib=.5f+.5f*sinf(105.f*asinf(mn(1,mx(-1,v))));
    L=.30f+.33f*sat(N*1.3f)+.61f*sq(sq(sat(N+.18f)))+.34f*rib;
   }else{
    float radial=sqrtf(sq(m)+sq(v));
    float k=dollar(m*cr+v*sr,v*cr-m*sr);
    float edge=mn(fabsf(radial-.771f)-.012f,fabsf(radial-.928f)-.047f);
    if(fabsf(radial-.835f)<.03f) edge=mn(edge,sqrtf(sq(radial-.835f)+sq(.099f*(frac(53.f*atan2f(v,m)*.159155f)-.5f)))-.022f);
    float side=mn(edge,k);
    float along=m*.33f-v*.94f;
    L=.69f+.33f*sun-.14f*(m*si+v*co)+.095f*cosf(9*along+phase*2);
    if(side<0)L+=.23f;
    if(edge<k&&edge<0)L+=.07f;
    float edgeW=.023f+.34f*inv;
    if(fabsf(side)<edgeW*1.8f){
      float nx=m,ny=v;
      if(k<edge){
       float A=m*cr+v*sr,B=v*cr-m*sr,dx=dollar(A+.02f,B)-dollar(A-.02f,B),dy=dollar(A,B+.02f)-dollar(A,B-.02f);
       nx=(dx*cr-dy*sr)*25;ny=(dy*cr+dx*sr)*25;
      }else if(radial<.771f||(radial>.8f&&radial<.928f)){nx=-m;ny=-v;}
      float n=-nx*(co+si)-ny*(co-si);
      L+=.57f*n*sat(1.4f-fabsf(side)/edgeW);
      if(side>0)L-=.41f*sat(1.7f-side/edgeW);
    }
    float refl=sat(1.f-fabsf(.42f*m+.88f*v+1.64f*sinf(phase*2+.34f))*3.f);
    L+=.86f*refl*refl;
    if(radial>.961f)L+=.28f*(1-m*co+v*si);
   }
   L=mx(.105f,L);
   over(rgb+3*(i+720*j),308*L,194*L*L+12,18*L+380*mx(0,L-1.02f),cov);
 }
}
inline void gleam(u8* rgb,float x,float y,float sz,float light){
 int a=int(sz)+2;
 for(int j=std::max(0,(int)y-a);j<=std::min(1279,(int)y+a);j++)for(int i=std::max(0,(int)x-a);i<=std::min(719,(int)x+a);i++){
   float h=(i-x)/sz,v=(j-y)/sz;
   float u=.9f*h-.435f*v,w=.9f*v+.435f*h;
   float dx=fabsf(u),dy=fabsf(w);
   float G=sq(sat(1-dx-dy))*(1/(1+1450*sq(mn(dx,dy)))+.28f/(1+65*(u*u+w*w)));
   G*=light;
   u8 *px=rgb+3*(i+720*j);
   px[0]=mn(255,px[0]+G*560);
   px[1]=mn(255,px[1]+G*448);
   px[2]=mn(255,px[2]+G*285);
 }
}
inline void draw(unsigned char* rgb,int shot,float elapsed){
 bool gold=(shot==12||shot==14);
 if(!gold&&shot!=13&&shot!=5&&shot!=15)return;
 int count=shot==5?52:shot==12?70:shot==13?31:shot==14?18:30;
 float t=elapsed;
 for(int i=0;i<count;i++){
  int h=shot*1727+i*13;
  float a=rr(h),b=rr(h+1),c=rr(h+2),d=rr(h+3),e=rr(h+4),f=rr(h+5);
  float depth=(i+.5f)/count;
  float size=.26f+1.13f*depth*depth;
  float sign=i&1?-1.f:1.f;
  float x,y,r,alpha=1,phase=10*e+sign*(3.7f+3*d)*t;
  float ang=5*f+(c-.5f)*t*3.2f;
  if(shot==5||shot==15){
    float q=frac(b+t*(.52f+.24f*d));
    float scale=.35f/(1.12f-q);
    x=360+sign*(176+310*a)*scale;
    y=(shot==5?412:600)+(c-.44f)*1760*scale+scale*scale*(shot==15?194:-92);
    r=(29+57*depth)*scale;
    alpha=.94f*sat(5*q)*sat((scale-.32f)*4);
    if(shot==15){x+=sign*45*sinf(2*t+5*d);y+=70*scale;}
   }else{
    float q=frac(b+t*(.25f+.32f*size+.11f*d));
    float drift=(42+29*depth)*sinf(2.7f*t+6*e);
    x=360+sign*(a*401)+drift;
    if(shot==14)x=360+sign*(321+85*a)+drift*.45f;
    if(shot==13 && depth>.31f)x=360+sign*(190+a*211)+drift;
    y=-180+1640*q;
    r=(gold?44:82)*size*(.67f+.65f*f);
    if(shot==14)r*=.74f;
    alpha=.96f;
   }
   if(shot==14){
     float weight=sat(1.7f-fabsf(y-831)*.004f);
     x+=weight*(sign<0?-5:42);
   }else if(shot!=12){
     float y0=shot==5?327.f:shot==13?293.f:440.f;
     float d=shot==5?102.f:shot==13?155.f:152.f;
     float offset=shot==5?65.f:shot==13?-32.f:28.f;
     float weight=sat(1.8f-fabsf(y-y0)*.0041f);
     float avoid=mx(0,d+offset*sign+r-fabsf(x-360));
     x+=weight*avoid*sign;
   }
   if(x+r*1.3f<0||x-r*1.3f>=720||y+r*1.3f<0||y-r*1.3f>=1280||alpha<=0)continue;
   if(gold){
    coin(rgb,x,y,r,ang,phase,alpha);
    float intensity=sat((cosf(phase*1.8f)-.85f)/.15f);
    if(r>20&&intensity>.01f)gleam(rgb,x+.87f*r*sinf(ang),y-.87f*r*cosf(ang),r*1.24f,intensity);
   }
   else bill(rgb,x,y,r,ang,phase,alpha);
 }
}
}
