extends RefCounted
# Effect-only nearest-neighbor axis warp. No world/actor mutation, no new art.
# Ground projection uses the actual screen-space projected endpoints. Airborne ray
# source and body target are separate local/world controls, keeping the cloud upright.
static func blend(dst:Image,src:Image,local_a:Vector2,world_a:Vector2,local_b:Vector2,world_b:Vector2)->void:
 var v=local_b-local_a
 var w=world_b-world_a
 if v.length()<.01:return
 var e=v.normalized()
 var f=w.normalized() if w.length()>.01 else e
 var s=clampf(w.length()/v.length(),.045,4.)
 var side=e.orthogonal()
 var ws=f.orthogonal()
 var scale_side=clampf(sqrt(s),.65,1.25)
 var bounds=Rect2(Vector2(1e8,1e8),Vector2.ZERO)
 var lo=Vector2(1e8,1e8)
 var hi=Vector2(-1e8,-1e8)
 var rr=src.get_used_rect()
 if rr.size.x<=0 or rr.size.y<=0:return
 for q in [Vector2(rr.position),Vector2(rr.end),Vector2(rr.position.x,rr.end.y),Vector2(rr.end.x,rr.position.y)]:
  var d=q-local_a
  var p=world_a+f*d.dot(e)*s+ws*d.dot(side)*scale_side
  lo=lo.min(p);hi=hi.max(p)
 var l=Vector2i(lo.floor()).clamp(Vector2i.ZERO,dst.get_size())
 var h=Vector2i(hi.ceil()+Vector2.ONE).clamp(Vector2i.ZERO,dst.get_size())
 for y in range(l.y,h.y):
  for x in range(l.x,h.x):
   var d=Vector2(x,y)-world_a
   var p=Vector2i((local_a+e*d.dot(f)/s+side*d.dot(ws)/scale_side).round())
   if p.x<0 or p.y<0 or p.x>=src.get_width() or p.y>=src.get_height():continue
   var c=src.get_pixelv(p)
   if c.a>.0:dst.set_pixel(x,y,dst.get_pixel(x,y).blend(c))

static func stamp(dst:Image,src:Image,at:Vector2)->void:
 var p=Vector2i(at.round())
 var r=Rect2i(p,src.get_size()).intersection(Rect2i(Vector2i.ZERO,dst.get_size()))
 if r.size.x>0 and r.size.y>0:dst.blend_rect(src,Rect2i(r.position-p,r.size),r.position)

# Endpoint deformation of the *same* approved beam plate. The source and early
# part remain fixed; the late arc bends smoothly toward a live valid endpoint.
# Inverse mapping uses 3 Newton iterations, no new particles or random redraw.
static func bend(dst:Image,src:Image,la:Vector2,wa:Vector2,lb:Vector2,wb:Vector2,live:Vector2)->void:
 var v=lb-la
 var w=wb-wa
 if v.length()<.1 or w.length()<4. or (live-wb).length()>w.length()*.60:
  blend(dst,src,la,wa,lb,live)
  return
 var e=v.normalized()
 var f=w.normalized()
 var s=w.length()/v.length()
 var side=e.orthogonal()
 var ws=f.orthogonal()
 var transverse=clampf(sqrt(s),.65,1.25)
 var delta=live-wb
 var par=delta.dot(f)
 var lat=delta.dot(ws)
 if w.length()+par*1.76<4.:
  blend(dst,src,la,wa,lb,live)
  return
 var rr=src.get_used_rect()
 if rr.size.x<=0 or rr.size.y<=0:return
 var lo=Vector2(1e8,1e8)
 var hi=Vector2(-1e8,-1e8)
 for q in [Vector2(rr.position),Vector2(rr.end),Vector2(rr.position.x,rr.end.y),Vector2(rr.end.x,rr.position.y)]:
  var d=q-la
  var x=wa+f*d.dot(e)*s+ws*d.dot(side)*transverse
  lo=lo.min(x).min(x+delta)
  hi=hi.max(x).max(x+delta)
 var low=Vector2i(lo.floor()).clamp(Vector2i.ZERO,dst.get_size())
 var high=Vector2i(hi.ceil()+Vector2.ONE).clamp(Vector2i.ZERO,dst.get_size())
 for y in range(low.y,high.y):
  for x in range(low.x,high.x):
   var q=Vector2(x,y)-wa
   var along=q.dot(f)
   var t=along/maxf(.1,w.length())
   for n in 3:
    var u=clampf((t-.15)/.85,0.,1.)
    var g=u*u*(3.-2.*u)
    var dg=6.*u*(1.-u)/.85
    t-=(t*w.length()+par*g-along)/maxf(.1,w.length()+par*dg)
   var u=clampf((t-.15)/.85,0.,1.)
   var g=u*u*(3.-2.*u)
   var cross=(q.dot(ws)-lat*g)/transverse
   var p=Vector2i((la+e*(t*v.length())+side*cross).round())
   if p.x<0 or p.y<0 or p.x>=src.get_width() or p.y>=src.get_height():continue
   var c=src.get_pixelv(p)
   if c.a>0.:dst.set_pixel(x,y,dst.get_pixel(x,y).blend(c))
