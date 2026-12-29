#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <zlib.h>
#define dance gbavfx_dance
#define fire gbavfx_dance_private_fire
namespace gbavfx_dance_private {
#include "../source/firedance63/dance.cpp"
}
#undef dance
#undef fire
