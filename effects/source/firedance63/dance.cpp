#include "fire.cpp"
namespace {
V unit(V a){return a*(1/std::max(.001f,a.len()));}
V up{0,-1};
struct Dance:Fire{
 uint8_t *front;
 void glyph(V center,V d,float t,float u,float age,float size,float width){
  float bloom=smooth((u-.05f)/.64f),breakup=smooth(age/.34f);
  float scale=size*(.07f+.93f*bloom+.34f*smooth(age/.15f));
  V line[][3]={{{0,-.27},{-.47,-.24},{-1,-.19}},{{0,-.27},{.5,-.31},{1,-.33}},{{0,-.27},{.04,-.6},{.05,-.96}},{{0,-.27},{-.04,.46},{-.91,.88}},{{0,-.18},{.18,.48},{.91,.82}}};
  for(int l=0;l<5;l++)for(int i=0;i<=22;i++){
   float q=i/22.f,b=1-q,k=l*23+i,ph=11*q-24*t+l*5,noise=hash(k);
   V a=line[l][0]*b*b+line[l][1]*(2*q*b)+line[l][2]*q*q;
   V radial=unit(line[l][2]-line[l][0]);
   V p=center+a*scale+radial.normal()*(.69f*sinf(ph)*bloom);
   p=p+(radial*(5+noise*10)+up*(8+hash(k+125)*15))*breakup;
   float f=sat(1-age/(.19f+.25f*noise));
   float r=width*(.51f+.49f*bloom)*(.99f+.12f*sinf(ph)+.12f*noise-.23f*q*q)*f;
   V gust=unit(up*(1.2f+.45f*cosf(ph))-d*(.69f*(1-breakup))+radial*(.17f+breakup)+V{.25f*sinf(ph),0});
   mass(p,gust,r,1.36f+.42f*sinf(ph+2),ph,.99f+.17f*cosf(ph)-.33f*breakup);
   if(i%4==2)mass(p+gust*r*1.25f,gust,r*(.42f+.25f*cosf(ph)),2.5,ph,.82);
   if(i%3==0){
    float e=fmodf(t*2.9f+noise,1.f);
    V g=p+(up*14-d*7+radial*9)*e;
    if(r>.66f&&e<.83f&&f>.1f)splinter(g,up*(1.6f-e),0,6+int(noise*3));
   }
  }
 }
 void spin(V foot,float t,float left,float pulse,float start,float R,float H,float hz){
  constexpr float scale=.70f; // 37 only: world-space orbit, rise, parcel and ember size
  // A train of finite flame parcels. No persistent arc or full-turn geometry.
  const float step=.182f, life=.88f, omega=tau*hz;
  const float flare=1-smooth(pulse/.29f);
  const int last=int(t/step);
  for(int k=std::max(0,last-6);k<=last;k++){
   const float age=t-k*step;
   const float duration=life*(.94f+.12f*hash(17*k+2));
   const float u=age/duration;
   if(u>=1||age+left<.24f)continue;
   const float grow=smooth(age/.103f);
   const float dissolve=smooth((u-.64f)/.35f);
   const float strength=grow*(1-dissolve)*smooth(left/.24f);
   const float launch=start -1.24f*k+.21f*sinf(k*1.43f);
   const float top=H*(.92f+.16f*hash(5*k));
   const float size=scale*(2.54f+.68f*hash(k+13))*(1+.14f*flare);
   // Reconstruct the orbit at each emission time. The free edge preserves
   // its release tangent under drag, then rolls outward in the updraft.
   const float beat=k*2.17f;
   const float tail=.225f+.029f*sinf(10*age+beat);
   for(int j=0;j<=36;j++){
    float q=j/36.f,lag=std::min(age,q*tail*grow),a=age-lag;
    float h=a/duration, surge=10*a+beat;
    float phase=launch+omega*a+.28f*h*h+.239f*(sinf(surge)-sinf(beat));
    float speed=omega+.56f*h/duration+2.39f*cosf(surge);
    float z=sinf(phase),x=cosf(phase),f=beat+23*a+3*q;
    float rad=scale*R*(.53f+.57f*h+.041f*sinf(6*h+k))*(1+.08f*flare);
    float drift=rad*speed*(1-expf(-8*lag))*.036f;
    float roll=1.65f*q*q*grow;
    float radial=rad+roll*(1+.75f*sinf(f+4*q));
    float depth=radial*z+drift*x;
    float height=scale*(top*(.045f+.94f*h)+5*dissolve)+roll*(1.7f+1.45f*cosf(f+4*q))+.46f*sinf(f);
    V p=foot+V{radial*x-drift*z,depth*(94.f/224.f)-height};
    out=front-(depth<0?w*this->h:0);
    float shear=smooth((q-.47f)/.5f);
    float tear=1-shear*(.49f+.48f*sinf(39*a+beat));
    float r=size*(.97f+.11f*z)*strength*(1-.77f*q)*(.99f+.13f*sinf(f))*tear;
    V flame=unit(V{.13f*speed*z+.48f*cosf(f),-1.f+.36f*x});
    mass(p,flame,r,1.36f+.41f*cosf(f),f,1.16f-.39f*q-.25f*dissolve);
    if(j%9==3)mass(p+flame*r*1.32f,flame,.57f*r,2.16f,f,.93f);
    if((j==29||j==35||j==8)&&age>.24f&&u<.97f&&left>.05f){
     float loose=smooth((u-(j==8?.62f:.34f))/.35f);
     V v=V{-speed*z*rad*.022f,-1.7f+.42f*x};
     if(loose>.05f)splinter(p+v*(loose*1.56f),unit(v)*(1.38f-loose),0,8-int(3*loose));
    }
   }
  }
  out=front;
 }
};
}
extern "C" int dance(uint8_t*buf,float*in,int id,unsigned seed){
 Dance f{{buf+57600,320,180,seed},buf+57600};
 V org{in[0],in[1]},end{in[2],in[3]},foot{in[4],in[5]};
 float t=in[6],impact=in[7],age=in[8],left=in[9],pulse=in[10];
 V d=unit(end-org);if(d.len()<.5)d={1,0};
 float u=sat((t-.068f)/(impact-.068f)),l=sat((t-impact)/.19f);
 V p=org+(end-org)*(u*(.52f+.48f*u))+up*(sinf(u*tau*.5f)*5);
 if(age>=0)p=end;
 if(t<impact||age>=0){
  if(t<impact)for(int i=0;i<13;i++){
   float q=i/13.f,ph=q*9-t*31;
   V b=p-d*(q*std::min(23.f,(p-org).len()))+d.normal()*(sinf(ph)*q*6);
   f.mass(b,unit(up-d*1.8f),5*(1-q)*smooth(t/.1f)*(id==34?1-smooth(u/.68f):1),2,ph,1.21f-.48f*q);
  }
  if(id==34&&age<.46f)f.glyph(p,d,t,u,std::max(0.f,age),in[11],in[12]*smooth(t/.087f));
  if(age>=0)f.hit(p,d,age,in[13],id==34?.55f:.37f,id==37,.46f);
 }else if(id==34&&l<1)f.glyph(end+d*l*18,d,t,u,l*.46f,in[11],in[12]*(1-l));
 else if(l<1)f.mass(end+d*l*16+up*6*l,up,4*(1-l),2,t*24,.83f);
 if(id==37&&age>=0&&left>0)f.spin(foot,age,left,pulse,atan2f(-d.y*224/94,-d.x),in[11],in[12],in[14]);
 if(id==37&&pulse>=0&&pulse<.35f)f.hit(foot+up*9,d,pulse,6,.35,1,.28);
 return (age>=0?1:0)+(left>0&&age>=0?2:0);
}
extern "C" void tide(uint8_t* buf,float* v){
 V org{v[0],v[1]},aim{v[2],v[3]},foot{v[4],v[5]};
 float t=v[6],T=v[7],age=v[8],left=v[9],u=sat(t/T);
 Fire f{buf+57600,320,180,23};
 auto drop=[&](V p,float r,int hue){
  for(int y=-int(r);y<=r;y++)for(int x=-int(r);x<=r;x++)
   if(x*x+y*y<=r*r)f.put(roundf(p.x)+x,roundf(p.y)+y,hue+(y<0));
 };
 if(age<0){
  float fade=1-smooth((t-T)/.2f);if(fade<=0)return;
  for(int i=0;i<18;i++){
   float q=i/18.f,k=std::max(0.f,u-.2f*q);
   V p=org+(aim-org)*k+V{q*3*sinf(t*21+q*8),-8*sinf(k*tau/2)+q*5*cosf(t*21+q*8)};
   drop(p,(1-q)*5*fade,3);drop(p+V{0,-1},(1-q)*3*fade,6);
  }return;
 }
 float g=smooth(age/.24f)*smooth(left/.44f);
 if(g<=0)return;
 for(int j=0;j<3;j++)for(int i=0;i<140;i++){
  float q=i/140.f,a=t*8.3f+j*tau/3-q*5.5f,z=sinf(a),x=cosf(a);
  float r=g*(25-16*q+1.4f*sinf(3*a-t*6)),wave=1.5f*sinf(6*a-19*t+j);
  V p=foot+V{r*x,.42f*r*z-g*(1+16*(1-q)*(1-q)+wave)};
  f.out=buf+(z<0?0:57600);
  float w=g*(1-q)*3.3f;
  drop(p,w,2);drop(p+V{0,-1},w*.78f,4);
  if(wave>.1f)drop(p+V{0,-w},w*.42f,6);
  if(i%14==0)drop(p+V{2*z,-w-2-wave},1.15f*g,7);
 }
}
