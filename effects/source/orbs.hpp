// Procedural cores share a lifetime but retain their own silhouettes in the expiry pass.
if(m==26||m==30||m==42||m==127){
 const bool leaf=m==30,shock=m==26,focus=m==42;
 if(!ok){
  float r=R*ease(q*3);
  if(r<.35f)return;
  auto spin=[&](float ph,float tilt,float flat,float u0){
   return p+(polar(tilt)*(cosf(ph)*u0)+polar(tilt).n()*(sinf(ph)*flat))*r;
  };
  if(q>.34f&&r>2)for(int j=0;j<5;j++){
   float s0=fmodf(t*4+j*.2f,1.f);
   V y=p-d*((1+1.74f*s0)*r)+n*((rand(j+22)*2-1)*r*.74f);
   if(!shock)cut(y,y-d*(r*(1-s0)*.85f),1.3f*(1-s0),j%2?4:7);
  }
  disc(p,r,1);disc(p+up*r*.034f,.89f*r,3);
  disc(p+up*r*.19f,.68f*r,5);disc(p+V{-.19f,-.24f}*r,.43f*r,7);
  if(shock){
   for(int j=0;j<N;j++){
    float th=j*6.283f/N+w*.86f;
    V y=p+polar(th)*r*(1.2f+rand(j+int(22*t))*.6f);
    cut(p+polar(th-.54f)*r*.69f,y,1.3f,6);cut(y,p+polar(th+.22f)*r,.72f,9);
   }
   gem(p,r*.86f,8);
  }else if(leaf){
   for(int j=0;j<3;j++){
    float theta=t*6+j*2.094f;
    auto path=[&](float h){
     V axis=polar(theta);
     return p+axis*(r*(1.32f-h*1.95f))+axis.n()*(r*(.28f+.66f*bell(h)-.81f*h));
    };
    ribbon(path,r*.30f,2,7);
    for(float v:{.24f,.43f,.61f})cut(path(v),path(v)+polar(theta+.87f)*r*.28f,.6f,6);
   }
   disc(p,r*.32f,8);
  }else if(focus){
   for(int j:{-1,1}){
    float th=w*j*.92f;
    auto path=[&](float h){return spin(th+4*h,.5f*j,.44f,1.58f);};
    ribbon(path,r*.26f,2,8);
    gem(path(.84f),r*.27f,9);
   }
   gem(p,r*.74f,8);
  }else{
   for(int j=0;j<6;j++){
    float th=j*1.0472f+w*.51f;
    V y=spin(th,-.39f,.54f,1.32f);if(sinf(th)<0)continue;
    bead(y,r*(.27f+.18f*rand(j)),3);
   }
   arc(p,r*1.48f,r*.56f,w,3.8,.92f,5,-.39f);
  }
 }else{
  float f=1-powf(1-a,3);
  float rr=(R+11)*f;
  if(a<.34f)gem(g,7.5f*(1-a/.34f),9);
  for(int j=0;j<(shock?8:leaf?12:focus?9:13);j++){
   float h=rand(j+33);if(a>.65f+.34f*h)continue;
   float th=j*2.39996f+h*.39f;
   V v=polar(th),P=g+v*(rr*(.52f+h*.68f))+d*(f*4);
   float k=(1-a);
   if(shock){
    V y=g+v*rr*a;
    for(int l=1;l<5;l++){
     V z=g+v*(rr*(a+k*l*.25f))+v.n()*((rand(j*14+l+int(28*age)*81)-.5f)*8*b);
     cut(y,z,1.8f*k,4);cut(y,z,k,8);y=z;
    }
   }else if(leaf){
    V ax=polar(th+a*5);
    auto blade=[&](float u0){return P+ax*((u0-.5f)*9*k)+ax.n()*(2.1f*bell(u0)*k)+up*(4*b-8*a*a);};
    ribbon(blade,2.25f*k,2,7);
   }else if(focus){
    if(j%3)cut(P,P-v*(k*7.5f),1.5f*k,6);
    else{
     float phi=th+a*1.35f;
     auto arc0=[&](float h0){
      float h1=phi+h0*1.72f*k;
      return g+(n*cosf(h1)+d*(.46f*sinf(h1)))*rr+d*a*8;
     };
     ribbon(arc0,3*b*k,3,8);
    }
   }else{
    V wispy=P+up*(6*b+3*a);
    if(j%3==0)gem(wispy,3.5f*k,8);
    else arc(wispy,5*k,3*k,w+j,3.2f*k,1.4f*k,4);
   }
  }
 }
 return;
}
