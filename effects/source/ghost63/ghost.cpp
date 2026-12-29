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
struct Shade{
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
 void burst(V p,V d,float u,float R,int count,int col){
  if(u<0||u>=1)return;
  for(int i=0;i<count;i++){
   V h=polar(2.4f*i+.48f*rand(i));float r=R*(.5f+.64f*rand(i+27)),s=1-powf(1-u,3);
   V a=p+h*(r*s)+d*(R*.22f*s)+up*(u*u*9);
   if(u<.24f)cut(p+h*(s*r*.58f),p+h*r*(.7f+s*.48f),2.3f*(1-u/.24f),col+2);
   float k=bell(u)*(.48f+rand(62+i));
   cut(a,a+h.n()*(4*k)-h*(2*k),1.5f*k,col+(i%2));
   if(k>.27f)dot(a,8);
  }
  if(u<.21f){
   float w=1-ease(u/.21f);
   for(int i:{1,-1}){cut(p,p+d*(i*R*w),3.2f*w,9);cut(p,p+d.n()*(i*R*.64f*w),2*w,9);}
  }
 }
 // A broken lenticular shadow on the ground plane.
 void pool(V p,float r,float phase){
  front=0;
  for(int i=0;i<3;i++)for(int j=0;j<60;j++){
   float q=j/60.f,a=i*2.094f+phase+q*1.98f;
   V v{cosf(a),.42f*sinf(a)};
   disc(p+v*(r*(.92f-.22f*q)),r*.12f*bell(q),i==1?3:1);
  }front=1;
 }
 void mask(V p,float r,float t,float erosion){
  if(r<1)return;
  int k=int(1.7f*r+2);
  for(int y=-k;y<=k;y++)for(int x=-k;x<=k;x++){
   float X=x/r,Y=y/r,F=fabsf(X);
   float edge=hypotf(X,Y*.91f)+.038f*sinf(t*21+Y*7+X*4);
   float rag=.60f+.23f*sinf(10*X+t*8)+.17f*cosf(X*18-t*13);
   bool horn=F>.36f&&F<.95f&&Y<-.35f&&Y>-.79f-(F-.41f)*1.02f&&F<.75f-Y*.13f;
   if((edge>1&&!horn)||Y>rag)continue;
   if(erosion>.01f&&rand((x+61)/2+95*((y+70)/2))<erosion)continue;
   int c=edge>.88f?3:edge>.76f?2:1;
   if(horn)c=F>.83f?4:2;
   float v=Y+.12f+F*.34f;
   if(F>.10f&&F<.68f&&fabsf(v)<.126f*bell((F-.10f)/.58f)+.034f)c=F>.47f?10:11;
   if(F<.54f&&fabsf(Y-.24f+F*F*.65f)<.072f+.044f*cosf(25*X))c=6;
   dot(p+V{float(x),float(y)}+up*(erosion*(4+rand(x+65)*15)),c);
  }
 }
 void night(V a,V b,float t,float u,float after,float hit,float R,int count){
  V d=(b-a).norm(),n=d.n();
  if(after<.17f){
   float grow=ease(u/.43f),head=ease((u-.29f)/.71f),fade=1-ease(after/.17f);
   front=0;mask(a+up*(11*grow),R*.77f*grow,t,ease((u-.39f)/.49f));front=1;
   for(int j:{-1,1}){
    auto line=[&](float q){
     float v=head*(1-q*(.74f+.15f*j));
     return a+(b-a)*v+up*(9*bell(v))+n*(j*(3+5*sinf(v*12-t*20))*bell(v)+j*2*q);
    };
    ribbon(line,5.4f*head*fade,1,j==1?6:4);
    for(int i=0;i<7;i++){
     float q=fmodf(t*2.2f+rand(i+32),1.f);
     disc(line(q)+n*(j*q*9),1.5f*bell(q)*head*fade,i%2?5:2);
    }
   }
  }
  if(hit>=0&&hit<1){
   float open=ease(hit/.24f),fade=ease((hit-.48f)/.51f);
   pool(b-up*9,R*(1.23f*open)*(1-fade),t*9);
   front=0;mask(b+up*(13*open+4*hit),R*(.51f+.56f*open),t,fade);front=1;
   for(int j:{-1,1}){
    auto hook=[&](float q){return b+V{j*R*(.27f+.91f*bell(q*.87f)),R*(.56f-1.63f*q)}+up*(fade*9);};
    ribbon(hook,R*.29f*open*(1-fade),1,5);
   }
   if(hit<.28f)burst(b,d,hit/.28f,R*.72f,count,4);
  }
 }
 void confuse(V a,V b,float t,float u,float after,float hit,float R,int count){
  V d=(b-a).norm(),n=d.n();
  if(after<.13f){
   float f=ease(u*5)*(1-ease(after/.13f));
   for(int i=0;i<3;i++){
    float phi=i*2*pi/3;
    auto trail=[&](float q){
     float x=sat(u-.39f*q),ang=phi+15*x;
     return a+(b-a)*x+n*(R*.65f*sinf(ang)*bell(x))+up*(7*bell(x))+d*(cosf(ang)*3*bell(x));
    };
    ribbon(trail,2*f,3+i,7);
    V p=trail(0);disc(p,3.2f*f,3+i);gem(p,4.3f*f,i==0?11:i==1?13:7);
   }
  }
  if(hit>=0&&hit<1){
   float f=1-ease((hit-.67f)/.33f);
   for(int i=0;i<count;i++){
    float a0=t*10+i*2*pi/count;
    auto ring=[&](float q){
     float phi=a0-q*1.38f;
     return b+V{cosf(phi)*R*ease(hit*6),4*sinf(phi)-13*ease(hit*4)-hit*4};
    };
    front=sinf(a0)>0;ribbon(ring,1.55f*f,4,7);
    gem(ring(0),f*(3.2f+.84f*cosf(a0*2)),i%2?11:13);
   }front=1;
  }
 }
 void lick(V a,V b,float t,float u,float after,float hit,float R,int count){
  V d=(b-a).norm(),n=d.n();
  float pull=ease(after/.29f),s=powf(sat((u-.08f)/.92f),1.62f)*(1-pull);
  if(s>.01f){
   V tip=a+(b-a)*s+up*((hit>=0?10:4)*bell(sat(after/.18f)))+d*(hit>=0?3*bell(sat(after/.17f)):0);
   auto tongue=[&](float q){return a+(tip-a)*q+up*(5*bell(q)*s)+n*(3*sinf(q*6-15*t)*bell(q)*s);};
   for(int k=0;k<4;k++)for(int i=0;i<=75;i++){
    float q=i/75.f,w=R*(.48f+.52f*q*q)*ease(s*4);
    V p=tongue(q);if(k==3)p=p+up*(w*.46f);
    disc(p,w*(k==0?1:k==1?.78f:k==2?.5f:.15f),k==0?1:k==1?14:k==2?15:16);
   }
  }
  if(hit>=0&&hit<1)for(int i=0;i<count;i++){
   V v=polar(i*2.4f);V p=b+v*((8+8*rand(i))*ease(hit*2.2f))+up*(16*hit-19*hit*hit);
   disc(p,bell(hit)*1.8f,12);disc(p,bell(hit)*.92f,9);
  }
 }
 // Local knuckle, tucked fingers and folded thumb are drawn in strike coordinates.
 void fist(V p,V d,float r,float fade){
  if(r<1)return;
  V n=d.n();if(n.y<0)n=n*(-1);
  for(int k=0;k<3;k++){
   float e=k==0?0:k==1?.12f:.21f;
   disc(p-d*(r*.28f),r*(.77f-e),1+k);
   for(int j=0;j<4;j++){
    float z=(j-1.5f)*.43f;V v=p+(n*z+d*(.38f-.45f*z*z))*r;
    disc(v,r*(.37f-e),k==0?1:k==1?4:6);
    if(k==2)disc(v+d*r*.08f,r*.083f,8);
   }
  }
  V thumb=p+n*(r*.43f)-d*(r*.23f);
  for(int j=0;j<3;j++)cut(thumb,thumb-n*r*.92f+d*r*.45f,r*(.34f-j*.095f),j==0?1:j==1?3:5);
 }
 void punch(V a,V b,float t,float u,float after,float hit,float R,int count){
  V d=(b-a).norm(),n=d.n();
  if(after<.16f){
   float q=sat((u-.26f)/.74f),s=q*q*(2-q),grow=ease(u*2.8f)*(1-ease(after/.16f));
   V p=a+(b-a)*s+up*(9*bell(s))+d*(after*39);
   for(int i=-2;i<=2;i++){
    auto strand=[&](float l){return p-d*(l*(p-a).len()*.92f)+n*(i*R*.29f+3*sinf(t*22+l*6+i)*l);};
    ribbon(strand,(3-.41f*abs(i))*grow,1,4);
   }
   fist(p,d,R*grow,0);
  }
  if(hit>=0&&hit<1){
   for(int i=0;i<7;i++){
    V v=polar(i*2.4f+.4f);
    float h=1-ease(hit),k=ease(hit/.6f);
    V e=b+(v+d*.34f)*R*(.5f+1.08f*k);
    auto slash=[&](float q){return e-v*(q*R*h*1.28f)+v.n()*(R*.41f*bell(q)*h);};
    ribbon(slash,R*.44f*h,1,5);
   }
   burst(b,d,hit,R*1.92f,count,4);
  }
 }
 void claw(V a,V b,float t,float u,float after,float hit,float R,int count){
  V d=(b-a).norm(),n=d.n();if(n.y<0)n=n*(-1);
  float s=ease((u-.35f)/.65f),fade=1-ease(after/.30f);
  for(int j=-1;j<=1;j++){
   float head=.54f*s+.46f*ease(after/.124f);
   auto edge=[&](float q){
    float v=head*(1-q*(1-ease(after/.24f)));
    float arc=(v-.54f)*2.37f;
    return b+n*(R*(arc+j*.21f))+d*(R*(-.45f*arc-.83f*arc*arc+j*.37f))+(a-b)*(.14f*(1-v));
   };
   ribbon(edge,3.95f*fade*s,1,7);
   if(head>.06f&&fade>.2f&&after<.17f)cut(edge(0),edge(.17f),1.1f*fade,9);
  }
  if(hit>=0)burst(b,d,hit,R*.77f,count,4);
 }
 void hex(V b,float t,float u,float after,float hit,float R,int count){
  float f=hit>=0?1-ease((hit-.44f)/.56f):1-ease(after/.17f);
  float open=ease(u/.78f)*f;
  if(open<.02f)return;
  pool(b-up*9,R*open,t*6);
  for(int i=0;i<count;i++){
   float start=i*2*pi/count+u*3.8f+after*8;
   auto hook=[&](float q){return b+polar(start-(1.1f+.55f*sinf(i*4+t*9))*q)*(R*open*(.52f+.84f*q+.16f*cosf(i*9+t*5)))+up*(12*open);};
   front=sinf(start-1)<0?0:1;
   ribbon(hook,4.3f*open,1,hit<0?10:11);
   float drift=fmodf(t*1.9f+rand(i+9),1.f);
   disc(hook(.76f)+up*drift*11,2.05f*bell(drift)*f,10);
  }front=1;
  V center=b+up*(12*open);
  for(int i=-16;i<=16;i++){
   float z=i/(R*.78f*open);if(fabsf(z)>=1)continue;
   float w=(1-z*z)*R*.43f*open*(hit<0?.28f:1);
   for(int j=-int(w);j<=int(w);j++)dot(center+V{float(i),float(j)},fabsf(j)>w-1?1:abs(i)<1.9f*open?1:abs(i)<4?9:11);
  }
  if(hit>=0&&hit<.5f)burst(b,up,hit*2,R,count*2,4);
 }
};
}
extern "C" int ghost(uint8_t* dst,int id,float* v,unsigned seed){
 Shade g{dst,seed};
 V a{v[0],v[1]},b{v[2],v[3]};float t=v[4],T=v[5],u=sat(t/T),after=std::max(0.f,t-T),h=v[6]/v[7],r=v[8];int n=int(v[9]);
 if(t<=0||after>=std::max(.31f,v[7]))return 0;
 switch(id){
  case 76:g.night(a,b,t,u,after,h,r,n);break;
  case 16:g.confuse(a,b,t,u,after,h,r,n);break;
  case 68:g.lick(a,b,t,u,after,h,r,n);break;
  case 99:g.punch(a,b,t,u,after,h,r,n);break;
  case 98:g.claw(a,b,t,u,after,h,r,n);break;
  case 52:g.hex(b,t,u,after,h,r,n);break;
 }
 return h>=0&&h<1;
}
