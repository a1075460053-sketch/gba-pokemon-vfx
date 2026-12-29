case 45:case 67:case 71:case 74:case 96:case 111:case 65:case 12:{
 if(m==45){
  for(int i=0;i<N;i++){
   float h=ok?sat(a*1.4-i*.05):u;
   V x=(ok?g:s)+(ok?s-g:g-s)*h+n*(bell(h)*sinf(i*3.8+w*.4)*R);
   if(h>0&&h<1)gem(x,(ok?5:2)*bell(h),6);
  }
 }else if(m==67||m==96){
  if(!ok)bead(p+up*(R*bell(u)),m==67?3:7);
  else for(int i=0;i<N;i++){
   V dir=polar(i*6.28/N);
   ribbon([&](float h){return g+dir*(R*h*b)+up*(h*h*11*b);},2.8*b,2,6);
  }
 }else if(!ok)for(int i=0;i<N;i++){
  float h=ease((q-.32*i/N)/(1-.32*i/N));
  V x=s+(g-s)*h+n*((i%2?1:-1)*bell(h)*R*(.42+rand(i)*.66));
  if(m==71)ribbon([&](float v){return x+polar(w+i)*((v-.5)*10)+up*bell(v)*2;},2.7,2+i%3,8);
  else if(m==74)bead(x+up*bell(h)*10,5-h*2);
  else if(m==12)arc(x,4,4,w+i,5.7,1,4);
  else star(x,4+rand(i)*3,w+i);
 }
 if(m!=67&&m!=45)hit();break;}
case 26:case 30:case 42:case 49:case 127:{
 float r=R*ease(q*3)*(1-a);
 V x=m==49?s:p;
 if(!ok){
  bead(x,r);
  for(int i=0;i<N;i++){
   float z=w+i*6.28/N;
   if(m==26){V mid=x+polar(z)*r*1.6;cut(x+polar(z-.7)*r,mid,1,6);cut(mid,x+polar(z+.4)*r,1,8);}
   else if(m==49)cut(x+polar(z)*r,x+polar(z+.5)*r*1.65,3,5);
   else arc(x,r*1.34,r*.49,z,3,1.68,3+i%3,i*3.14/N+w*.21);
  }
 }else hit();
 break;}
