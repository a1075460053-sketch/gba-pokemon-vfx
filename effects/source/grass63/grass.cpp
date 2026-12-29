#include <algorithm>
#include <cmath>
#include <cstdint>
namespace{
constexpr float pi=3.14159265f;
struct V{
 float x,y;
 V operator+(V b)const{return{x+b.x,y+b.y};}
 V operator-(V b)const{return{x-b.x,y-b.y};}
 V operator*(float s)const{return{x*s,y*s};}
 float len()const{return hypotf(x,y);}
 V unit()const{return len()<.0001f?V{1,0}:*this*(1/len());}
 V perp()const{return {-y,x};}
 V rot(float a)const{return *this*cosf(a)+perp()*sinf(a);}
};
float sat(float x){return std::clamp(x,0.f,1.f);}
float ease(float u){u=sat(u);return u*u*(3-2*u);}
V up{0,-1};
struct Bush{
 uint8_t* buf;unsigned seed;
 float rand(int i){uint32_t x=(seed+i*113u)*747796405u+2891336453u;x=((x>>((x>>28)+4))^x)*277803737u;return (x&65535)/65536.f;}
 void dot(V p,int c,int layer=1){
  int x=lroundf(p.x),y=lroundf(p.y);
  if(unsigned(x)<320&&unsigned(y)<180)buf[layer*57600+y*320+x]=c;
 }
 void stroke(V a,V b,int c,float r=0){
  int n=ceilf((b-a).len()*1.65f)+1;
  V N=(b-a).unit().perp();
  for(int i=0;i<=n;i++){
   float u=float(i)/n;V p=a+(b-a)*u;
   for(int j=-int(r*(1-u));j<=int(r*(1-u));j++)dot(p+N*j,c);
  }
 }
 // Asymmetric blade and a curved midrib, rolling onto its edge in flight.
 void leaf(V p,V dir,float L,float roll){
  if(L<.7f)return;
  V n=dir.perp();float w=L*(.16f+.34f*fabsf(cosf(roll)));
  for(float q=-1;q<=1;q+=.35f/L){
   float b=1-q*q;
   V a=p+dir*(L*q)+n*(L*.21f*b*sinf(roll));
   float radius=w*powf(b,.82f);
   for(float j=-ceilf(radius);j<=ceilf(radius);j+=.65f)
     dot(a+n*j,fabsf(j)>radius-.2f?1:j*cosf(roll)>0?3:5);
  }
  stroke(p-dir*(.76f*L)+n*(L*.16f*sinf(roll)),p+dir*(.89f*L),fabsf(cosf(roll))>.5?7:5);
 }
 void burst(V p,V d,float age,float life,float R,int id){
  if(age<0||age>=life)return;
  float u=age/life, s=ease(u*3.4f),f=1-ease((u-.39f)*1.64f);
  for(int i=0;i<13;i++){
   V n=d.rot(i*2.4f+rand(i));
   float k=rand(i+17),v=1-powf(1-u,3);
   V q=p+(n*(.57f+k*.83f)+d*.24f)*R*v+V{sinf(float(i))*2.f*u, R*(1.33f*u*u-.7f*u)};
   if(i%3==0&&id!=14)leaf(q,n.rot(u*8),3.1f*f,.8f+i+u*11);
   else if(f>.16f&&u<k*.45f+.43f)stroke(q,q-n*((1-u)*3),id==14?(i%2?10:12):(i%2?6:4));
   if(u<.34f){
    V a=p+n*(R*s*.68f),b=p+n*R*(.53f+.76f*k)*(.51f+s*.51f);
    stroke(a,b,id==14?11:6,2*(1-s));stroke(a,a+(b-a)*.68f,8,1.13f*(1-s));
   }
  }
  if(id==88&&u<.55f){
   V n=d.rot(-.95f);
   float z=sat(u/.55f);
   for(int i:{-1,1}){
    V v=p+n.perp()*(i*3)+n*(R*(2.6f*z-1.22f));
    stroke(v,v+n*R*(1-z),5,2.3f*(1-z));
    stroke(v,v+n*R*(1-z),7,1.2f*(1-z));
   }
  }
  if(u<.26f){
   V n=d.rot(id==88?-.92f:.84f);
   float h=R*(1-ease(u/.26f));
   for(int i:{-1,1}){stroke(p,p+n*(h*1.23f*i),8,h*.19f);stroke(p,p+n.perp()*(h*.82f*i),8,h*.14f);}
  }
 }
 void whip(V root,V dest,float t,float T,float age,float curl,float gauge,float rewind){
  float recoil=sat((t-T)/rewind);if(recoil>=1||t<.01f)return;
  V d=(dest-root).unit(),n=d.perp();if(d.x>.36f)n=n*(-1);
  float u=sat(t/T),snap=ease((u-.49f)/.51f),start=ease(u/.52f);
  float hold=age<0?0:sinf(pi*sat(age/.18f));
  float back=ease(recoil);
  
  float twist=start*(1-snap)+sinf(back*pi)*.78f;
  V tip=root+(dest-root)*((.17f*start+.83f*snap)*(1-back))+n*(curl*twist*.83f)+d*(hold*8);
  // Tangent at the distal end flips before the propagated recoil reaches the root.
  V a=root+(n*(.9f+.31f*sinf(9*t))+d*(.27f-.72f*twist))*curl*ease(u/.32f)*(1-back);
  V b=tip+d*(curl*twist*1.26f)+n*(curl*(.92f*twist-.2f*snap)*(1-back));
  auto arc=[&](float q){
    float h=1-q;
    float a0=sat((q-.5f)*2),roll=a0*4.7f;
    V hook=(d*sinf(roll)+n*(cosf(roll)-1))*twist*a0*curl*.30f;
    hook=hook+n*(hold*8*sinf(pi*q*1.5f)*q);
    return hook+root*(h*h*h)+a*(3*h*h*q)+b*(3*h*q*q)+tip*(q*q*q)+n*(sinf(pi*q)*sinf(7*q-13*t)*(.28f*curl)*start*(1-back));
  };
  for(int pass=0;pass<3;pass++)for(int i=0;i<=180;i++){
   float q=i/180.f;
   V p=arc(q),normal=(arc(q+.005f)-arc(q-.005f)).unit().perp();
   float w=gauge*(1-.54f*q)*ease(u/.2f)*(1-ease((recoil-.66f)/.34f));
   if(w<.25f)continue;
   float r=w+(pass==0?.7f:pass==1?-.14f:-1);
   for(float j=-r;j<=r;j+=.42f)dot(p+normal*j,pass==0?1:pass==1?2:4,q<.08?0:1);
   if(pass==2&&w>.92f)dot(p+up*(w*.42f),q>.8f?6:5);
  }
  if(start*(1-back)>.4f)for(float q:{.23f,.31f}){
    V v=(arc(q+.02f)-arc(q)).unit().rot(q<.3?-.94f:.86f);
    leaf(arc(q)+v*3,v,3.9f*(1-back),t*6+q*9);
  }
  if(snap>.42f&&u<1)stroke(tip+n*(curl*(1-snap)),tip,7);
 }
 void blades(V p,V end,float t,float rel,float T,float R,float L,int count){
  V d=(end-p).unit(),n=d.perp();
  for(int i=0;i<count;i++){
   float q=(i+.5f)/count-.5f,early=.146f*rand(i),u=(t-rel-early)/(T-rel-early);
   float appear=ease((t-i*.009f)/.115f),fade=1-ease((u-.98f)/.41f);
   float a=i*2.4f+t*9;
   if(appear*fade<.06f)continue;
   float v=sat(u),flight=v*(.68f+.32f*v);
   V src=p+(d*(cosf(a)*12)+n*(sinf(a)*12))*appear;
   V b=src+(end-src)*flight+n*(q*R*1.8f*sinf(v*pi)+sinf(a)*6*v)+d*(std::max(0.f,u-1)*48);
   V dir=d.rot(q*cosf(v*pi)*.99f);
   if(u>0&&u<1.16f)stroke(b-dir*(12*v*fade),b,5);
   leaf(b,dir.rot(.44f*sinf(a*2)+.85f*(1-appear)),L*appear*fade,i+15*t);
  }
 }
 void kernel(V p,V end,float t,float T,float duration,float r,float hop){
  float u=(t-T)/duration+1;
  if(u<0&&u>-.86f){
   float r=-u*16;
   for(int i=0;i<5;i++){
    V n=(end-p).unit().rot(i*1.23f+t*8);
    stroke(p+n*r,p+n*(r+2),i%2?6:12);
   }
   return;
  }
  if(u<0||u>=1.41f)return;
  V d=(end-p).unit();float k=ease(u*5)*(1-ease((u-1)*2.5f));
  V a=p+(end-p)*std::min(1.f,u)+d*(std::max(0.f,u-1)*39)+up*(hop*sinf(pi*u));
  if(u<.34f)for(int i:{-1,1})stroke(p+d*2,p+d.rot(i*.67f)*(10*(1-u*2.7f)),6,1.4f);
  for(int i:{-1,1})stroke(a-d*5+d.perp()*(2*i),a-d*(12*k)+d.perp()*(2*i),5);
  stroke(a,a-d*(15*k),10,2*k);stroke(a,a-d*(12*k),12);
  for(int j=-5;j<=5;j++)for(int i=-5;i<=5;i++){
   float h=i*i+j*j;
   if(h<=r*r*k*k)dot(a+V{float(i),float(j)},h>(r*k-.77f)*(r*k-.77f)?9:j>0?10:j<0?12:11);
  }
  if(k>.35f)dot(a+up,8);
 }
};
}
extern "C" int grass(uint8_t* pixels,float* a,int m,unsigned seed){
 Bush g{pixels,seed};
 V p{a[0],a[1]},b{a[2],a[3]};float t=a[4],rel=a[5],T=a[6],age=a[7];
 if(m==123)g.whip(p,b,t,T,age,a[8],a[9],a[10]);
 if(m==88)g.blades(p,b,t,rel,T,a[8],a[9],int(a[10]));
 if(m==14&&age<0)g.kernel(p,b,t,T,a[10],a[9],a[8]);
 g.burst(b,(b-p).unit(),age,a[11],a[12],m);
 return age>=0&&age<a[11];
}
