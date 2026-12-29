// Original 2-D procedural fire. Integer indexed output. No textures or random state.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
namespace {
constexpr float tau=6.28318530718f;
struct V {
 float x,y;
 V operator+(V b)const{return{x+b.x,y+b.y};}
 V operator-(V b)const{return{x-b.x,y-b.y};}
 V operator*(float b)const{return{x*b,y*b};}
 V normal()const{return{-y,x};}
 float len()const{return hypotf(x,y);}
};
float sat(float x){return std::clamp(x,0.f,1.f);}
float smooth(float x){x=sat(x);return x*x*(3-2*x);}
float rnd(unsigned i){i=i*747796405u+2891336453u;i=((i>>((i>>28)+4))^i)*277803737u;return float((i>>10)&65535)/65536;}
struct Fire {
 uint8_t* out; int w,h;unsigned seed;
 float hash(int i){return rnd(seed+unsigned(i)*3157u);}
 void put(int x,int y,int value){
  if(unsigned(x)<unsigned(w)&&unsigned(y)<unsigned(h))out[y*w+x]=std::max(int(out[y*w+x]),value);
 }
 // Paint overlapping, internally shaded tongues. Distort their local coordinates:
 // recessed trailing scallop, hooked tip, thicker leading shoulder, off-axis heat.
 void mass(V p,V f,float r,float stretch,float phase,float hot){
  if(r<.53f)return;
  int m=ceilf(r*(stretch+1.3f));
  float a=sinf(phase),b=cosf(phase),ir=1/r;
  for(int y=std::max(0,int(p.y)-m);y<=std::min(h-1,int(p.y)+m);y++)
   for(int x=std::max(0,int(p.x)-m);x<=std::min(w-1,int(p.x)+m);x++){
    V d=(V{float(x),float(y)}-p)*ir;
    float u=d.x*f.x+d.y*f.y, v=d.y*f.x-d.x*f.y;
    if(u< -1.24f||u>stretch*1.22f||fabsf(v)>1.7f)continue;
    float t=std::max(0.f,u/stretch);
    v+=t*t*a*.63f+.13f*sinf(4*u+phase);
    float s=u<0?u:t;
    float density=1.f-s*s-v*v*(1+1.45f*t)+.14f*sinf(5*v+phase+u)*cosf(5*u-phase)+.055f*sinf(11*v-4*u+phase);
    if(density<=0)continue;
    float core=density-.16f*u+.20f*b*v-.13f*sinf(4*u+2*v+phase);
    int col=density<.18f?4:core*hot<.45f?5:core*hot<.70f?6:core*hot<.9f?7:core*hot<1.16f?8:9;
    put(x,y,col);
   }
 }
 void ash(V p,float r){
  for(int y=-int(r);y<=int(r);y++)for(int x=-int(r);x<=int(r);x++){
   float v=(x*x+y*y)/(r*r+.01f);
   if(v<1)put(lroundf(p.x)+x,lroundf(p.y)+y,v>.82f?1:y>0?2:3);
  }
 }
 void splinter(V p,V v,float radius,int c){
  int n=std::max(1,int(v.len()*1.5f));
  for(int i=0;i<=n;i++){
   float t=float(i)/n;V q=p+v*t;
   for(int j=-int(radius*(1-t));j<=int(radius*(1-t));j++){
    V a=q+v.normal()*(j/std::max(1.f,v.len()));
    put(lroundf(a.x),lroundf(a.y),abs(j)>0?c-1:c);
   }
  }
 }
 V rot(V d,float a){return d*cosf(a)+d.normal()*sinf(a);}
 void hit(V p,V d,float t,float R,float life,int variant,float soot){
  if(t<0||t>=life)return;
  V up={0,-1};
  float k=t/life, rise=smooth(k/.27f), cool=1-smooth((k-.24f)/.62f);
  // Hot compression before multiple lobes separate. The contact point is independent of the stream.
  if(k<.21f){
   float s=.58f+.5f*smooth(k/.13f);
   mass(p,d,R*.59f*s,1.1,1.6,1.9);
   for(int j=0;j<8;j++){
    V v=rot(d,j*.7854f+.17f+hash(j)*.34f);
    float a=(.85f+hash(j+22)*1.28f)*s;
    splinter(p+v*(k*R*4),v*(R*a*(1-smooth(k/.22f))),R*.20f,9);
   }
  }
  for(int j=0;j<10;j++){
   float a=hash(j+79),b=hash(j+22),delay=a*.095f;
   float u=sat((k-delay)/(1-delay));
   if(u<=0)continue;
   V v=rot(d,tau*(j+.32f*b)/10.f);
   float arc=(1-powf(1-u,3.f))*(.75f+.65f*b);
   V center=p+(v*arc+d*(.26f*rise)+up*(u*u*1.23f))*R;
   float size=R*(.35f+.33f*a)*sinf(3.14159f*sat(u*1.31f));
   if(k>.21f&&j<soot*10){
    float rr=R*(.19f+.21f*b)*sinf(3.14159f*(k-.21f)/.79f);
    V z=center+up*(R*(u-.23f)*.75f);
    ash(z,rr);ash(z+v*rr,rr*.61f);
   }
   V flame=rot(v,sinf(6*u+j)*.55f);
   if(variant==1){
    center=p+(v*(.35f+.85f*b)*rise+up*(u*1.72f)+d*.17f)*R;
    flame=rot(up,(b-.5f)*1.6f);
   }
   mass(center,flame,size,1.12f+.74f*b,2*j+6*u,1.27f-1.02f*u);
   mass(center+flame*size*.73f+v.normal()*(size*.57f),up,size*.51f,1.66f,j-9*u,.98f-u*.83f);
   if(k>.14f&&u<.84f){
    V q=p+(v*(1.1f+a*.94f)*sqrtf(u)+up*(u*u))*R;
    V stray=q+v*(R*u*.64f);
    splinter(stray,v*(R*.46f*(1-u))+up*(u*2),1.65f*(1-u),u<.45?8:6);
   }
  }
  if(k<.55f)mass(p+d*(k*R*.82f),up,R*cool*(.43f+.48f*rise)*(1-smooth((k-.25f)/.30f)),1.21f,16*k,1.55f-k);
 }
 void flow(V start,V end,float now,float rel,float arrival,float stop,const float* c,bool ember,float phaseTravel=-1.f){
  V delta=end-start;float L=delta.len();if(L<1)return;
  V d=delta*(1/L),n=d.normal(),up{0,-1};
  float age=now-rel,fly=std::max(.016f,arrival-rel),R=c[0],speed=c[1],hz=c[2],curl=c[3],tail=c[4];
  if(age<-.12f||now>stop+tail)return;
  if(age<0){
   float q=smooth((age+.12f)/.12f);
   mass(start,d,q*R*.42f,1.25f,12*age,1.18f);
   return;
  }
  float front=sat(age/fly)*L,shut=sat((now-stop)/tail),fade=1-smooth(shut);
  float root=ember?std::max(0.f,front-std::min(L*.87f,36.f)):L*smooth(shut);
  if(ember&&now>arrival)root+=(L-root)*smooth((now-arrival)/tail);
  auto track=[&](float x){
   float u=x/L;return start+d*x+up*((ember?4:1.5f)*sinf(3.14159f*u))
    +n*(R*curl*sinf(3.14159f*u)*sinf(x*.16f-now*17.f));
  };
  // Nested eddies are spaced in pixels. Back edges cool quicker than their crests.
  float spacing=std::max(3.f,speed/hz),travel=phaseTravel>=0.f?phaseTravel:age*speed;
  int first=int(floorf((travel-front)/spacing))-1,last=int(ceilf((travel-root)/spacing))+1;
  for(int j=first;j<=last;j++){
   int id=j*31;float a=hash(id),b=hash(id+1),x=travel-(j+.35f*a)*spacing;
   if(x<root||x>front)continue;
   float u=x/L,phase=x*.17f+a*tau;
   float q=ember?sat(1-(front-x)/36.f):.43f+.64f*u;
   float size=R*q*(.59f+.44f*a)*fade;
   if(!ember)size*=.46f+.54f*smooth((front-x)/9.f);
   V pos=track(x);
   if(ember&&x<front-9&&b<c[7]){
    ash(pos+up*(1+4*a),R*(.24f+.34f*a)*fade);
   }
   if(!ember){
    float sign=j%2?-1:1;
    V lateral=n*sign;
    V t=rot(d,sign*(.74f+.42f*sinf(phase)));
    V l=pos+lateral*(size*(.35f+.30f*b));
    mass(l,t,size*.82f,1.32f+b,phase,.81f+.22f*b);
    mass(l+t*(size*.72f),rot(d,-sign*.11f),size*.47f,1.52f,phase+1,.67f);
   }
   mass(pos,ember?d*-1:d,size*.75f,1.8f,phase,.94f+.27f*cosf(phase));
   for(int k=0;k<3;k++){
    float off=hash(id+k+2)*2-1;
    V pt=pos+n*(off*(size+1)*1.55f)+up*(3*u);
    if(k==0&&a<c[7])ash(pt+up*(size*.65f),size*.37f);
    if(hash(id+k+11)<c[6]*fade)splinter(pt,d*(1+2*b),0,off>.3f?7:5);
   }
  }
  if(!ember){
   float stride=std::min(3.5f,.47f*R);
   for(float x=root;x<front;x+=stride){
    float phase=(x-travel)*.29f;
    float r=R*(.24f+.28f*x/L)*(.92f+.21f*sinf(phase))*fade;
    mass(track(x),d,r,1.44f,.69f*phase,1.07f+.23f*cosf(phase));
   }
  }
  if(ember||age<fly){
   float r=R*fade*(.46f+.49f*front/L);
   V h=track(front);
   mass(h,d*-1,r,1.95f,age*17,1.39f);
   for(int j:{-1,1})mass(h-d*r+n*(r*.44f*j),rot(d*-1,j*.56f),r*.63f,2.16f,age*28+j,1.f);
  }
 }
};
}
extern "C" int fire(uint8_t* pixels,int w,int h,float x,float y,float ex,float ey,float hx,float hy,float t,float rel,float arrival,float hit_time,const float* c,unsigned seed,int ember,int variant){
 std::memset(pixels,0,w*h);
 Fire fx{pixels,w,h,seed};V start{x,y},end{ex,ey},hit{hx,hy};
 if((end-start).len()<1)end=start+V{0,-1};
 if(arrival<=rel||c[0]<1||c[1]<=0||c[2]<=0||c[4]<=0||c[5]<=0)return 0;
 bool valid=hit_time>=rel&&hit_time<=t;
 float stop=valid?hit_time+(ember?0:c[8]):arrival;
 fx.flow(start,end,t,rel,arrival,stop,c,ember);
 if(!valid)return 0;
 // Only a confirmed hit enables a sustained contact roll. No repeated flash.
 if(!ember&&t<stop+c[4]){
  float fade=(1-smooth((t-stop)/c[4]))*smooth((t-hit_time)/.18f);
  V d=(end-start)*(1/(end-start).len()),up{0,-1};
  for(int j=0;j<5;j++){
   float u=fmodf((t-hit_time)*4.4f+.2f*j,1.f);
   float side=j%2?1.f:-1.f;
   V v=d.normal()*side;
   V pt=end+v*(u*8)+d*(1+u*2)+up*(u*u*10);
   float r=c[0]*(1-u)*fade*.82f;
   fx.mass(pt,fx.rot(up,.65f*side),r*.72f,1.73f,j*4+u*5,1.18f-.8f*u);
   if(j<5*c[7])fx.ash(pt+up*(4+u*5),r*.61f*sinf(u*3.14f));
  }
 }
 // Last curls split into glowing fragments, then leave a few cool ash cells.
 if(!ember&&t>=stop&&t<stop+c[4]){
  float u=(t-stop)/c[4];
  for(int i=0;i<12;i++){
   float b=fx.hash(801+i),a=fx.hash(611+i);
   V at=end+V{(b-.5f)*(7+23*u),-u*(9+17*a)};
   if(i<c[7]*10&&u>.18f)fx.ash(at,c[0]*(.21f+.21f*b)*sinf((u-.18f)*3.83f));
   if(i<12*c[6]&&u<.93f)fx.splinter(at,V{(a-.5f)*4,-4}*(1-u),1.6f*(1-u),u<.47f?8:5);
  }
 }
 if(t-hit_time>=c[5])return 0;
 V v=hit-start;fx.hit(hit,v*(1/std::max(1.f,v.len())),t-hit_time,c[9],c[5],variant,c[7]);
 return 1;
}
