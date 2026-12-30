extends RefCounted
# Same native pitch as main.gd wpoint()/feet(). Normalized deck plane.
const ORIGIN=Vector2(48.,56.)
const SCALE=Vector2(224.,94.)
static func unproject(p:Vector2)->Vector2:
 return (p-ORIGIN)/SCALE
static func project(p:Vector2,height_px:float=0.)->Vector2:
 return ORIGIN+p*SCALE-Vector2(0.,height_px)
static func along(origin:Vector2,axis:Vector2,u:float,v:float,height_px:float=0.)->Vector2:
 return project(origin+axis*u+axis.orthogonal()*v,height_px)
static func depth(p:Vector2)->float:
 return p.y
