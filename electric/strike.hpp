#pragma once
// Native presentation-only port of MIT PixelFX
// lighting/_lib.js, core/math.js, core/painter.js and core/fx.js,
// Copyright (c) 2026 Hugo Duprez / Patch. Upstream notices and exact
// source attribution is recorded in NOTICE.md.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>
namespace gba_vfx::electric {
constexpr int W=422,H=237,OW=320,OH=180;
constexpr double SCALE=.76,THICK=.75;
struct V{double x,y;};
struct Path{std::vector<V> p;double w=1;};
inline double distance(V a,V b){return std::hypot(a.x-b.x,a.y-b.y);}
inline double cl(double v){return std::clamp(v,0.,1.);}
inline uint32_t hash(std::initializer_list<int> ns){uint32_t h=0x9e3779b9u;for(auto n:ns){h=(h^uint32_t(n))*0x85ebca6bu;h^=h>>13;h*=0xc2b2ae35u;h^=h>>16;}return h;}
struct Rng{
 uint32_t s;explicit Rng(uint32_t n):s(n?n:1){}
 double next(){uint32_t t=(s+=0x6d2b79f5u);t=(t^(t>>15))*(t|1);t^=t+(t^(t>>7))*(t|61);return double(t^(t>>14))/4294967296.;}
 double range(double a,double b){return a+(b-a)*next();}int sign(){return next()<.5?-1:1;}
};
inline std::vector<Path> zigzag(Rng& r,V a,V b,double jag=.32,double forks=.35,double w=1,int depth=0){
 const double L=distance(a,b);std::vector<V> pts{a,b};double off=L*jag;
 while(double(pts.size())<2+L/3){
  std::vector<V> nxt;nxt.reserve(pts.size()*2-1);nxt.push_back(pts.front());
  for(size_t i=0;i+1<pts.size();i++){auto x=pts[i],y=pts[i+1];double l=distance(x,y);if(!l)l=1;double o=r.range(-off,off);nxt.push_back({(x.x+y.x)/2-(y.y-x.y)/l*o,(x.y+y.y)/2+(y.x-x.x)/l*o});nxt.push_back(y);}
  pts.swap(nxt);off*=.52;
 }
 std::vector<Path> out;out.push_back({pts,w});
 if(depth<2) for(size_t i=2;i+3<pts.size();i++)if(r.next()<forks/(1+depth)/std::max(4.,pts.size()/6.)){
  auto x=pts[i],y=pts[std::min(pts.size()-1,i+3)];const int sign=r.sign();const double rr=r.range(.35,.9);
  double a0=std::atan2(y.y-x.y,y.x-x.x)+sign*rr,l=(L-(double(i)/pts.size())*L)*r.range(.25,.55);
  auto z=zigzag(r,x,{x.x+std::cos(a0)*l,x.y+std::sin(a0)*l},jag*1.1,forks,w*.55,depth+1);
  out.insert(out.end(),std::make_move_iterator(z.begin()),std::make_move_iterator(z.end()));
 }
 return out;
}
inline std::vector<Path> shape(V a,V b,int frame){
 Rng r(hash({3,31,0,frame}));double L=distance(a,b);if(!L)L=1;
 const double bow=-L*r.range(.015,.085),nx=-(b.y-a.y)/L,ny=(b.x-a.x)/L;
 V m{(a.x+b.x)/2+nx*bow+r.range(-2,2),(a.y+b.y)/2+ny*bow};
 auto x=zigzag(r,a,m,.30,.8);auto y=zigzag(r,m,b,.30,.8);
 x[0].p.insert(x[0].p.end(),y[0].p.begin()+1,y[0].p.end());x.insert(x.end(),std::make_move_iterator(y.begin()+1),std::make_move_iterator(y.end()));return x;
}
struct RGB{int r,g,b;};
constexpr std::array<RGB,8> C={RGB{80,48,24},RGB{139,79,22},RGB{193,130,32},RGB{255,174,25},RGB{255,217,51},RGB{255,242,118},RGB{255,252,203},RGB{255,255,255}};
inline uint32_t packed(RGB c){return 0xff000000u|uint32_t(c.r)|(uint32_t(c.g)<<8)|(uint32_t(c.b)<<16);}
constexpr std::array<int,16> BAYER={0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5};
struct Raster{
 std::vector<uint32_t> color,light;
 std::vector<uint8_t> grid;
 std::vector<int> marked;
 Raster():color(W*H),light(W*H),grid(W*H){marked.reserve(6000);}
 inline bool inside(int x,int y){return x>=0&&y>=0&&x<W&&y<H;}
 inline void put(int x,int y,RGB c,double alpha=1){if(!inside(x,y)||alpha<=0)return;if(alpha<1&&alpha<=(BAYER[((y&3)<<2)|(x&3)]+.5)/16.)return;color[y*W+x]=packed(c);}
 inline void mark(int x,int y,int lvl){if(!inside(x,y))return;const int i=y*W+x;if(!grid[i])marked.push_back(i);if(lvl>grid[i])grid[i]=uint8_t(lvl);}
 inline void stamp(double x,double y,double r,int lvl){
  if(r<=.5){mark(int(std::floor(x+.5)),int(std::floor(y+.5)),lvl);return;}
  const double r2=r*r;
  for(int py=int(std::floor(y-r));py<=int(std::ceil(y+r));py++){double dy=py+.5-y;for(int px=int(std::floor(x-r));px<=int(std::ceil(x+r));px++){double dx=px+.5-x;if(dx*dx+dy*dy<=r2)mark(px,py,lvl);}}
 }
 inline void glow(V p,double r,RGB c,double k){
  if(r<1||k<=.004)return;
  for(int y=std::max(0,int(std::floor(p.y-r)));y<=std::min(H-1,int(std::ceil(p.y+r)));y++){double dy=(y+.5-p.y)/r;
   for(int x=std::max(0,int(std::floor(p.x-r)));x<=std::min(W-1,int(std::ceil(p.x+r)));x++){double dx=(x+.5-p.x)/r,d=dx*dx+dy*dy;if(d>=1)continue;double f=1-std::sqrt(d),q=f*f*k;if(q<=.004)continue;auto &p0=light[y*W+x];int rr=int(std::min(255.,(p0&255)+c.r*q)),gg=int(std::min(255.,((p0>>8)&255)+c.g*q)),bb=int(std::min(255.,((p0>>16)&255)+c.b*q));p0=uint32_t(rr)|(uint32_t(gg)<<8)|(uint32_t(bb)<<16);}
  }
 }
 void stroke(const std::vector<Path>& paths,double k,double core,double lk,double upto=-1){
  if(k<=.02)return;constexpr double s=1.5*THICK;
  for(const auto& q:paths){bool trunk=q.w>=1;if(!trunk&&k<.5)continue;
   const double rh=(trunk?(k>.6?2.1:1.6):1.1)*s,rb=(trunk?(k>.6?1.3:.8):.5)*s;
   size_t count=q.p.size();
   if(trunk&&upto>=0)count=std::min(count,std::max<size_t>(2,size_t(std::ceil(count*upto))));
   for(size_t i=0;i+1<count;i++){auto a=q.p[i],b=q.p[i+1];double l=std::max(1.,distance(a,b));for(double d=0;d<=l;d+=.5){double x=a.x+(b.x-a.x)*d/l,y=a.y+(b.y-a.y)*d/l;stamp(x,y,rh,1);stamp(x,y,rb,trunk?3:2);if(trunk&&k>.3)stamp(x,y,core,4);}}
   for(size_t i=0;i+1<count;i+=3)glow(q.p[i],(trunk?14:7)*s,C[4],lk*k*q.w);
  }
  const RGB cols[]={C[2],C[4],C[5],C[7]};for(auto i:marked){color[i]=packed(cols[grid[i]-1]);grid[i]=0;}marked.clear();
 }
 void circle(V p,double r,RGB c){for(int y=int(std::floor(p.y-r));y<=int(std::ceil(p.y+r));y++)for(int x=int(std::floor(p.x-r));x<=int(std::ceil(p.x+r));x++)if(std::hypot(x+.5-p.x,y+.5-p.y)<=r)put(x,y,c);}
 void line(V a,V b,RGB c,double alpha){int x=int(std::floor(a.x)),y=int(std::floor(a.y)),ex=int(std::floor(b.x)),ey=int(std::floor(b.y)),dx=std::abs(ex-x),dy=-std::abs(ey-y),sx=x<ex?1:-1,sy=y<ey?1:-1,err=dx+dy;for(;;){put(x,y,c,alpha);if(x==ex&&y==ey)break;int e2=2*err;if(e2>=dy){err+=dy;x+=sx;}if(e2<=dx){err+=dx;y+=sy;}}}
 static double level(double t){double a=t-.30;if(a<0)return 0;double hum=a<.1?(int(std::floor(a*30))==1?.55:1):.78+.22*std::sin(t*61)*std::sin(t*23);double b=t-.35;return b<0?hum:b<.10?hum*(1-b/.10)*(int(std::floor(b*60))%3==1?.5:1):0;}
 void render(int frame,V src,V end,uint8_t* out){
  std::fill(color.begin(),color.end(),0);std::fill(light.begin(),light.end(),0);std::fill(grid.begin(),grid.end(),0);marked.clear();
  double t=frame/30.;V a{src.x/SCALE,src.y/SCALE},b{end.x/SCALE,end.y/SCALE};
  if(frame>=0&&t<.57){
   if(t<.30){double u=1-std::pow(1-t/.30,2);const auto sh=shape(a,b,-1);std::vector<Path> trunk{sh[0]};stroke(trunk,1,1.05*THICK,.5,u);auto &p=sh[0].p;auto head=p[std::min(p.size()-1,size_t(std::floor(u*(p.size()-1))))];circle(head,2*THICK,C[7]);glow(head,16*THICK,C[5],.7);}
   double k=level(t);if(k>0){auto sh=shape(a,b,int(std::floor(t*30+1e-4))>>1);stroke(sh,k,1.1*THICK,.38);}
   else if(t>=.45&&t<.80){double g=1-(t-.45)/.35;auto sh=shape(a,b,int(std::floor(.45*15)));const auto& p=sh[0].p;for(size_t i=0;i+1<p.size();i++)line(p[i],p[i+1],g>.5?C[4]:C[2],g*.9);}
  }
  // Constant isotropic source scale sampled nearest, matching approved CPU reference.
  // No distance-derived UV sampling or transformation.
  for(int y=0;y<OH;y++)for(int x=0;x<OW;x++){
   int sy=int((y+.5)*H/OH),sx=int((x+.5)*W/OW),i=sy*W+sx,j=(y*OW+x)*4;uint32_t c=color[i],l=light[i];double rr=c&255,gg=(c>>8)&255,bb=(c>>16)&255,aa=(c>>24)&255;
   if(l){double lr=l&255,lg=(l>>8)&255,lb=(l>>16)&255;if(aa<255){double pa=aa/255.,na=std::min(1.,std::max(pa,std::max({lr,lg,lb})/255.));if(na>0){rr=std::min(255.,(rr*pa+lr)/na);gg=std::min(255.,(gg*pa+lg)/na);bb=std::min(255.,(bb*pa+lb)/na);aa=na*255.;}}
    else{rr=std::min(255.,rr+lr);gg=std::min(255.,gg+lg);bb=std::min(255.,bb+lb);}}
   out[j]=uint8_t(std::nearbyint(rr));out[j+1]=uint8_t(std::nearbyint(gg));out[j+2]=uint8_t(std::nearbyint(bb));out[j+3]=uint8_t(std::nearbyint(aa));
  }
 }
};
inline uint64_t pack(int frame,V a,V b){uint64_t p=uint64_t(std::clamp(frame,0,63));double vs[]={a.x,a.y,b.x,b.y};for(int i=0;i<4;i++)p|=uint64_t(std::clamp(int(std::lround(vs[i]*4)),0,2047))<<(6+11*i);return p;}
inline void unpack(uint64_t p,int& f,V& a,V& b){f=int(p&63);auto c=[p](int i){return double((p>>(6+11*i))&2047)/4.;};a={c(0),c(1)};b={c(2),c(3)};}
}
