case 86:case 108:{
 if(ok)for(int i=0;i<N;i++){
  float x=rand(i)*320;
  if(m==86){V p0={x,fmodf(350*age+rand(90+i)*180,180)};p0.x-=p0.y*.23;cut(p0,p0+V{3,-13}*b,1.1*b,7);if(p0.y>132)arc({x,135},6*b,2*b,0,6.28,.63,6);}
  else {V y={x,0};cut(y,y+V{-58,169}*b,6*b,10);gem({x,rand(i+60)*144},3*b,8);}
 }else gem(s+up*(14*q),q*6,6);
 break;}
case 55:case 125:case 20:case 126:case 61:case 78:{
 if(!ok)for(int i=0;i<N;i++){
  float h=sat(u-.11*i);if(h<=0)continue;
  V x=s+(g-s)*h;
  if(m==55||m==125)arc(x,R*h,R*h*.46,0,6.28,2,2+i%3,atan2f(n.y,n.x));
  else if(m==20){V y=s+polar(i*2.4)*h*L;V l=(s+y)*.5+polar(w+i)*7;cut(s,l,2,5);cut(l,y,1,8);}
  else {float angle=i*2.4;V y=m==126?x+up*(27*bell(h))+n*(i-3)*2:x+polar(angle)*R*h;
   ribbon([&](float v){return y+up*(17*v*h)+V{3*sinf(w+i+v*6),0};},3.8,2,7);bead(y,4);}
 }else {hit();if(m==61||m==78)for(int i=0;i<N;i++){
 V base=g+V{cosf(2.4*i)*R*b*.74f,sinf(i*2.4f)*5*b+4};
 ribbon([&](float v){return base+up*(R*(.55+rand(i))*v*b)+V{3*sinf(w*1.5+i+v*5)*v,0};},4.5*b,2+i%3,7);
 }}
 break;}
case 105:case 139:{
 float radius=R*(ok?(1-a)*(1-a):ease((q-.32)/.38));
 if(!ok)for(int i=0;i<N;i++)gem(s+polar(w*.33+i*2.4)*18*(1-q),2*bell(q),7);
 V end=ok?g:s+(g-s)*ease((q-.48)/.52);
 if(radius>.36)for(int layer=0;layer<3;layer++)for(int i=0;i<=int(L)+1;i++){
  float h=i/(int(L)+1.f);V x=s+(end-s)*h;float r=radius*(.91+.08*cosf(h*22-w*2));
  disc(x,r*(layer==0?1:layer==1?.71:.31),layer==0?3:layer==1?6:9);
 }
 if(ok){for(int i=0;i<N;i++)if(a>.38&&a<.73+rand(i+6)*.27)gem(s+(g-s)*rand(i)+n*(rand(i+10)-.5)*a*19,2.6*b,6);if(a<.35)spray(g,R*2,N); }
 break;}
case 93:{
 for(int i=0;i<N;i++){
  V x=g+V{cosf(i*6.28/N)*R,sinf(i*6.28/N)*R*.46f};front=x.y>=g.y;
  x=x+up*(64*(1-u)+5*bell(a));
  float r=(3+rand(i)*4)*(1-a*a);
  for(int j=-r;j<=r;j++){float h=r-fabsf(j)*.51f;for(int l=-h;l<=h;l++)dot(x+V{float(l),float(j)},j<-r*.55?6:l+j<0?4:2);}
 }front=1;if(ok)spray(g,R,14,true);break;}
