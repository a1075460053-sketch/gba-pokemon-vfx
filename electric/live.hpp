#pragma once
#include "strike.hpp"
#include "sustain.hpp"
namespace gba_vfx::electric {
// Both profiles share the same local zigzag/integer raster toolkit.
// Real endpoints and temporal sample are explicit inputs, not baked texture UVs.
enum class Profile { ThundershockV4 = 84, ThunderboltV5 = 85 };
inline void render(Profile profile,Raster& scratch,int frame,V source,V target,uint8_t* rgba){
 if(profile==Profile::ThundershockV4)scratch.render(frame,source,target,rgba);
 else sustain::thunder(frame,source,target,rgba);
}
}
