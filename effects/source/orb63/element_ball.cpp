#include <cmath>
#include <algorithm>
namespace {
constexpr float tau=6.28318531f;
float rand01(unsigned a){a^=a>>16;a*=0x7feb352d;a^=a>>15;a*=0x846ca68b;a^=a>>16;return (a&65535)/65535.f;}
float cut(float t){return std::clamp(t,0.f,1.f);}
struct Orb{
 unsigned char* z;int m;float t,dir;
 void dot(float x,float y,int c){int i=lroundf(x),j=lroundf(y);if(i>=0&&i<320&&j>=0&&j<180&&c)z[j*320+i]=std::clamp(c,1,9);}
 void circle(float x,float y,float r,int c){int l=ceilf(r);for(int i=-l;i<=l;i++)for(int j=-l;j<=l;j++)if(i*i+j*j<=r*r)dot(x+i,y+j,c);}
 void bolt(float x,float y,float a,float r,float len,int seed,int c){
  float b=0;for(int i=0;i<=int(len*2);i++){
   float k=i*.5f;b+=.46f*(rand01(seed*831+i/5)*2-1);
   float px=x+(r+k)*cosf(a)-b*sinf(a),py=y+(r+k)*sinf(a)+b*cosf(a);
   if(k<len*.55f)dot(px,py+1,4);
   dot(px,py,c);
  }
 }
 int sample(float x,float y,float d,float a,float r){
  float s=sinf(3*a+6*d-12*t),w=cosf(5*a-11*t+3*d),h=sinf(8*a+7*t+2*d);
  float light=-.4f*x-.65f*y;
  switch(m){
  case 97:{
   float edge=d+.021f*h+.012f*w;
   if(edge<.65f)return edge<.51f+.04f*w?1:2;
   if(edge<.73f)return 7+int(s*1.9f);
   if(edge<.81f)return 5+int(w*2);
   float q=d+.09f*s+.032f*h;
   if(q<1.01f)return q<.92f?4+int(2*w):3;
   if(q<1.23f&&s>.12f)return q>1.14f?2:5+int(w*2);
   if(d<1.39f&&s>.91f)return 7;break;}
  case 26:{
   // Refracted highlight, warm lower crescent and a distinct amber rim.
   float focus=hypotf(x+.18f+.032f*cosf(t*16),y+.16f+.028f*sinf(t*15));
   if(focus<.405f+.022f*w)return 9;
   if(focus<.535f+.023f*s)return 8;
   if(d>.908f+.022f*h)return light<-.12f?1:2;
   if(d>.811f+.024f*s)return light<-.14f?3:5;
   return focus<.73f?7:6;}
  case 900:{
   float star=std::pow(std::abs(cosf(2*a+1.8f*t)),9.f);
   if(d<.34f+.66f*star+.03f*h)return 9;
   if(d<.61f+.1f*w)return 7+int(s);
   if(d<1+.09f*h&&s+w>-.54f)return 4+int(s*2);
   if(d<1.18f&&h>.83f)return 8;break;}
  case 30:{
   // A white seed suspended between two counter-rotating broken envelopes.
   float lobe=cosf(2*a+7*d-12*t+.4f*w);
   float curl=sinf(3*a-5*d+8*t+.55f*h);
   float spec=sinf(13*a+17*t+15*d);
   if(d<.225f+.083f*lobe+.034f*h)return 9;
   if(d>.902f+.026f*s)return curl>.24f?8:5;
   if(d>.785f+.038f*w)return curl>.45f?5:1;
   if(d<.56f+.09f*curl){
    if(lobe>.51f)return spec>.45f?9:7;
    return lobe>-.1f?5:3;
   }
   if(curl>.63f)return spec>.24f?9:6;
   return lobe>.32f?3:2;}
  case 42:{
   float jet=sinf(11*d-4*a+16*t);
   if(d<.68f+.08f*s)return 8+int(jet*1.6f);
   if(d<.98f+.06f*w)return 4+int(2*jet+light);
   if(d<1.2f&&jet>.58f)return 8;break;}
  case 127:{
   float wind=cosf(11*(y+.22f*s+.41f*x)+t*9);
   if(d<.91f)return wind>.48f?8:4+int(w+light*2);
   if(d<1.03f)return 9;
   if(d<1.18f&&wind>.82f)return 7;break;}
  case 102:{
   float q=d+.088f*s+.045f*w;
   if(q>1)return 0;
   if(q>.86f)return 2;
   if(hypotf(x+.35f,y+.42f)<.16f+.045f*w)return 8;
   return 5+int(2*light+w+.45f*s);}
  case 145:{
   if(d<.89f){
    float gap=hypotf(x-.28f*cosf(t*3),y+.26f);
    return gap>.68f?9:5+int(w+light*2);}
   if(d<1.01f)return 8;
   if(d<1.32f&&s>.79f)return 6;break;}
  }
  return 0;
 }
 void body(float x,float y,float radius,float fade,float charge){
  float f=cut(fade/.77f),r=radius*charge*(1-f*f);
  if(r>.3f){
   int q=ceilf(r*1.5f);
   x=floorf(x)+.5f;y=floorf(y)+.5f;
   for(int j=-q;j<=q;j++)for(int i=-q;i<=q;i++){
    float X=(i+.5f)/r,Y=(j+.5f)/r,d=hypotf(X,Y),a=atan2f(Y,X);
    if(f>0&&d+.23f*sinf(4*a+7*d+t*9)+.1f*cosf(7*a-t*7)>1.66f-1.7f*f)continue;
    if(d>1&&m!=97&&m!=127&&m!=145&&m!=42&&m!=900)continue;
    int c=sample(X,Y,d,a,r);
    if(!c&&d<=1)c=m==900?2:m==102?2:4;
    if(c)dot(x+i+.5f,y+j+.5f,c);
   }
   if(m==26){
    for(int i=0;i<5;i++){
     int k=int(t*24)+i*151;
     float a=dir+tau*i/5+t*4+.54f*(rand01(k)-.5f);
     float l=(.33f+.34f*rand01(k+71))*r;
     float dx=cosf(a),dy=sinf(a);
     for(int j=0;j<=2*l;j++){
      float u=j/(2*l),q=r*.83f+j*.5f;
      float b=(i%2?1:-1)*1.32f*sinf(u*6.28f)*cut(r*.25f);
      float X=x+q*dx-b*dy,Y=y+q*dy+b*dx;
      if(u<.74f)dot(X,Y+1,5);
      dot(X,Y,u>.55f?9:8);
     }
    }
   }
   if(m==900){
    int n=10;
    for(int i=0;i<n;i++){
     int k=int(t*15)+i*704;
     bolt(x,y,dir+tau*(i+.53f*rand01(k))/n,r*.64f,r*(.38f+rand01(k+21)*(m==26?.35f:.84f)),k,9-i%3);
    }
   }
   if(m==102)for(int i=0;i<5;i++){
    float a=dir+3.14f+.48f*sinf(i*9+t*7),l=r*(.87f+.6f*rand01(i+32));
    circle(x+l*cosf(a),y+l*sinf(a),r*.23f,3+i%3);
   }
   if(m==30&&f==0)for(int i=0;i<3;i++){
    for(int j=0;j<12;j++){
     float a=i*tau/3+t*6-.064f*j,l=r*(.875f+.038f*j+.07f*sinf(t*12+i));
     if(j<7||sinf(t*17+i)>.35f)dot(x+l*cosf(a),y+l*sinf(a),j<4?9:6);
    }
   }
   if(m!=26&&f==0)for(int i=0;i<8;i++){
    float a=t*(m==97?-5:6)+i*2.4f,l=r*(1.07f+.45f*rand01(i+16));
    float u=x+cosf(a)*l,v=y+sinf(a)*l;
    dot(u,v,i%3==0?9:5);
    if((m==145||m==30||m==97)&&sinf(t*15+i*4)>.54f){dot(u+1,v,8);dot(u-1,v,8);dot(u,v+1,8);dot(u,v-1,8);}
   }
  }
  if(fade>0)for(int i=0;i<7;i++){
   float p=(fade-.23f*rand01(i+32))/(.5f+.28f*rand01(i+54));if(p<0||p>=1)continue;
   float a=i*2.4f+dir,l=radius*(.48f+.28f*rand01(i+19))+p*5;
   float X=x+l*cosf(a),Y=y+l*sinf(a)-p*4+(m==102?11:3)*p*p;
   dot(X,Y,8-int(4*p));if(p<.36f)dot(X,Y+1,6);
  }
 }
 // Zap Cannon only: a tapered, broken electric wake in flight coordinates.
 void zap_wake(float x,float y,float radius,float strength,float life){
  if(m!=900||strength<=0||life<=0)return;
  float dx=cosf(dir),dy=sinf(dir),nx=-dy,ny=dx;
  float span=(radius*6.f+5.f)*strength;
  for(int lane=0;lane<3;lane++){
   float sign=lane==1?-1.f:1.f, side=lane==0?0.f:sign*(2.1f+lane*.65f);
   float length=span*(lane==0?1.f:lane==1?.78f:.60f);
   for(int j=0;j<=int(length*2);j++){
    float q=j*.5f,u=q/std::max(.1f,length);
    float back=radius*.66f+q;
    float jitter=(rand01((int(t*57)+lane*113)*251u+j/4)-.5f)*(lane==0?1.15f:2.2f);
    float offset=(side*(.65f+.8f*sinf(u*3.14f))+(lane==0?.6f:1.6f)*sinf(u*11.f-t*24.f+lane*1.2f)+jitter)*(1-.55f*u);
    float fade=life*(1-u*.85f);
    if(fade<.12f||((j/4+lane*3+int(t*40))%9==0&&u>.23f))continue;
    float X=x-dx*back+nx*offset,Y=y-dy*back+ny*offset;
    int c=fade>.65f?9:fade>.38f?7:fade>.2f?5:3;
    if(lane==0&&fade>.20f){float width=3.2f*life*std::pow(1-u,1.4f);for(int k=1;k<=int(width);k++){int shade=k==1?(fade>.55f?7:4):4;dot(X+nx*k,Y+ny*k,shade);dot(X-nx*k,Y-ny*k,shade);}}
    dot(X,Y,c);
   }
  }
  for(int j=0;j<6;j++){float u=rand01(j*137+int(t*29)*17);if(life*(1-u)<.25f)continue;
   float back=radius*.9f+span*u,offset=(rand01(j*73+int(t*37))-.5f)*8.f*(1-u);
   dot(x-dx*back+nx*offset,y-dy*back+ny*offset,5+j%3);
  }
 }
 void impact(float x,float y,float p){
  float e=1-p, u=1-e*e*e;
  bool heavy=m==900;
  float reach=(heavy?38:m==97?29:22)*u;
  if(p<.38f)circle(x,y,(heavy?14:9)*(1-p/.38f),p<.14f?9:6);
  for(int i=0;i<(heavy?23:15);i++){
   float a=dir+i*2.4f,b=rand01(i+37),l=reach*(.52f+.48f*b),dx=cosf(a),dy=sinf(a);
   if(p>.55f+.45f*b)continue;
   if(m==26||heavy)bolt(x,y,a,l*(1-e*e),l*e*e,int(t*23)+i*51,i%2?9:7);
   else if(m==102){
    float r=e*(1+4*b),X=x+dx*l,Y=y+dy*l+18*p*p;
    circle(X,Y,r,3);circle(X,Y-1,r*.7f,6);}
   else {
    for(int j=0;j<14;j++){
     float q=j/13.f,k=l*(1-e*e*q),ang=a+q*e*(m==97?1.12f:m==30?.48f:.11f);
     circle(x+k*cosf(ang),y+k*sinf(ang),e*(m==97?3:2)*sinf(q*3.14f),m==97?2+int(6*q):8-int(q*4));
    }
   }
  }
 }
};
}
extern "C" void ball(unsigned char* z,int m,float* v){
 Orb o{z,m,v[4],atan2f(v[3],v[2])};
 int phase=int(v[5]);float p=cut(v[6]);
 if(phase>=3&&p>=1)return;
 if(phase==4){if(m==900&&p<.23f)o.zap_wake(v[0],v[1],8.f,1.f,1-p/.23f);o.impact(v[0],v[1],p);return;}
 const float r=m==900?8.f:10.f; // Ordinary diameter 20; Zap Cannon exception diameter 16.
 if(m==900&&phase==2)o.zap_wake(v[0],v[1],r,cut(p/.70f),1.f);
 if(m==900&&phase==3&&p<.34f)o.zap_wake(v[0],v[1],r,1.f,1-p/.34f);
 o.body(v[0],v[1],r,phase==3?p:0,phase==1?1-(1-p)*(1-p):1);
}
