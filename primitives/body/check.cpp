#include "mantle.h"
#include <cmath>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <algorithm>
uint32_t b[57600],f[57600],copybuf[57600];
int main(){
 int cases=0;
 for(int r:{5,11,23}){
 uint8_t m[2500]={};assert(!mantle_pose(m,50,50,50,25,49));
 for(int i=0;i<2500;i++)m[i]=hypot(i%50-25,i/50-25)<r?255:0;
 void *P=mantle_pose(m,50,50,50,25,49);assert(P);
 for(int j=0;j<8;j++)for(int k:{RUSH,SHELL,STEEL,SILK,SHOCK})for(int e=0;e<=2;e++){
 float a=.78539816f*j;
 Cue c{k,e,77,k==4?3:10,0,1,1,1.15f,.42f,{160-80*cosf(a),90-80*sinf(a)},{160,114},{160,90},{160,109},{0,0}};
 for(float t:{0.f,.34f,.62f,.91f,1.f}){
 c.t=t;assert(!mantle_render(P,&c,b,f));int n=0;
 for(int i=0;i<57600;i++)if(f[i]||b[i]){
 n++;if(k==STEEL){int x=i%320-135,y=i/320-65;assert(x>=0&&x<50&&y>=0&&y<50&&m[x+50*y]&&!b[i]);}
 }
 if(t==0||t==1||(k==SHOCK&&e!=1))assert(!n);
 else if(t==.34f)assert(n);
 if(k==SILK&&e!=1)assert(std::none_of(b,b+57600,[](auto v){return v;}));
 memcpy(copybuf,f,sizeof f);assert(!mantle_render(P,&c,b,f)&&!memcmp(copybuf,f,sizeof f));cases++;
 }
 c.t=.35f;c.foot=c.from=c.contact=c.ground={-2,179};assert(!mantle_render(P,&c,b,f));
 c.t=NAN;assert(mantle_render(P,&c,b,f)<0);
 }
 mantle_free(P);
 }
 printf("%d cases passed\n",cases);
}
