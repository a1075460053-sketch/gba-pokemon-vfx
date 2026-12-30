extends RefCounted
# Exact approved 719 effect-only atlas (no actors or room), nearest-neighbor horizontal/diagonal reprojection.
# Source plate calibrated for 126,108->194,108; outlying directions/distances
# keep upright cloud/charge/impact stamps separate from the connection beam.
const Warp=preload("anchor_warp.gd")
const Ritual=preload("../z_live/ritual.gd")
const Rainbow=preload("cap719_rainbow_live.gd")
var rainbow=Rainbow.new()
var tiles:Image
var continued:Image
var motion:Dictionary
var mark:Image=Ritual.pixelmark()
func load_assets()->bool:
 var p=get_script().resource_path.get_base_dir()
 tiles=load_image(p+"/fx719.png")
 continued=load_image(p+"/continued719.png")
 motion=JSON.parse_string(FileAccess.get_file_as_string(p+"/motion719.json"))
 return not tiles.is_empty() and not continued.is_empty() and motion.has("track")
func ramp(f:float,a:float,b:float)->float:
 return Ritual.ramp(f,a,b)
func render(f:int,source:Vector2,target:Vector2,trainer_torso:Vector2i,body_torso:Vector2i,hit_resolved:bool,tracked_body:Vector2=Vector2(INF,INF),cast_aim:Vector2=Vector2(INF,INF))->Dictionary:
 var layer=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 var front=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 var pos=source
 var delta=target-source

 var supported=delta.length()>=1.


 if f<0 or f>=162:return {"back":layer,"front":front,"caster_display":pos,"supported":supported}
 if f<43:
  Ritual.draw_to(front,mark,trainer_torso,Ritual.strength(f))
  Ritual.draw_to(front,mark,body_torso,Ritual.strength(f))
 if not supported:return {"back":layer,"front":front,"caster_display":pos,"supported":false}
 # Vertical lift only. Never apply the old screen-space x track to the fighter.
 var lift=clampf(source.y-32.,12.,43.)*smoothstep(53.,81.,float(f))*(1.-smoothstep(146.,161.,float(f)))
 pos=source-Vector2(0,lift)
 if f>=43 and f<156:
  var fx=tiles.get_region(Rect2i((f%12)*288,floori(f/12.)*180,288,180))
  thunderhead(layer,source,cast_aim if cast_aim.is_finite() else target,f)
  var center=pos-Vector2(0,9)
  var target_body=tracked_body if tracked_body.is_finite() else target+Vector2(0,-9)
  var world_root=center+center.direction_to(target_body)*5.
  var gain=smoothstep(43.,53.,float(f))*(1.-smoothstep(105.,130.,float(f)))
  if f<87:
   # Leave no rectangular part of the old plate near the cloud ceiling.
   var track=motion.track[f]
   var pivot=Vector2(126.+track[0],108.+track[1])
   var local=Vector2i(pivot)-Vector2i(0,9)
   for dy in range(-19,20):
    for dx in range(-19,20):
     var radius=Vector2(dx,dy).length()
     if radius>=19.:continue
     var sample=local+Vector2i(dx,dy)
     if not Rect2i(0,24,288,156).has_point(sample):continue
     var color=fx.get_pixelv(sample)
     if color.a>.01:rainbow.put(layer,Vector2i(center.round())+Vector2i(dx,dy),Color(color,color.a*(1.-smoothstep(12.,19.,radius))))
   if f>=63 and center.y>22.:
    var top=Vector2(center.x+9.*sin(float(f)*.09),12.)
    var edge=rainbow.jagged(top,center,2.,8712+int(f/3))
    var pulse=rainbow.segment(edge,smoothstep(78.,87.,float(f)),smoothstep(63.,74.,float(f)))
    rainbow.poly(layer,pulse,Color("ffc825"),.48,2)
    rainbow.poly(layer,pulse,Color("fff9ac"),1.,0)
  rainbow.corona(layer,center,f,gain)
  if f>=87:
   rainbow.render(front,world_root,target_body,f)
   if f>=114 and hit_resolved:
    var impact_plate=fx.get_region(Rect2i(170,20,118,160))
    if f==114:impact_plate.fill_rect(Rect2i(0,0,12,160),Color.TRANSPARENT)
    Warp.stamp(layer,impact_plate,target-Vector2(24,88))

 return {"back":layer,"front":front,"caster_display":pos,"supported":true,"title_alpha":ramp(f,60,63)*(1.-ramp(f,94,99))}

func load_image(path:String)->Image:
 var r=load(path) if ResourceLoader.exists(path) else null
 if r is Texture2D:
  var im:Image=r.get_image()
  if im!=null and not im.is_empty():return im
 return Image.load_from_file(path)

# Camera-relative ceiling. Columns advect under the same wind but with depth
# parallax. The lower lobes form at charge and are lit by the actual discharge.
func thunderhead(img:Image,p:Vector2,q:Vector2,f:int):
 var g:=smoothstep(43.,73.,float(f))*(1.-smoothstep(127.,155.,float(f)))
 if g<.005:return
 var cx:=lerpf(p.x,q.x,.34)
 var wind:=1. if q.x>=p.x else -1.
 var tick:=float(f-43)
 for layer in range(3):
  var drift:=wind*(.14+layer*.17)*tick
  var extent:float=(47.+125.*g)*(1.-layer*.06)
  var rad:=float(16+layer*3)
  for x in range(maxi(0,int(cx-extent)),mini(320,int(cx+extent)+1)):
   var a:=smoothstep(0.,.34,1.-absf(x-cx)/extent)
   var col:=floori((x-drift)/rad)
   var level:=0.
   for n in range(col-1,col+2):
    var seed:=float(n*13+layer*7)
    var rel:float=(x-drift-(n+.5)*rad)/rad
    var lobe:=sqrt(maxf(0.,.64-rel*rel))
    level=maxf(level,lobe*(9.+3.*sin(seed+tick*.039))+sin(seed*.72)*2.6)
   var depth:=roundi((12.+level-layer*4.5+sin(.063*x-.025*tick)*2.)*a*g)
   if depth<=0:continue
   var flash:=maxf(0.,sin(float(f)*.31-.055*x))*.52*smoothstep(65.,91.,f)
   var base:=Color("666593") if layer==0 else Color("434864") if layer==1 else Color("2b3249")
   for y in depth:
    var c:=base
    var h:=depth-y
    if h<=2:c=c.lerp(Color("c7bde8"),.38+flash*.53)
    elif h<5:c=c.lerp(Color("aca3da"),.15+flash*.31)
    img.set_pixel(x,y,Color(c,minf(1.,a*g*1.4)))
