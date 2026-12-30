extends RefCounted
# Z 642 uses a procedural, depth-separated hydraulic basin and breaker.
# Legacy atlas accessors remain available for compatibility. Only the ritual is shared.
const Ritual=preload("ritual.gd")
const W=320
const H=180
var arms=Ritual.pixelmark()
var atlases:Dictionary={}
var metas:Dictionary={}
func load_assets()->bool:
 if not atlases.is_empty():return true
 metas=JSON.parse_string(FileAccess.get_file_as_string(get_script().resource_path.get_base_dir()+"/atlas.json"))
 for id in metas:
  var tex:Texture2D=load(get_script().resource_path.get_base_dir()+"/"+str(id)+".png")
  if tex==null:return false
  var im:Image=tex.get_image()
  if im==null or im.is_empty():return false
  im.convert(Image.FORMAT_RGBA8)
  atlases[id]=im
 return true
func smooth(a:float,b:float,v:float)->float:
 var q=clampf((v-a)/(b-a),0.,1.)
 return q*q*(3.-2.*q)
func sprite(id:String,j:int)->Image:
 var m:Dictionary=metas[id]
 var w:int=int(m.w)
 var h:int=int(m.h)
 var col:int=int(m.columns)
 return atlases[id].get_region(Rect2i((j%col)*w,int(j/col)*h,w,h))
func stamp(dst:Image,im:Image,p:Vector2i)->void:
 var extent=Rect2i(p,im.get_size()).intersection(Rect2i(0,0,W,H))
 if extent.size.x<=0 or extent.size.y<=0:return
 dst.blend_rect(im,Rect2i(extent.position-p,extent.size),extent.position)
func render(kind:String,t:float,caster_foot:Vector2,target_foot:Vector2,trainer_torso:Vector2i,caster_torso:Vector2i,hit_resolved:bool,hit_foot:Vector2,body_height:float=11.)->Dictionary:
 var b=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
 var f=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
 if t>=20 and t<69:
  var a=Ritual.strength(t-20)
  Ritual.draw_to(f,arms,trainer_torso,a)
  Ritual.draw_to(f,arms,caster_torso,a)
 if t>=73 and t<177:
  preload("breaker63.gd").surge(b,f,caster_foot,target_foot,hit_foot,t,hit_resolved)
 return {"back":b,"front":f,"caster_display":caster_foot,"target_display":target_foot,"caster_alpha":1.,"target_alpha":1.,"target_scale":Vector2.ONE,"supported":true,"approved":false}
