#include "raster.hpp"
namespace{
struct Drake:Raster{
 void glint(V p,V dir,float l,float w,int c){
  if(l<.55f)return;
  cut(p,p-dir*l,w,c);cut(p,p+dir*l*.51f,w,c);
  cut(p,p-dir*l*.67f,w*.39f,8);
 }
 void strike(V p,V d,float h,float R,int n,bool violet){
  if(h<0||h>=1)return;
  int base=violet?10:2;
  float s=1-powf(1-h,3);
  for(int i=0;i<n;i++){
   float k=rand(i+9);V v=polar(i*2.4f+.41f*k);
   V q=p+(v*(.73f+.8f*k)+d*.28f)*R*s;
   if(n==9){
    if(h<.21f)cut(p+v*s*R*.52f,p+v*R*(.6f+.65f*k),2.4f*(1-h/.21f),8);
   }else if(h<.50f&&i<8){
    float f=1-ease(h/.50f),j=(i%2?1:-1),a=.54f+.68f*k;
    V u=d.n()*j;
    auto turn=[&](float x){
      float b=(x+s)*a;
      return p+u*(R*b)+d*(R*((violet?.46f:.22f)*sinf(3.5f*b)+.08f*i)*b);
    };
    ribbon(turn,(violet?3.6f:2.7f)*f,base,violet?14:7);
   }
   float amp=bell(powf(h,.65f))*(1-h);
   auto claw=[&](float x){return q-v*(x*R*(.38f+.32f*k))+v.n()*(R*bell(x)*.21f*(i%3==0?-1:.54f));};
   if(i%2&&i%3)ribbon(claw,amp*4,base,7);
   else glint(q,v,amp*6,amp*1.8f,base+2);
  }
  if(h<.24f)gem(p,R*(n==9?1.f:.43f)*(1-ease(h/.24f)),9);
 }
 void slash(V a,V b,float u,float tail,float R,int n){
  V d=(b-a).norm(),side=d.n();if(side.y<0)side=side*(-1);
  float wind=ease(u/.48f),p=ease((u-.42f)/.58f),fade=1-ease(tail/.31f);
  if(fade<=0)return;
  V o=a+(b-a)*p+up*(R*.56f*bell(p));
  for(int j=0;j<n;j++){
   float k=j-(n-1)*.5f;
   auto blade=[&](float q){
    float z=q*(.55f+.45f*p),ang=-1.62f+z*1.87f+ease(tail/.17f)*.83f;
    return o+side*((sinf(ang)*1.10f+k*.05f)*R*wind)+d*((cosf(ang)-.95f+k*.42f)*R*wind);
   };
   ribbon(blade,2.97f*wind*fade,1,7);
   if(wind>.3f&&fade>.3f)cut(blade(.91f),blade(1),1,9);
   if(u>.56f&&tail<.13f)gem(blade(.80f),2.5f*fade,8);
  }
 }
 void breath(V a,V b,float t,float u,float post,float R,int count){
  V d=(b-a).norm(),n=d.n();float f=1-ease(post/.28f);
  if(f<.04f)return;
  for(int i=0;i<count;i++){
   float x=fmodf(.09f*i+t*2.9f,1.f),k=rand(i+91),drift=(2*k-1);
   V p=a+(b-a)*(x*u)+n*((R*drift*(.2f+x)+2*sinf(12*x-t*23))*u);
   float w=bell(x)*u*f;
   if(i%3==0)glint(p,d,6*w,1.4f*w,4);
   else if(w>.26f)disc(p,w*1.27f,i%2?7:6);
  }
  for(int i=-2;i<=2;i++){
   auto wave=[&](float q){
    float x=q*u,ph=x*14-30*t+i*1.23f;
    return a+(b-a)*x+n*((i*.33f*R+3.25f*sinf(ph))*(.15f+.85f*x)*f);
   };
   ribbon(wave,(i==0?4.5f:3.1f)*f*ease(u*5),i==0?4:2,i==0?9:6);
  }
  for(int j=0;j<4;j++){
   float q=fmodf(t*3.6f+.25f*j,1.f),r=R*(.27f+.83f*q)*f*u;
   auto arc=[&](float x){float th=(x-.5f)*2.76f;return a+(b-a)*q*u+n*(sinf(th)*r)+d*(cosf(th)*r*.59f);};
   ribbon(arc,2.1f*bell(q)*f*u,4,8);
  }
 }
 void pulse(V a,V b,float t,float u,float post,float R){
  float fade=1-ease(post/.25f);if(fade<.05f)return;
  V d=(b-a).norm(),n=d.n();if(n.y<0)n=n*(-1);
  float scale=fade*ease(u*3.8f),r=R*scale;
  V head=a+(b-a)*u+up*(bell(u)*8);
  for(int k=-1;k<=1;k++){
   auto body=[&](float q){float x=u*(1-q*.91f);return a+(b-a)*x+up*(bell(x)*8)+n*((k*.42f+sinf(q*10-t*16)*.55f)*r*bell(q));};
   ribbon(body,scale*(k==0?5.6f:3.45f),k==0?11:10,k==0?8:13);
  }
  for(int j:{-1,1}){
   auto horn=[&](float q){return head-d*(q*r*1.58f)+n*(j*r*(.25f+q*.73f+.14f*bell(q*2)));};
   ribbon(horn,3.8f*scale,10,14);
   auto jaw=[&](float q){return head+d*((q-.65f)*r)+n*(j*r*(.21f+.26f*q+.1f*sinf(t*28)));};
   ribbon(jaw,3.8f*scale,11,8);
  }
  disc(head-d*r*.43f,r*.45f,11);
  disc(head-d*r*.42f,r*.3f,13);
  for(int j=0;j<6;j++){float q=.2f+j*.115f;V spine=a+(b-a)*(u*(1-q*.91f))+up*(bell(u*(1-q*.91f))*8)+n*(sinf(q*10-t*16)*.55f*r*bell(q));cut(spine-n*r*.23f,spine-n*r*(.65f+.25f*sinf(q*16))-d*r*.39f,1.66f*scale,12);}
  disc(head-d*r*.41f-n*r*.36f,2.25f*scale,10);
  for(int j:{-1,1})cut(head+d*r*.12f+n*(r*.38f*j),head+d*r*.01f+n*(r*.16f*j),1.15f*scale,8);
  cut(head-d*r*.17f-n*r*.22f,head-d*r*.68f-n*r*.47f,1.4f*scale,9);
 }
};
}
extern "C" int paint(uint8_t* dst,int id,float* v,unsigned seed){
 Drake g{dst,seed};V a{v[0],v[1]},b{v[2],v[3]};
 float t=v[4],T=v[5],h=v[6]/v[7],R=v[8],rel=v[10],tail=std::max(0.f,t-T);
 if(t<=0||tail>=v[7])return 0;
 if(id==23)g.slash(a,b,sat(t/T),tail,R,int(v[9]));
 else{
  float u=sat((t-rel)/(T-rel));
  float w=ease(t/rel)*(1-ease(u/.37f));
  if(w>.05f){
   for(int j=0;j<6;j++){V d=polar(t*12+j*pi/3);g.glint(a+d*(11-6*w),d,4*w,1.3f*w,id==22?4:12);}
   g.gem(a,w*6,8);
  }
  if(u>0){
   if(id==22)g.breath(a,b,t,u,tail,R,int(v[9]));
   if(id==24)g.pulse(a,b,t,u,tail,R);
  }
 }
 g.strike(b,(b-a).norm(),h,v[11],id==23?9:13,id==24);
 return h>=0&&h<1;
}
