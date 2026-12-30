extends RefCounted
# PixelFX generated texture frames. Only position, uniform scale, rotation and alpha
# are computed here. No hand drawn attack pixels, no stretch based on range.
const CELL=176
const COLS=8
var imgs:Dictionary={}
var frames={"orb":30,"drake":36,"impact":45,"ground":45}
var tile_cache:Dictionary={}
func load_assets()->bool:
    for k in frames:
        var p=get_script().resource_path.get_base_dir()+"/"+k+".png"
        var tex=load(p) if ResourceLoader.exists(p) else null
        var im:Image=tex.get_image() if tex is Texture2D else null
        if im==null or im.is_empty():im=Image.load_from_file(p)
        if im==null or im.is_empty():return false
        im.convert(Image.FORMAT_RGBA8)
        imgs[k]=im
    return true
func ramp(a:float,b:float,t:float)->float:
    return smoothstep(a,b,t)
func paint(dest:Image,k:String,no:int,at:Vector2,scale:float=1.,angle:float=0.,alpha:float=1.):
    if alpha<.015:return
    var n=clampi(no,0,int(frames[k])-1)
    var key="%s:%d"%[k,n]
    var data:Dictionary
    if tile_cache.has(key):data=tile_cache[key]
    else:
        var t=imgs[k].get_region(Rect2i((n%COLS)*CELL,(n/COLS)*CELL,CELL,CELL))
        data={"im":t,"bounds":t.get_used_rect()}
        tile_cache[key]=data
    var im:Image=data.im
    var rr:Rect2i=data.bounds
    if rr.size.x<=0 or rr.size.y<=0:return
    var center=Vector2(CELL*.5,CELL*.5)
    var lo=Vector2(INF,INF)
    var hi=Vector2(-INF,-INF)
    for v in [Vector2(rr.position),Vector2(rr.end),Vector2(rr.position.x,rr.end.y),Vector2(rr.end.x,rr.position.y)]:
        var q=at+(v-center).rotated(angle)*scale
        lo=lo.min(q)
        hi=hi.max(q)
    var l=Vector2i(lo.floor()).clamp(Vector2i.ZERO,dest.get_size())
    var h=Vector2i(hi.ceil()+Vector2.ONE).clamp(Vector2i.ZERO,dest.get_size())
    for y in range(l.y,h.y):
        for x in range(l.x,h.x):
            var p=Vector2i((center+(Vector2(x,y)-at).rotated(-angle)/scale).round())
            if not rr.has_point(p):continue
            var c=im.get_pixelv(p)
            if c.a>.0:
                c.a*=alpha
                dest.set_pixel(x,y,dest.get_pixel(x,y).blend(c))
func flight(p:Vector2,target:Vector2,t:float)->Vector2:
    var distance=p.distance_to(target)
    var q=clampf(t,0.,1.)
    # Lift is in screen-vertical independent of the real arena direction; no
    # rotation/stretch of an entire scene. For each flight frame rotate around nose.
    var height=minf(17.,distance*.21)
    return p.lerp(target,q)+Vector2(0,-height*sin(PI*q))
func draw(back:Image,front:Image,t:float,p:Vector2,release:Vector2,target_body:Vector2,foot:Vector2,hit_resolved:bool)->void:
    var d=(target_body-release).normalized()
    if d.length()<.001:d=Vector2.RIGHT
    var start=release+d*4
    var distance=start.distance_to(target_body)
    var s=clampf(.94+distance*.004,1.06,1.28)
    if t<96:
        # Same attribute's own orb only after common emblem has finished.
        var q=ramp(76.,95.,t)
        paint(back,"orb",int((t-69)*1.4)%30,start,.52+.60*q,0.,q*.75)
        paint(front,"orb",int((t-69)*1.4)%30,start,.47+.53*q,0.,q)
    elif t<131.:
        var q=pow(clampf((t-96.)/35.,0.,1.),1.30)
        var prev=flight(start,target_body,maxf(0.,q-.035))
        var now=flight(start,target_body,q)
        var next=flight(start,target_body,minf(1.,q+.035))
        var angle=(next-prev).angle()
        var born=ramp(96.,105.,t)
        if t<106:paint(back,"orb",int(t*1.8)%30,now,1.08,.0,1-born)
        # Travel turns with the projected aim and retains intrinsic proportions.
        # Close range receives a uniformly smaller wyvern, never a short/fat picture.
        paint(back,"drake",int((t-96.)*1.6)%36,now-d*7.,s*(.68+.38*born),angle,born*.28)
        paint(front,"drake",int((t-96.)*1.6)%36,now,s*(.65+.35*born),angle,born)
    elif hit_resolved and t<178.:
        # No apparent hit shock before native hit event, no explosion for MISS.
        var age=t-131.
        if age<36.:paint(back,"ground",int(age),foot,.86,0.,.79*(1.-ramp(22.,36.,age)))
        paint(front,"impact",int(age),target_body,1.04,0.,1.-ramp(33.,47.,age))
