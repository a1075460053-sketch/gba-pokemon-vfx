// Procedural layer
{
 const float A=ok?sat(age/life):0,F=1-ease((A-.34f)/.63f),r=sat((q-.09f)/.91f),U=r*r*(1.55f-.55f*r);
 auto fade=[&](int i){return 1-ease((A-.27f-rand(i+650)*.28f)/.42f);};
 auto drop=[&](V x,V axis,float rad,int c=3){
  if(rad<.42f)return;
  if(rad>1.35f)cut(x,x-axis*(rad*1.83f),rad*.63f,c);
  disc(x,rad,c);disc(x+up*(rad*.24f),rad*.70f,c+2);
  if(rad>1)dot(x+V{-.30f,-.60f}*rad,8);
 };
 auto splash=[&](V x,float span,int count,int shade,float bias=0.f){
  for(int i=0;i<count;i++){
   V v=polar(i*2.4f+rand(i+19)*.73f);
   V vel=(V{v.x,v.y*.62f}+up*(.44f+.61f*rand(i+29))+d*bias)*span;
   V y=x+v*2+vel*(A*1.28f)-up*(span*1.46f*A*A);
   drop(y,(vel-up*(span*2.28f*A)).norm(),(.77f+1.68f*rand(19+i))*fade(i),i%4?shade:5);
  }
 };
 auto leaf=[&](V x,float z,float len,float tilt){
  if(len<.85f)return;
  V v=polar(z),y=v.n();
  float width=len*(.14f+.36f*fabsf(cosf(tilt)));
  for(int l=0;l<2;l++)for(int j=0;j<14;j++){
   float f=j/13.f;
   V at=x+v*(len*(2*f-1))+y*(sinf(tilt)*len*bell(f)*.24f);
   float rr=width*bell(f);
   if(!l)disc(at,.47f+rr,2);
   else {disc(at+y*(rr*.09f),rr*.83f,4); if(j>2&&j<12)dot(at-y*(rr*.4f),j>8?8:6);}
  }
 };
 auto flame=[&](V root,V dir,float h,float radius,float phase){
  if(h<1.1||radius<.34)return;
  for(int l=0;l<3;l++)for(int j=0;j<=22;j++){
   float v=(j/22.f)*(1-l*.24f);
   V x=root+dir*(v*h)+dir.n()*(radius*v*(.77f*sinf(5*v+phase)+.34f*sinf(9*v-phase)));
   disc(x,radius*(1-v)*(.73f+.61f*bell(v*1.33f))*(1-.32f*l)+.23f,l==0?2:l==1?4:7);
  }
 };
 if(m==55){
  for(int i=0;i<N;i++){
   float f=U-i*.116f+A*1.58f;
   if(f<0||f>1.83f)continue;
   float h=ease(f/.28f)*fade(i)*(1-ease((f-1.08f)/.72f)),rad=R*(.27f+.72f*f);
   V center=s+d*(std::min(f,1.f)*L+std::max(0.f,f-1)*R*1.8f);
   for(int j:{1,-1}){
    float split=sat((f-.97f)*1.48f);
    ribbon([&](float v){
     float z=j*(v*(1.84f-.53f*split)+split*.48f);
     return center+d*(rad*.34f*(cosf(z)-1))+n*(rad*sinf(z));
    },(i==0?2.55f:1.74f)*h,2+i%2,8);
    if(h>.42f&&f>.62f)cut(center+n*(rad*j*.72f)-d*3,center+n*(rad*j*.9f)-d*10,.67f*h,6);
   }
  }
  if(ok)for(int i=0;i<11;i++){
   V v=polar((i/10.f-.5f)*3.4f+atan2f(d.y,d.x));
   V x=g+v*(R*(.2f+A*(.63f+rand(i+80))));
   if(fade(i)>.32f)cut(x,x+v*(fade(i)*(2+rand(i)*4)),.91f*fade(i),i%3?6:9);
  }
  return;
 }
 if(m==12||m==125){
  if(m==12){
   for(int i=0;i<N+3;i++){
    float h=(r-i*.036f)/(.99f-i*.00936f)+A*1.62f;
    if(h<=0)continue;
    float f=sat(h),burst=sat((h-1-.07f*rand(i+11))*2.1f);
    if(burst>=.99f)continue;
    float rad=(2.45f+rand(i+7)*3.2f)*ease(f/.25f)*(1+.65f*burst);
    V x=s+(g-s)*f+n*((i%2?1:-1)*(4+rand(i)*7)*sinf(f*2.46f)+sinf(w+i*1.3f)*1.67f)+d*(burst*(5+9*rand(i+10)))-up*(burst*burst*4);
    for(int j=0;j<24;j++){
     if(burst>0&&rand(i*24+j)<burst*1.62f)continue;
     V dir=polar(j*pi/12);dot(x+dir*rad,dir.y<-.45f?8:3);
    }
    if(rad>1.8&&burst<.35)disc(x+V{-.37f,-.53f}*rad,.86f,9);
   }
   if(ok)splash(g,13,10,3,.48f);
  }else if(!ok){
   V x=s+(g-s)*U;float rad=R*ease(r*2.7f);
   for(int j=0;j<3;j++)arc(x-d*(j*4.f),rad*(1-.19f*j),rad*.54f,w+j*2,5.32f,1.72f,2+j,atan2f(n.y,n.x));
   for(int j=0;j<5;j++){
    float z=j*1.256f+w;
    drop(x+n*(rad*.71f*cosf(z))+d*(rad*.49f*sinf(z)),d,rad*.20f,3);
   }
  }else{
   for(int j=0;j<3;j++){
    float f=A-.086f*j;
    if(f<0||f>.8f)continue;
    float h=1-ease(f/.8f),rad=(.6f+1.78f*f)*R;
    for(int i=0;i<4;i++)arc(g+d*(f*9),rad,rad*(.64f-.20f*f),1.57f*i+.31f*j+f,1.53f*h,2.37f*h,3+j);
   }
   splash(g,R*1.5f,17,3,.23f);
  }
  return;
 }
 if(m==126){
  for(int j=-1;j<=1;j++){
   float top=std::min(28.f,10+L*.24f)*(.6f+.4f*fabsf(d.x))*(1+.3f*j),width=(j==0?4.6f:2.4f);
   for(int layer=0;layer<3;layer++)for(int i=0;i<=96;i++){
    float v=i/96.f,h=r-v-abs(j)*.074f+A*1.7f;
    if(h<0||h>.66f)continue;
    V x=s+(g-s)*v+up*(4*top*v*(1-v))+n*(bell(v)*(j*14+2.25f*sinf(9*v-w)));
    float rad=width*(1-layer*.35f)*(.66f+.32f*cosf(h*24+j)+.21f*sinf(h*44))*(1-ease(h/.66f));
    disc(x+up*(layer*.37f),rad,layer==0?2:layer==1?4:8);
   }
  }
  if(ok){
   for(int j:{-1,1})if(F>.12f)ribbon([&](float f){return g+V{j*(5+A*20+j*3)*f,6-(7+j*3)*bell(f)*b-4*f};},4*F,2,8);
   splash(g,R*1.36f,26,3);
  }
  return;
 }
 if(m==128||m==137||m==140||m==66){
  const bool tide=m==128,wind=m==137,scale=m==140,leaves=m==66;
  float k=ease(r*2.7f);
  V axis=s+(g-s)*U+d*(A*(wind?24.f:leaves?15.f:scale?20.f:0.f));
  if(tide)axis=axis+V{0,7};
  int num=tide?10:leaves?9:7;
  for(int i=0;i<num;i++){
   float h=(i+.5f)/num,z=w*(1.47f+.2f*h)+i*2.4f;
   float rad=R*k*(tide?1.32f-.71f*h+.14f*sinf(w+9*h):.23f+.79f*h)*(1+(tide?-.43f:.42f)*A);
   V x=axis+up*(tide?h*8-4:(h-.4f)*R*1.47f);
   front=sinf(z)>0 && (!tide||h<.61f);
   if(F>.05&&rad>1&&(!leaves||i%3==0)){
    ribbon([&](float v){
     float theta=z+(v-.5f)*(tide?3.11f:wind?3.15f:1.8f)*F;
     return x+V{rad*cosf(theta),rad*sinf(theta)*.34f}-up*(v*4);
    },(tide?2.92f:wind?1.91f:1.14f)*F,2+i%3,8);
    if(tide)drop(x+V{rad*cosf(z),rad*.34f*sinf(z)},polar(z+pi/2),2*F,5);
   }
  }
  if(leaves||scale)for(int i=0;i<(scale?31:19);i++){
   float h=rand(i),z=w*1.75f+i*2.4f;
   float rad=k*R*(.32f+.66f*h)*(1+A*.79f);
   V x=axis+V{rad*cosf(z),rad*.47f*sinf(z)}+up*((h-.45f)*R*1.76f+A*8);
   front=sinf(z)>0;float f=k*fade(i);
   if(leaves)leaf(x,z+pi*.43f,(2.7f+rand(i+60)*2.32f)*f,w+i);
   else if(f>.34f){
    cut(x,x+polar(z+1.6f)*(f*(2+rand(i+40)*4)),1.28f*f,rand(i+20)<.53f?8:5);
    if(sinf(3*w+i)>.63f)gem(x,2.41f*f,9);
   }
  }
  front=1;
  if(ok&&tide)splash(g+V{0,6},R*1.33f,19,4);
  if(ok&&!tide)for(int i=0;i<10;i++){
   float f=fade(i);if(f<.28f)continue;
   V x=g+polar(2.4f*i)*(R*(.12f+.98f*A))+d*(A*15);
   cut(x,x+polar(2.4f*i+.88f)*(f*(4+rand(i)*7)),1.2f*f,i%3?6:9);
  }
  return;
 }
 if(m==51||m==61||m==78){
  if(m==51){
   for(int i=0;i<13;i++){
    float h=U-i*.026f+A*1.17f;
    if(h<=0||h>1.93f)continue;
    float z=(i%2?-1:1)*(.14f+rand(i+7)*.88f);
    V x=s+d*(L*std::min(h,1.f)+28*std::max(h-1.f,0.f))+n*(z*R*std::min(1.37f,h)+2*sinf(w+i));
    float k=ease(h*4)*fade(i);
    flame(x,(d*(-1)+up*.26f).norm(),k*(15+rand(i)*12),k*(1.5f+rand(i+15)*2),w+i*2);
   }
  }else if(m==61){
   for(int i=0;i<11;i++){
    float z=w*.53f+i*.571f,f=ok?F:ease(r*2);
    float size=R*(1-.48f*A)*(.54f+.46f*U);
    V x=s+(g-s)*U+V{size*cosf(z),size*.41f*sinf(z)+8};
    front=sinf(z)>0;
    float h=f*(sinf(z)>0?.64f:1.f)*(.42f+.58f*U)*(10+rand(i+22)*13+6*sin(w*1.4f+i));
    flame(x,(up+V{-.48f*cosf(z),0}).norm(),h,3.85f*f,w*2+i);
   }
   front=1;
  }else{
   float v=ok?F:ease(r*2);
   V center=s+(g-s)*U;
   for(int i=0;i<13;i++){
    V axis=polar(i*2.4f+w*.16f+rand(i)*.45f);
    V x=center+axis*(ok?3+R*.47f*A:5)*v;
    flame(x,(axis+up*.79f).norm(),v*(ok?1.04f*b+.68f:.36f+.4f*U)*(9+rand(i)*12),v*(ok?5:3),i+2*w);
   }
   disc(center,v*(1-A)*(ok?7:3),8);
  }
  if(ok)for(int i=0;i<22;i++){
   V v=polar(2.4f*i+rand(i)*.51f);
   V x=g+v*(R*(.44f+.8f*rand(i+61))*(.27f+A))+up*(R*A*A*.73f);
   if(fade(i)>.29)cut(x,x-(v+up*A)*(3.4f*fade(i)),.69f*fade(i),i%3?5:8);
  }
  return;
 }
 if(m==74||m==93){
  auto rock=[&](V x,float rad,int j){
   if(rad<.75f)return;
   for(int y=-rad;y<=rad;y++)for(int l=-rad;l<=rad;l++){
    float u0=l/rad,v=y/rad;
    if(fabsf(u0)+.42f*fabsf(v)>.92f+.08f*rand(j)||fabsf(v)+.31f*fabsf(u0)>.97f)continue;
    int c=v<-.4f+u0*.21f?6:l<0?-u0+v*.34f<.59f?4:3:2;
    if(v>.57f||u0>.61f)c=1;
    dot(x+V{float(l),float(y)},c);
   }
  };
  if(m==93){
   for(int i=0;i<N+1;i++){
    float z=i*6.28f/(N+1)+.27f;
    V x=g+V{R*1.4f*cosf(z),9+R*.62f*sinf(z)};
    float k=(4.4f+rand(i)*4)*F;
    front=sinf(z)>0;
    for(int j=-k;j<k;j++)disc(x+V{float(j),0},k*.29f*sqrtf(sat(1-j*j/(k*k+.01f))),1);
    float fall=ok?4*bell(A*2+i*.042f):(1-U)*(32+28*rand(i+65));
    rock(x+up*(k*.78f+fall),k*ease(r*3),i);
   }
   front=1;
   if(ok)splash(g+V{0,9},22,16,2);
  }else{
   for(int i=0;i<16;i++){
    float h=U-i*.026f+A*1.72f;if(h<=0||h>=1)continue;
    V x=s+(g-s)*h+up*(bell(h)*(6+rand(i+24)*12))+n*((rand(i)-.5f)*bell(h)*12);
    float k=i%4==0?5.f:2.6f;
    cut(x,x-d*(k*2.6f),k*.71f,2);disc(x,k,3);disc(x+up*(k*.46f),k*.56f,5);
   }
   if(ok)splash(g,R,20,2,.56f);
  }
  return;
 }
 if(m==103||m==122){
  bool wave=m==103;
  for(int j=0;j<(wave?25:4);j++){
   float l=wave?(j-12.f)/12:(j-1.5f)*.19f;
   float h=U-fabsf(l)*.14f+A;
   if(h<0)continue;
   V x=s+d*(L*std::min(h,1.f)+R*std::max(0.f,h-1))+n*(l*R*1.15f*ease(r*2));
   float k=ease(r*4)*fade(j);
   if(wave){
    // The transverse displacement is on the floor. Free surface height is independent.
    V world=V{d.x,d.y*(224.f/94)}.norm();
    V lateral=V{-world.y,world.x*(94.f/224)};
    float width=l*R*1.15f*ease(r*2);
    x=x+(lateral-n)*width+V{0,9}+d*(2.4f*sinf(j*.57f+w)+rand(j)*3);
    front=l*lateral.y>-.11f && (fabsf(l)>.22f || d.y>.33f || A<.04f);
    float height=(5.7f+3.5f*sinf(j*.53f+w)+4.9f*rand(j))*k*(1-.35f*A);
    for(int i=0;i<12;i++)disc(x+up*(height*i/12)+d*(3*i*i/144.f),k*(3.65f-i*.13f),i<3?1:i<8?3:5);
    drop(x+up*height+d*3,up,2*k,4);
   }else{
    for(int i=0;i<33;i++){
     float here=h-i*.013f;
     if(here<0||here>1)continue;
     drop(s+d*(L*here)+n*(l*9+2*sinf(here*9-w+j)),d,(1-i/35.f)*k*2.3f,j+1);
    }
   }
  }
  front=1;
  if(ok)splash(g,wave?24:16,19,2,wave?.24f:.72f);
  return;
 }
 if(m==45||m==71||m==46||m==96){
  if(m==45){
   if(ok&&A<.32f)for(int i=0;i<6;i++){
    V v=polar(i*pi/3+w*.35f);
    V x=g+v*(10*(1-A*2));
    leaf(x,i*pi/3+w*.35f,(1-A/.32f)*4,w+i);
   }
   for(int i=0;i<14;i++){
    float v=ok?sat(A*1.76f-i*.042f):U;
    if(v<=0||v>=1)continue;
    V x=(ok?g:s)+(ok?s-g:g-s)*v+n*(bell(v)*sinf(i*2.4f+w*.31f)*R);
    float h=bell(v)*(ok?3.1f:1.3f);
    cut(x,x+d*(h*(ok?2.73f:-1)),h*.61f,4);
    disc(x,h,5);gem(x,h*1.49f,8);
   }
  }else if(m==71){
   for(int i=0;i<N+2;i++){
    float v=U-i*.05f+A*1.48f;if(v<0)continue;
    V x=s+d*(L*std::min(v,1.f)+std::max(0.f,v-1)*31)+n*(sinf(v*pi)*R*(i%2?-1:1)*(.4f+.65f*rand(i)));
    leaf(x,w+i*2.4f,5.6f*fade(i),i+w);
    if(fade(i)>.5f)gem(x-d*6,1.67f,8);
   }
  }else if(m==46){
   for(int j:{1,-1}){
    float v=ease(r*1.31f)*(1-.74f*a);
    V root=g+V{j*13.f,9};
    if(v>.12f&&F>.1)ribbon([&](float h){return root+V{-j*21*v*h,-sinf(h*pi)*6*v+4*sinf(h*5+j)*v};},2.7f*F,2,6);
    leaf(root+V{5.f*j,-4},-1.57f+.8f*j,6*v*F,w);
   }
   if(ok)for(int j=0;j<7;j++)leaf(g+V{cosf(2.4f*j)*A*20,7-16*b*rand(j)},j+w,3.62f*fade(j),w+j);
  }else if(!ok){
   V x=s+(g-s)*U+up*(17*bell(U));
   disc(x,7,1);disc(x+up,5.8f,4);disc(x+up*3,3,6);
   leaf(x+up*6,w,4.5,w);
  }else{
   for(int i=0;i<13;i++){
    V v=polar(i*2.4f);V x=g+v*(3+R*A*(.62f+.9f*rand(i)));
    if(A<.6f)cut(x,g+v*R*b,2*fade(i),3);
    leaf(x,i+w,(3+rand(i)*3)*fade(i),w*.53f+i);
   }
  }
  return;
 }
 if(m==20){
  for(int i=0;i<N;i++){
   V dir=i?V{cosf(i*2.4f)*69,sinf(i*2.4f)*29}*(.6f+.4f*rand(i)):g-s;
   float reach=ok?1:ease((q-.28f-rand(i)*.27f)/.45f);
   V last=s;
   for(int j=1;j<=10;j++){
    float v=j*.1f;
    V x=s+dir*(reach*v)+dir.norm().n()*(bell(v)*reach*11*(rand(i*18+j+int(t*24)*199)-.5));
    if(v>a&&reach>.02&&A<.56f+.4f*rand(i)){
     cut(last,x,1.48f*(1-A),4);cut(last,x,.72f*(1-A),8);
     if(j%4==0)cut(x,x+(dir.norm()+dir.norm().n()*(i%2?1:-1))*10*reach*(1-A),.72f,6);
    }
    last=x;
   }
  }
  if(ok)for(int i=0;i<8;i++){
   V v=polar(i*.7854f);V x=g+v*(3+A*19);
   V y=x+v*4+v.n()*(rand(i+int(t*23))-.5f)*5;
   if(fade(i)>.19f){
    cut(x,y,1.5f*fade(i),5);cut(x,y,.64f*fade(i),9);cut(y,y+v*(5*fade(i)),fade(i),8);
   }
  }
  return;
 }
}
