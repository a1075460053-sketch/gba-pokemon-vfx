extends RefCounted
# A render-only 30-fps clock, not the native battle clock. The former is allowed to
# continue through the gameplay freeze. No hit/debit/camera/pose authority.
const FIRST=7
const FULL=22
const RELEASE=30
const CLEAR=43
const TRAINER_IDLE=2
const TRAINER_TORSO_FROM_FEET=-5
const CREATURE_SIDE_IDLE=4
const SMALL_MARK=[
 "......#......","....#####....","..#########..","#####...#####",
 "...#######...","....#####....","...#######...","....#####....","...#######..."
]
static func ramp(f:float,a:float,b:float)->float:
 var u=clampf((f-a)/(b-a),0.,1.)
 return u*u*(3.-2.*u)
static func strength(f:float)->float:
 var blink=ramp(f,22.,25.)*(1.-ramp(f,25.,29.))
 return (.82+.15*blink)*ramp(f,FIRST,FULL)*(1.-ramp(f,RELEASE,CLEAR))
static func pixelmark()->Image:
 var mark=Image.create_empty(15,11,false,Image.FORMAT_RGBA8)
 for y in SMALL_MARK.size():
  for x in 13:
   if SMALL_MARK[y][x]=="#":
    for d in [Vector2i.UP,Vector2i.DOWN,Vector2i.LEFT,Vector2i.RIGHT]:
     mark.set_pixelv(Vector2i(x+1,y+1)+d,Color(1.,.72,.18,.12))
 for y in SMALL_MARK.size():
  for x in 13:
   if SMALL_MARK[y][x]=="#":mark.set_pixel(x+1,y+1,Color(1.,.96,.56,1.))
 return mark
static func torso(visible:Rect2i,trainer:bool=false)->int:
 if trainer:return TRAINER_TORSO_FROM_FEET
 if visible.size.y<8:return -9
 # Sprite is stamped at foot-30. Estimate the mid-body, not the head, for variable heights.
 return clampi(roundi(visible.position.y+float(visible.size.y)*.65)-30,-16,-6)
static func draw_to(layer:Image,badge:Image,anchor:Vector2i,alpha:float)->void:
 if alpha<=.001:return
 var tex=badge.duplicate()
 for y in tex.get_height():
  for x in tex.get_width():
   var c=tex.get_pixel(x,y)
   if c.a>0.:tex.set_pixel(x,y,Color(c,c.a*alpha))
 layer.blend_rect(tex,Rect2i(Vector2i.ZERO,tex.get_size()),anchor-Vector2i(7,5))

# Exact rendered frame and reflection are sampled once before the cue. Do not aim
# at the trainer, presentation camera, or newly moved target while the world is frozen.
static func capture_world_facing(rendered_cell:int,mirrored:bool)->Vector2i:
 return Vector2i(rendered_cell,1 if mirrored else 0)

# Battle renderer presently derives its ordinary idle facing from the target delta
# (front/back/left/right) and encodes mirrored side cel as 6. This adapter captures
# that *already displayed* world direction at constructor time; it does not turn.
static func native_idle_cel(rendered_delta:Vector2)->int:
 if absf(rendered_delta.x)<absf(rendered_delta.y)*.85:
  return 2 if rendered_delta.y<0. else 0
 return 6 if rendered_delta.x>0. else 4
