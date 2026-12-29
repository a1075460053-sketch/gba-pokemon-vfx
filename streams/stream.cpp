#include "stream.hpp"
#include <vector>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
// Material algorithms are the previous firehit63 and waterdrop63 source, not new textures.
namespace aim_fire_material{
#define fire gba_vfx_stream_fire
#include "../effects/source/firehit63/fire.cpp"
#undef fire
}
namespace aim_water_material{
#define water gba_vfx_stream_water
#include "../effects/source/waterdrop63/water.cpp"
#undef water
}
namespace gba_vfx::stream{
struct V{float x,y; V operator+(V o)const{return{x+o.x,y+o.y};} V operator-(V o)const{return{x-o.x,y-o.y};} V operator*(float r)const{return{x*r,y*r};} float len()const{return std::hypot(x,y);} float dot(V o)const{return x*o.x+y*o.y;}};
static constexpr uint32_t firepal[]={0,0x85352740,0xbf3b2c41,0xb36a6176,0xff312998,0xff2135da,0xff1e63ff,0xff2bafff,0xff78e9ff,0xffe0fcff};
static constexpr uint32_t waterpal[]={0,0xff9a5421,0xffd58524,0xffeaa933,0xfff7d657,0xffffeb93,0xfffff9ca,0xfffbfeff,0x77fac986,0xd4fff7bb,0xbad66556};
void rgba(Material move,const Point* p,int n,int tick,int emission_end,uint8_t*out,float phaseTravel){
 constexpr int W=320,H=180;std::memset(out,0,W*H*4);if(n<2)return;
 // Input ordered oldest to newest. Draw source materials in continuous arc coordinates.
 std::vector<V> pos;std::vector<float> arc;pos.reserve(n);arc.reserve(n);float length=0;
 for(int j=n-1;j>=0;--j){V v{p[j].x,p[j].y};if(!pos.empty()){float d=(v-pos.back()).len();if(d<.12f)continue;length+=d;}pos.push_back(v);arc.push_back(length);}
 if(length<1)return;
 int count=int(pos.size());
 constexpr float pad=28,center=32;
 constexpr int SW=512,SH=64;std::array<uint8_t,SW*SH> raw{};float sec=tick/60.f;
 // Existing local fire/water structure. Fundamental wavelength/width in fixed logical pixels.
 const float cf[]={9.2f,162,23,.26f,.24f,.53f,.54f,.55f,.82f,13};
 const float cw[]={7.4f,154,25,1.46f,1.35f,.59f,12,244,.60f,.23f,.48f,16};
 float L=std::min(length,440.f);float dissipate=std::clamp((tick-emission_end)/18.f,0.f,1.f);float rearFade=std::max(0.f,1-dissipate);
 if(move==Material::Fire){aim_fire_material::Fire f{raw.data(),SW,SH,73};f.flow({pad,center},{pad+L,center},sec,sec-L/162.f,sec,sec+1,cf,false,phaseTravel);}
 else{aim_water_material::Water w{raw.data(),SW,SH,73};w.stream({pad,center},{pad+L,center},sec,L,0,cw[0],cw);}
 // Inverse nearest segment mapping. Arc positions come only from immutable native packets.
 // Never scale the source along its length or rotate an old released packet.
 int x0=W,y0=H,x1=0,y1=0;for(auto a:pos){x0=std::min(x0,int(a.x)-24);y0=std::min(y0,int(a.y)-24);x1=std::max(x1,int(a.x)+24);y1=std::max(y1,int(a.y)+24);}
 for(int y=std::max(0,y0);y<=std::min(H-1,y1);y++)for(int x=std::max(0,x0);x<=std::min(W-1,x1);x++){
   V px{float(x),float(y)};float best=1e9,along=0,side=0;
   for(int j=0;j<count-1;j++){V d=pos[j+1]-pos[j];float seg=std::max(.001f,d.len());V unit=d*(1/seg);float t=(px-pos[j]).dot(unit);if(j>0)t=std::max(0.f,t);else t=std::max(-6.f,t);if(j<count-2)t=std::min(seg,t);else t=std::min(seg+10.f,t);
   V residual=px-pos[j]-unit*t;float dist=residual.dot(residual);if(dist<best){best=dist;along=arc[j]+t;side=residual.dot({-unit.y,unit.x});}}
   if(best>24*24||along<0||along>length+6)continue;
   int sx=std::clamp(int(std::round(pad+along)),0,SW-1);int sy=int(std::round(center+side));if(sy<0||sy>=SH)continue;
   int idx=raw[sy*SW+sx];if(!idx)continue;uint32_t c=move==Material::Fire?firepal[idx]:waterpal[idx];float fade=std::min(1.f,std::max(0.f,(length-along+1)/9.f))*std::min(1.f,std::max(0.f,(along+2)/(2+8*dissipate)));if(dissipate>0)fade*=rearFade*.75f+.25f;
   auto i=(y*W+x)*4;out[i]=c;out[i+1]=c>>8;out[i+2]=c>>16;out[i+3]=std::clamp(int((c>>24)*fade),0,255);
 }
}
// Exact impact raster, with explicit host coordinates and time.
void flamethrower_impact(Point source, Point target, float hit_age, unsigned seed, uint8_t* rgba){
 using namespace aim_fire_material;
 aim_fire_material::V src{source.x,source.y},dst{target.x,target.y};
 constexpr int W=320,H=180;
 std::array<uint8_t,W*H> pix{};std::memset(rgba,0,W*H*4);
 auto d=dst-src;float len=std::max(1.f,d.len());
 Fire f{pix.data(),W,H,seed};f.hit(dst,d*(1/len),hit_age,13.f,.53f,0,.55f);
 for(int k=0;k<W*H;k++)if(pix[k]){
   auto c=firepal[pix[k]];auto*q=rgba+k*4;q[0]=c;q[1]=c>>8;q[2]=c>>16;q[3]=c>>24;
 }
}
}
