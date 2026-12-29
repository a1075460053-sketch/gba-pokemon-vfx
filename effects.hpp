#pragma once
#include <array>
#include <cstdint>
#include <string_view>
#include <cstddef>

namespace gba_vfx {
constexpr int width=320,height=180,area=width*height;
enum class Family { atlas18fx=1,drake63=4,strata63=5,ice63=6,ghost63=7,grass63=8,firedance63=9,firehit63=10,orb63=11,waterdrop63=12 };
struct Recipe {
    int id; std::string_view name;
    uint32_t type; Family family;
    std::string_view effect_group, tags, source, version, status;
    const float* parameters; size_t parameter_count;
    const uint32_t* rgba_palette; size_t palette_count;
    std::string_view parameter_names; // comma-separated exact native preset order
};
// IDs are canonical Pokémon move numbers.
const Recipe* find(int move_id);
const std::array<Recipe,6>& recipes();
std::string_view family_name(Family family);

struct Point { float x{}, y{}; };
struct Frame {
    Point source{100,88}, target{200,90}, origin{100,88}, caster{100,88}, opponent{200,90};
    Point projectile{150,90}, axis{1,0}, hit{};
    float time{.25f}, release{.08f}, impact{.50f}, hit_age{-1.f};
    float speed{.8f}, binding_left{}, pulse{99.f}, progress{.5f}, scale{1.f};
    int phase{2};
    // optional real hit point; host must supply if hit_age>=0 and relevant
    bool hit_valid{false};
    unsigned seed{0}; // 0 => original recipe seed=the stable algorithm seed
};
struct Image {
    std::array<uint8_t,area*2> indexed{};
    std::array<uint8_t,area*2*4> rgba{};
};
// Presets are immutable. Source-specific tunable candidates require explicit new recipe revisions.
bool render(int move_id, const Frame& f, Image& out);
}
