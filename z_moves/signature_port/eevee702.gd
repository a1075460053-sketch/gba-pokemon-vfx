extends RefCounted
# World-space only. The battle owns the camera, opponent, floor, HUD and time.
# Each row is a runner's destination relative to the caster, entry, duration,
# route bend, first frame, and the colour of the energy they lend.
const EeveeBoost=preload("evoboost_view.gd")
const Ritual=preload("../z_live/ritual.gd")
const FORMS=["vaporeon","jolteon","flareon","espeon","umbreon","leafeon","glaceon","sylveon"]
# Destination relative to caller, origin in normalized gym view, frame duration,
# curve bend, launch frame, energy hue. The ordinary scene uses screen floor x48..272/y56..150.
const ROUTES=[
    [Vector2(-33,1),Vector2(0.09,.40),34,3.0,45,"3fbfea"],
    [Vector2(-24,-21),Vector2(0.10,.10),37,-8.0,44,"ffcf27"],
    [Vector2(-1,-27),Vector2(.37,.04),30,-5.0,49,"ff652d"],
    [Vector2(25,-22),Vector2(.66,.04),35,7.0,47,"cfa4f8"],
    [Vector2(35,0),Vector2(.78,.30),37,-6.0,44,"8072dd"],
    [Vector2(27,19),Vector2(.86,.83),34,6.0,52,"9ae942"],
    [Vector2(2,27),Vector2(.43,.96),31,4.0,53,"a9edff"],
    [Vector2(-25,20),Vector2(.12,.87),32,-5.0,50,"ff91bd"]]
var held_caller_cell:int=6
var runner_states:Array=[]
var last_seen:Array=[]
var seen_ever:Array=[]
var route_debug_only=false
const STATS=["attack","defense","spAttack","spDefense","speed"]
# The original paths and colours are unchanged. Temporal separation is explicit:
# all beams complete before any source converts, and each source completes
# conversion before its own ball starts following that exact same light path.
const INTRO_END=120
const LAND=156
const LENGTH=204
const BEAM_START=94
const BEAM_READY=108
const CONVERT_START=125
const CONVERT_END=132
const TRAVEL_START=136
const TRAVEL_END=152
const GOLD=Color("ffbf3d")
const MILK=Color("fffbd4")
var pic=Image.create(320,180,false,Image.FORMAT_RGBA8)
var cels=[]
var poses={}
var paths=[]
var previous=[]
var delta=[]
var cache={}
var dusk=0.
var seen=0
var settled=0
var variant=-1
var channel_floor=0.
var available=[]

func u(t,a,b):return clampf(float(t-a)/(b-a),0.,1.)

func stage_ramp(t,a,b):
    var k=u(t,a,b)
    return k*k*(3.-2.*k)

func dot(p,c):
    var x=roundi(p.x)
    var y=roundi(p.y)
    if x>=0 and x<320 and y>=0 and y<180:
        pic.set_pixel(x,y,pic.get_pixel(x,y).blend(c) if c.a<.999 else c)

func stamp(im,p):
    pic.blend_rect(im,Rect2i(Vector2i.ZERO,im.get_size()),Vector2i(p.round()))

func star(p,col,r):
    if r<.4:return
    for i in range(1,roundi(r)+1):
        var c=col.lerp(MILK,1.-i/r) if r>i else col
        dot(p+Vector2(0,i),c)
        dot(p-Vector2(0,i),c)
        if i<=r*.7:
            dot(p+Vector2(i,0),c)
            dot(p-Vector2(i,0),c)
    dot(p,Color.WHITE)

func light(p,r,c,a):
    if a<.03:return
    var key=Vector3i(c.to_rgba32(),r,roundi(a*12))
    if not cache.has(key):
        var im=Image.create(r*2+1,r*2+1,false,Image.FORMAT_RGBA8)
        for y in range(-r,r+1):
            for x in range(-r,r+1):
                var v=maxf(0.,1.-sqrt(float(x*x+y*y))/r)
                if v>0:im.set_pixel(x+r,y+r,Color(c,v*v*key.z/12.))
        cache[key]=im
    stamp(cache[key],p-Vector2(r,r))

func shade(p,a):
    for y in range(-1,2):
        var w=7-2*abs(y)
        for x in range(-w,w+1):
            dot(p+Vector2(x,y),Color(.06,.14,.16,a*.31))

