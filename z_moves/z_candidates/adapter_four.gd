extends RefCounted
const Ritual=preload("../z_live/ritual.gd")
const IceRebuild=preload("ice_rebuild/runtime.gd")
var ice_rebuild=IceRebuild.new()
const Factory={"ice":preload("ice/kernel.gd"),"ghost":preload("ghost/kernel.gd"),"poison":preload("poison/kernel.gd"),"bug":preload("bug/kernel.gd")}
var kernels={}
var mark:Image=Ritual.pixelmark()
func load_assets()->bool:
 for kind in Factory:
  var k=Factory[kind].new()
  if not k.load_assets():return false
  kernels[kind]=k
 return ice_rebuild.load_assets()
func beam_port(k,img:Image,frame:float,pos:Vector2,target:Vector2):
 # Exact original ice transparent beam layers, local axis rotation with nearest-neighbor sampling.
 # Preserve source pixel geometry; actual horizontal separation replaces former fixed ~104 pixels.
 var slab=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 var q=Vector2(115,90)
 k.draw_fx(slab,"frost-breath",int(frame*1.4)%36,q+Vector2(6,-8),.85,1)
 k.draw_fx(slab,"arcane-beam",int(frame*1.5)%36,q-Vector2(6,-2),.66,.88)
 var d=target-pos
 var axis=d.normalized()
 if axis.length()<.001:axis=Vector2.RIGHT
 var side=axis.orthogonal()
 var factor=clampf(d.length()/104.,.4,2.4)
 for y in 180:
  for x in 320:
   var delta=Vector2(x,y)-pos
   var local=Vector2(q.x+delta.dot(axis)/factor,q.y+delta.dot(side))
   if local.x<0 or local.x>=319 or local.y<0 or local.y>=179:continue
   var c=slab.get_pixelv(Vector2i(local.round()))
   if c.a>0:img.set_pixel(x,y,c)
func render(kind:String,t:float,p:Vector2,target:Vector2,trainer_torso:Vector2i,caster_torso:Vector2i,hit_resolved:bool,hit_foot:Vector2,release_anchor:Vector2=Vector2(INF,INF),body_off:Vector2=Vector2(0,-11),live_foot:Vector2=Vector2(INF,INF),can_wrap:bool=false)->Dictionary:
 var back=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 var front=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 var pos=p
 var supported=kernels.has(kind)
 if t>=20 and t<69:
  Ritual.draw_to(front,mark,trainer_torso,Ritual.strength(t-20))
  Ritual.draw_to(front,mark,caster_torso,Ritual.strength(t-20))
 if t<69 or t>=178 or not supported:return {"back":back,"front":front,"caster_display":pos,"supported":supported,"approved":false}
 var k=kernels[kind]
 var foot=hit_foot if hit_resolved else target
 var e=foot+body_off
 var direction=-1. if foot.x<p.x else 1.
 var axis=(target-p).normalized()
 var release=release_anchor if release_anchor.is_finite() else p+Vector2(11*direction,-8)
 var alpha=1-k.smooth(151,173,t)
 match kind:
  "ice":
   pos=ice_rebuild.cast_ice(back,front,t,p,target,foot,hit_resolved,release,body_off,live_foot)
  "ghost":
   if t>=83 and t<169:
    k.draw_fx(front,"grasping-hands",roundi((t-83)*1.05),foot,1.06,alpha)
    if t>=131 and hit_resolved:k.draw_fx(front,"dark-explosion",int((t-131)*1.65),e,.62,alpha)
  "poison":
   if t>=80 and t<178:
    preload("../z_basin63.gd").lagoon(back,target,t)
    if t<156:
     k.draw_fx(front,"acid-splash",int(t-80),foot,1.35,alpha)
     for j in 32:
      var r3=k.rand(j*7+17)
      var age3=fmod((t-80)*.049+k.rand(j*17),1.)
      var q3=Vector2(foot.x+(r3-.5)*114,foot.y-93*(1-age3))
      if t>86:k.line(front,q3-Vector2(1,7),q3,Color8(187,116,214),2)
  "bug":
   var pose=preload("../z_silk63.gd").play(k,back,front,t,p,foot,live_foot,body_off,release,hit_resolved,can_wrap)
   var silk={"back":back,"front":front,"caster_display":pose.caster_display,"supported":true,"approved":false}
   # Never pin a dodging or replacement actor to a cast anchor.
   if hit_resolved and live_foot.is_finite():silk["target_display"]=pose.target_display
   return silk
 var result={"back":back,"front":front,"caster_display":pos,"supported":true,"approved":false}
 if kind=="ice" and hit_resolved and live_foot.is_finite():
  var lift=ice_rebuild.victim_lift(t)
  result["target_display"]=live_foot-Vector2(0,lift)
  result["ice_visual_lift"]=lift
 return result
