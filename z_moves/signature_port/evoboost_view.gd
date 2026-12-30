extends RefCounted
# Rendering only; the C++ battle owns stat stage values and their removal/reset.
const STAGES=["attack","defense","spAttack","spDefense","speed"]
const GOLD_LIGHT=Color8(255,226,143)
const GOLD_DIM=Color8(198,139,49)
static func actual_positive_mask(state:Dictionary)->int:
 if not state.has("z") or not state.has("fighters"):return 0
 var z:Array=state.z
 if z.size()<5 or not bool(z[2]) or int(z[1])!=702 or int(z[4])<0:return 0
 if state.fighters.is_empty() or float(state.fighters[0].hp)<=0.:return 0
 var result=0
 for e in state.get("activeEffects",[]):
  if int(e.owner)!=0 or str(e.type)!="stage" or int(e.stack)<=0:continue
  var i=STAGES.find(str(e.kind))
  if i>=0:result|=1<<i
 return result

static var masks={}
static func outline_pixels(tile:Image)->Array:
 var result:Array=[]
 for y in range(1,31):
  for x in range(1,31):
   if tile.get_pixel(x,y).a>.2:continue
   var adjacent=false
   for dir in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]:
    if tile.get_pixelv(Vector2i(x,y)+dir).a>.70:adjacent=true
   if adjacent:result.append(Vector2i(x,y))
 return result

static func rows_for_tile(tile:Image,foot:Vector2,time:float,strength:float=1.,cache_key:String="")->Array:
 var points:Array
 if cache_key!="" and masks.has(cache_key):points=masks[cache_key]
 else:
  points=outline_pixels(tile)
  if cache_key!="":masks[cache_key]=points
 var result:Array=[]
 for q in points:
  var hue=fposmod(float(q.x+q.y)*.037+time*.23,1.)
  var rgb=Color.from_hsv(hue,.68,1.)
  var level=.56+.21*sin(time*4.+float(q.x-q.y)*.35)
  var p=foot+Vector2(q)-Vector2(16,30)
  result.append({"p":p.round(),"color":Color(rgb,level*strength)})
  # Outer glow remains a restrained second pixel in each outward direction.
  var v=Vector2(q)-Vector2(16,20)
  if int(q.x+q.y)%3==0 and v.length()>4:
   var outward=v.normalized()
   result.append({"p":(p+outward).round(),"color":Color(rgb,level*.38*strength)})
 return result

static func rows(state:Dictionary,foot:Vector2,tile:Image=null,key:String="")->Array:
 var mask=actual_positive_mask(state)
 if mask==0 or tile==null:return []
 return rows_for_tile(tile,foot,float(state.tick)/60.,.89,key)