func character(p,cel,tint=Color.WHITE,mix=0.,alpha=1.):
    var im=cels[cel]
    if mix>0. or alpha<1.:
        var key=Vector3i(cel+8*(variant+1),tint.to_rgba32(),roundi(mix*100.))
        if alpha==1. and poses.has(key):
            stamp(poses[key],p-Vector2(16,30))
            return
        im=im.duplicate()
        for y in range(0,32):
            for x in range(0,32):
                var c=im.get_pixel(x,y)
                if c.a>0:
                    var value=mix*(.50+.5*c.v)
                    im.set_pixel(x,y,Color(c.lerp(tint,value),alpha))
        if alpha==1.:poses[key]=im
    stamp(im,p-Vector2(16,30))

func normal_facing(face:Vector2)->int:
    return (0 if face.y>0 else 2) if absf(face.y)>absf(face.x)*.87 else (6 if face.x>0 else 4)

func runner_pose(i:int,f:int)->Dictionary:
    var a=ROUTES[i]
    var block=paths[i]
    var t=f-int(a[4])
    var k=u(t,0,int(a[2]))
    var movement=k*(1.24-.24*k)
    var point=Vector2(block[0]).bezier_interpolate(Vector2(block[0]).lerp(block[1],.6667),Vector2(block[2]).lerp(block[1],.6667),block[2],movement)
    var face=(Vector2(block[1])-Vector2(block[0])).lerp(Vector2(block[2])-Vector2(block[1]),movement)
    var done=t>=int(a[2])
    if done:face=Vector2(block[2])-Vector2(block[1])
    var hop=sin(PI*float(t%6)/6.)*1.65 if t>=0 and not done else 0.
    # Establish a beam while the source is still recognizable, then dissolve and travel.
    var delay=i%3
    var beam=stage_ramp(f,BEAM_START+delay,BEAM_READY+delay)
    var opacity=1.-stage_ramp(f,CONVERT_START+delay,CONVERT_END+delay)
    var charge=stage_ramp(f,CONVERT_START+delay,CONVERT_END+delay)
    var travel=stage_ramp(f,TRAVEL_START+delay,TRAVEL_END+delay)
    var direction=normal_facing(face)
    return {"name":FORMS[i],"i":i,"entered":t>=0,"age":t,"running":t>=0 and not done,
            "settled":done,"foot":point,"body":point-Vector2(0.,hop),"facing":direction,
            "cel":direction+(floori(float(t)/3.)%2 if t>=0 and not done else 0),
            "charge":charge,"alpha":opacity,"beam":beam,"travel":travel,"color":Color(a[5])}

func color_path(a:Vector2,b:Vector2,c:Color,k:float)->void:
    var n=maxi(1,ceili(a.distance_to(b)))
    var side=(b-a).normalized().orthogonal()
    for j in range(n+1):
        var p=a.lerp(b,float(j)/n)
        dot(p+side,Color(c,k*.67))
        dot(p-side,Color(c,k*.48))
        dot(p,Color(c.lerp(MILK,.38),k))

func channel_link(row:Dictionary,f:int,caller:Vector2)->void:
    var i:int=row.i
    var beam:float=row.beam
    var travel:float=row.travel
    if beam<=.001 or not row.entered or not row.settled:return
    if not available[i] and not route_debug_only:return
    var body:Vector2=row.foot-Vector2(0,9)
    var target=caller-Vector2(0,8)
    var control=(body+target)*.5+Vector2(0,-5.-float(i%3)*1.5)
    var color:Color=row.color
    # This exact curve is both the visible first beam and the later transport path.
    var path:Callable=func(t:float):return body.lerp(control,t).lerp(control.lerp(target,t),t)
    # The advancing conversion front erases the consumed arc geometrically.
    # Bounds are parameters of the same quadratic path as the transport orb.
    var consumed:=clampf(travel,0.,1.)
    if beam>consumed+.0001:
        var last:Vector2=path.call(consumed)
        for j in range(floori(24.*consumed),24):
            var q:=minf((j+1.)/24.,beam)
            var pt:Vector2=path.call(q)
            var phase=fposmod((float(f)-BEAM_START-i%3)*.071-q+i*.24,1.)
            var head=1.-smoothstep(.0,.27,phase)
            color_path(last,pt,color.lerp(MILK,head*.77),.52+head*.47)
            last=pt
            if q>=beam:break
        var cursor=fposmod((float(f)-BEAM_START-i%3)*.071+i*.24,1.)
        if cursor<beam and cursor>consumed+.04:
            var center:Vector2=path.call(cursor)
            light(center,4,color,.86)
            star(center,color.lerp(MILK,.64),1.9)
        light(path.call(beam),4,color,.60)
    if travel>=1.:return
    var opacity=1.-float(row.alpha)
    if opacity<=.001:return
    var pos:Vector2=path.call(travel)
    light(pos,8,color,opacity*.94)
    light(pos,4,color.lerp(MILK,.52),opacity*.97)
    star(pos,color,3.*opacity)
    if travel>.85:light(target,12,color,opacity*.70)

