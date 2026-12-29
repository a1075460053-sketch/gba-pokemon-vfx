// Wind helix, crossing blades, filament and wing scales
case 137:case 140:case 66:case 51:case 128:case 87:{
 V center=m==87?s:ok?g:p;
 float r=R*(ok?1-a*a:ease(q*2));
 for(int i=0;i<N;i++){
  float h=fmodf(i*1.f/N+t*.88f,1),z=w*1.32+i*2.4;
  float width=r*(m==128?1-h*.78:.38+.62*h);
  V x=center+up*((h-.36)*r*1.48);
  front=sinf(z)>0;
  arc(x,width,width*.33,z,m==87?3.1:1.92,1.35,2+i%4);
  V tip=x+V{width*cosf(z),width*.33f*sinf(z)};
  if(m==66||m==140)ribbon([&](float f){return tip+polar(z)*((f-.5f)*9)+up*(2*bell(f));},2.1,2,7);
  if(m==51)cut(tip,tip+up*7,2,6);
  if(m==128)bead(tip,1.8);
 }front=1;hit();break;}
case 142:case 46:case 82:{
 for(int i=0;i<N;i++){
  float reach=ok?1-a:u;
  V end=s+(g-s)*reach+n*((i-.5f)*(m==82?7.f:0)*reach);if(m==46){s=g-up*10;end=g+n*((i-.5f)*17*reach)+up*(R*reach);}
  ribbon([&](float f){return s+(end-s)*f+n*(sinf(f*8-w*.6+i*2)*(m==142?3:11)*bell(f));},m==142?.8:2.6,2,6,.52);
  if(ok)arc(g+up*(i*3.f-4),R*(1-a*.7),3,w+i*2,5.8,1.45*(1-a),3,-.26);
 }if(m!=142)hit();break;}
case 132:case 134:case 32:case 95:case 44:case 100:case 72:case 70:case 43:case 33:case 10:{
 for(int i=0;i<N;i++){
  float f=sat((q-.36f-i*(m==44?.107f:.036f))/.47f);
  if(!f||a>.84-i*.06)continue;
  V l=m==132||m==44?(d+n*(i%2?1.f:-1.f)).norm():(d+n*.56).norm();
  V x=ok?g:s+(g-s)*f;
  float span=R*f*(1-a*.52f);
  ribbon([&](float h){return x+l*((h-.5)*span*1.95)+l.n()*(span*.36*bell(h)+(m==132?0:(i-(N-1)*.5)*4.1));},(m==10?4:2.45)*(1-a),2,8,.41);
 }if(m==10&&ok)for(int i:{-1,1})cut(g+n*(i*R*a),g+n*(i*R*(.3+a))+up*R*(1-a),3*b,4);
 hit();break;}
