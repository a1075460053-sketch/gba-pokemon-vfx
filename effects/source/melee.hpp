// Independent 320x180 contact layer, included in Ink::draw.
// Source, screen-space strike axis and contact lock are provided by the player.
// No projectiles or gameplay events originate here.
{
 const float f=sat(age/life), e=1-(1-f)*(1-f), h=ease((q-.28f)/.72f);
 const float side=d.x<0?-1.f:1.f;
 const bool contact=m==2||m==3||m==9||m==31||m==28||m==91||m==5||m==40||m==106||m==129;
 const V across=n*side, horizontal={1,0}, pivot=contact?g:g-d*std::min(4.f,.22f*L);
 auto streak=[&](V x,V y,float width,int c=2){
  if(width<.25f)return;
  cut(x,y,width,c);cut(x+(y-x)*.06f,x+(y-x)*.89f,width*.59f,6);
  if(width>.94f)cut(x+(y-x)*.12f,x+(y-x)*.66f,width*.27f,8);
 };
 // Feathered curl. Never keep a full line at zero thickness.
 auto curl=[&](V x,V y,V bow,float width,int c=2,int light=8){
  if(width<.28f)return;
  ribbon([&](float v){return x+(y-x)*v+bow*(4*v*(1-v));},width,c,light);
 };
 auto flash=[&](V x,V axis,float power){
  float k=(1-ease(f/.32f))*power;if(k<.06f)return;
  for(int j:{-1,1})streak(x,x+(axis.n()*(j*9.f)+axis*(j>0?3.f:-1.f))*k,2.35f*k);
  disc(x,3.2f*k,8);disc(x,1.9f*k,9);
 };
 auto chips=[&](V x,V axis,int count,float span,float lift,bool gravel=false){
  for(int i=0;i<count;i++){
   float k=f/(.52f+.47f*rand(137+i));if(k>=1)continue;
   V dir=(axis*(.27f+.8f*rand(32+i))+axis.n()*((rand(i)-.5f)*2.3f)).norm();
   if(i%6==4)dir=dir*(-1);
   V y=x+dir*((.45f+.61f*rand(44+i))*span*(1-(1-k)*(1-k)))+up*(lift*k*(1-1.4f*k));
   float r=(.8f+1.4f*rand(56+i))*(1-k);
   if(gravel){disc(y,r,2);disc(y+up*.54f,r*.71f,5);}
   else if(r>.34f)cut(y,y+dir*(r*3.4f),r*.58f,i%3?6:8);
  }
 };
 auto waterburst=[&](V x,float scale){
  float k=1-f;
  for(int j:{-1,1})for(int i=0;i<3;i++){
   float t0=sat(f*(1+.24f*i)),m0=scale*(.97f-i*.18f);
   V dir=d*(.34f+.44f*i)+n*(j*(1-.16f*i));
   V tip=x+dir*((5+16*e)*m0)+up*((5*b-11*f*f)*m0);
   V base=x+(tip-x)*ease(t0*1.67f);
   curl(base,tip,up*(4*m0*(1-t0))+d*(j*1.7f*k),3.35f*(1-t0)*m0);
   if(k>.18f)bead(tip+dir*(3*e),2.2f*k,3);
  }
  chips(x,d,13,scale*19,14);flash(x,d,.64f);
 };
 auto flame=[&](V root,V axis,float len,float width,int key){
  if(width<.37f)return;
  float sw=sinf(w*1.4f+key*1.83f);
  V tip=root+axis*len+axis.n()*(width*sw);
  for(int layer=0;layer<3;layer++)for(int j=0;j<=13;j++){
   float z=j/13.f, v=z*(1-.23f*layer);
   V y=root+(tip-root)*v+axis.n()*(width*sinf(v*7+key*2+w)*bell(v)*.7f);
   disc(y,width*(1-z*z)*(.75f+.21f*bell(z*1.6f))*(1-.32f*layer),layer==0?2:layer==1?5:7);
  }
 };
 auto burn=[&](V x,float scale){
  for(int i=0;i<9;i++){
   float k=f/(.55f+.4f*rand(50+i));if(k>1)continue;
   float j=(i-4)*.25f;
   V y=x+horizontal*(j*(4+10*e)*scale)+up*((e*6-2+3*sinf(i*4))*scale);
   flame(y,(up+horizontal*(.48f*j)).norm(),(6+10*bell(k))*(1-.48f*fabsf(j))*scale,(1-k)*4*scale,i);
  }
  chips(x,up,12,scale*22,7);flash(x,d,.66f);
 };
 auto arcBolt=[&](V x,V y,float width,int key){
  if(width<.26f)return;
  V start=x;
  for(int j=1;j<=5;j++){
   V to=x+(y-x)*(.2f*j);
   if(j<5)to=to+(y-x).norm().n()*((rand(70+key*17+j+int(24*t)*100)-.5f)*5*width);
   cut(start,to,1.16f*width,3);cut(start,to,.42f*width,8);start=to;
  }
 };
 auto spark=[&](V x,float power){
  for(int i=0;i<7;i++){
   V v=polar(i*.898f+rand(i)*.26f);
   float k=f/(.45f+.5f*rand(i+22));
   if(k<1)arcBolt(x+v*(e*e*15*power),x+v*((6+10*e)*power),1-k,i);
  }
  flash(x,d,.75f);chips(x,d,7,14*power,3);
 };
 switch(m){
 case 2: case 3: case 9: case 31: case 28: case 91: {
  // Shoulder drive, double recoil, press, bracing charge, shove, rising blow.
  bool press=m==9, heavy=m==3;
  V axis=press?up*(-1):m==91?(d+up*(1.15f-.95f*fabsf(d.y))+d.n()*(.32f*fabsf(d.y))).norm():d;
  if(!ok){
   float k=ease((q-(m==31?.58f:.2f))/.55f);
   if(m==31)for(int j:{-1,1}){
    float r=15-7*h;
    curl(s+across*(r*j)-d*7,s+across*(r*j)+d*6,across*(j*3.f),1.8f*bell(q),3);
   }
   if(press){
    V center=s+up*(17*bell(q));front=0;
    for(int i=-3;i<=3;i++){
     V x=center+horizontal*(i*3.6f)+up*(4*rand(i+4));
     streak(x,x+up*(k*(11+rand(i+4)*17)),k*(1.5f-.18f*abs(i)));
    }
    front=1;
    curl(center-horizontal*10,center+horizontal*10,up*(-4),1.7f*k);
   }else{
    V center=s+(m==28?up*(-5):m==91?up*(6*h-5):V{0,0});
    front=0;
    for(int i=0;i<(heavy?11:m==28?4:6);i++){
     V x=center+n*((rand(i)-.5f)*(m==28?8:21))-d*(rand(87+i)*7);
     float travel=k*(.38f+rand(i+27)*.82f)*R;
     streak(x,x-d*travel+up*(m==91?-6.f*k:m==28?2.f*k:0.f),k*(i%3?.9f:1.6f));
    }
    front=1;
    for(int j:{-1,1})curl(center-axis*(heavy?12:6)+axis.n()*(j*(heavy?11:8)),center+axis*9,axis*(5*k)+axis.n()*(j*2.f),k*(heavy?2.9f:1.45f));
   }
  }else{
   V x=pivot+up*(press?-8:m==28?-4:0);
   float r=R*(m==28?.76f:1.f);
   if(press||m==28||heavy){
    V foot=g-up*8;
    for(int j:{-1,1}){
     float l=(press?24:heavy?18:11)*e;
     V edge=foot+horizontal*(j*l);
     curl(edge-horizontal*(j*12*(1-f)),edge+horizontal*(j*6*(1-f)),up*(3*b),2.2f*(1-f),3);
     for(int i=0;i<4;i++){
      float v=f/(.53f+.11f*i); if(v>=1)continue;
      V y=edge+horizontal*(j*(2*i-4))+up*(bell(v)*(3+rand(i)*6)-1);
      float rad=(1-v)*(2.5f+i*.7f);
      disc(y,rad,2);disc(y+up*.8f,rad*.85f,4);disc(y+up*1.3f,rad*.53f,6);
     }
    }
   }
   for(int j:{-1,1}){
    V v=press?horizontal*j:axis.n()*j;
    V end=x+v*(r*(.5f+e*.75f))+axis*(r*.49f*e);
    curl(x+(end-x)*ease(f*1.8f),end,axis*(r*.22f*(1-f)),(heavy?3:2)*(1-e),3);
   }
   if(!press)chips(x,axis,heavy?16:9,r*1.34f,m==91?10:3);
   if(heavy)chips(x,d*(-1),8,22,8);
   if(m==31||m==91)streak(x,x+axis*(24*(1-e)),2.7f*(1-e));
   flash(x,axis,heavy?1.45f:press?.91f:1.f);
  }
  return;}
 case 5:case 40:case 106:case 129:{
  if(!ok){
   front=0;
   for(int j:{-1,1})for(int i=0;i<3;i++){
    V x=s+n*(j*(5+2*i)*h)+d*(6-i*2);
    V y=x-d*((11+rand(7+i)*R)*h);
    if(m==5)curl(x,y,n*(j*3*h),h*(3.5f-i*.7f));
    if(m==40)flame(x,(d*(-1)+up*(i*.25f)).norm(),(13+rand(9+i)*13)*h,h*(4.7f-.65f*i),i+j+2);
    if(m==129)arcBolt(x,y,h*1.1f,3+i+j);
   }
   front=1;
   if(m==5||m==40)for(int j:{-1,1})
    curl(s+n*(j*9.f)-d*4,s+d*10,n*(j*4.f)+d*4,h*2.5f,3);
   else for(int i=0;i<6;i++){
    float z=i*pi/3+w*.63f;
    arcBolt(s+polar(z)*(9*h),s+polar(z+1.05f)*((m==129?14:10)*h),h*(m==129?1.15f:.72f),i);
   }
  }else if(m==5)waterburst(pivot,1.04);
  else if(m==40)burn(pivot,1.02);
  else spark(pivot,m==106?.76f:1.42f);
  return;}
 case 6:case 63:{
  // Tail base stays on the caster. Tip takes a swept arc to the strike in the local d,n frame.
  V root=s-d*4;
  float span=std::min((g-root).len(),m==63?20.f:25.f);
  float sweep=ease((q-.30f)/.70f);
  auto tip=[&](float t0){
   float angle=-side*(2.42f*(1-ease((t0-.30f)/.70f))-.93f*ease(f*2.6f));
   V dir=d*cosf(angle)+n*sinf(angle);
   return root+dir*(7+(span-7)*ease(t0*1.3f));
  };
  if(f<.48f){
   float k=ease(q*4)*(1-ease(f/.48f));V end=tip(q);
   V bend=across*((m==6?5:2)*sinf(q*pi));
   curl(root,end,bend,(m==6?3.65f:2.85f)*k);
   if(m==63)streak(root+(end-root)*.41f,end,3.3f*k,1);
   for(int i=0;i<(m==6?3:1);i++){
    float reach=.19f+i*.061f;
    V old=tip(std::max(.0f,q-reach));
    V x=old+(root-old)*(.08f*i);
    V y=end+(root-end)*(.12f*i);
    curl(x,y,(x+y-root*2)*(.09f+.04f*i),k*sweep*(m==6?2.7f:1.52f),3);
    if(m==6&&sweep>.3f)bead(x-across*(i*1.5f),k*(2-.26f*i));
   }
  }
  if(ok){
   if(m==6)waterburst(g,.82f);
   else{
    V v=(across+d*.32f).norm();
    streak(g+v*(17*e),g+v*(19+4*f),3*(1-e));
    chips(g,v,11,18,7);flash(g,v,1);
   }
  }
  return;}
 case 95:case 100:case 72:case 32:case 33:case 39:case 43:
 case 134:case 70:case 132:case 10:{
  bool claw=m==95||m==72, cross=m==132, flail=m==39;
  constexpr float claw_hit_scale=1.60f; // Shared reviewed hit emphasis; flight stroke unchanged.
  float wind=ease((q-.18f)/.57f);
  if(!ok&&q>.1f){
   if(m==33||m==43||m==134||flail){
    V start=m==43?g:s;
    V finish=m==43?s:g;
    curl(start,start+(finish-start)*wind,across*(m==134?-12:7),2.6f*bell(wind),3);
   }
   if(m==10||m==100)streak(s+up*5,s+up*(6+14*wind)-d*(6-5*wind),2.9f*bell(wind));
  }
  int count=claw?3:flail||cross?2:1;
  for(int i=0;i<count;i++){
   float dir=(m==33||m==134||((cross||flail)&&i))?-1.f:1.f;
   V axis=(d*(m==10?.22f:m==32?1.8f:1.f)+across*(dir*(m==10?1.6f:m==134?.52f:.98f))).norm();
   float offset=claw?(i-1)*3.8f:0;
   float h0=sat((q-.55f-(claw?.045f*i:0))/.44f);
   float k=ok?1-ease(f*(m==32?3.4f:flail?2.1f:1.63f)):ease(h0);
   if(k<.09f)continue;
   float length=(m==32?9:claw?10:m==33?11:R)*k*(claw&&ok?claw_hit_scale:1.f);
   V x=(m==32?pivot:g)+axis.n()*offset;
   if(!ok)x=x-d*((1-k)*std::min(17.f,L));
   if(flail){
    float rhythm=sat((t-.32f*H-i*.17f*H)/(.76f*H));
    float reach=ok?(1-ease(f*(i==0?3.8f:2.05f))):bell(rhythm*.83f);
    x=x+across*((i==0?1:-1)*2.2f)+axis*(6*(rhythm-.6f));
    for(int j:{-1,1}){
     V y=x+axis.n()*(j*1.5f);
     curl(y-axis*(9*reach),y+axis*(9*reach),axis.n()*(reach*3.5f),1.7f*reach,3);
    }
    continue;
   }
   float shift=ok?e*(m==100?12:8):-(1-k)*7;
   V left=x+axis*(shift-length),right=x+axis*(length+shift);
   curl(left,right,axis.n()*((cross?1:3)*dir*k),(m==10?3.8f:claw?1.8f:m==100?3.4f:2.5f)*k,m==72?1:2);
   if(m==72||m==100||(claw&&ok))streak(left+axis.n()*1.5f,right,1.2f*k,4);
   if(m==70)for(int j:{-1,1})curl(left,right+axis.n()*(j*8.f*k),axis.n()*(j*4.f*k),1.7f*k,3);
   if(m==43)curl(right,s,across*(-8*k),1.7f*k,4);
  }
  if(ok){
   if(m==70)waterburst(pivot,.81f);
   else if(m==10){
    for(int j:{-1,1})for(int i=0;i<4;i++){
     V x=pivot+d*(j*(4+12*e)+i)+across*(3*i-5+f*f*10);
     streak(x,x+across*(j*(1+rand(i)*4)*(1-f)),(1-f)*(1.6f+rand(i)),1);
    }
   }else if(m==134)curl(s,pivot+d*(23*e),across*(9*b),1.6f*(1-e));
   if(m==32)gem(pivot,3*(1-e),7);
   else{chips(pivot,d,claw?10:10,claw?32.f:15.f,6.f*(claw?claw_hit_scale:1.f));flash(pivot,d,((claw||m==33)?.48f:.84f)*(claw?claw_hit_scale:1.f));}
  }
  return;}
 case 87: case 49:{
  bool metal=m==49;
  float k=ok?1-ease(f*1.37f):ease(q*3);
  for(int i=0;i<(metal?6:4);i++){
   float theta=t*(metal?25:18)+i*2.4f;
   front=sinf(theta)>0;
   V x=s+up*(metal?0:i*4-6);
   float r=(metal?15:13)*(.7f+.3f*k);
   if(k>.07f){
    float tilt=metal?-.56f:.09f;
    V along=polar(tilt);
    auto point=[&](float j){return x+along*(r*cosf(j))+along.n()*(r*.36f*sinf(j));};
    ribbon([&](float v){return point(theta+v*k*2.45f);},k*(metal?2.6f:1.5f),2,8);
    if(metal)streak(point(theta),point(theta)-along.n()*(4*k),2.2f*k);
   }
  }
  front=1;
  if(ok){
   for(int j:{-1,1})chips(pivot,n*j,metal?8:5,metal?19:14,5);
   flash(pivot,d,.86f);
  }
  return;}
 case 36:case 25:case 80:{
  float extend=ease((q-.4f)/.6f),k=ease(q*3)*(1-ease(f*2.6f));
  V knuckle=s+d*6+(pivot-s-d*6)*extend-d*(5*e)+up*(4*bell(extend));
  if(k>.07f){
   for(int i=-1;i<=2;i++){
    V x=knuckle+n*((i-.5f)*3.5f*k)-d*(.7f*fabsf(i-.5f));
    V y=x-d*((m==36?12:8)*k);
    if(m==36)flame(x,(d*(-1)+up*(.5f+.2f*i)).norm(),(7+7*extend)*k,(2+2*extend)*k,i+1);
    else streak(x,y,k*2.6f);
    bead(x,2.68f*k,2);
    if(m==80)streak(x,x+d*(7*k),1.53f*k,4);
   }
   bead(knuckle-d*(5*k)+across*(3*k),3.2f*k,2);
  }
  if(ok){
   if(m==36)burn(pivot,1.0f);
   if(m==25)for(int i=0;i<7;i++){
    float l=sat((f-i*.045f)/.68f);
    V x=g+(s-g)*ease(l)+up*((i%2?-1:1)*bell(l)*(6+i));
    gem(x,bell(l)*3.4f,7);
   }
   if(m==80)for(int i=0;i<8;i++){
    V x=g+polar(i*.79f)*(13*e)+up*(4*b-6*f*f);
    bead(x,(1-f)*(1+rand(i)*2.2f),2);
   }
   flash(pivot,d,.7f);chips(pivot,d,7,14,4);
  }
  return;}
 case 7: case 17: case 13: case 38: case 54: case 109:
 case 35: case 117: case 58: case 64: case 79: case 85:{
  // Two jaw hinges pivot independently. Incisors, paired mandibles, canines.
  bool shear=m==13||m==38, incisor=m==54||m==109, crush=m==17;
  float spread=1-ease((q-.59f)/.41f);
  float snap=m==64?.58f:crush?.28f:.12f;
  float recoil=ease((f-snap)/(1-snap));
  float k=ease((q-.15f)/.31f)*(1-ease(recoil*1.8f));
  V middle=pivot+d*(e*(m==64?8:5));
  V jawAxis=shear?d:across;
  if(!shear&&fabsf(d.y)>.55f)jawAxis=(up*(-1)+across*.44f).norm();
  if(crush)jawAxis=(jawAxis+d*.53f).norm();
  V tangent=jawAxis.n();
  if(k>.065f)for(int j:{-1,1}){
   // The rear hinge passes behind the victim. Only the instant of closure crosses the foreground.
   if(crush)front=(j==1 || (ok&&f<.052f));
   float gap=spread*(crush?9:6)+recoil*(incisor?14:6);
   V y=middle+jawAxis*(j*(gap+1.25f));
   if(shear){
    float size=m==38?12:8;
    V tip=y+tangent*(size*k),joint=y-tangent*(size*k);
    V bow=jawAxis*(j*size*.75f*k);
    curl(joint,tip,bow,3*k,1,7);
    for(int i=-1;i<=1;i++){
     V x=y+bow*.83f+tangent*(i*4*k);
     streak(x,x-jawAxis*(j*k*(i==0?5:3)),1.6f*k,3);
    }
   }else if(incisor){
    // offset in anger variant so the front teeth close like shears
    float len=m==109?8:6;
    y=y+tangent*(m==109?j*(1+spread*4):0);
    for(int l:{-1,1}){
     V x=y+tangent*(l*2.75f*k);
     V end=x+jawAxis*(j*len*k);
     for(int c=0;c<2;c++)for(int i=0;i<=9;i++){
      float v=i/9.f;
      disc(x+(end-x)*v,(2.75f-v*.45f)*k-c*.82f,c?6:1);
     }
     cut(x+tangent*1.2f,x+tangent*1.2f+jawAxis*(j*len*k*.58f),.52f*k,8);
    }
   }else{
    float width=crush?10.35f:m==7?8:10;
    V base=y+jawAxis*(j*(crush?7.f:5.f)*k);
    if(crush){
     V hinge=middle-d*(13*k);
     curl(hinge,base-d*(6*k),d*(-3*k),2.4f*k,1,4);
     for(int l=0;l<2;l++)
      streak(base+d*((2+4*l)*k),base+d*((7+5*l)*k)+jawAxis*(j*5*k),2.3f*k,1);
    }
    // Lip, dark rim, small lateral teeth and two elongated, hooked canines.
    curl(base-tangent*(width*k),base+tangent*(width*k),jawAxis*(j*k*2.f),2.15f*k,1,5);
    int teeth=crush?5:m==7?4:5;
    for(int i=0;i<teeth;i++){
     float v=2.f*i/(teeth-1)-1.f;
     V x=base+tangent*(v*width*.83f*k)+jawAxis*(j*(1-v*v)*k);
     float len=(fabsf(v)>.65f?(crush?9.f:6.f):(crush?4:3))*k;
     V tip=x-jawAxis*(j*len)-tangent*(1.44f*v*k)+d*(j*k*.47f);
     cut(x,tip,1.87f*k,1);cut(x,tip,1.14f*k,7);
     dot(x+up,8);
    }
   }
  }
  front=1;
  if(!ok) return;
  if(crush){
   for(int j:{-1,1}){
    float l=1-ease((f-.08f)/.52f);
    V x=middle+tangent*(j*5.f*l);
    V mid=x+tangent*(j*3.f*l)+jawAxis*(j*4.f*l);
    if(l>.04f){streak(x,mid,2*l,1);streak(mid,mid+tangent*(j*10.f*l)-jawAxis*(j*4.f*l),1.45f*l,1);}
    chips(middle,(tangent*j+jawAxis*.35f).norm(),9,22,12,true);
   }
  }else if(m==38)waterburst(middle,.79f);
  else if(m==35)burn(middle,.88f);
  else if(m==117)spark(middle,.98f);
  else if(m==58||m==79){
   for(int i=0;i<11;i++){
    float k1=f/(.55f+rand(7+i)*.41f);if(k1>=1)continue;
    V v=polar(i*.571f+rand(i)*.3f);
    V x=pivot+v*(e*(10+7*rand(i)))+up*(b*5-k1*k1*11);
    if(m==58){
     streak(x,x+v*(7*(1-k1)),2.4f*(1-k1),2);
     gem(x,2.3f*(1-k1),7);
    }else bead(x,(2.8f+rand(28+i))*(1-k1),2);
   }
  }else if(m==85){
   for(int j:{-1,1}){
    float fade=1-ease(f);if(fade<.05f)continue;
    ribbon([&](float h){V v=polar(w*.56f+pi*j*.5f+2.75f*fade*h);return middle+v*(7+14*e);},1.84f*fade,3,8);
   }
  }else if(m==64){
   for(int j:{-1,1})for(int i=0;i<3;i++){
    float z=1-ease((f-i*.09f)/.7f);
    V x=middle+tangent*(j*(10+4*i)*z);
    curl(x-jawAxis*(2*z),x+jawAxis*(2*z),tangent*(j*2.f*z),1.38f*z,2,7);
   }
  }else chips(middle,tangent,m==109?11:6,m==109?21:12,4);
  flash(middle,jawAxis,(crush||m==109)?.99f:.55f);
  return;}
 default:break;
 }
}
