#include "raster.hpp"
namespace{
struct Ice:Raster{
 void crystal(V p,V d,float L,float W){
  if(L<.6f)return;
  V n=d.n();
  for(int i=0;i<=int(L*2);i++){
   float q=i/(2*L),w=W*std::min(q/.34f,(1-q)/.66f);
   V a=p+d*(L*q);
   for(float j=-w;j<=w;j+=.45f)dot(a+n*j,fabsf(j)>w-.49f?2:q<.34f?(j<0?4:3):j<-.18f*w?6:j<.26f*w?9:5);
  }
  dot(p+d*L,9);
 }
 void flake(V p,float r,float t){
  if(r<.5f)return;
  for(int i=0;i<6;i++){
   V d=polar(i*pi/3+t);
   cut(p,p+d*r,.52f,7);
   if(r>4)for(int j:{-1,1})cut(p+d*r*.54f,p+d*r*.68f+d.n()*(j*r*.24f),.21f,6);
  }disc(p,.26f*r,9);
 }
 void split(V p,V d,float u,float R,int count){
  if(u<0||u>=1)return;
  float rise=ease(u*4.6f),decay=1-ease((u-.32f)/.42f);
  for(int i=0;i<count;i++){
   float k=rand(i+22),a=i*2.4f+.3f*rand(i);V dir=polar(a);
   V v=dir+d*(count==16?.55f:.16f);
   if(count==16&&i%2==0&&u<.55f){
    V edge=p+d*(R*(2.2f*u+rand(i)*.4f))+d.n()*(R*(rand(81+i)-.5f)*1.52f);
    flake(edge,3*(1-u/.55f),i+6*u);
   }
   front=dir.y>0;
   crystal(p+dir*(rise*3),dir,R*(.48f+.67f*k)*rise*decay,R*.22f*decay);
   V b=p+v*(R*(.96f+.8f*k)*(1-powf(1-u,3)))+up*(R*(u-1.34f*u*u));
   float w=bell(u)*(.5f+k);
   if(i%3)crystal(b,polar(a+u*7),w*5,w*1.5f);
   else gem(b,w*3,7);
   if(count<16&&u<.18f)cut(p,p+dir*(R*(.5f+k)*(1-u/.18f)),1.6f,8);
  }
  front=1;
  if(u<.21f)gem(p,R*(count==16?.32f:1.f)*(1-u/.21f),9);
 }
 void beam(V a,V b,float t,float u,float tail,float charge,float R){
  V d=(b-a).norm(),n=d.n();
  float w=1-ease(tail/.24f);
  if(w<.09f)return;
  float glow=ease(charge);
  for(int i=0;i<6;i++){
   float s=fmodf(t*3+i*.17f,1.f);
   V v=polar(t*4+i*pi/3);
   if(s>.12f&&w>.18f)cut(a+v*4,a+v*(4+s*8*glow),.78f*w,6);
  }
  disc(a,glow*w*5,4);gem(a,glow*w*7,9);
  V end=a+(b-a)*sat(u*1.09f);
  if(u<=0)return;
  for(int l:{1,-1,0}){
   for(int pass=0;pass<2;pass++)for(int j=0;j<=160;j++){
    float q=j/160.f,ph=q*16-33*t;
    V p=a+(end-a)*q+n*(l*(2.7f+1.7f*sinf(ph))*bell(q)*w);
    float r=w*(l==0?2.35f:1.26f)*(.94f+.16f*cosf(ph));
    disc(p,pass?r*.51f:r,pass?(l==0?9:7):l==0?5:3);
   }
  }
  for(int i=0;i<10;i++){
   float q=fmodf(i*.1f+t*2,1.f);
   V p=a+(end-a)*q+n*((rand(i)*2-1)*(5+tail*22));
   crystal(p,d,6*w*bell(q),1.6f*w);
  }
  gem(end,6*w,9);
 }
 void wind(V a,V b,float t,float u,float tail,float R,int count,bool storm){
  V d=(b-a).norm(),n=d.n();
  float w=ease(u*5)*(1-ease(tail/(storm?.39f:.24f)));
  if(w<.09f)return;
  V end=a+(b-a)*u+d*tail*28;R*=ease(u/.70f);
  int bands=storm?6:3;
  for(int i=0;i<bands;i++){
   float off=2.f*i/(bands-1)-1;
   auto track=[&](float q){
    float s=q*.93f+.07f,ph=s*6.1f-t*12+i;
    return a+(end-a)*s+n*((off*R+4*sinf(ph))*s*w)+up*(storm?6*bell(s):3*bell(s));
   };
   ribbon(track,(storm?3.2f:2.35f)*w,storm?10:11,storm?6:7);
   if(!storm&&i!=1){
    auto curl=[&](float q){float h=q*(2.9f+1.3f*sinf(t*12+i*2)),r=w*(.62f+.38f*cosf(t*11+i));return track(.99f)+d*(sinf(h)*8*r)+n*(off*(1-cosf(h))*5*r);};
    ribbon(curl,1.3f*w,11,7);
   }
  }
  for(int i=0;i<count;i++){
   float q=fmodf((storm?1.56f:1.9f)*t+rand(i),1.f),k=rand(i+162);
   V p=a+(end-a)*q+n*((2*k-1)*R*(.44f+.88f*q)*w)+up*(storm?12*bell(q):3*bell(q));
   float size=w*bell(q)*(.58f+rand(i+60));
   if(i%5==0)flake(p,size*(storm?4.7f:3.7f),t*3+i);
   else if(i%3==0)crystal(p,d,size*(storm?8:5),size*1.75f);
   else if(size>.28f)cut(p,p-d*(size*(storm?7:3)),.67f*size,8);
  }
 }
 void gauntlet(V a,V b,float u,float tail,float R){
  float f=ease(u*1.84f)*(1-ease(tail/.13f));if(f<.06f)return;
  V d=(b-a).norm(),n=d.n();if(n.y<0)n=n*(-1);
  V p=a+(b-a)*(u*u)+up*(6*bell(u))-d*(R*.56f);float r=R*f;
  for(int j=-2;j<=2;j++)crystal(p+n*(j*r*.27f),d*(-1),r*(1.13f+.61f*rand(j+2)),r*.29f);
  for(int l=0;l<3;l++){
   disc(p-d*r*.24f,r*(.79f-.14f*l),2+l);
   for(int i=0;i<4;i++){
    float x=(i-1.5f)*.44f;
    V q=p+d*(r*(.41f-x*x*.41f))+n*(r*x);
    disc(q,r*(.38f-l*.112f),l==0?1:l==1?5:8);
   }
  }
  for(int l=0;l<3;l++)cut(p+n*r*.45f-d*r*.17f,p-n*r*.5f+d*r*.16f,r*(.31f-l*.09f),2+l*2);
  gem(p+d*.42f*r-n*.44f*r,3.8f*f,9);
 }
};
}
extern "C" int paint(uint8_t*dst,int id,float* v,unsigned seed){
 Ice g{dst,seed};V a{v[0],v[1]},b{v[2],v[3]};
 float t=v[4],T=v[5],u=sat(t/T),tail=std::max(0.f,t-T),h=v[6]/v[7],R=v[8],rel=v[10];int count=int(v[9]);
 if(t<=0||tail>std::max(v[7],.4f))return 0;
 if(id==57)g.beam(a,b,t,sat((t-rel)/(T-rel)),tail,t/rel,R);
 if(id==59)g.gauntlet(a,b,u,tail,R);
 if(id==8||id==60)g.wind(a,b,t,u,tail,R,count,id==8);
 if(h>=0)g.split(b,(b-a).norm(),h,v[11],id==8?16:10);
 return h>=0&&h<1;
}
