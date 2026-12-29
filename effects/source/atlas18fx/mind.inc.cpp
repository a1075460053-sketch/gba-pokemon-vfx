// Psychic compression, hypnotic interference, opposing mirror planes
case 84: case 135: case 56: case 107:{
 if(!ok){
  for(int i=0;i<N;i++){
   float f=u-i*.135f;if(f<0)continue;
   V x=s+(g-s)*f;
   float r=R*(.24+.76*bell(f*.84));
   arc(x,r,.4*r,w+i,6.28,m==56?1:2,2+i%3,atan2f(n.y,n.x));
   if(m==107)gem(x+n*(r*sinf(w+i)),3,6);
  }
 }else{
  for(int j=0;j<3;j++){
   float r=R*(m==56?a:1-a)*(1+j*.28);
   arc(g,r,.55*r,j*2+w,4,2.7*b,2+j,j*1.04);
  }
  if(m!=56)hit();else if(a<.7)gem(g+up*(6+a*15),3*b,7);
 }break;}
case 15:case 75:{
 V o=s+up*10;
 for(int i=0;i<N;i++){
  float z=i*6.283/N+w*.38;front=sinf(z)>0;
  V x=o+V{R*cosf(z),R*.42f*sinf(z)}*(ok?1-a:q);
  if(m==15)gem(x,3*(ok?1-a:q),6);
  else arc(x,3,4,z,4.8,1.7,3);
 }
 if(ok){front=1;arc(s+up*(a*18),R*b,4*b,w,6.25,1.5,4);}
 break;}
case 69:case 89:{
 V x=s+d*13, ax=V{-d.y,d.x*.43f};if(ax.len()<.54)ax.x=.47;
 float size=R*(ok?1-a*a:ease(q*2));
 for(int j=0;j<2;j++){
  V center=x+d*(j*3.f);
  for(int i=-int(size);i<=int(size);i++){
   float h=size*.86-std::max(0.f,fabsf(i)-size*.71f);
   V l=center+ax*i;for(int k=-h;k<=h;k++)if(fabs(k)>h-1||abs(i)>=int(size)-1||(!j&&((i+k+42)%6==0||fabs(i+k+size*2-4*size*(q+a)*.6)<1.6)))dot(l+up*k,j?3:7);
  }
 }break;}
case 18:case 110:case 131:{
 if(m==110){
  if(!ok){V x=p+up*(9*bell(u));for(int i:{-1,1}){disc(x+V{2.f*i,-2},3,5);cut(x+V{1.8f*i,0},x-up*5,3,5);}dot(x+V{-3,-3},9);}
  else for(int i=0;i<6;i++)gem(g+polar(i*1.047+w*.1)*a*R+up*(a*8),3*b,6);
 }else{
  V x=m==131?s+up*(12+16*(ok?1-a:q)):ok?g:p;
  for(int i=0;i<N;i++)gem(x+polar(w*.27+i*6.28/N)*(R*(ok?a:1-q)),(1+rand(i)*3)*(ok?b:q),6);
  star(x,R*.6*(ok?1-a:q),w*.19);if(m==18)hit();
 }break;}
