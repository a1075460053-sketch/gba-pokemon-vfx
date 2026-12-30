extends RefCounted
const Warp=preload("anchor_warp.gd")
const Ritual=preload("../z_live/ritual.gd")
var mark:Image=Ritual.pixelmark()
var tiles:Image
var roll:Image
var flight:Array=[]
var current=preload("cap719_rainbow_live.gd").new()
func load_assets()->bool:
 var path=get_script().resource_path.get_base_dir()
 tiles=load_image(path+"/fx658.png")
 roll=load_image(path+"/roll658.png")
 flight=JSON.parse_string(FileAccess.get_file_as_string(path+"/flight.json"))
 return not tiles.is_empty() and not roll.is_empty() and flight.size()==144
func render(f:int,source:Vector2,target:Vector2,trainer_torso:Vector2i,caster_torso:Vector2i,hit_resolved:bool)->Dictionary:
 var back=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 var front=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 var pos=source
 var sprite:Image=null
 var d=target-source
 var old_axis=absf(d.x)>=24. and absf(d.y)<=absf(d.x)*1.5
 var supported=d.length()>=1.
 var axis=d.normalized()
 if f<0 or f>=151:return {"back":back,"front":front,"caster_display":pos,"roll_tile":sprite,"supported":supported,"approved":false}
 if f<43:
  var a=Ritual.strength(f)
  Ritual.draw_to(front,mark,trainer_torso,a)
  Ritual.draw_to(front,mark,caster_torso,a)
 if not supported:return {"back":back,"front":front,"caster_display":pos,"roll_tile":sprite,"supported":false,"approved":false}
 var scale_x=d.x/60.
 var off=Vector2.ZERO
 if f>=56 and f<144:
  off=Vector2(flight[f][0],flight[f][1])
  pos=source+Vector2(off.x*scale_x,off.y+off.x/60.*d.y) if old_axis else source+axis*(off.x/60.*d.length())+Vector2(0,off.y)
 if f>=80 and f<114:
  var i=f-80
  sprite=roll.get_region(Rect2i((i%12)*32,floori(i/12.)*32,32,32))
  if d.x<0:sprite.flip_x()
 if f>=43 and f<144:
  var plate=tiles.get_region(Rect2i((f%12)*192,floori(f/12.)*136,192,136))
  if old_axis and absf(scale_x)>=.8 and absf(scale_x)<=1.25 and absf(d.y/60.)<=.30:
   # Keep all approved normal-horizontal raster arithmetic exactly unchanged.
   for y in 180:
    for x in 320:
     var lx=(float(x)-source.x)/scale_x+60.
     if lx<0. or lx>=192.:continue
     var ly=float(y)-source.y+92.-(lx-60.)/60.*d.y
     if ly<0. or ly>=136.:continue
     var c=plate.get_pixel(roundi(clampf(lx,0,191)),roundi(clampf(ly,0,135)))
     if not hit_resolved and f>=114:continue
     if c.a>0.:back.set_pixel(x,y,c)
  elif old_axis:
   # Exact approved normal-axis plate retained inside the ordinary scale range.
   # At extremes keep the rolling envelope / impact on its own actual anchor,
   # never stretch the entire effect with the distance between combatants.
   var saturated_x=clampf(absf(scale_x),.8,1.25)*signf(scale_x)
   var saturated_y=clampf(d.y/60.,-.30,.30)
   var local_anchor=Vector2(60,92)+off if f<114 else Vector2(120,92)
   var world_anchor=pos if f<114 else target
   for y in 180:
    for x in 320:
     var lx=(float(x)-world_anchor.x)/saturated_x+local_anchor.x
     if lx<0. or lx>=192.:continue
     var ly=float(y)-world_anchor.y+local_anchor.y-(lx-local_anchor.x)*saturated_y
     if ly<0. or ly>=136.:continue
     var c=plate.get_pixel(roundi(clampf(lx,0,191)),roundi(clampf(ly,0,135)))
     if not hit_resolved and f>=114:continue
     if c.a>0.:back.set_pixel(x,y,c)
  elif hit_resolved or f<114:
   # End-on effects retain native pixel size. The moving wake rotates along
   # the real flight; stationary charge and impact remain upright.
   var la=Vector2(60,92)+off if f<114 else Vector2(120,92)
   var wa=pos if f<114 else target
   if f>=80 and f<114:
    Warp.blend(back,plate,la,wa,la+Vector2(60,0),wa+axis*60.)
   else:
    if d.x<0.:
     plate.flip_x()
     la.x=191.-la.x
    Warp.stamp(back,plate,wa-la)
 # Sample previous actual roll poses. The broken arcs retain their origin
 # when the roll dives, rather than rotating a rigid streak with the body.
 if f>=56 and f<114:
  var body=pos-Vector2(0,10)
  var gain=smoothstep(56.,77.,float(f))
  current.corona(back,body,f,gain)
  if f>=80:
   for j in 3:
    var path=PackedVector2Array()
    for k in range(0,mini(14,f-75),2):
     var row=flight[f-k]
     var prev=source+d*float(row[0])/60.+Vector2(0.,float(row[1])-10.)
     var wave=Vector2.from_angle(float(f-k)*.48+j*TAU/3.)*(10.-k*.54)
     path.append(prev+wave)
    current.poly(back,path,Color("e58c17"),.54,2)
    current.poly(back,path,Color("fff497"),.97,0)
    if path.size()>1 and j>0:
     var arc=current.jagged(path[0],path[-1],1.9,f/2+j*479)
     current.poly(back,arc,Color("fffbd3"),.96,0)
 if f>=114 and f<142 and hit_resolved:
  var q=clampf((f-114.)/28.,0.,1.)
  var at=target-Vector2(0,10)
  for j in 10:
   var v=Vector2.from_angle(j*TAU/10.+.14*sin(j*9.1))
   var r=(24.+17.*absf(sin(j*5.)))*(1.-pow(1.-q,3.))
   var arc=current.jagged(at+v*(5.+r*.24),at+v*r,2.,f/3+812*j)
   var seg=current.segment(arc,smoothstep(.31,.99,q),1.)
   current.poly(front,seg,Color("ffb31b"),.82*(1.-q),1)
   current.poly(front,seg,Color("fff79b"),1.-q,0)
 return {"back":back,"front":front,"caster_display":pos,"roll_tile":sprite,"supported":true,"approved":false,"title_alpha":Ritual.ramp(f,35,42)*(1.-Ritual.ramp(f,64,70))}

func load_image(path:String)->Image:
 var r=load(path) if ResourceLoader.exists(path) else null
 if r is Texture2D:
  var im:Image=r.get_image()
  if im!=null and not im.is_empty():return im
 return Image.load_from_file(path)
