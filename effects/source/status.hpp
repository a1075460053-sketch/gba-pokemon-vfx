// Host clocks: q approaches event, z counts recovery, k tapers both geometry and stroke.
{
 const float z=ok?sat(age/life):0.f,k=ok?1-a:ease(q);const V right{1,0};
 auto shine=[&](V x,float r){
  if(r<.6f)return;
  for(int j:{-1,1}){cut(x,x+up*(j*r),r*.19,7);cut(x,x+right*(j*r*.74),r*.16,6);}
  disc(x,.35*r,9);
 };
 auto curve=[&](V A,V B,V C,float wid,int base,int core){
  if(wid>.18f)ribbon([&](float h){return A*((1-h)*(1-h))+B*(2*h*(1-h))+C*(h*h);},wid,base,core,.04);
 };
 if(m==21){
  for(int j:{-1,1})for(int i=-1;i<=1;i++){
   V x=s+V{j*(7+13*k),j*2.f+i*5.f},dir=right*(ok?-j:j);
   curve(x-dir*(12*k),x+up*1.5f,x+dir*(4*k),k*(i?1.f:1.5f),i?10:2,7);
  }return;
 }
 if(m==19){
  V x=s+d*8+up*5;
  if(k>.08f){
   for(int j:{-1,1})curve(x-right*(8*k),x+up*(j*6*k),x+right*(8*k),1.38*k,2,6);
   disc(x,k*2.4,2);shine(x,6.7*k);cut(x-right*12*k,x+right*12*k,.65*k,8);
  }return;
 }
 if(m==29){
  for(int i=0;i<3;i++){
   float f=ok?1-ease((z-i*.07f)/.76f):ease(q*1.5f-i*.22f);if(f<.09)continue;
   V c=s+up*(i*5-9+4*a)+right*(ok?2.4f*sinf(19*z)*f:0.f);
   for(int j:{-1,1}){
    V edge=c+V{j*R,-6.f}*f;
    cut(edge,c,1.8*f,1);cut(edge+up,c+up,1.55*f,i==2?6:4);
    if(i==2)shine(edge,3.6*f);
   }
  }return;
 }
 if(m==138||m==62){
  // Amber shell grows from the feet, steel plates lock in separate rows.
  float f=ok?1-ease((z-.18f)/.75f):ease(q*1.6f);if(f<.04)return;
  float slide=ok?.54f+z*.68f:q*.54f;
  for(int y=-13;y<=10;y++)for(int x=-12;x<=12;x++){
   float X=x/(11.8f*f),Y=(y+1)/(12.f*f),r=X*X+Y*Y;if(r>1)continue;
   float light=fabsf((x+y*.43f)*.038f+.50f-slide);V v=s+V{float(x),float(y)};
   if(m==138){
    if(Y<1-2*f)continue;
    if(r>.86f)dot(v,2);else if(r>.6f)dot(v,X+Y<0?6:11);else if(r>.28f)dot(v,10);
    if(light<.057f*f)dot(v,light<.023f*f?8:5);
   }else{
    int row=(y+13+abs(x)/3)/6;if(!ok&&q*6<row)continue;
    int band=(y+13+abs(x)/3)%6;
    if(r>.84f)dot(v,1);else if(band==0)dot(v,11);else if(band==1)dot(v,X<0?5:3);else if(r>.42f)dot(v,10);
    if(light<.113f*f&&band>0)dot(v,light<.06f*f?8:6);
   }
  }
  if(ok)shine(s+V{6,-7},5*bell(sat(z*1.34f)));return;
 }
 if(m==48){
  for(int i=0;i<3;i++)for(int j:{-1,1}){
   float f=ok?1-ease((z-i*.055f)/.82f):ease((q-i*.17f)*1.85f);
   if(f<.06f)continue;front=i==0;
   V l=s+V{j*4.f,8.f-i*6.f-5*a},r=l+V{j*(13.f-i*3.f),-7.f-i*3.f}*f;
   V mid=(l+r)*.5f+up*7*f;
   curve(l,mid,r,3.8*f,i?1:2,5);curve(l,mid+up,r,1.1*f,5,7);
   if(ok)shine(r+up*7*a,3*b*f);
  }return;
 }
 if(m==113){
  V sun=s+up*(25-16*a);float f=ok?1-ease(z*1.45f):ease(2.4f*q);
  disc(sun,5.1*f,4);disc(sun,3.6*f,7);shine(sun,4*f);
  for(int i=0;i<8;i++){
   V v=polar(i*pi*.25f+w*.1f);if(f>.1)cut(sun+v*7*f,sun+v*10*f,f,6);
   float h=ok?.58f+a*.42f:ease(q)*.58f;
   shine(s+V{(i-3.5f)*5.f*(1-h),-37.f+26*h+cosf(i*2+w*.4f)*2.5f},k*(i%2?3:4));
  }return;
 }
 if(m==112){
  for(int i=0;i<3;i++){
   float theta=i*2*pi/3+.28f+q*3+a*1.8f;
   float f=ok?1-ease((z-.08f*i)/.75f):ease((q-.06f*i)*1.9f);if(f<.085f)continue;
   front=sinf(theta)>0;
   V h=s+V{(R+2)*cosf(theta),7*sinf(theta)+10-7*q-10*a};
   V blade=V{.39f*cosf(theta),-1.f}.norm()*f,cross=blade.n();
   for(int j:{-1,1})cut(h+cross*(j*1.4f),h+blade*18,2.55f*f,1);
   cut(h,h+blade*17,2.12f*f,5);cut(h+cross,h+blade*17,1.12f*f,8);
   cut(h-cross*5,h+cross*5,1.94f*f,3);cut(h-cross*4,h+cross*4,1.1f*f,7);
   cut(h,h-blade*5,1.8f*f,2);disc(h-blade*5,1.1f*f,6);
   shine(h+blade*16,3.8f*f*bell(sat((q+z-.61f-i*.12f)*2)));
  }return;
 }
 if(m==75||m==90){
  for(int i=0;i<(m==75?2:3);i++){
   float f=ok?1-ease((z-.12f*i)/.70f):ease((q-.22f*i)*2.2f);if(f<.12f)continue;
   if(m==90){
    V l=s+V{7.f+i*5.f+sinf(w*.44f+i)*2,-10.f-i*6.f-10*a};
    V dx=right*((3.1f+i*1.7f)*f),dy=up*((2.8f+i*1.6f)*f);
    for(int j:{1,0}){
     V x=l+V{float(j),float(j)};int c=j?2:8;
     cut(x+dy,x+dx+dy,f,c);cut(x+dx+dy,x,f,c);cut(x,x+dx,f,c);
    }
   }else{
    V x=s+V{(i?8.f:-8.f)+sinf(w*.36f+i),-14.f-7*a-i*5.f};
    float hook=ok?1-ease((z-.08f*i)/.58f):f;
    if(hook>.08f){
     V c=x+up*(4*hook);
     arc(c,4*hook,3.6f*hook,pi*.98f,4.42f*hook,1.9f*hook,2);
     curve(c+V{2.5f,2}*hook,c+V{-.8f,3}*hook,x-up*hook,1.7f*hook,2,7);
    }
    disc(x-up*3,1.5*f,5);dot(x-up*3,8);
   }
  }return;
 }
 if(m==86||m==108){
  if(!ok){
   if(m==108)shine(s+up*(10+15*k),7*k);
   else for(int i=0;i<5;i++)disc(s+V{(i-2)*4.f,-11-8*k-sinf(i*.8f)*4},(3+i%3)*k,11);
   return;
  }
  if(m==86){
   for(int i=0;i<N+15;i++){
    float depth=rand(35+i),speed=270+depth*180;
    float delta=fmodf(age*speed+rand(220+i)*228,234)-176;
    V last={rand(i+100)*364-12,49+depth*109},v=last+V{-.24f,1}*delta;
    if(delta<0&&b>.08){
     cut(v,v+V{.24f,-1}*((8+depth*10)*b),.76f*b,depth>.45f?7:11);disc(v,1.1*b,8);
    }else if(delta>=0&&delta<54){
     float h=delta/54;
     arc(last,(2+6*h)*b,(1+2*h)*b,pi*h,6.1f*(1-h),.88f*(1-h)*b,4);
    }
   }
  }else for(int i=0;i<10;i++){
   V base={(i+.75f)*35+rand(50+i)*24-9*a,0};
   float f=bell(sat((z-.09f*rand(i))*1.14f));if(f<.06f)continue;
   V end=base+V{-66,174}*(.72f+rand(i)*.36f);
   cut(base,end*f+base*(1-f),(7+rand(i+42)*14)*f,10);
   if(i%3==1)cut(base+right*9,base+(end-base)*f+right*8,2.8*f,11);
   for(int j=0;j<3;j++)shine(base+(end-base)*(rand(i*3+j+80)*.8f+.1f)+up*(a*12),f*(2.3f+2*sinf(i*2+j*7+w)));
  }return;
 }
 if(m==50||m==73||m==104){
  for(int i=0;i<N;i++){
   float f=ok?1-ease((z-rand(i)*.25f)/.71f):ease(q*(1.5f+rand(i)));
   if(f<.05)continue;
   float h=(rand(i+38)*2-1);
   front=i%3!=0;
   if(m==104){
    float reach=ok?1:ease((q-rand(i)*.31f)*1.49f);
    V x=s+(g-s)*reach+V{h*(11+13*a),rand(i+63)*12-6-12*a}*reach+polar(i+w*.37f)*3;
    float r=(4+rand(i+1)*6)*f;
    disc(x,r,11);disc(x+up*(.27f*r),r*.78,10);
    arc(x,r,r,-3+z,1.84f*f,.64*f,3);
   }else{
    V center=s+V{h*(R*(m==50?1.8f:1.18f)+16*a)*ease(q*1.36f),9-12*rand(i+89)-a*(m==50?3:13)-(m==73?(1-h*h)*8:0)};
    float width=(9+13*rand(i+61))*f;
    V lhs=center-right*width,rhs=center+right*width;
    V mid=center+up*(5*sinf(i+w*.34f)*f);
    for(int j=0;j<20;j++){
     float h0=j/19.f;
     V x=lhs*((1-h0)*(1-h0))+mid*(2*h0*(1-h0))+rhs*(h0*h0);
     disc(x,(m==50?6:3.9)*f*bell(h0),i%3?10:11);
    }
    if(i%3==0)curve(lhs,mid+up*(m==73?6:4),rhs,1.38*f,m==73?4:1,m==73?7:3);
   }
  }return;
 }
 if(m==81||m==101||m==121){
  for(int i=0;i<N;i++){
   float h=ok?1:ease((q-rand(i+31)*.34f)*1.53f);
   float f=ok?1-ease((z-rand(i)*.26f)/.68f):ease(h*3);
   if(f<.06f)continue;
   V x=s+(g-s)*h+V{(rand(i+66)-.5f)*R*1.45f,(rand(234+i)-.5f)*R}*h;
   if(m==121){
    x=x+up*(a*11+bell(h)*7)+polar(i+w*.46f)*2;
    float radius=(1.6f+rand(i+98)*3.8f)*f;
    if(f>.56)bead(x,radius,1+i%3);else for(int j=0;j<4;j++)disc(x+polar(j*1.57f+i)*(6*(1-f)),1.7*f,5+j%2);
   }else if(m==81){
    x=x+up*(14*bell(h)-a*13)+polar(i*4+w*.56f)*2;
    disc(x,1.78*f,1);disc(x+up,1.43*f,i%2?4:6);
   }else{
    x=x+up*(10*bell(h)+a*6)+polar(w*.38f+i)*4;
    if(i%6)disc(x,f*(.86f+rand(i)),i%3?5:8);else shine(x,2.4*f);
   }
  }return;
 }
 if(m==56||m==135){
  if(!ok){
   for(int i=0;i<(m==56?4:2);i++){
    float h=ease((q-i*.106f)/(1-i*.106f));if(h<.012)continue;
    float radius=(.46f+.5f*bell(h*.78f))*R*ease(h*5);
    V x=s+(g-s)*h;
    if(m==56){
     ribbon([&](float r){return x+(n*cosf(w+r*8)+d*(.44f*sinf(w+r*8)))*radius*(1-.72f*r);},1.35,3,8);
    }else for(int j:{-1,1})curve(x+n*radius,x+d*radius*.65f*j,x-n*radius,1.88,2,8);
   }
  }else if(m==56){
   for(int i=0;i<3;i++){
    float f=1-ease((z-.15f*i)/.64f);if(f<.035f)continue;
    float theta=i*2.094f+w*.65f;
    V c=g+up*(i*3+a*10);
    arc(c,(R+3*a)*(.68f+f*.32f),5*f,theta,4.33f*f,1.75f*f,3+i,-.22f);
    shine(c+polar(theta)*(R*.7f),2.7f*f);
   }
  }else{
   for(int j:{-1,1}){
    V v=g+up*(4*b);
    arc(v,15*k,10*k,w+.7f+j*pi*.5f,2.4f*k,2*k,3,-.54f);
    shine(v+polar(w+j*pi*.5f)*9*k,4.f*k);
   }
  }return;
 }
 if(m==84){
  // Converge two pressure fronts; release refracted facets radially.
  float f=ok?1-ease(z*1.28f):ease(q*2.7f);
  for(int j:{-1,1}){
   V x=s+(g-s)*u+n*(j*(24*bell(q*.9f)*f+4*b));
   if(f>.05f)for(int i=0;i<3;i++){
    V c=x+n*(j*i*3.f*f);
    curve(c-d*(16*f),c+n*(j*13.f*f),c+d*(16*f),f*(2.7f-i*.73f),i+1,i==0?8:5);
   }
  }
  if(ok)for(int i=0;i<9;i++){
   V dir=polar(2*pi*i/9+.48f),v=g+dir*((1-k*k)*(14+rand(i)*10));
   curve(v-dir*(5*k),v+dir.n()*2*k,v+dir*(4*k),2.3*k,3,8);
  }
  if(ok)shine(g,9*sat(1-z*3));return;
 }
 if(m==107){
  if(!ok){
   float fly=ease((q-.53f)/.47f);V h=s+(g-s)*fly;
   for(int i=0;i<6;i++){
    float angle=i*pi/3+w*.74f;front=sinf(angle)>0;
    V v=s+V{cosf(angle),.56f*sinf(angle)}*((1-ease(q*1.7f))*18+5);
    v=v+(h-v)*fly-n*(cosf(i*1.4f)*bell(fly)*6)-d*(bell(fly)*i*3);
    disc(v,3.3*ease(q*4),2);shine(v,3.5f*ease(q*4));
   }
   front=1;bead(h,7*ease(q*1.9f));
   if(fly>.05)for(int j:{-1,1})curve(h+n*j*6,h+n*j*11-d*8,h-d*(21*fly),2.2,2,8);
  }else{
   shine(g,10*k*k);
   for(int i=0;i<6;i++){
    V v=polar(i*pi/3+a*1.2f);V x=g+v*(5+13*b);
    shine(x,4.3f*k);curve(x,x+v.n()*11*b,x+v.n()*9*b-v*6*b,1.75f*k,3,7);
   }
  }return;
 }
 if(m==110){
  if(!ok){
   V x=p+up*(13*bell(u));float f=ease(3*q);
   if(f>.09f){
    for(int j:{-1,1}){
     V l=x+V{j*2.8f,-2.5f}*f;
     disc(l,3.73f*f,2);cut(l,x-up*6*f,3.5*f,2);
     disc(l,2.91f*f,5);cut(l,x-up*5*f,2.76*f,5);
    }
    dot(x+V{-4,-4}*f,9);dot(x+V{-3,-5}*f,8);dot(x+V{4,-4}*f,8);
    for(int i=1;i<4;i++)shine(x-d*5*i+up*sinf(i+w)*3,2.3f*bell(u));
   }
  }else for(int i=0;i<7;i++){
   float f=1-ease((z-rand(i)*.27f)/.7f);
   shine(g+polar(2*pi*i/7+w*.1f)*((1-k*k)*R)+up*10*a,f*(2+2*rand(i+9)));
  }return;
 }
 if(m==18||m==65){
  if(!ok){
   V c=s+(g-s)*u;
   if(m==65){
    for(int i=0;i<5;i++){
     float h=w*.67f+i*2*pi/5;
     V x=c+V{cosf(h),.78f*sinf(h)}*(19*bell(q));
     front=sinf(h)>0;
     if(q>.12)star(x,(3+rand(i)*4)*bell(q),h*.4f,5);
    }
   }else{
    for(int i=-2;i<=2;i++){
     float h=ease((q-.09f*abs(i))/(1-.09f*abs(i)));
     V x=s+(g-s)*h+n*(i*bell(h)*9);
     shine(x,(i==0?8.f:4.f)*bell(h));disc(x+up*(bell(h)*7),1.4f*bell(h),6);
    }
   }
  }else{
   for(int i=0;i<10;i++){
    float f=bell(sat((z-i*.041f)/.56f)),theta=i*2.4f+a*.32f;
    V x=g+polar(theta)*((1-k*k)*(10+rand(i)*16));
    if(m==65&&i%2==1){if(f>.21f)star(x,f*5,theta,5);}
    else shine(x,(3+rand(i+25)*5)*f);
   }
   shine(g,10*sat(1-z*3));
   if(m==18&&z<.42f)for(int i:{-1,1})cut(g,g+right*i*(24*(1-z*2.38f)),1.6*(1-z*2.38f),7);
  }return;
 }
}

