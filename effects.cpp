#include "effects.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <mutex>
#include <limits>
extern "C" int gbavfx_atlas(uint8_t*,int,float*,unsigned);
namespace gba_vfx {
namespace {
#include "effects/catalog.inc"
void map_color(const Recipe&r,Image& out){
    for(size_t i=0;i<out.indexed.size();i++){
        auto idx=out.indexed[i];
        uint32_t c=idx<r.palette_count?r.rgba_palette[idx]:0;
        out.rgba[i*4]=c>>24;out.rgba[i*4+1]=c>>16;out.rgba[i*4+2]=c>>8;out.rgba[i*4+3]=c;
    }
}
bool finite_point(Point p){return std::isfinite(p.x)&&std::isfinite(p.y)&&std::abs(p.x)<4096&&std::abs(p.y)<4096;}
bool valid_frame(const Frame&f){
    for(Point p:{f.source,f.target,f.origin,f.caster,f.opponent,f.projectile,f.axis,f.hit})if(!finite_point(p))return false;
    for(float v:{f.time,f.release,f.impact,f.hit_age,f.speed,f.binding_left,f.pulse,f.progress,f.scale})if(!std::isfinite(v)||std::abs(v)>600)return false;
    return f.time>=0&&f.impact>0&&f.release>=0&&f.phase>=1&&f.phase<=4;
}
}
static int algorithm_index(int move_id) {
    switch(move_id) {
        case 337: return 23;
        case 202: return 45;
        case 387: return 65;
        case 232: return 72;
        case 10: return 95;
        case 92: return 121;
        default: return -1;
    }
}
const Recipe* find(int id){for (const auto& recipe : all_recipes) if (recipe.id == id) return &recipe; return nullptr;}
const std::array<Recipe,6>& recipes(){return all_recipes;}
std::string_view family_name(Family f){
    switch(f){
      case Family::atlas18fx:return "atlas18fx";
      case Family::drake63:return "drake63";
      case Family::strata63:return "strata63";
      case Family::ice63:return "ice63";
      case Family::ghost63:return "ghost63";
      case Family::grass63:return "grass63";
      case Family::firedance63:return "firedance63";
      case Family::firehit63:return "firehit63";
      case Family::orb63:return "orb63";
      case Family::waterdrop63:return "waterdrop63";
    }
    return "";
}
bool render(int move_id,const Frame&f,Image&out){
    out.indexed.fill(0);out.rgba.fill(0);
    const auto*r=find(move_id);
    const int id=algorithm_index(move_id);
    if(!r||!valid_frame(f))return false;
    const float*p=r->parameters;
    for(size_t i=0;i<r->parameter_count;i++)if(!std::isfinite(p[i])||p[i]<0||p[i]>2048)return false;
    unsigned seed=f.seed?f.seed:113+id;
    float v[]={f.source.x,f.source.y,f.target.x,f.target.y,f.time,f.impact,f.hit_age,p[0],p[1],p[2],f.source.x,f.source.y};
    gbavfx_atlas(out.indexed.data(),id==23?95:id,v,seed);
    map_color(*r,out);return true;
}
}
