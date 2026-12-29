// Suspended dust, rising vapour, poison globules
case 81:case 101:case 104:case 50:case 73:case 103:case 121:case 122:case 130:case 133:{
 bool fog=m==104||m==50||m==73, mist=m==81||m==101;
 for(int i=0;i<N;i++){
  float f=ok?a:sat((q-rand(i)*.42)*1.8);
  float k=ok?1-a:bell(f*.78);
  if(k<.04)continue;
  V x=ok?(m==50||m==73?s:g):s+(g-s)*f;
  float rad=R*(ok?.5+a:.13+f*.66);
  x=x+V{(rand(i+46)-.5f)*1.8f,(rand(i+87)-.5f)}*rad+up*(ok?a*14:bell(f)*6)+polar(w*.42+i)*3;
  front=i%4!=0;
  if(fog){float l=(4+rand(i)*6)*k;disc(x,l,10+i%2);arc(x,l,l,-2.9,1.96,.75*k,3);}
  else if(mist){if(i%6==0)gem(x,2.8*k,7);else disc(x,k*(.9+rand(i)),i%3?4:8);}
  else if(m==130){ribbon([&](float v){return x+up*(13*k*v)+V{2*sinf(6*v+w+i),0};},3*k,2,8);bead(x,3*k);}
  else if(m==133){arc(x,5*k,5*k,0,6.28,.7,4);dot(x+up*(4*k),9);}
  else bead(x,k*(1.4+4*rand(i+6)),1+i%3);
 }front=1;if(m==103||m==122)hit();break;}
case 7:case 13:case 17:case 35:case 38:case 54:case 58:case 64:case 79:case 85:case 109:case 117:{
 float f=ease((q-.28)/.55);V x=s+(g-s)*f;
 if(f>0&&a<.29)for(int j:{1,-1}){
  float gap=R*(.27+.75*bell(f*.87)*(1-ease((q-.78)/.22))+.4*a);
  V jaw=x+up*(j*gap);
  for(int i=0;i<N;i++){
   float h=i*2.f/(N-1)-1;
   V base=jaw+V{h*R*.8f,j*h*h*R*.23f};
   V tip=base-up*(j*R*(i%2?.32:.51)*f);
   cut(base,tip,2.1*f,1);cut(base,tip,1.32*f,8);
  }
  arc(jaw,R*.9,R*.34,j>0?pi:0,pi,2.6,3);
 }
 if(ok&&(m==35||m==58||m==117))for(int i=0;i<6;i++){
 V x=g+polar(i*1.047)*R*b;
 if(m==35)ribbon([&](float v){return x+up*12*b*v+V{2*sinf(v*5+w),0};},2.2*b,2,7);
 if(m==58)cut(x,x+polar(i*1.047)*8*b,2*b,7);
 if(m==117){V mid=x+polar(i+w)*5*b;cut(x,mid,b,6);cut(mid,mid+polar(i)*5*b,b,8);}
 }
 if(ok&&m==79)for(int i=0;i<5;i++)bead(g+polar(4+i)*R*a+up*8*a,3*b);
 hit();break;}
