extends RefCounted
# Visual-only source adapter. Call on actual presentation clock, not physics frame.
# 320x180 transparent layers in game world pre-camera pixels.
# A caller renders actual actors between back and front and can apply optional display
# offsets; never mutate authoritative state. No fake hit, PP, pose, or camera authority.
const Ritual=preload("ritual.gd")
const Kernels={
 "flying":preload("flying/kernel.gd"),
 "ground":preload("ground_approved/kernel.gd"),
 "fight":preload("fight/kernel.gd"),
 "psychic":preload("psychic/kernel.gd"),
 "fairy":preload("fairy/kernel.gd"),
 "dark":preload("dark/kernel.gd")
}
var kernels:Dictionary={}
var marker:Image=Ritual.pixelmark()
func load_assets()->bool:
 for k in Kernels:
  var item=Kernels[k].new()
  if not item.load_assets():return false
  kernels[k]=item
 return true
func supported(kind:String)->bool:
 return kernels.has(kind)
func blank()->Image:
 return Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
func render(kind:String,t:float,p:Vector2,foot:Vector2,trainer_torso:Vector2i,caster_torso:Vector2i,hit_resolved:bool,hit_foot:Vector2,body_height:float=11.,preview_dark:bool=false,live_foot:Vector2=Vector2(INF,INF),hit_off:Vector2=Vector2(0,-11),release_anchor:Vector2=Vector2(INF,INF))->Dictionary:
 # t is original 30fps presentation frame, start ritual freeze at frame20.
 # hit_resolved only true for actual native Hit, hit_foot captured from event.
 # For multi-target render one shared cast and terminal anchors per native event
 # (dedup by event id in caller); do not repeat prelude per target.
 var back=blank()
 var front=blank()
 var pos=p
 var target_pos=live_foot if live_foot.is_finite() else foot
 var caster_visible=1.
 var target_visible=1.
 var target_scale=Vector2.ONE
 if t>=20 and t<69:
  var a=Ritual.strength(t-20)
  Ritual.draw_to(front,marker,trainer_torso,a)
  Ritual.draw_to(front,marker,caster_torso,a)
 if t<69 or t>=178 or not supported(kind):return {"back":back,"front":front,"caster_display":pos,"target_display":target_pos,"caster_alpha":caster_visible,"target_alpha":target_visible,"target_scale":target_scale,"supported":supported(kind)}
 var k=kernels[kind]
 k.current_frame=roundi(t)
 var e=foot-Vector2(0,body_height)
 var u=(foot-p).normalized()
 if u.length()<.001:u=Vector2.RIGHT
 var direction=-1. if u.x<0 else 1.
 var alpha=1-k.smooth(151,173,t)
 var impact=hit_foot if hit_resolved else foot
 var ie=impact+hit_off
 match kind:
  "flying":
   if t>=70 and t<104:k.flying_launch(back,p,t)
   if t>=80 and t<110:
    var ascend=k.smooth(80,107,t)
    pos=p-u*18*ascend+Vector2(0,-145*ascend)
   elif t>=110 and t<132:
    var q=clampf((t-110)/18,0,1)
    var start=impact-u*84+Vector2(0,-126)
    pos=start.lerp(impact,q*q)
    var strength=k.smooth(.02,.51,q)
    k.flying_wake(back,pos,impact-start,strength,t)
    k.flying_wake(front,pos,impact-start,strength,t,true)
   elif t>=132 and t<162:
    pos=impact.lerp(p,k.smooth(142,162,t))
    if hit_resolved:
     preload("../z_basin63.gd").fracture(back,front,impact,p,t-132.)
  "ground":
   if t>=82:
    pos=p+Vector2(0,16*k.smooth(82,101,t))
    if t>=100 and t<124:caster_visible=0.
    # Original approved world-axis projection and near/far depth split.
    k.ground_surface(back,p,impact,t)
    k.fault_dust(back,(impact-Vector2(48,56))/Vector2(224,94),t,false)
    k.ground_ridges(back,impact,t,false)
    k.ground_fragments(back,p,impact,t,false)
    k.ground_ridges(front,impact,t,true)
    k.fault_dust(front,(impact-Vector2(48,56))/Vector2(224,94),t,true)
    k.ground_fragments(front,p,impact,t,true)
    if t>=123:
     pos=impact.lerp(p,k.smooth(147,166,t))
     if t<145:pos.y-=12*sin(PI*clampf((t-123)/22,0,1))
  "fight":
   if t>=84 and t<164:
    for i in range(8):
     var dt=t-84-i*8
     if dt>=0 and dt<17:
      var aim=ie+Vector2(0,(-1 if i%2==0 else 1)*7)
      var at=p.lerp(aim,k.smooth(0,7,dt))
      k.draw_fx(front,"megapunch",clampi(int(dt),0,16),at,1.12 if i<7 else 1.8,1-k.smooth(11,17,dt))
      if dt>=7 and hit_resolved:k.draw_fx(front,"blunt-hit",int(dt-7),aim,.65 if i<7 else 1.,1-k.smooth(13,17,dt))
    pos=p+u*6*sin(t*.7)+Vector2(0,-2*absf(sin(t*.7)))
  "psychic":
   if t>=82 and t<178:
    var a=k.smooth(82,94,t)*(1-k.smooth(160,177,t))
    k.field(back,e+Vector2(-12*direction,-5),68,a*.95,t,Color8(151,50,208))
    k.draw_fx(back,"rune-circle",int(t-82)*2,foot,.78,a*.83)
    if t<96:target_pos=foot+Vector2(0,-19*k.smooth(82,96,t))
    elif t<111:target_pos=(foot+Vector2(0,-19)).lerp(foot+Vector2(-45*direction,-30),k.smooth(96,111,t))
    elif t<126:target_pos=(foot+Vector2(-45*direction,-30)).lerp(foot+Vector2(38*direction,-30),k.smooth(111,126,t))
    elif t<145:target_pos=(foot+Vector2(38*direction,-30)).lerp(foot,k.smooth(126,145,t))
    else:
     # Finish the approved psychic recoil around the real Hit and blend back
     # to the current authoritative victim, rather than the stale Cast aim.
     var rec_foot=hit_foot.lerp(live_foot,k.smooth(145,157,t)) if hit_resolved and live_foot.is_finite() else foot
     target_pos=rec_foot+Vector2(0,-6*sin(PI*k.smooth(145,157,t)))
    for j in range(4):
     var dt=t-[90,110,125,145][j]
     if dt>=0 and dt<22:
      var h=target_pos-Vector2(0,12)
      if j==0:h=p-Vector2(0,12)
      k.draw_fx(front,"mana-burst",int(dt*2),h+Vector2(0,12),.82 if j<3 else 1.12,1-k.smooth(14,22,dt))
      if j>0 and dt<9 and hit_resolved:k.draw_fx(front,"blunt-hit",int(dt*2),ie+Vector2(0,6),.48 if j<3 else .72,1-k.smooth(4,9,dt))
    for ht in [87.,107.,122.,143.]:k.pulse_fringe(front,target_pos+Vector2(0,-11),t,ht)
    for j in range(3):
     var q=k.smooth(82+j*3,96+j*3,t)
     var rad=16+8*j+5*sin(t*.23+j)
     var f=1-k.smooth(141+j*2,152+j*3,t)
     k.ring(front,target_pos+Vector2(0,-12),rad,rad*.62,Color(.76,.46,1.,.62*q*f),.62,t*.09+j*.18)
    pos=p+Vector2(0,-4*sin(PI*clampf((t-81)/23,0,1)))
  "fairy":
   if t>=82 and t<178:
    var a=k.smooth(82,94,t)*(1-k.smooth(162,177,t))
    k.field(back,e,61,a,t,Color8(105,128,235))
    k.stellar_light(back,e,54,a*.72,t*.03)
    k.draw_fx(back,"star-fall",int(fposmod(t-82,60.)),foot,.79,a*.86)
    if t<103:pos=p.lerp(foot+Vector2(16*direction,-20),k.smooth(82,103,t))
    elif t<120:pos=foot+Vector2(16*direction*cos(PI*k.smooth(103,120,t)),-21+5*sin(PI*k.smooth(103,120,t)))
    elif t<132:pos=(foot+Vector2(-16*direction,-21)).lerp(foot+Vector2(-41*direction,-43),k.smooth(120,132,t))
    elif t<146:pos=(foot+Vector2(-41*direction,-43)).lerp(impact,k.smooth(132,146,t))
    else:pos=impact.lerp(p,k.smooth(146,167,t))
    for j in range(34):
     var q=fposmod(t*.043+k.rand(j*21+4),1.)
     var angle=k.rand(j*23+9)*TAU+q*1.5
     var rad=(12+k.rand(j*51+2)*42)*(1-.42*q)
     var c=e+Vector2(cos(angle)*rad,sin(angle)*rad*.63)
     if q<.8 and j%3==0:k.star(front,c,2.5+3.5*k.rand(j+11),-PI/2+t*.035)
     elif q<.85:
      var co=Color8(242,216,255)
      co.a=a*(.2+.7*(1-q))
      k.pixel(front,Vector2i(c.round()),co)
    if t>=132 and t<157:
     var h=k.smooth(132,146,t)
     var star_at=pos+Vector2(0,-12) if t<146 else ie
     var bloom=1-k.smooth(151,157,t)
     k.stellar_light(front,star_at,34+13*h,bloom,t*.07)
     k.star(front,star_at,(9+17*h)*bloom,-PI/2+t*.035)
     if t>=146 and hit_resolved:
      k.draw_fx(front,"mana-burst",int((t-146)*3),impact,.94,1-k.smooth(157,168,t))
      k.draw_fx(front,"blunt-hit",int((t-146)*1.3),impact-Vector2(0,2),.62,1-k.smooth(153,159,t))
    if t>=144:k.draw_fx(front,"star-fall",int((t-144)*2),impact,.99,1-k.smooth(160,173,t))
  "dark":
   var start=(release_anchor if release_anchor.is_finite() else p+Vector2(9*direction,-8))+Vector2(0,-23)
   var hole=e-Vector2(u.x*38.,u.y*10.)+Vector2(0,-14)
   var at=start.lerp(hole,k.smooth(91,105,t))
   if t>=80 and t<111:
    var ss=.10+.29*k.smooth(78,90,t)
    k.draw_fx(front,"z-eclipse-vortex",int(t-79)*2,at+Vector2(0,62*ss),ss,1-k.smooth(105,111,t))
   if t>=104 and t<158:
    var r=(11+18*k.smooth(105,118,t))*(1-k.smooth(150,158,t))
    var live=k.smooth(104,114,t)*(1-k.smooth(151,158,t))
    k.field(back,hole,66.,live*.70,t,Color8(142,24,42))
    k.accrete(back,hole,r,t-103,live,false)
    k.eclipse_mass(back,hole,r,t,live)
    var raw=clampf((t-107)/45,0,1)
    var pull=pow(raw,1.75)
    if hit_resolved or preview_dark:
     var target_base:=hit_foot if hit_resolved else (live_foot if live_foot.is_finite() else foot)
     target_pos=target_base.lerp(hole+Vector2(0,8),pull)+Vector2(5*direction*sin(raw*PI)*(1-pull),-12*sin(pull*PI))
     var swallow=k.smooth(.66,1,pull)
     var stretch=sin(raw*PI)*.39
     target_scale=Vector2((1+stretch)*(1-.69*swallow),(1-.11*stretch)*(1-.69*swallow))
     target_visible=1-k.smooth(.8,1,pull)
    k.accrete(front,hole,r,t-103,live,true)
   if t>=155 and hit_resolved:
    k.collapse_fx(front,int((t-155)*3.4),hole+Vector2(0,29),.49,1-k.smooth(169,177,t))
    if t<161:k.eclipse_mass(front,hole,5*(1-k.smooth(155,161,t)),t,1-k.smooth(158,161,t))
    target_visible=k.smooth(164,177,t)
   pos=p+Vector2(0,-8*sin(PI*k.smooth(78,97,t)))
 if t>=170:pos=p
 if not hit_resolved and not (kind in ["dark","psychic"] and preview_dark):
  target_pos=live_foot if live_foot.is_finite() else foot
  target_visible=1.
  target_scale=Vector2.ONE
 return {"back":back,"front":front,"caster_display":pos,"target_display":target_pos,"caster_alpha":caster_visible,"target_alpha":target_visible,"target_scale":target_scale,"supported":true}
