// Independent front pedal, rear pedal, crank and spoke light trails.
inline float curve(float x,float a,float b){return smooth((x-a)/(b-a));}
inline float ellipse(float x,float y,float u,float v,float w,float h){return sq((x-u)/w)+sq((y-v)/h);}
void pedal(vector<B>&p,int s,float d){
 const auto* in=scenes[s].near.data();
 if(s==9){
  // Dark sea and spray behind the crank in the insert.
  for(int y=270;y<766;y++)for(int x=186;x<452;x++){
   float l=curve(y,290,385)*curve(x,(y<480?222:182),(y<480?261:209))*curve(y,757,729)*curve(x,449,431);
   if(l==0)continue;
   C a=sample(in,455+.16f*(x-290),y-18);
   C b=sample(in,463+15*sinf(.033f*x)-.045f*(x-290),y+92);
   C c=sample(in,479+.13f*(x-260),y+50);
   C far=mix(mix(a,b,smooth((y-468)/76)),c,.21f);
   B*o=&p[3*(y*P+x)];
   mix(get(o),far,l).write(o);
  }
 }else{
  for(int y=528;y<704;y++)for(int x=86;x<210;x++){
   float k=curve(ellipse(x,y,143,657,62,47),1.1,.80);
   k=max(k,curve(ellipse(x,y,140,589,25,63),1.1,.68));
   if(k<=0)continue;
   B*o=&p[3*(y*P+x)];
   mix(get(o),sample(in,89-(x-95)*.27f,y+21),k).write(o);
  }
 }
 float crank=2*pi*(s==8?d*1.73f:d*2.12f+.09f);
 for(int h=1;h>=0;h--){
  if(s==8&&h)continue;
  float a=crank+h*pi;
  float lm=s==9?.78f:.33f;
  float ax=s==9?310:174,ay=s==9?556:722;
  float mx=ax+(-20*cosf(a)-70*sinf(a))*lm;
  float my=ay+(-132*cosf(a)+33*sinf(a))*lm;
  float rx=s==9?(h?292:333):146,ry=s==9?(h?690:429):673;
  float x0=mx-rx,y0=my-ry;
  float L=sq(ax-mx)+sq(ay-my);
  for(int j=max(0,(int)min(ay,my)-24);j<min(Q,int(max(ay,my))+25);j++)for(int i=max(0,(int)min(ax,mx)-23);i<min(P,int(max(ax,mx))+24);i++){
   float m=sat(((i-ax)*(mx-ax)+(j-ay)*(my-ay))/L);
   float r=hypotf(i-ax-m*(mx-ax),j-ay-m*(my-ay))/lm;
   B*o=&p[3*(j*P+i)];
   mix(get(o),C{43,38,32}+C{180,165,138}*sat(1-abs(r-9)*.28),smooth((14-r)*.5f)).write(o);
  }
  float xin=s==8?137:(h?303:344);
  float hmin=s==8?498:(h?450:140),top=s==8?477:136,ht=ry-hmin;
  float angle=atan2f(xin-mx, max(1.f,my-top))-.035f;
  float cs=cosf(angle),sn=sinf(angle);
  for(int y=max(0,int(top)-24);y<min(Q,85+int(my));y++)for(int x=max(0,int(mx)-145);x<min(P,int(mx)+168);x++){
   float tx=rx+(x-mx)*cs+(y-my)*sn,ty=ry+(y-my)*cs-(x-mx)*sn;
   float k=(ty-hmin)/ht;
   float xj=mixf(tx,x-x0,smooth((k-.64f)/.28f)),yj=mixf(ty,y-y0,smooth((k-.64f)/.28f));
   float w;
   // Continue the shin all the way to the upper leg as the crank turns.
   float joint=s==8?95.f:(h?120.f:120.f);
   float shaft=curve(my-y,joint*.52f,joint);
   float len=sat((my-y-joint)/max(1.f,my-joint-top));
   float base=s==8?135.f:(h?304.f:348.f);
   float knee=s==8?134.f:(h?336.f:384.f);
   float nw=s==8?140.f:(h?301.f:341.f);
   float yd=s==8?583.f:(h?563.f:318.f);
   float yk=s==8?504.f:(h?479.f:132.f);
   float center=mixf(mx,knee,sat((my-y-joint*.5f)/max(1.f,my-joint*.5f-top)));
   float diff=x-center;
   float xu=mixf(nw,base,len)+diff;
   float yu=mixf(yd,yk,len);
   if(!h&&s==9)xu+=40*len;
   xj=mixf(xj,xu,shaft);yj=mixf(yj,yu,shaft);
   if(s==8){
    float a=curve(ellipse(xj,yj,140,553,27,101),1,.60);
    float b=curve(ellipse(xj,yj,145,657,50,33),1.12,.92);
    float c=curve(abs(xj-146),37,31)*curve(abs(yj-681),15,9);
    w=max(max(a,b),c);
   }else if(!h){
    float foot=curve(abs(xj-334),44+max(0.f,yj-328)*.57f,36+max(0.f,yj-328)*.57f)*curve(yj,310,347)*curve(yj,466,456)*curve(xj,433,426)*curve(xj,236,244);
    float ankle=curve(abs(xj-342),33,25)*curve(yj,185,227)*curve(yj,401,354);
    float feathers=curve(ellipse(xj,yj,376,168,60,117),1,.54);
    w=max(max(foot,ankle),feathers);
   }else{
    float foot=curve(abs(xj-300),40+max(0.f,yj-559)*.54f,35+max(0.f,yj-559)*.54f)*curve(yj,544,578)*curve(yj,734,720)*curve(xj,405,398)*curve(xj,193,200);
    float ankle=curve(abs(xj-305),30,21)*curve(yj,462,489)*curve(yj,630,585);
    w=max(foot,ankle);
   }
   float shin=curve(abs(diff),(s==8?19.f:(h?21.f:28.f))+len*(s==8?15.f:(h?3.f:21.f)),(s==8?14.f:(h?16.f:21.f))+len*(s==8?11.f:(h?3.f:13.f)));
   w=mixf(w,shin,shaft)*curve(y,top,top+55.f);
   if(w<.001)continue;
   B*o=&p[3*(y*P+x)];
   mix(get(o),sample(in,xj,yj)*(h?.69f:1.f),w).write(o);
  }
 }
}
void spokes(B*out,const Take&a){
 bool full=a.s==8;
 auto hubx=full?360.f:110.f,huby=full?738.f:617.f;
 float u=full?76:101,v=full?159:244;
 for(int i=0;i<28;i++){
  float phase=i*(2*pi/28)+a.d*20.0f;
  float x=cosf(phase)*u,y=sinf(phase)*v;
  if(full&&x<0&&y<-20)continue;
  auto [j,k]=a.fg.project(hubx+x*.145,huby+y*.145);
  auto [l,m]=a.fg.project(hubx+x,huby+y);
  line(out,l,m,j,k,{225,239,246},.25f+.12f*cosf(i+phase),1.22f);
  for(int r=0;r<10;r++){
   float p=phase+r*.015f;
   float ra=1.05f+.09f*randf(i);
   auto [e,f]=a.fg.project(hubx+ra*cosf(p)*u,huby+ra*sinf(p)*v);
   auto [g,h]=a.fg.project(hubx+ra*cosf(p+.018f)*u,huby+ra*sinf(p+.018f)*v);
   line(out,e,f,g,h,{255,191,76},(.64f-.058f*r)*randf(i+34),1.2);
  }
 }
}
