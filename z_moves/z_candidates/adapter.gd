extends RefCounted
# All SEVEN families are user-unreviewed attack candidates. No visual approval implied.
# Shares real Z presentation clock; no world changes. Empty for unsupported kinds.
const Warp=preload("../signature_port/anchor_warp.gd")
const Ritual=preload("../z_live/ritual.gd")
const Factory={"normal":preload("normal/kernel.gd"),"fire":preload("fire/kernel.gd"),"grass":preload("grass/kernel.gd"),"dragon":preload("dragon/kernel.gd"),"electric":preload("electric/kernel.gd"),"rock":preload("rock/kernel.gd"),"steel":preload("steel/kernel.gd")}
const DragonRework=preload("dragon/rework/dragon_attack.gd")
var dragon_rework=DragonRework.new()
const Rock=preload("rock/rock_attack.gd")
const Steel=preload("steel/steel_attack.gd")
var rock=Rock.new()
var steel=Steel.new()
var kernels={}
var mark:Image=Ritual.pixelmark()
func load_assets()->bool:
 if not dragon_rework.load_assets():return false
 for kind in Factory:
  var k=Factory[kind].new()
  if not k.load_assets():return false
  kernels[kind]=k
 return true
func render(kind:String,t:float,p:Vector2,target:Vector2,trainer_torso:Vector2i,caster_torso:Vector2i,hit_resolved:bool,hit_foot:Vector2,release_anchor:Vector2=Vector2(INF,INF),body_off:Vector2=Vector2(0,-11))->Dictionary:
 var back=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 var front=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 var pos=p
 if t>=20 and t<69:
  Ritual.draw_to(front,mark,trainer_torso,Ritual.strength(t-20))
  Ritual.draw_to(front,mark,caster_torso,Ritual.strength(t-20))
 var supported=kernels.has(kind)
 if not supported or t<69 or t>=178:return {"back":back,"front":front,"caster_display":pos,"supported":supported,"approved":false}
 var k=kernels[kind]
 var d=(target-p).normalized()
 if d.length()<.001:d=Vector2.RIGHT
 var signx=-1. if d.x<0 else 1.
 var foot=hit_foot if hit_resolved else target
 var release=release_anchor if release_anchor.is_finite() else p+Vector2(11*signx,-8)
 var target_body=foot+body_off
 match kind:
  "normal":
   if t<94:
    var q=k.smooth(69,93,t)
    k.draw_fx(front,"sunburst",int(t*2)%120,pos-Vector2(0,10),.44+.22*q,.49*q)
    if q>.6:k.draw_fx(back,"heavy-landing",int(5+(q-.6)*12),pos,.52,.65*q)
   elif t<109:
    var u=clampf((t-94)/14.,0.,1.)
    var q=pow(u,1.45)
    pos=p.lerp(foot-d*13,q)
    k.draw_fx(back,"heavy-landing",int(t-94),p,.72,.8*(1-u))
    # Unchanged original transparent wake only horizontally; mirrored around actual anchor on left.
    if absf(d.x)>.65:
     if d.x>0:k.wake(back,int((t-94)*3),pos+Vector2(11,-10),.70+.25*q,.96)
     else:
      var mirror=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
      k.wake(mirror,int((t-94)*3),Vector2(319-pos.x+11,pos.y-10),.70+.25*q,.96)
      mirror.flip_x()
      k.merge(back,mirror,Vector2i.ZERO)
    else:
     # Rotate existing transparent wake around the real caster trajectory.
     var slab=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
     var local=Vector2(160,90)
     k.wake(slab,int((t-94)*3),local+Vector2(11,-10),.70+.25*q,.96)
     Warp.blend(back,slab,local,pos,local+Vector2(68,0),pos+d*68.)
    k.draw_fx(front,"sunburst",int(t*2)%120,pos-Vector2(0,10),.49,.27)
   elif t<150:
    var age=(t-109)/30
    pos=(foot-d*13).lerp(p,k.smooth(.10,.75,age))
    if age>.12 and age<.75:pos.y-=10*sin(PI*clampf((age-.12)/.63,0,1))
    if hit_resolved:
     if age<.24:k.draw_fx(front,"crit-hit",int(age*30),foot-d*7,1.,.92)
     k.draw_fx(front,"blunt-hit",int(age*30),foot-d*4,1.15,1-k.smooth(.65,.9,age))
     k.draw_fx(back,"ground-slam",int(age*30),foot-d*4,.73,.8*(1-k.smooth(.72,1.3,age)))
  "fire":
   if t<100:
    var q=k.smooth(69,99,t)
    k.draw_fx(front,"z-inferno-charge",int(t-69)%36,release+d*11+Vector2(0,-21-8*q),.23+1.26*q,.94)
   elif t<113:
    var u=clampf((t-100)/12.,0,1)
    var center=(release+d*6+Vector2(0,-29)).lerp(target_body,u)
    k.draw_fx(front,"z-inferno-ball",int(t*1.5)%36,center,1.30+u*.24,1.)
   elif hit_resolved and t<155:
    var age=(t-113)/30
    if age<.18:k.draw_fx(front,"z-inferno-charge",int(t)%36,foot-Vector2(0,15),1.5+.3*k.smooth(0,.1,age),1-k.smooth(.05,.18,age))
    k.draw_fx(front,"small-explosion",int(age*36),foot,1.1,1-k.smooth(.78,1.4,age))
    k.draw_fx(front,"flame-pillar",int(18+age*37),foot,.72,1-k.smooth(.85,1.4,age))
   elif hit_resolved:k.draw_fx(front,"small-explosion",int(50+(t-155)*1.5),foot,.86,.4*(1-k.smooth(155,177,t)))
  "grass":
   k.draw_flower_field(back,int(t),p,target)
   preload("../z_basin63.gd").bloom(back,front,foot,t,hit_resolved)
   if t>=107 and t<155 and hit_resolved:
    var tt=(t-107)/30
    k.draw_fx(front,"z-bloom-flower",int(30+tt*23),foot,1.10,1-k.smooth(.9,1.55,tt))
    k.draw_fx(front,"holy-pillar",int(20+tt*34),foot,.76,.60*(1-k.smooth(1.05,1.6,tt)))
    k.draw_fx(front,"plasma-explosion",int(tt*30),foot-Vector2(0,16),.94,1-k.smooth(.8,1.55,tt))
    k.draw_fx(front,"leaf-storm",int(t-107)%72,foot,.90,.91*(1-k.smooth(.93,1.6,tt)))
  "dragon":
   dragon_rework.draw(back,front,t,p,release,target_body,foot,hit_resolved)
  "electric":
   # Original electrical move uses frame-36 after common prelude (not a shared electric cue).
   var f=t-36
   if f>=43 and f<73:
    var u=k.smooth(33,73,f)
    pos=p+Vector2(0,-5.5*sin(PI*clampf((f-33)/40,0,1)))
    k.orb(front,int(f),release+(pos-p)+d*13+Vector2(0,-19-8*u),4+24*k.smooth(43,72,f),1.)
   elif f>=73 and f<82:
    var u=clampf((f-73)/9.,0,1)
    var e=target_body
    var start=release+d*7+Vector2(0,-27)
    for j in range(3,0,-1):
     var v=u-float(j)*.10
     if v>0:k.orb(front,int(f-j*3),start.lerp(e,v),25-j*3,.12+.03*j)
    k.orb(front,int(f),start.lerp(e,u),28+5*u,1.)
   elif f>=82 and f<124 and hit_resolved:
    var age=(f-82)/30
    var e=target_body
    if age<.19:k.orb(front,int(f),e,33+9*k.smooth(0,.19,age),1-k.smooth(.06,.19,age))
    k.draw_fx(front,"plasma-explosion",int(age*30),e,.88,1-k.smooth(.75,1.32,age))
    k.draw_fx(back,"thunderclap",int(age*30),foot,.68,.75*(1-k.smooth(.65,1.37,age)))
    if age<.65:k.draw_fx(front,"zap-hit",int(age*30),e,.72,.66*(1-k.smooth(.36,.65,age)))
  "rock":
   # Original 6.3 independently tested attack kernel with actual target foot.
   rock.draw(k,front,foot,t if hit_resolved else minf(t,128.5))
  "steel":
   # Native steel: 0.50s charge, 0.20s thrust; the view clock maps release to 69+62*.50/.70.
   if t>=83 and t<135:pos=p.lerp(foot,k.smooth(113.2857143,131,t))
   elif t>=131 and t<157:pos=foot.lerp(p,k.smooth(141,157,t))
   steel.draw(k,front,p,foot,pos,t if hit_resolved else minf(t,130.5))
 return {"back":back,"front":front,"caster_display":pos,"supported":true,"approved":false}
