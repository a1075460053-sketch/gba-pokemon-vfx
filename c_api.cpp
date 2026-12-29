#include "effects.hpp"
#include <algorithm>
#include <memory>
#include <cstring>
// Stable plain-C bridge for external preview scripts. Independent of the game engine.
extern "C" int gba_vfx_render(int id,float time,float release,float impact,float hit_age,unsigned seed,
                                            uint8_t*out,size_t len){
    using namespace gba_vfx;
    if(!out||len!=area*2*4)return -1;
    Frame f;f.time=time;f.release=release;f.impact=impact;f.hit_age=hit_age;f.seed=seed;
    f.hit_valid=hit_age>=0;f.hit=f.target;
    f.phase=hit_age>=0?4:time<release?1:2;
    f.progress=hit_age>=0?hit_age/.4f:(time-release)/std::max(.01f,impact-release);
    f.progress=std::max(0.f,std::min(1.f,f.progress));
    // Current source's preview calculations are driven by native anchors.
    if(f.phase==2) {f.projectile.x=f.source.x+(f.target.x-f.source.x)*f.progress;f.projectile.y=f.source.y+(f.target.y-f.source.y)*f.progress;}
    if(f.phase==4)f.projectile=f.target;
    auto img=std::make_unique<Image>();
    if(!render(id,f,*img))return -1;
    std::memcpy(out,img->rgba.data(),len);
    return 0;
}
