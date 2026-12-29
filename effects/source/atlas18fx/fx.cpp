#include "raster.hpp"
struct Ink:Raster{
 void arc(V p,float r,float h,float a,float sweep,float w,int c,float tilt=0){
  if(r<.6)return;
  V x=polar(tilt),y=x.n();
  ribbon([&](float u){float b=a+sweep*u;return p+x*(r*cosf(b))+y*(h*sinf(b));},w,c,8,.38);
 }
 void star(V p,float r,float a,int c=6){
  for(int i=0;i<5;i++)cut(p,p+polar(a+2*pi*i/5)*r,r*.39,c);
  disc(p,r*.41,8);dot(p,9);
 }
 void bead(V p,float r,int c=2){
  disc(p,r,c);disc(p+up*.55,r*.8,c+2);disc(p+V{-.33f,-.43f}*r,.28*r,8);
 }
 void draw(int m,V s,V g,V orig,float t,float H,float age,float life,float R,int N){
  V d=(g-s).norm(),n=d.n();float L=(g-s).len();
  float q=sat(t/H),a=ease(age/life),b=bell(age/life),w=t*12;
  bool ok=age>=0&&age<life;
  float u=ease((q-.16f)/.84f);
  V p=s+(g-s)*u;
  auto spray=[&](V o,float len,int count,bool gravity=false){
    for(int i=0;i<count;i++){
     V dir=polar(rand(i)*6.283f);
     V x=o+dir*(len*(.4+rand(i+78))*(1-(1-a)*(1-a)))+up*(gravity?len*a*(.6-1.4*a):0);
     if(a<.45+rand(i+27)*.55)cut(x,x+dir*(len*.47*(1-a)),(1-a)*1.5,i%3?5:8);
    }
  };
  auto hit=[&](){
   if(!ok)return;
   spray(g,R,N);
   if(a<.42)star(g,R*(1-a/.42),w*.1);
   if(age<.03)dot(g,9);
  };
#include "../geometry.hpp"
#include "../orbs.hpp"
#ifndef SOLO
#include "../melee.hpp"
#include "../elements.hpp"
#include "../status.hpp"
#else
#include SOLO
#endif
  switch(m){
#include "groups.inc"
  }
 }
};
extern "C" int paint(unsigned char* dst,int m,float*v,unsigned seed){
 Ink I{};I.dst=dst;I.seed=seed;
 if(v[6]>=v[7]|| (v[6]<0&&v[6]>-2&&v[4]>=v[5]))return 0;
 I.draw(m,{v[0],v[1]},{v[2],v[3]},{v[10],v[11]},v[4],std::max(.016f,v[5]),v[6],v[7],v[8],int(v[9]));
 return v[6]>=0;
}
