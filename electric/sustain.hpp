#pragma once
// Presentation-only adaptation of MIT PixelFX, Sprite Fusion (Hugo Duprez), Patch.
// Exact source: electric-origin/clash-electric.js, v7-vine.js and v7-lick.js.
// Approved Thundershock implementation is not modified. Source pixel scale is constant.
#include "strike.hpp"
namespace gba_vfx::electric::sustain {
using namespace gba_vfx::electric;
inline V add(V a,V b){return {a.x+b.x,a.y+b.y};}
inline V sub(V a,V b){return {a.x-b.x,a.y-b.y};}
inline V mul(V a,double s){return {a.x*s,a.y*s};}
inline double dot(V a,V b){return a.x*b.x+a.y*b.y;}
inline V unit(V a){return mul(a,1/std::max(1e-12,distance(a,{0,0})));}
inline V mix(V a,V b,double u){return add(a,mul(sub(b,a),u));}
inline double smooth(double a,double b,double t){auto u=cl((t-a)/(b-a));return u*u*(3-2*u);}
inline double lerp(double a,double b,double t){return a+(b-a)*t;}
inline V polar(double a,double r){return {cos(a)*r,sin(a)*r};}
constexpr double PI=3.14159265358979323846;
// Native independent painter uses source raster at fixed unit and original local rotation.
struct Painter{
 int w,h;double scale,fade=1,cs=1,sn=0;V origin{};
 std::vector<uint32_t> color,light;
 std::vector<uint8_t> grid;std::vector<int> touched;
 Painter(double s):w(int(ceil(320/s))),h(int(ceil(180/s))),scale(s),color(w*h),light(w*h),grid(w*h){}
 bool inside(int x,int y) const{return x>=0&&x<w&&y>=0&&y<h;}
 V point(V p)const{return add(origin,{p.x*cs-p.y*sn,p.x*sn+p.y*cs});}
 V cell(V p)const{auto q=point({floor(p.x)+.5,floor(p.y)+.5});return {floor(q.x),floor(q.y)};}
 void place(V a,double angle,double alpha=1){origin=mul(a,1/scale);cs=cos(angle);sn=sin(angle);fade=alpha;}
 void put(int x,int y,RGB c,double a=1){a*=fade;if(!inside(x,y)||a<=0||(a<1&&a<=(BAYER[((y&3)<<2)|(x&3)]+.5)/16.))return;color[y*w+x]=packed(c);}
 void px(V p,RGB c,double a=1){auto q=cell(p);put(q.x,q.y,c,a);}
 void blend(V p,RGB c,double a){a*=fade;auto q=cell(p);int x=q.x,y=q.y;if(a<=.004||!inside(x,y))return;auto &d=color[y*w+x];double da=(d>>24)/255.,oa=a+da*(1-a),k=a/oa;d=(uint32_t(oa*255)<<24)|(uint32_t(c.b*k+((d>>16)&255)*(1-k))<<16)|(uint32_t(c.g*k+((d>>8)&255)*(1-k))<<8)|uint32_t(c.r*k+(d&255)*(1-k));}
 void lightat(int x,int y,RGB c,double k){k*=fade;if(k<=.004||!inside(x,y))return;auto&p=light[y*w+x];p=uint32_t(std::min(255.,(p&255)+c.r*k))|(uint32_t(std::min(255.,((p>>8)&255)+c.g*k))<<8)|(uint32_t(std::min(255.,((p>>16)&255)+c.b*k))<<16);}
 void glowline(V a,V b,double r,RGB c,double k){a=point(a);b=point(b);auto d=sub(b,a);double L=std::max(1e-9,dot(d,d));for(int y=std::max(0,int(floor(std::min(a.y,b.y)-r)));y<=std::min(h-1,int(ceil(std::max(a.y,b.y)+r)));y++)for(int x=std::max(0,int(floor(std::min(a.x,b.x)-r)));x<=std::min(w-1,int(ceil(std::max(a.x,b.x)+r)));x++){V p{double(x)+.5,double(y)+.5};double u=cl(dot(sub(p,a),d)/L),f=1-distance(p,add(a,mul(d,u)))/r;if(f>0)lightat(x,y,c,f*f*k);}}
 void glow(V p,double r,RGB c,double k){glowline(p,p,r,c,k);}
 void line(V a,V b,RGB c,double alpha=1){a=cell(a);b=cell(b);int x=a.x,y=a.y,ex=b.x,ey=b.y,dx=std::abs(ex-x),dy=-std::abs(ey-y),sx=x<ex?1:-1,sy=y<ey?1:-1,err=dx+dy;for(;;){put(x,y,c,alpha);if(x==ex&&y==ey)break;int e=2*err;if(e>=dy){err+=dy;x+=sx;}if(e<=dx){err+=dx;y+=sy;}}}
 template<size_t N>void poly(const std::array<V,N>&pts,RGB c,double alpha,bool soft){double x0=INFINITY,y0=INFINITY,x1=-INFINITY,y1=-INFINITY;for(auto p:pts){x0=std::min(x0,p.x);x1=std::max(x1,p.x);y0=std::min(y0,p.y);y1=std::max(y1,p.y);}for(int y=floor(y0);y<=ceil(y1);y++)for(int x=floor(x0);x<=ceil(x1);x++){bool yes=false;for(size_t i=0,j=N-1;i<N;j=i++){auto a=pts[i],b=pts[j];if((a.y>y+.5)!=(b.y>y+.5)&&x+.5<(b.x-a.x)*(y+.5-a.y)/(b.y-a.y)+a.x)yes=!yes;}if(yes){if(soft)blend({double(x),double(y)},c,alpha);else px({double(x),double(y)},c,alpha);}}}
 void mark(int x,int y,int k){if(!inside(x,y))return;int i=y*w+x;if(!grid[i])touched.push_back(i);grid[i]=std::max(grid[i],uint8_t(k));}
 // Original inking stamps in local source-pixel space. For rotation, aggregate before painting.
 void stamp(V p,double r,int k){if(r<=.5){auto a=cell({floor(p.x+.5),floor(p.y+.5)});mark(a.x,a.y,k);return;}for(int y=floor(p.y-r);y<=ceil(p.y+r);y++)for(int x=floor(p.x-r);x<=ceil(p.x+r);x++)if(hypot(x+.5-p.x,y+.5-p.y)<=r){auto a=cell({double(x),double(y)});mark(a.x,a.y,k);}}
 void circle(V p,double r,RGB c){for(int y=floor(p.y-r);y<=ceil(p.y+r);y++)for(int x=floor(p.x-r);x<=ceil(p.x+r);x++)if(hypot(x+.5-p.x,y+.5-p.y)<=r)px({double(x),double(y)},c);}
 void flush(const std::array<RGB,4>& cols){for(int i:touched){put(i%w,i/w,cols[grid[i]-1]);grid[i]=0;}touched.clear();}
 void result(uint8_t*out){for(int y=0;y<180;y++)for(int x=0;x<320;x++){int i=int((y+.5)*h/180)*w+int((x+.5)*w/320),j=(y*320+x)*4;auto c=color[i],l=light[i];double rr=c&255,gg=(c>>8)&255,bb=(c>>16)&255,aa=c>>24;if(l){double lr=l&255,lg=(l>>8)&255,lb=(l>>16)&255;if(aa<255){double pa=aa/255.,na=std::min(1.,std::max(pa,std::max({lr,lg,lb})/255.));if(na>0){rr=std::min(255.,(rr*pa+lr)/na);gg=std::min(255.,(gg*pa+lg)/na);bb=std::min(255.,(bb*pa+lb)/na);aa=na*255.;}}else{rr=std::min(255.,rr+lr);gg=std::min(255.,gg+lg);bb=std::min(255.,bb+lb);}}out[j]=uint8_t(nearbyint(rr));out[j+1]=uint8_t(nearbyint(gg));out[j+2]=uint8_t(nearbyint(bb));out[j+3]=uint8_t(nearbyint(aa));}}
};
inline std::vector<Path> bowed(Rng&r,V a,V b,double bow,double jag,double forks){double L=std::max(1e-9,distance(a,b));V n{-(b.y-a.y)/L,(b.x-a.x)/L},m=add(mix(a,b,.5),mul(n,bow));m.x+=r.range(-2,2);auto x=zigzag(r,a,m,jag,forks),y=zigzag(r,m,b,jag,forks);x[0].p.insert(x[0].p.end(),y[0].p.begin()+1,y[0].p.end());x.insert(x.end(),y.begin()+1,y.end());return x;}
inline void stroke(Painter&p,const std::vector<Path>&paths,double k,double s,double core,double lk,double until=-1){
 if(k<=.02)return;
 for(auto&q:paths){bool tr=q.w>=1;if(!tr&&k<.5)continue;double rh=(tr?(k>.6?2.1:1.6):1.1)*s,rb=(tr?(k>.6?1.3:.8):.5)*s;size_t n=q.p.size();if(tr&&until>=0)n=std::min(n,std::max<size_t>(2,ceil(n*until)));for(size_t i=0;i+1<n;i++){auto a=q.p[i],b=q.p[i+1];double l=std::max(1.,distance(a,b));for(double d=0;d<=l;d+=.5){auto v=mix(a,b,d/l);p.stamp(v,rh,1);p.stamp(v,rb,tr?3:2);if(tr&&k>.3)p.stamp(v,core,4);}}for(size_t i=0;i+1<n;i+=3)p.glow(q.p[i],(tr?14:7)*s,C[4],lk*k*q.w);}
 p.flush({C[2],C[4],C[5],C[7]});
}
// V5 exact original sustain source in the current atlas, not the later rejected bundle.
// Re-evaluate its bowed/zigzag at actual span; preserve k, ink, and temporal phase.
inline void thunder(int frame,V src,V dst,uint8_t*out){
 Painter p(.88);auto d=sub(dst,src);double L=distance(src,dst)/p.scale,t=(frame+1)/30.;p.place(src,atan2(d.y,d.x));
 if(L>.1){double a=t-.02;double k=a<0?0:a<.1?(int(floor(a*30))==1?.55:1):.78+.22*sin(t*61)*sin(t*23);
  if(t>1)k*=cl(1-(t-1)/.10);
  Rng r(hash({3,31,0,int(floor(t*30+1e-4))>>1}));auto path=bowed(r,{0,0},{L,0},-L*r.range(.015,.085),.30,.8);
  if(k>.02){double z=(1.2+1.6*k+sin(t*53)*.4)*std::min(1.,k*1.5);p.circle({0,0},z+1.2,C[4]);p.circle({0,0},z,C[6]);p.circle({0,0},z*.5,C[7]);p.glow({0,0},18,C[4],.6*k);
   Rng r2(hash({3,5,int(floor(t*30+1e-4))}));double ang=r2.range(0,2*PI),len=r2.range(4,8);auto zigs=zigzag(r2,{0,0},polar(ang,len),.4,.3);stroke(p,zigs,.6*k,.8,.6,.3);
   stroke(p,path,k,1.5,1.1,.38);
  }
 }
 p.result(out);
}
}
