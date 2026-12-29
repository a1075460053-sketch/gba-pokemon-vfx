#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
// Feet in logical camera-independent pixels. Contact and ground are latched by host.
// t is normalized phase age. event: 0 travelling, 1 confirmed, 2 missed/cancelled.
enum Mode { RUSH=0, SHELL=2, STEEL=3, SILK=4, SHOCK=5 };
typedef struct {float x,y;} Pt;
typedef struct {
 int mode,event,seed,count;
 float t,power,thickness,turns,depth;
 Pt from,foot,contact,ground,velocity;
} Cue;
// Immutable per-pose field. Cache by species, cel and facing. alpha is one byte/pixel.
void *mantle_pose(const uint8_t* alpha,int w,int h,int stride,int pivotX,int pivotY);
void mantle_free(void*);
int mantle_render(const void* pose,const Cue* cue,uint32_t* back,uint32_t* front);
#ifdef __cplusplus
}
#endif
