#include "effects.hpp"
#include "electric/live.hpp"
#include "streams/stream.hpp"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <memory>
int main() {
  using namespace gba_vfx;
  auto image=std::make_unique<Image>();
  for (auto const& recipe : recipes()) {
    bool visible=false;
    for (auto t : {.025f,.08f,.15f,.22f,.36f,.46f,.51f,.55f,.65f,.8f}) {
      Frame f; f.time=t; f.release=.08f; f.impact=.5f;
      f.hit_age=t>.5f?t-.5f:-1.f; f.hit_valid=f.hit_age>=0; f.hit=f.target;
      f.phase=t>.5f?4:t<.08f?1:2; f.progress=std::clamp((t-.08f)/.42f,0.f,1.f);
      f.projectile={f.source.x+(f.target.x-f.source.x)*f.progress, f.source.y+(f.target.y-f.source.y)*f.progress};
      if (!render(recipe.id,f,*image)) return 1;
      visible |= std::any_of(image->indexed.begin(),image->indexed.end(),[](auto x){ return x!=0; });
    }
    if(!visible){std::fprintf(stderr,"blank recipe %d\n",recipe.id);return 2;}
  }
  for(int id=1;id<=1000;++id){bool keep=id==337||id==202||id==387||id==232||id==10||id==92; if((find(id)!=nullptr)!=keep)return 5; if(!keep&&render(id,Frame{},*image))return 6;}
  std::array<uint8_t,320*180*4> px{};
  auto raster=std::make_unique<electric::Raster>();
  for(auto p:{electric::Profile::ThundershockV4,electric::Profile::ThunderboltV5}){
    bool visible=false;
    for(int frame=0;frame<32;++frame){
      electric::render(p,*raster,frame,{80,80},{160,130},px.data());
      visible|=std::any_of(px.begin(),px.end(),[](auto x){return x!=0;});
    }
    if(!visible) return 3;
  }
  stream::Point bend[]={{140,110,0},{110,85,0},{80,85,0}};
  for(auto m:{stream::Material::Fire,stream::Material::Water}){
    stream::rgba(m,bend,3,25,45,px.data());
    if(!std::any_of(px.begin(),px.end(),[](auto x){return x!=0;})) return 4;
  }
  std::puts("6 presets, two lightning profiles, two curved streams: OK");
}
