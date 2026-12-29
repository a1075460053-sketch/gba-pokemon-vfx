// s and g are screen-space anchors. The ground projects with unequal x/y scale.
// Age encoded as -2 - seconds since miss is visual release only, never a Hit.
if(m==69||m==89){
 const bool mirror=m==89;
 V D=V{d.x,d.y*(224.f/94)}.norm();
 float edge=fabsf(D.y), f=ok?1-ease((a-.36f)/.64f):ease(q*1.48f);
 if(f<.025f)return;
 V center=s+V{D.x*16,D.y*11}+up*2.f;
 V xdir={.48f+.52f*edge,(D.y>.012f?-1.f:1.f)*D.x*.43f};
 float span=R*f, h0=R*(mirror?.88f:1.06f)*sqrtf(f);
 float sweep=(t/(H+life))*2.6f-1.28f;
 front=D.y>-.24f;
 auto at=[&](float x,float y){return center+xdir*x+up*y;};
 for(int j=-int(ceilf(h0));j<=h0;j++){
  float v=j/h0;
  float width=span*(1-(mirror?.44f:.24f)*sat((fabsf(v)-(mirror?.52f:.76f))/(mirror?.48f:.24f)));
  for(float i=-width;i<=width;i+=.57f){
   float ux=i/span, rim=std::min(width-fabsf(i),h0-fabsf(float(j)));
   V X=at(i,j);float stripe=ux-.52f*v-sweep;
   if(rim<1.25f){dot(X+d*1.3,2);dot(X,(j>0||i<0)?7:5);}
   else if(mirror){
    float seam=fabsf(fabsf(ux)-.50f+.28f*fabsf(v));
    if(seam<.031f||fabsf(stripe)<.034f)dot(X,7);
    else if(fabsf(stripe)<.18f||seam<.12f)dot(X,11);
    else dot(X,10);
   }else{
    if(fabsf(stripe)<.09f||fabsf(stripe+.26f)<.03f)dot(X,7);
    else if(fabsf(stripe)<.27f||rim<2.5f)dot(X,11);
    else if(i<0||j>0)dot(X,10);
   }
  }
 }
 for(int j:{-1,1}){
  V P=at(span*j*(mirror?.56f:.76f),h0*j);
  gem(P,(1.7f+1.35f*sinf(t*11+j))*f,9);
  if(!mirror)cut(at(j*(span+2),.52*h0),at(j*(span+2),-.45*h0),.69f*f,6);
  if(mirror)cut(at(j*span*.55f,h0*.86f),at(j*span*.79f,h0*.52f),1.21*f,8);
 }
 return;
}
if(m==105||m==139){
 bool solar=m==105,expired=age<=-2,finished=ok||expired;
 float tail=expired?sat((-age-2)/(.68f*life)):sat(age/life);
 float f=finished?powf(1-ease(tail),1.45f):ease((q-.33f)/.37f);
 float travel=finished?1:ease((q-.48f)/.52f);
 V end=s+(g-s)*travel;
 if(!finished){
  for(int i=0;i<N;i++){
   float r=(1-sat(q*1.6f));
   V v=polar(i*2.4f+(solar?1:-1)*t*5);
   if(r>0)gem(s+v*(21*r),2.4*bell(r),7);
  }
 }
 float rad=R*f;
 if(rad>.34f)for(int l=0;l<4;l++){
  int steps=int(L*1.6f)+2;
  for(int i=0;i<=steps;i++){
   float v=float(i)/steps;
   float wave=cosf(v*21-w*2);
   V X=s+(end-s)*v;
   float r=rad*(solar?.9f+.07f*wave:.81f+.10f*wave+.18f*powf(.5f+.5f*cosf(v*32-t*38),3));
   if(!solar&&l>=1)X=X+n*(sinf(v*18-t*32)*rad*.13f);
   disc(X,r*(l==0?1:l==1?.83f:l==2?.59f:.26f),l==0?2:l==1?4:l==2?6:9);
  }
 }
 if(!solar&&rad>.8f)for(int j=0;j<4;j++){
  float y=fmodf(t*3+j*.25f,1.f);
  for(int sign:{1,-1})ribbon([&](float h){
    float v=y+h*.07f;
    return s+(end-s)*v+n*(sign*rad*(1.31f-.46f*h));
  },f*1.57*bell(y),3,8);
 }
 if(finished){
  for(int i=0;i<N;i++){
   float z=sat((tail-rand(i)*.32f)*1.54f);
   if(z>0&&z<1)gem(s+(g-s)*rand(i+81)+n*((rand(i+62)-.5f)*15*z)+up*(z*z*5),bell(z)*(solar?2.3f:1.85f),i%3==0?8:6);
  }
  if(ok&&a<.48f){spray(g,R*2,N);gem(g,7*(1-a/.48f),8);}
 }
 return;
}
if(m==82){
 // Asynchronous side sweep and overhand snap. Different distal paths; no loop between tips.
 bool lost=age<=-2;
 float after=lost?(-age-2)/life:age/life;
 for(int j=0;j<2;j++){
  float side=j==0?-1:1;
  float reach=ease((q-.08f-j*.19f)/(.77f-j*.06f));
  float back=ease((after-.03f-.09f*j)/.77f);
  float k=reach*(1-back);
  if(k<.016f)continue;
  float height=std::min(11.f,L*(.21f+.04f*fabsf(d.x)));
  V root=s+n*side*3.5f+up*3;
  V tip=g+n*side*(4+3*(1-q)+2*std::max(0.f,after)) + d*(j?4.4f:-2.7f);
  auto cord=[&](float h){
   float ph=5.1f*h-13*t+1.4f*j;
   float wind=height*sqrtf(k)*bell(h)*(.31f+.72f*sinf(ph));
   return root+(tip-root)*(h*k)+n*(side*wind+side*height*(1-k)*sin(pi*.69*h)*sqrtf(k))+up*(height*bell(h)*k*.36f);
  };
  for(int l=0;l<3;++l)for(int i=0;i<=112;i++){
   float h=i/112.f;V X=cord(h);front=h>.06;
   disc(X+up*(l==2?.59f:0),(l==0?1.69f:l==1?1.18f:.54f)*ease(k*5),l==0?1:l==1?3:6);
  }
 }
 front=1;
 if(ok){
  for(int i=0;i<11;i++){
   V v=polar(2.4f*i);
   V x=g+v*(R*(1-powf(1-a,4))*(.61f+rand(i)))+up*(4*b-6*a*a);
   if(a<.72f+rand(i)*.26f)cut(x,x-v*(1-a)*6,(1-a)*2.25f,i%3?5:8);
  }
  for(float side:{1.f,-1.f})if(a<.32f)cut(g+n*side*3,g+n*side*(12*(1-a/.32f))+d*4,1.72f,8);
 }
 return;
}
