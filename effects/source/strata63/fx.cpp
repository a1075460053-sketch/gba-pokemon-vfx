#include "raster.hpp"
namespace{
V ground(V a){return {a.x,.419643f*a.y};}
struct Strata:Raster{
 void tri(V a,V b,V c,int col){
  auto cross=[](V x,V y){return x.x*y.y-x.y*y.x;};
  float area=cross(b-a,c-a);if(fabsf(area)<.01f)return;
  for(int y=int(std::min({a.y,b.y,c.y}));y<=std::max({a.y,b.y,c.y});y++)
   for(int x=int(std::min({a.x,b.x,c.x}));x<=std::max({a.x,b.x,c.x});x++){
    V p{float(x),float(y)};
    if(cross(b-a,p-a)*area>=0&&cross(c-b,p-b)*area>=0&&cross(a-c,p-c)*area>=0)dot(p,col);
   }
 }
 void stone(V p,float r,float spin,int id,float stretch=1){
  if(r<.55f)return;
  if(r<2.2f){disc(p,r,2);dot(p+up*.5f,5);return;}
  V edge[8],cap[8];V center=p+V{-.19f,-.27f*stretch}*r;
  for(int i=0;i<8;i++){
   V d=polar(spin+i*pi*.25f+.28f*rand(i+id));
   d.y*=stretch;
   edge[i]=p+d*(r*(.81f+.24f*rand(id*8+i)));
   cap[i]=center+d*r*(.38f+.18f*rand(id+i+9));
  }
  for(int i=0;i<8;i++){
   int j=(i+1)%8;
   V v=(edge[i]+edge[j])*.5f-p;
   float light=-(v.x*.63f+v.y*.81f)/r;
   int col=light>.51f?5:light>0?4:light>-.6f?3:2;
   tri(edge[i],edge[j],cap[i],col);
   tri(cap[i],cap[j],edge[j],col+(i%2));
   tri(center,cap[i],cap[j],i%3==0?5:6);
   cut(edge[i],edge[j],.58f,1);
   if(light>.37f)cut(cap[i],cap[j],.33f,7);
  }
  if(r>5){cut(edge[2],cap[2],.42f,2);cut(cap[2],center,.33f,4);}
 }
 void dust(V p,float t,float R,int N){
  if(t<0||t>=1)return;
  for(int i=0;i<N;i++){
   float a=i*2.4f,w=rand(122+i),u=sat((t-.16f*w)/.84f),r=R*bell(u)*(.14f+.22f*w);
   V q=p+ground(polar(a))*(R*(.6f+rand(i))*(1-powf(1-u,3)))+up*(u*u*R*.83f);
   front=sinf(a)>0;
   disc(q,r,11);disc(q+up*.35f*r,r*.81f,12);disc(q+V{-.43f,-.66f}*r,r*.5f,13);
  }front=1;
 }
 void shatter(V p,V d,float t,float R){
  if(t<0||t>=1)return;
  dust(p-up*8,t,R,14);
  for(int i=0;i<17;i++){
   V v=polar(i*2.4f+.48f*rand(i));float k=rand(i+22),s=1-powf(1-t,3);
   V b=p+(ground(v)+d*.15f)*R*(.68f+.83f*k)*s+up*(R*((.32f+k)*bell(t)-.36f*t*t));
   stone(b,(1.3f+2.6f*rand(i+17))*(1-ease((t-.28f)/.7f)),t*8+i,123+i);
   if(t<.2f)cut(p+v*R*s,p+v*R*(.48f+.65f*k),2.5f*(1-t*5),i%2?7:9);
  }
  if(t<.15f)gem(p,R*(1-t/.15f),9);
 }
 void slide(V b,V d,float u,float after,float R,int N){
  V foot=b-up*9;
  for(int i=N-1;i>=0;i--){
   float k=rand(i+7),f=i?i%2?1:-1:0;
   float q=u+after/.63f-(i*.052f),fall=sat((q-.14f)/.86f);
   float land=std::max(0.f,q-1);
   if(q<=0||land>.27f)continue;
   float r=(i?R*(.39f+k*.4f):R)*ease(q/.44f)*(1-ease(land/.27f));
   V e=foot+V{f*(8+3.f*i),i?float(i%3-1)*6:0};
   front=0;
   for(int x=-int(r);x<=int(r);x++)disc(e+V{float(x),0},.34f*sqrtf(std::max(0.f,r*r-x*x)),10);
   front=e.y>=foot.y;
   float height=(1-fall*fall)*(55+28*k);
   V p=e+up*(height+r*.78f+bell(land/.27f)*6)-d*(height*.25f)+V{f*land*23,0};
   for(int j=0;j<4;j++){
    float s=rand(i*17+j);
    stone(p+V{(s-.5f)*3*r,-(j+1)*r*.68f},r*.17f,q*5+j,i+j);
   }
   stone(p,r,q*(i%2?-2.5f:2.5f)+i*4,7+i);
  }front=1;
 }
 void quake(V a,V b,float u,float after,float R,int N){
  V axis{b.x-a.x,(b.y-a.y)*224/94};V side=ground(axis.norm().n());
  float f=1-ease(after/.45f);
  if(f<=0)return;
  front=0;
  V prev=a;
  V forward=ground(axis.norm());
  for(int i=1;i<=N;i++){
   float q=float(i)/N,k=rand(41+i);
   float progress=sat((u-q)*N+1);
   if(progress<=0)break;
   V p=a+(b-a)*q+side*((i%2?1:-1)*(.16f+.79f*k)*R*bell(q));
   V end=prev+(p-prev)*progress;
   float width=(1.25f+1.87f*k)*f;
   if(width<.48f)break;
   cut(prev+up*1.7f,end+up,width,5);
   cut(prev,end,width,1);
   if(f>.35f&&i%3)cut(prev,end,.6f,2);
   float sign=i%2?1:-1;
   V root=end;
   for(int j=0;j<3;j++){
    float w=rand(301+3*i+j);
    V step=side*(sign*(.14f+.74f*w)*R)+forward*((j%2?-1:1)*R*(.26f+k*.45f));
    V tip=root+step*progress;
    if((1-j*.34f)*f>.19f){
     if(!j)cut(root+up,tip+up,.55f*f,5);
     cut(root,tip,(1.55f-j*.63f)*f,1);
    }
    root=tip;
   }
   if(rand(i+91)>.37f)stone(end+side*(R*(k-.5f)),f*2.7f,k*7,i);
   prev=end;
  }
  for(int i=1;i<=N;i++)for(int lane:{-1,1}){
   float q=float(i)/N,w=rand(i*4+lane+7);
   float age=(u-q)*.75f+after;
   if(age<0||age>.36f)continue;
   float h=bell(powf(age/.36f,.65f));
   V p=a+(b-a)*q+side*(lane*(.66f+w*.73f)*R);
   front=side.y*lane>0;
   float r=R*(.28f+.35f*w)*h;
   stone(p+up*(r*.73f),r,1.7f+lane*age,i*3+lane,1.44f);
   stone(p+up*(r*2.69f)+side*(lane*age*28),r*.33f,age*9,i);
  }
  front=1;
 }
 void sand(V a,V b,float t,float u,float after,float hit,float R,int count){
  V d=(b-a).norm(),n=d.n();
  float fade=1-ease(after/.25f);if(fade<.01f)return;
  for(int i=0;i<count;i++){
   float k=rand(i),q=sat((u-.33f*k+after*1.8f)/(.81f+.26f*rand(i+22)));
   float w=bell(q*.91f)*fade;
   if(w<.11f)continue;
   V p=a+(b-a)*q+n*((rand(i+47)-.5f)*R*q*2.14f)+up*(R*(.27f+.8f*k)*bell(q));
   if(i%4==0)disc(p,3*w,12);
   else cut(p,p-d*(w*4),.74f*w,4+i%4);
  }
  if(hit>=0)dust(b,hit*1.6f,R*.63f,7);
 }
};
}
extern "C" int paint(uint8_t*dst,int id,float* v,unsigned seed){
 Strata g{dst,seed};V a{v[12],v[13]},b{v[2],v[3]};
 float t=v[4],T=v[5],u=sat(t/T),after=std::max(0.f,t-T),h=v[6]/v[7],R=v[8];int n=int(v[9]);
 if(t<=0||after>=v[7])return 0;
 if(id==92)g.slide(b,(b-a).norm(),u,after,R,n);
 if(id==136)g.quake(a,b-up*9,u,after,R,n);
 if(id==94)g.sand(a,b,t,u,after,h,R,n);
 if(id!=94&&h>=0)g.shatter(b,(b-a).norm(),h,v[11]);
 return h>=0&&h<1;
}
