// Water in logical pixels. No textures. 0 clear, 1..7 deep through foam, 8..10 film.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
namespace {
struct P{
 float x,y;
 P operator+(P q)const{return{x+q.x,y+q.y};}
 P operator-(P q)const{return{x-q.x,y-q.y};}
 P operator*(float a)const{return{x*a,y*a};}
 float dot(P q)const{return x*q.x+y*q.y;}
 P right()const{return{-y,x};}
 float len()const{return hypotf(x,y);}
 P unit()const{return *this*(1/std::max(.001f,len()));}
};
const P down{0,1},left{-1,0};
constexpr float pi=3.14159265f;
float sat(float x){return std::clamp(x,0.f,1.f);}
float ease(float x){x=sat(x);return x*x*(3-2*x);}
float sq(float x){return x*x;}
struct Water{
 uint8_t* z;int w,h;unsigned seed;
 float noise(unsigned i){unsigned a=(seed+i*10007u)*2654435761u;a^=a>>15;a*=2246822519u;return (a>>9)/8388608.f;}
 void set(int x,int y,int c){if(unsigned(x)<unsigned(w)&&unsigned(y)<unsigned(h))z[y*w+x]=c;}
 void point(P p,int c){set(lroundf(p.x),lroundf(p.y),c);}
 void disk(P p,float r,int c){
  if(r<.42f)return;
  if(r<.84f){point(p,c);return;}
  for(int y=ceilf(p.y-r);y<=p.y+r;y++){
   float s=sqrtf(std::max(0.f,r*r-sq(y-p.y)));
   for(int x=ceilf(p.x-s);x<=p.x+s;x++)set(x,y,c);
  }
 }
 // Surface tension and refraction. Highlights keep the same light direction.
 void drop(P p,P dir,float r,float elong,bool film=false){
  if(r<.54f)return;
  if(r<1.3f){point(p,5);if(r>.94f)point(p-down,7);return;}
  P n=dir.right();int m=ceilf(r*elong+1);
  for(int y=int(p.y)-m;y<=int(p.y)+m;y++)for(int x=int(p.x)-m;x<=int(p.x)+m;x++){
   P d=(P{float(x),float(y)}-p)*(1/r);
   float u=d.dot(dir),v=d.dot(n);
   float l=sq(u<0?u/elong:u)+v*v*(1+std::max(0.f,-u)*.19f);
   if(l>1)continue;
   float q=d.x*.43f+d.y*.81f;
   int c=l>.80f?(q>0?1:5):q>.49f?3:q>.05f?2:q<-.38f?5:4;
   if(film&&l<.74f)c=q>.32f?10:q<-.29f?9:8;
   if(l>.47f&&l<.80f&&q>.52f)c=6;
   if(sq((d.x+.36f)*.81f)+sq(d.y+.45f)<.072f)c=7;
   set(x,y,c);
  }
 }
 void ripple(P p,float r,float life){
  if(life<=0||life>=1)return;
  float a=r*(1-sq(1-life));
  for(int j=0;j<120;j++){
   float u=j*pi/60;
   if(sinf(5*u+life*3)+.4f*cosf(9*u)<life*1.85f-.45f)continue;
   P v=p+P{a*cosf(u),a*.29f*sinf(u)};
   point(v+down,9);point(v,j%19<8?6:5);
  }
 }
 // A travelling pressure wave changes the surface width, not the world scale.
 void stream(P a,P b,float t,float head,float rear,float width,const float* c){
  P d=(b-a).unit(),n=d.right();float L=(b-a).len();
  float speed=c[1],flow=t*speed,span=c[2],wobble=c[3];
  auto mid=[&](float x){
   float u=sat(x/L);
   return sinf(pi*u)*(wobble*(.76f*sinf((x-flow)*.137f)+.37f*sinf(.31f*x-t*22))+n.y*c[4]);
  };
  float reach=width*2+6;
  for(int y=std::max(0,int(std::min(a.y,b.y)-reach));y<=std::min(h-1.f,std::max(a.y,b.y)+reach);y++)
   for(int x=std::max(0,int(std::min(a.x,b.x)-reach));x<=std::min(w-1.f,std::max(a.x,b.x)+reach);x++){
    P p=P{float(x),float(y)}-a;
    float s=p.dot(d);if(s<rear||s>head)continue;
    float m=mid(s),v=p.dot(n)-m;
    float phase=(s-flow)*2*pi/span;
    float swell=sinf(phase+.3f*sinf(.11f*s))+.44f*sinf(2.4f*phase+.13f*s);
    float r=width*(.37f+.65f*sqrtf(sat(s/L)))*(1+.16f*swell);
    if(rear>0)r*=.15f+.85f*ease((s-rear)/12);
    if(r<.4f)continue;
    float q=v/r*(n.y<0?-1:1);
    float e=fabsf(q)+.07f*sinf(.59f*s-t*48+q);
    if(e>1)continue;
    float fold=sinf(phase*.67f+q*3.5f)+.38f*sinf(1.3f*phase-.18f*s+q*5);
    float level=q+.19f*fold;
    int color=level<-.64f?5:level<-.24f?4:level<.29f?3:level<.62f?2:3;
    if(e>.84f)color=q>0?1:6;
    if(fabsf(level+.37f)<.12f&&fold>-.3f)color=6;
    if(fabsf(level-.26f)<.095f&&fold<-.55f)color=5;
    if(q<-.7f&&swell>.63f)color=7;
    set(x,y,color);
   }
  // Broken crescent crests wrap around the stream, pulled forward at the sides.
  int lo=int(floorf((flow-head)/span))-1,hi=int(ceilf((flow-rear)/span))+1;
  for(int j=lo;j<=hi;j++){
   float s=flow-(j+noise(21*j)*.25f)*span;
   if(s<rear||s>head)continue;
   float r=width*(.27f+.8f*sqrtf(s/L)),strength=ease((s-rear)/8)*ease((head-s)/6);
   for(int i=-16;i<=16;i++){
    float v=i/16.f;
    if(sinf(7*v+j)>c[5]+.09f&&fabsf(v)<.7f)continue;
    float x=s+r*(.78f*v*v+.38f*v*sinf(j));
    P pt=a+d*x+n*(mid(x)+r*v*1.15f);
    float cap=(.49f+.104f*r)*(1+.41f*sinf(v*13+j))*strength;
    disk(pt+d*1.4f,cap,4);disk(pt,cap,i%7?6:7);
    if(abs(i)>13)disk(pt+n*v*1.35f,cap*.78f,7);
   }
   P side=n*(j%2?-1.f:1.f);
   drop(a+d*(s-3)+n*mid(s)+side*r*1.67f,d,1.6f*strength,1.7f);
   for(int i=0;i<15;i++){
    float u=i/15.f,px=s-r*(.14f+1.76f*u);
    if(px<rear)break;
    P loc=a+d*px+n*mid(px)+side*r*(1.1f+.39f*sinf(pi*u));
    disk(loc,(1.32f-u)*strength,i<6?6:4);
   }
  }
 }
 // Accelerating, stretching sheets detach from the body, break into ballistic drops.
 void splash(P p,P d,float age,float R,float duration,const float* c,int group){
  float t=age/duration;if(t<0||t>=1)return;
  int count=int(c[6]);
  for(int j=0;j<count;j++){
   unsigned k=group*103+j*19;
   float a=noise(k),b=noise(k+1),side=j%2?1:-1;
   float u=sat((t-.085f*b)/(.73f+.16f*a));
   if(u<=0||u>=1)continue;
   P tangent=d.right()*side;
   float phi=2*pi*(j+.37f*a)/count;
   P impulse=P{cosf(phi),sinf(phi)*.82f}*(.93f+.67f*noise(k+3))+d*.28f-down*(.65f+.47f*b);
   if(j<2)impulse=tangent*1.36f+d*.36f-down*.59f;
   if(impulse.y>.3f)impulse.y*=.5f;
   float gravity=.5f*c[7]*duration*duration;
   auto at=[&](float v){return p+impulse*(R*(2.37f*v-1.19f*v*v))+down*(gravity*v*v);};
   float begin=u*ease((u-.21f)/.48f);
   float r=R*(.15f+.075f*b)*(1-ease((u-.2f)/.56f));
   for(int layer=0;layer<3&&r>.4f;layer++)for(int i=0;i<=24;i++){
    float m=i/24.f,v=begin+(u-begin)*m;
    float thick=r*(1.36f-.89f*m+.23f*sinf(m*7+j));
    P q=at(v);
    if(!layer)disk(q,thick,2);
    if(layer==1)disk(q-down*.4f,thick*.8f,4);
    if(layer==2)disk(q-down*(thick*.53f),thick*.36f,m>.68f?7:5);
   }
   P velocity=(at(u+.015f)-at(u)).unit();
   float bead=R*(.092f+.058f*b)*(1-ease((u-.48f)/.52f));
   drop(at(u),velocity,bead,1.31f);
   if(j%3==0)drop(at(u)+tangent*(R*.39f*u)-down*(u*6),velocity,.72f*bead,1.8f);
  }
  float core=R*(group==1?.48f:.28f)*(1-ease(t/.36f));
  disk(p,core,5);
  for(int j=0;j<12;j++){
   float a=j*pi/6,taper=(.15f+.17f*noise(j+182));
   P b=p+P{cosf(a),sinf(a)}*core*.74f;
   disk(b,core*taper,6);disk(b-down*.8f,core*taper*.61f,7);
  }
  disk(p,core*.43f,7);
  if(group==1&&t<.24f){
   for(int j=0;j<7;j++){
    float a=2*pi*j/7+noise(j)*.36f;
    P v{cosf(a),sinf(a)};
    float len=R*(.48f+.54f*noise(j+31));
    float k=sat(t/.24f);
    for(int i=0;i<18;i++){
     float q=i/18.f;
     P loc=p+v*(len*(.14f+.76f*q+.45f*k))+v.right()*(q*q*R*.26f)-down*(k*R*.33f);
     float width=R*(.21f-.13f*q)*(1-ease(k));
     disk(loc,width,q>.32f?4:6);
     disk(loc-down*.7f,width*.63f,q>.60f?6:7);
     if(i==17)drop(loc+v*(k*R*.48f),v,width*1.31f,1.68f);
    }
   }
  }
  if(group==1)for(int j=0;j<9;j++){
   float a=2*pi*(j+noise(j+12)*.55f)/9,u=sat((t-.08f)/.72f);
   P velocity=P{cosf(a),sinf(a)*.62f-.59f};
   P q=p+velocity*R*(.35f+1.58f*u)+down*(.44f*c[7]*age*age);
   if(t>.08f)drop(q,(velocity+down*(u*1.83f)).unit(),(1.05f+noise(j+29))*sinf(u*pi),1.51f);
  }
 }
};
}
extern "C" int water(uint8_t* pixels,int w,int h,float x,float y,float tx,float ty,float hx,float hy,float sec,float rel,float arrival,float hit_time,const float* c,unsigned seed,int light){
 std::memset(pixels,0,w*h);
 Water g{pixels,w,h,seed};P a{x,y},b{tx,ty},hit{hx,hy};
 if(c[0]<=0||c[2]<3||c[9]<=0||c[10]<=0||arrival<=rel)return 0;
 float L=(b-a).len();if(L<1)b=a+P{1,0},L=1;
 P d=(b-a).unit(),n=d.right();
 bool ok=hit_time>=rel&&sec>=hit_time;
 float stop=ok?hit_time+c[8]:arrival;
 float age=sec-rel,u=sat(age/std::max(.016f,arrival-rel)),off=ease((sec-stop)/c[9]);
 float R=c[0]*(1-off),front=u*L;
 if(age>=-.09f&&age<0)g.drop(a,d,c[0]*.46f*ease((age+.09f)/.09f),1.1f,true);
 if(age>=0&&sec<stop+c[9]){
  if(light){
   for(int j=5;j>=0;j--){
    float dist=front-std::min(6.f,L/7)*j*(1-off);
    if(dist<0)continue;
    float q=dist/L,curve=sinf(pi*q);
    P p=a+d*dist-down*(curve*c[4])+n*(j?curve*(j%2?1:-1)*(.6f+j*.81f):0);
    float size=R*(j==0?.64f+.36f*u:(.76f-j*.095f));
    g.drop(p,d,size,1.22f,j!=0);
   }
  }else{
   g.stream(a,b,age,front,L*off,R,c);
   if(u<1)g.drop(a+d*front,d,R*(.36f+.44f*u),1.17f);
   if(off>0)for(int i=0;i<8;i++){
    float start=.09f+.09f*i;
    if(off<start)continue;
    float dt=(off-start)/(1-start);
    P pt=a+d*(L*start+(L*.18f)*dt)+n*(g.noise(i+300)-.5f)*c[0]+down*(dt*dt*10);
    g.drop(pt,(d+down*(dt*2)).unit(),(1-dt)*2.05f,1.5f);
   }
  }
 }
 if(!ok)return 0;
 float t=sec-hit_time;
 if(t>=c[8]+c[10])return 0;
 P axis=(hit-a).unit();
 g.ripple(hit+down*10,c[11]*1.55f,(t-.075f)/c[10]);
 g.splash(hit,axis,t,c[11],c[10],c,1);
 if(!light){
  for(int j=1;j<=4;j++){
   float dt=t-j*c[8]/4;
   g.splash(b,d,dt,c[11]*(j==4?.46f:.63f),c[10]*.78f,c,j+1);
  }
  g.ripple(b+down*10,c[11]*1.12f,(t-c[8])/c[10]);
 }
 return 1;
}
