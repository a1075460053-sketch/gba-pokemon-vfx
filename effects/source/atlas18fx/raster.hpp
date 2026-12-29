// 320x180 indexed, [behind actors][over actors]. All motifs are evaluated at sample time.
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace {
constexpr float pi=3.14159265f;
float sat(float x){return std::clamp(x,0.f,1.f);}
float ease(float x){x=sat(x);return x*x*(3-2*x);}
float bell(float x){return sinf(pi*sat(x));}
struct V{
 float x,y;
 V operator+(V b)const{return{x+b.x,y+b.y};}
 V operator-(V b)const{return{x-b.x,y-b.y};}
 V operator*(float k)const{return{x*k,y*k};}
 V n()const{return{-y,x};}
 float len()const{return hypotf(x,y);}
 V norm()const{float L=len();return L>.001f?(*this)*(1/L):V{1,0};}
};
V up{0,-1};
V polar(float a){return {cosf(a),sinf(a)};}
struct Raster{
 uint8_t* dst;unsigned seed;
 int front=1;
 float rand(int i){unsigned a=(seed+i*113u)*747796405u+2891336453u;a=((a>>((a>>28)+4))^a)*277803737u;return ((a^(a>>15))&65535)/65536.f;}
 void dot(V p,int c){
  int x=lroundf(p.x),y=lroundf(p.y);
  if(unsigned(x)<320&&unsigned(y)<180)dst[front*57600+y*320+x]=c;
 }
 void disc(V p,float r,int c){
  if(r<.36f)return;
  if(r<.83f){dot(p,c);return;}
  for(int y=int(p.y-r);y<=p.y+r;y++)for(int x=int(p.x-r);x<=p.x+r;x++)
   if((x-p.x)*(x-p.x)+(y-p.y)*(y-p.y)<=r*r)dot({float(x),float(y)},c);
 }
 void cut(V a,V b,float w,int c){
  int N=int((b-a).len()*1.55f)+1;
  for(int i=0;i<=N;i++){float q=float(i)/N;disc(a+(b-a)*q,w*(1-q)+.38f,c);}
 }
 void gem(V p,float r,int c){
  if(r<.64f)return;
  for(int j:{-1,1}){cut(p,p+up*(r*j),r*.25f,c);cut(p,p+V{.7f*r*j,0},r*.19f,c);}
  dot(p,9);
 }
 template<class Fn> void ribbon(Fn fn,float width,int base,int core,float tail=.04f){
  for(int layer=0;layer<3;layer++)
   for(int i=0;i<=58;i++){
    float q=i/58.f;V p=fn(q);
    float r=width*powf(std::max(0.f,bell(q)),.68f)*(1-.33f*q);
    r=r*(layer==0?1:layer==1?.68f:.28f)+tail;
    disc(p,r,layer==0?base:layer==1?base+1:core);
   }
 }
};}
