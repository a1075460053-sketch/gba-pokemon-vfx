// Exact packed ice-beam route used by the ice Z recipe. No combat or engine code.
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstddef>
#include "../../effects/source/ice63/fx.cpp"

extern "C" int gba_vfx_z_ice_rgba(uint64_t value, uint8_t* rgba, size_t len) {
    constexpr int area = 320*180;
    if (!rgba || len != area*8 || ((value>>34)&7)!=6 || (value>>63)!=0) return 0;
    const float ax=value&511, ay=(value>>9)&255, bx=(value>>17)&511, by=(value>>26)&255;
    const float t=((value>>37)&127)/60.f, T=std::max(1.f,float((value>>44)&127))/60.f;
    const int ha=(value>>51)&127;
    const float age=ha?float(ha-1)/60.f:-1.f;
    const float rel=std::clamp(float((value>>58)&31)/31.f*T,.001f,std::max(.001f,T-.001f));
    constexpr std::array<uint32_t,13> palette={0x00000000,0x18395aff,0x215d96ff,0x2d8bd1ff,0x44bdfaff,0x70e6ffff,0xa0f3ffff,0xc8fdffff,0xe9ffffff,0xffffffff,0x4caee24e,0xa2eaff79,0xd3fcffaf};
    std::array<uint8_t,area*2> out{};
    Ice g{out.data(),113u+57u}; V a{ax,ay},b{bx,by};
    if(t>0 && age<.45f){
        g.beam(a,b,t,std::clamp((t-rel)/.12f,0.f,1.f),std::max(0.f,t-T-.10f),t/rel,5);
        if(age>=0)g.split(b,(b-a).norm(),age/.45f,14.f,10);
    }
    bool seen=false;
    for(int i=0;i<area*2;i++){
        const auto v=out[i];const auto c=v<palette.size()?palette[v]:0;
        seen|=c!=0;rgba[i*4]=c>>24;rgba[i*4+1]=c>>16;rgba[i*4+2]=c>>8;rgba[i*4+3]=c;
    }
    return seen;
}
