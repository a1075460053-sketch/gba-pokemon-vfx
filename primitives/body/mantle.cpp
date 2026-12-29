#include "mantle.h"
#include <algorithm>
#include <cmath>
#include <vector>
#include <new>
using namespace std;
namespace {
constexpr float tau=6.283185307f;
using V=Pt;using U=uint32_t;
V operator+(V a,V b){return {a.x+b.x,a.y+b.y};}
V operator-(V a,V b){return {a.x-b.x,a.y-b.y};}
V operator*(V a,float x){return {a.x*x,a.y*x};}
float dot(V a,V b){return a.x*b.x+a.y*b.y;}
float len(V a){return sqrtf(dot(a,a));}
V unit(V a){float r=len(a);return r<.001f?V{1,0}:a*(1/r);}
V perp(V a){return {-a.y,a.x};}
V pol(float a){return {cosf(a),sinf(a)};}
float sat(float a){return clamp(a,0.f,1.f);}
float ease(float a){a=sat(a);return a*a*(3-2*a);}
float sq(float x){return x*x;}
float rnd(U x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return (x^(x>>16))*.00000000023283064365f;}
struct Cell {V p,normal;float distance;};
struct Body{
 vector<Cell> field;vector<V> rim;V mid;float rx,ry,fit=1;
 bool build(const uint8_t*a,int w,int h,int s,int px,int py){
  auto inside=[&](int x,int y){return x>=0&&y>=0&&x<w&&y<h&&a[y*s+x]>=128;};
  int l=w,r=-1,b=-1,t=h;
  for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(inside(x,y)){
   l=min(l,x);r=max(x,r);t=min(t,y);b=max(b,y);
   if(!inside(x+1,y)||!inside(x-1,y)||!inside(x,y+1)||!inside(x,y-1))rim.push_back({float(x-px),float(y-py)});
  }
  if(r<0)return false;
  mid={(l+r)*.5f-px,(t+b)*.5f-py};rx=(r-l+1)*.5f;ry=(b-t+1)*.5f;
  for(auto v:rim)fit=max(fit,1.055f*len({(v.x-mid.x)/(rx+3),(v.y-mid.y)/(ry+3)}));
  // Exact nearest opaque boundary at pixel centres, precomputed once, not per frame.
  for(int y=t-5;y<=b+5;y++)for(int x=l-5;x<=r+5;x++){
   V p{float(x-px),float(y-py)},v{};float d=1e8f;
   for(auto q:rim){float z=dot(q-p,q-p);if(z<d){d=z;v=p-q;}}
   bool in=inside(x,y);if(!in&&d>25)continue;
   V normal=unit(v*(in?-1.f:1.f)+unit(p-mid)*1.65f);
   field.push_back({p,normal,(in?-1:1)*(sqrtf(d)+.5f)});
  }
  return true;
 }
};
struct Draw{
 const Body&B; Cue c; U *back,*front;
 V mid,d,n;float t,R,X,Y,w,p,z;
 float noise(int i){return rnd(U(c.seed)+U(i)*31337u);}
 void ink(V v,U color,float opacity=1,bool near=true){
  if(opacity<=.002f||v.x<-.49f||v.y<-.49f||v.x>=319.5f||v.y>=179.5f)return;
  U &a=(near?front:back)[int(v.y+.5f)*320+int(v.x+.5f)];
  U alpha=U(255*sat(opacity)+.5f);
  if(alpha>=(a>>24))a=(alpha<<24)|color;
 }
 void line(V a,V b,U col,float alpha=1,bool near=true,float size=1){
  int count=max(1,int(ceilf(len(b-a)*1.6f)));
  V normal=perp(unit(b-a));
  for(int i=0;i<=count;i++){V q=a+(b-a)*(float(i)/count);ink(q,col,alpha,near);
   for(int k=1;k<=int(size*.5f);k++)for(int sign:{-1,1})ink(q+normal*(sign*k),col,alpha,near);}
 }
 void glint(V q,int r,float f,U tint=0xffeca2,bool near=true){
  for(int i=-r;i<=r;i++)for(V axis:{V{1,0},V{0,1}})ink(q+axis*float(i),tint,f*(1-.65f*abs(i)/(r+1)),near);
  ink(q,0xfffffa,f,near);
 }
 // Moving band on actual opaque pixels, with separate chrome and trailing corona modes.
 void coat(bool metal,float f){
  float scan=(1.6f*t-.34f)*2-1;
  for(auto cell:B.field){
   V q=c.foot+cell.p,local=cell.p-B.mid;
   float h=cell.distance,noiseV=noise(int(cell.p.x*71+cell.p.y*127));
   float nx=local.x/B.rx,ny=local.y/B.ry;
   float k=nx*.51f+ny*.72f+.13f*cell.normal.y;
   if(metal){
    if(h>0)continue;
    float gate=ease((f-noiseV*.18f)*1.24f);
    float band=k-scan+.035f*floorf(local.y/3);
    float luma=.46f-.36f*cell.normal.y-.20f*cell.normal.x+.18f*cosf(8*k-3*t);
    U steel[]={0x18203c,0x384973,0x687fa5,0xa0bad4,0xe3f8ff};
    U col=steel[clamp(int(luma*5),0,4)];
    if(abs(band)<.14f||abs(band-.30f)<.042f)col=0xfaffff;
    else if(band<-.14f&&band>-.28f)col=0x21385f;
    ink(q,col,gate*(abs(band)<.14f?.96f:h>-.8f?.48f:.72f));
   }else if(h>0){
    float a=atan2f(ny,nx),k1=cosf(5*a-18*t+noiseV*.6f);
    float rim=(2.5f+1.25f*k1-.75f*dot(cell.normal,d))*w;
    if(h<rim)ink(q,h<1.7?0xfff9b8:h<2.7?0xffc327:0xdc6920,f*.96f,false);
   }
  }
 }
 void dash(){
  float f=ease(t*7)*ease((1-t)*5);coat(false,f);
  V dir=len(c.velocity)>.1f?unit(c.velocity):d;
  float speed=clamp(len(c.velocity)/180.f,.3f,1.45f);
  for(int j=0;j<c.count;j++){
   V a=B.rim[size_t(noise(123+j)*B.rim.size())%B.rim.size()];
   float u=fmodf(t*2.6f+noise(j),1.f),L=(9+R*1.75f)*speed*p;
   V root=a+c.foot-dir*(u*L*.55f);V prev=root;
   float alpha=f*sqrtf(max(0.f,sinf(3.1415926f*u)));
   for(int i=1;i<=9;i++){
    float v=i/9.f;V b=root-dir*(v*L*(.51f+noise(j+7)*.55f))+perp(dir)*(v*3*sinf(13*v+14*t+7*j));
    line(prev,b,i<5?0xfff99c:0xffa32b,alpha*(1-.7f*v),false);prev=b;
   }
  }
 }
 void shell(){
  float f=ease(t*5)*ease((1-t)*4.6f);
  float rx=X*B.fit*(.86f+.14f*f),ry=Y*B.fit*(.86f+.14f*f);
  for(int y=-int(ry);y<=ry;y++)for(int x=-int(rx);x<=rx;x++){
   float a=x/rx,b=y/ry,r=a*a+b*b;if(r>1)continue;
   float frontZ=sqrtf(1-r),angle=atan2f(b,a);
   float gate=ease((f*2.5f-1+b-.12f*cosf(6*angle))*3)*f;
   V q=mid+V{float(x),float(y)};
   float stripe=abs(.49f*a+.72f*b+.67f*frontZ+1.1f-2.55f*t);
   bool shine=sq(a+.47f)+sq(b+.61f)<.018f||stripe<.042f;
   float rim=(1-sqrtf(r))*min(rx,ry);
   ink(q,0x067583,.61f*gate,false);
   ink(q,shine?0xfbffff:rim<w?0x93fff0:rim<2*w?0x27d7c6:0x3cced7,
     gate*(shine?.86f:rim<w?.98f:rim<2*w?.6f:.12f+.22f*r));
  }
  for(int j=0;j<c.count;j++){
   float a=tau*j/c.count+1.65f*t;V v{rx*cosf(a),ry*sinf(a)};
   float fade=sat((t-.68f)*3);
   glint(mid+v*(1+.35f*fade),1+(j%3==0),f*(.53f+.44f*cosf(12*t+j)),0xb5fff7);
  }
 }
 void silk(){
  int num=min(5,c.count);
  for(int j=0;j<num;j++){
   float phase=tau*j/num;
   float u=c.event==2?t:sat((t-.04f*j)*1.23f);
   if(!u&&c.event!=2)continue;
   if(c.event!=1){
    // Feed to a world point; cancelled fibres retract along the same path.
    V a=c.from;float L=len(c.contact-a);
    if(c.event==2&&u>=1)continue;
    float end=c.event==2?1-ease(u):ease(u);
    int steps=int(L*end/2)+3;
    for(int i=1;i<=steps;i++){
     float v=end*i/steps;
     V b=c.from+(c.contact-c.from)*v+n*(sinf(v*3.141593f)*(4*cosf(phase)+1.7f*sinf(v*13-14*t+phase)));
     line(a+V{0,1},b+V{0,1},0x37517b,.61f);
     line(a,b,0xf6ffff,.94f);a=b;
    }
    continue;
   }
   float loose=ease((t-.71f)/.29f),start=loose*.84f,end=ease(u*2.7f);
   float f=ease(u*7)*(1-loose);
   int steps=int(ceilf(9*R*c.turns));
   V prev{};
   for(int i=0;i<=steps;i++){
    float v=start+(end-start)*i/steps;
    float a=phase+atan2f(d.y,d.x)+tau*c.turns*v+.35f*loose;
    float s=sinf(a),h=(1.5f*v-.75f)*(j%2?1:-1);
    float r=(1-.58f*h*h+loose*.35f);
    V b=mid+V{r*X*cosf(a),B.ry*h+s*min(X,Y)*z*.42f-5*loose};
    if(i&&(!loose||noise(j*81+i/8)>loose)){
     bool face=s>=0;
     line(prev+V{0,1},b+V{0,1},0x324572,.68f*f,face);
     line(prev,b,face?0xeaffff:0x91b8d6,f,face,w);
    }
    prev=b;
   }
   glint(prev,2,f,0xdfffff,sinf(phase+atan2f(d.y,d.x)+tau*c.turns*end+.35f*loose)>=0);
  }
 }
 void shock(){
  if(c.event!=1)return;
  float a=atan2f(d.y,d.x),scale=clamp(R,7.f,18.f)*p;
  for(int j=0;j<2;j++){
   float u=sat((t-.105f*j)*1.18f);if(u==0)continue;
   float r=scale*(.38f+(2.44f-.52f*j)*(1-sq(1-u)));
   for(int i=0;i<320;i++){
    float theta=tau*i/320;
    if(sinf(7*theta+j+u*3)<u*1.42f-.67f)continue;
    V q=c.ground+V{cosf(theta)*r,sinf(theta)*z*r-j*3};
    ink(q,j?0xffd261:0xfff6ce,(1-u)*.94f,sinf(theta)>0);
   }
  }
  float F=1-ease(t*2.4f);
  glint(c.contact,int(scale*F),F);
  for(int j=0;j<c.count;j++){
   float b=a+tau*(j+.42f*noise(j))/c.count;
   V dir=pol(b);
   float L=scale*(.95f+noise(j+1)*1.75f)*(.82f+.26f*dot(dir,d));
   float s=1-sq(1-t),f=1-ease(t*(1.12f+noise(j+7)));
   V end=c.contact+dir*(L*(.18f+s))+V{0,scale*t*t};
   V start=c.contact+(end-c.contact)*ease(t*1.86f);
   for(int i=0;i<=48;i++){
    float v=i/48.f;
    V q=start+(end-start)*v;
    float thick=w*(.45f+2.3f*f)*(1-abs(2*v-1));
    line(q-perp(dir)*thick,q+perp(dir)*thick,0xf37437,f*.93f);
    ink(q,v<.68f?0xfffbd4:0xffc343,f);
   }
   if(j%2==0)glint(end,1,1-ease(t),0xffcf5a);
  }
 }
 void run(){
  switch(c.mode){
   case RUSH:dash();break;
   case SHELL:shell();break;
   case STEEL:coat(true,ease(t*5)*ease((1-t)*4));break;
   case SILK:silk();break;
   case SHOCK:shock();break;
  }
 }
};
}
void* mantle_pose(const uint8_t*a,int w,int h,int s,int x,int y){
 if(!a||w<1||h<1||w>96||h>96||s<w||s>65536||abs(float(x))>128||abs(float(y))>128)return nullptr;
 Body*b=new(nothrow) Body;if(!b)return nullptr;
 try{if(b->build(a,w,h,s,x,y))return b;}catch(...){}
 delete b;return nullptr;
}
void mantle_free(void*b){delete static_cast<Body*>(b);}
int mantle_render(const void*pose,const Cue*in,U*b,U*f){
 if(!b||!f||b==f)return -1;
 fill_n(b,57600,0u);fill_n(f,57600,0u);
 if(!pose||!in)return -1;
 auto &B=*static_cast<const Body*>(pose);Cue c=*in;
 for(auto v:{c.foot,c.from,c.contact,c.velocity,c.ground})
  if(!(abs(v.x)<=8192&&abs(v.y)<=8192))return -1;
 for(float x:{c.t,c.power,c.thickness,c.turns,c.depth})if(!isfinite(x))return -1;
 if((c.mode!=RUSH&&c.mode!=SHELL&&c.mode!=STEEL&&c.mode!=SILK&&c.mode!=SHOCK)||c.event<0||c.event>2)return -1;
 if(c.t<=0||c.t>=1)return 0;
 c.count=clamp(c.count,1,32);c.turns=clamp(c.turns,.25f,3.f);
 V d=unit(c.contact-c.from);
 Draw a{B,c,b,f,c.foot+B.mid,d,perp(d),c.t,max(B.rx,B.ry),B.rx+3,B.ry+3,
 clamp(c.thickness,.5f,2.f),clamp(c.power,.5f,2.f),clamp(c.depth,.15f,.85f)};
 a.run();return 0;
}