var crew=[]
var mark:Image=Ritual.pixelmark()
func load_assets()->bool:
    var path=get_script().resource_path.get_base_dir()
    for name in FORMS:
        var sheet=load_image(path+"/"+name+".png")
        if sheet.is_empty() or sheet.get_width()!=192 or sheet.get_height()!=32:return false
        sheet.convert(Image.FORMAT_RGBA8)
        var row=[]
        for i in range(6):row.append(sheet.get_region(Rect2i(32*i,0,32,32)))
        for i in [4,5]:
            var im=row[i].duplicate()
            im.flip_x()
            row.append(im)
        crew.append(row)
        available.append(true)
    return true
func render(f:int,at:Vector2,trainer_torso:Vector2i,caster_torso:Vector2i,caster_tile:Image,actual_positive_stages:bool,actual_time_seconds:float,cache_key:String="")->Dictionary:
    var back=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
    var front=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
    # Exact source world paths; final gathering destinations relative to actual caster.
    # The host supplies eight helper sprite sheets.
    paths.clear()
    for i in 8:
        var a=ROUTES[i]
        var start=Vector2(48.,56.)+Vector2(a[1])*Vector2(224.,94.)
        var dest=(at+Vector2(a[0])).clamp(Vector2(48.,56.),Vector2(272.,150.))
        var d=dest-start
        var cp=start.lerp(dest,.56)+d.normalized().orthogonal()*float(a[3])
        paths.append([start,cp,dest])
    if f>=0 and f<LENGTH:
        pic=back
        var h=f-LAND
        var center=at-Vector2(0,8)
        var glow=stage_ramp(f,LAND-8,LAND+1)*(1.-stage_ramp(h,12,41))
        if f>LAND-9:
            for i in 8:
                var off=Vector2.from_angle(float(i)*TAU/8.+float(f)*.10)*8.
                light(center+off,18,Color(ROUTES[i][5]),glow*.60)
            light(center,12,MILK,glow*.65)
        var ordered=[]
        for i in 8:ordered.append(runner_pose(i,f))
        ordered.sort_custom(func(a,b):return Vector2(a.foot).y<Vector2(b.foot).y)
        for row in ordered:
            if not row.entered:continue
            pic=back if Vector2(row.foot).y<=at.y else front
            channel_link(row,f,at)
        for row in ordered:
            if not row.entered or row.alpha<=.001:continue
            var i:int=row.i
            pic=back if Vector2(row.foot).y<=at.y else front
            shade(row.foot,row.alpha)
            if row.running and int(row.age)%4==0:dot(row.foot+Vector2(-3,1),Color(.68,.63,.56,.28*row.alpha))
            var q:float=row.charge
            if q>0.:light(Vector2(row.body)-Vector2(0,9),14,Color(row.color),.62*q*row.alpha)
            variant=i
            cels=crew[i]
            character(row.body,row.cel,Color(row.color),.90*q,row.alpha)
            variant=-1
        Ritual.draw_to(front,mark,trainer_torso,Ritual.strength(f))
        Ritual.draw_to(front,mark,caster_torso,Ritual.strength(f))
    # Call with actual native positive 702 boost state, not a replay time inferred from animation.
    if actual_positive_stages and caster_tile!=null:
        pic=front
        for row in EeveeBoost.rows_for_tile(caster_tile,at,actual_time_seconds,.89,cache_key):dot(row.p,row.color)
    return {"back":back,"front":front,"caster_display":at,"supported":crew.size()==8,"approved":false}

func load_image(path:String)->Image:
 var r=load(path) if ResourceLoader.exists(path) else null
 if r is Texture2D:
  var im:Image=r.get_image()
  if im!=null and not im.is_empty():return im
 return Image.load_from_file(path)
