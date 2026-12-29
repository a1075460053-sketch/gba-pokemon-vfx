#pragma once
#include <cstdint>
namespace gba_vfx::stream {
struct Point { float x, y, age; };
enum class Material { Fire, Water };
// Points ordered oldest to newest; output is 320x180 RGBA.
void rgba(Material material, const Point* points, int count, int tick, int emission_end, uint8_t* out, float phase_travel=-1.f);
// Flamethrower (53); receipt is supplied by the host.
void flamethrower_impact(Point source, Point target, float hit_age, unsigned seed, uint8_t* out);
}
