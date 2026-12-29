case 2:case 3:case 5:case 9:case 28:case 31:case 39:case 40:case 77:case 91:case 106:case 129:{
 if(!ok){
  V dir=(s-orig).len()>2?(s-orig).norm():d;
  for(int i=0;i<N;i++){
   float j=rand(i)*2-1;
   V x=s+dir.n()*(j*10)+dir*(q*8);
   if(m==9){x=s+V{j*13,0};dir=V{0,1};}
   V tail=x-dir*(q*R*(.5+rand(i+4)));
   if(m==40||m==5)ribbon([&](float v){return x+(tail-x)*v+n*(2*sinf(i+v*6+w));},2.5,2,7);
   else if(m==77||m==106||m==129){V mid=(x+tail)*.5+n*(3*sinf(w*2+i));cut(x,mid,1.4,5);cut(mid,tail,.85,8);}
   else cut(x,tail,(1.6-fabs(j))*q,i%2?8:5);
  }
 }else{arc(g-up*8,R*a*1.5,R*.45*a,0,6.28,2*b,3);hit();}
 break;}
case 25:case 36:case 80:case 63:case 6:{
 if(m==63||m==6){
  float angle=atan2f(d.y,d.x);
  V root=s+(g-s)*(.72f*u);
  float len=std::min(24.f,L*.96f);
  arc(root,len,len*.95,angle-2.85+u*2.85+a*1.8,-2*u,4*(1-a),2);
 }else if(!ok){
  V x=p+up*bell(u)*6;
  for(int i=-2;i<3;i++){
   V k=x+n*(i*2.6)+d*(2-abs(i));
   cut(k,k-d*(R*q),3*q,2);bead(k,2.7*q,3);
   if(m==80)cut(k,k+d*7,1.6,8);
   if(m==36)cut(k-d*4,k-d*(R+3*sinf(i+w))-up*(-5),2.6,6);
  }
 }hit();if(m==25&&ok)for(int i=0;i<6;i++)gem(g+(s-g)*a+n*(i-3)*3*bell(a),3*b,6);
 break;}
case 4:case 21:case 19:case 29:case 62:case 83:case 138:case 112:case 48:case 113:case 90:case 141:{
 float k=ok?1-a:ease(q),r=R*k;
 if(m==4||m==21){
  for(int i=0;i<N;i++){V x=s+V{(i%2?1.f:-1.f)*(5+q*8+a*7),float(i*3-N)};
   if(m==4)cut(x,x+V{-3,7}*k,1.4*k,7);else arc(x,6*k,10*k,w+i,2.6,1.5,3);}
 }else if(m==112||m==48||m==113){
  for(int i=0;i<N;i++){
   float z=w*.54+i*6.28/N;front=sinf(z)>0;
   V x=s+V{cosf(z)*R,5*sinf(z)+9-15*(ok?a:q*.45f)};
   if(m==112){cut(x,x+up*(19*k),2.7,4);cut(x,x+up*(17*k),1.5,8);cut(x-V{4,0},x+V{4,0},1.55,6);cut(x,x-up*5,1.2,2);}
   else if(m==48)ribbon([&](float v){return x+polar(z)*v*10*k+up*bell(v)*3;},3*k,2,7);
   else gem(x,4*k,7);
  }
 }else if(m==90){
  for(int i=0;i<3;i++){V x=s+V{6.f+5*i, -6.f-5*i-9*a};float h=k*(2+i);
   cut(x,x+V{h,0},1,7);cut(x+V{h,0},x-up*h,1,8);cut(x-up*h,x+V{h,h},1,7);}
 }else if(m==141){
  V x=s-up*8;
  if(!ok)for(int i:{-1,1})cut(x+V{4.f*i,0},x+V{10.f*i,-5.f}*bell(q),1.3*bell(q),7);
  else spray(x,R,8,true);
 }else if(m==19){gem(s+d*6,6*k,8);cut(s,s+d*R*k,1.5,7);}
 else if(m==83){arc(s,r,r,0,6.28,3,3);arc(s,r*.8,r*.8,w,2,1.4,5);}
 else for(int i=0;i<N;i++){
  float z=i*6.28/N;V x=s+polar(z)*r;cut(x,x+polar(z+6.28/N)*r*.85-polar(z)*r,3*k,2+i%3);
  gem(x,2.3*k,7);
 }
 break;}
