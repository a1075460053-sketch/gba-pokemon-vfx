extends "../ice/kernel.gd"
# Ice Z: raised ice platform, directional polar breath, ground freezing,
# actual contact crystal prison and shatter. Local plugin-generated assets
# are independent of direction; beam and ground frost are generated in world space.
const NAVY:=Color8(25,62,99)
const MID:=Color8(76,153,194)
const PALE:=Color8(182,228,246)
const WHITE_ICE:=Color8(233,250,255)
const ICE_HIT_FRAME:=124.
const BEAM_AFTER_HIT_RATE:=.55
const BEAM_END_FRAME:=170.
# Separate growth, resting faceted body, fracture and debris clocks.
static func shatter_clock(t:float)->float:
 if t<136.:return lerpf(124.,138.,clampf((t-124.)/12.,0.,1.))
 if t<161.:return lerpf(138.,145.,(t-136.)/25.)
 return lerpf(145.,164.,clampf((t-161.)/16.,0.,1.))
func load_assets()->bool:
 for n in ["freeze","frost-nova","snowflake-burst","ice-crystal"]:
  var path=get_script().resource_path.get_base_dir()+"/"+n
  var im=load_image(path+".png")
  if im.is_empty():return false
  im.convert(Image.FORMAT_RGBA8)
  atlases[n]=im
  info[n]=JSON.parse_string(FileAccess.get_file_as_string(path+".json"))
 return true
func poly(img:Image,pts:Array[Vector2],co:Color)->void:
 if pts.size()<3 or co.a<.005:return
 var low=180.;var high=0.
 for p in pts:low=minf(low,p.y);high=maxf(high,p.y)
 for y in range(maxi(0,floori(low)),mini(180,ceili(high)+1)):
  var xx:Array[float]=[]
  for j in pts.size():
   var a=pts[j];var b=pts[(j+1)%pts.size()]
   if (a.y<=float(y)+.5 and b.y>float(y)+.5) or (b.y<=float(y)+.5 and a.y>float(y)+.5):
    xx.append(a.x+(float(y)+.5-a.y)*(b.x-a.x)/(b.y-a.y))
  xx.sort()
  for j in range(0,xx.size()-1,2):
   var x0=clampi(ceili(xx[j]-.5),0,320)
   var x1=clampi(ceili(xx[j+1]-.5),0,320)
   if x1>x0:
    if co.a>.999:img.fill_rect(Rect2i(x0,y,x1-x0,1),co)
    else:
     for x in range(x0,x1):img.set_pixel(x,y,img.get_pixel(x,y).blend(co))
func tint(c:Color,alpha:float)->Color:
 c.a*=clampf(alpha,0.,1.)
 return c
func floor_ice(img:Image,p:Vector2,r:float,a:float,seed:int)->void:
 if r<2. or a<.01:return
 var pts:Array[Vector2]=[]
 for i in range(10):
  var th=TAU*i/10.
  var j=lerpf(.84,1.06,rand(seed+i*19))
  pts.append(p+Vector2(cos(th)*r,sin(th)*r*.34)*j)
 poly(img,pts,Color(.39,.71,.86,.32*a))
 for i in pts.size():line(img,pts[i],pts[(i+1)%pts.size()],tint(PALE,.60*a))
 for i in [1,3,6,8]:
  var end=pts[i]
  var q=p.lerp(end,.5)+Vector2(2.*rand(seed+i)-1.,1.)
  line(img,p,q,tint(MID,.45*a))
  line(img,q,end,tint(PALE,.63*a))
# Freeze the floor as a connected irregular sheet, projected from world X/Y.
# Glints/cracks follow the surface, not repeated circular magic markers.
func floor_sheet(img:Image,p:Vector2,end:Vector2,alpha:float)->void:
 var d=end-p
 var length=d.length()
 if length<2. or alpha<=.01:return
 var world_axis=Vector2(d.x/224.,d.y/94.).normalized()
 var ns=world_axis.orthogonal()
 var side=Vector2(ns.x*224.,ns.y*94.)*.084
 var n=clampi(ceili(length/10.),4,15)
 var left:Array[Vector2]=[];var right:Array[Vector2]=[]
 for i in range(n+1):
  var u=float(i)/n
  var c=p+d*u
  var r=lerpf(.36,1.0,sin(PI*u)*.61+u*.39)
  left.append(c-side*r*lerpf(.71,1.12,rand(23+i*17)))
  right.append(c+side*r*lerpf(.71,1.12,rand(77+i*19)))
 var pts=left.duplicate()
 var rr=right.duplicate();rr.reverse()
 pts.append_array(rr)
 poly(img,pts,Color(.60,.84,.94,.43*alpha))
 for i in range(n):
  line(img,left[i],left[i+1],tint(PALE,.65*alpha))
  line(img,right[i],right[i+1],tint(PALE,.65*alpha))
  if i%2==0:
   var u=(float(i)+.5)/n
   var c=p+d*u
   var j=c+side*(rand(i*9+8)-.5)*.7
   line(img,left[i].lerp(left[i+1],.44),j,tint(WHITE_ICE,.64*alpha))
   line(img,j,right[i].lerp(right[i+1],.86),tint(MID,.66*alpha))
   line(img,j,j+d.normalized()*5.+side*.22,tint(PALE,.61*alpha))
func platform(img:Image,p:Vector2,h:float,r:float,fade:float)->void:
 if r<3. or fade<.01:return
 var floor_pts:Array[Vector2]=[]
 var top:Array[Vector2]=[]
 var profile:Array[Vector2]=[Vector2(1.,.02),Vector2(.63,.30),Vector2(.26,.39),Vector2(-.18,.34),Vector2(-.72,.27),Vector2(-1.04,.01),Vector2(-.84,-.21),Vector2(-.27,-.39),Vector2(.31,-.35),Vector2(.84,-.20)]
 for i in profile.size():
  var at=profile[i]*r
  floor_pts.append(p+at*.77+Vector2(0,1.5))
  top.append(p+at-Vector2(0,h))
 # Chunky but asymmetric ice facets; taper and cracks prevent a plain blue box.
 var colors:Array[Color]=[Color8(106,181,216),Color8(62,137,184),Color8(87,167,202),Color8(56,118,171),Color8(95,181,211)]
 for i in range(5):
  var j=i+1
  poly(img,[top[i],top[j],floor_pts[j],floor_pts[i]],tint(colors[i],fade))
  var a=top[i].lerp(top[j],.35)
  var b=top[i].lerp(floor_pts[j],.56)
  var c=floor_pts[i].lerp(floor_pts[j],.64)
  poly(img,[a,b,c],tint(PALE,.37*fade))
  line(img,top[i],floor_pts[i],tint(NAVY,.78*fade))
  line(img,floor_pts[i],floor_pts[j],tint(NAVY,.9*fade))
 poly(img,top,tint(Color8(152,211,235),fade))
 var c=p-Vector2(0,h)
 poly(img,[top[4],top[5],top[6],top[7],c],tint(Color8(203,239,251),.84*fade))
 poly(img,[top[0],top[1],top[2],c],tint(Color8(114,189,224),.82*fade))
 for i in top.size():line(img,top[i],top[(i+1)%top.size()],tint(WHITE_ICE,.92*fade))
 for i in [0,2,5,8]:
  var u=c.lerp(top[i],.48)+Vector2(1.5,-.8)
  line(img,c,u,tint(MID,.78*fade))
  line(img,u,top[i],tint(WHITE_ICE,.84*fade))
# Use only the frozen native ice63::Ice::beam. Op 91, slot six is also regular 57.
# Width adds coherent parallel jets, never scales the rendered pixels.
var native_ctl:Callable
var beam_width:=1.9
var beam_strength:=.88
const PLANE=320*180*4
func polar_stream(img:Image,a:Vector2,b:Vector2,t:float,hit:bool)->void:
 if not native_ctl.is_valid():return
 var axis:Vector2=a.direction_to(b)
 var side:=axis.orthogonal()
 var seal:=1.-smoothstep(148.,169.,t)
 var charge:=smoothstep(89.,104.,t)
 var spread:=clampf(beam_width-1.,0.,2.)*4.*seal*charge
 # Native flight progress must be applied exactly once. Pass the full measured
 # endpoint and map the first 8 native ticks over the visible leading edge.
 var beam_t:=minf(t,ICE_HIT_FRAME)+maxf(t-ICE_HIT_FRAME,0.)*BEAM_AFTER_HIT_RATE
 var clock:=roundi(15.+clampf(beam_t-90.,0.,28.)*8./28.+maxf(beam_t-118.,0.)*1.48)
 for lane in [-1,1,0]:
  if lane!=0 and spread<.55:continue
  var d:Vector2=side*float(lane)*spread
  var src:Vector2=(a+d*.68).round()
  var dst:Vector2=(b+d).round()
  var age:=1+clampi(roundi(t-124.),0,25) if lane==0 and hit and t>=124. else 0
  var bits:=clampi(int(src.x),0,319)|(clampi(int(src.y),0,179)<<9)|(clampi(int(dst.x),0,319)<<17)|(clampi(int(dst.y),0,179)<<26)|(6<<34)|(clock<<37)|(46<<44)|(age<<51)|(10<<58)
  var raw:=Marshalls.base64_to_raw(native_ctl.call(91,bits))
  if raw.is_empty():continue
  var pixels:=raw.decompress(2*PLANE,FileAccess.COMPRESSION_DEFLATE)
  if pixels.size()!=2*PLANE:continue
  for j in 2:
   var slice_img:=Image.create_from_data(320,180,false,Image.FORMAT_RGBA8,pixels.slice(j*PLANE,(j+1)*PLANE))
   var section:=slice_img.get_used_rect()
   if section.has_area():
    if lane!=0:
     for y in range(section.position.y,section.end.y):
      for x in range(section.position.x,section.end.x):
       var c=slice_img.get_pixel(x,y)
       if c.a>0.:slice_img.set_pixel(x,y,Color(c,c.a*clampf(beam_strength,.0,1.)))
    img.blend_rect(slice_img,section,section.position)
 # Axial refracted dashes follow the actual front and shed small crystals.
 var front:=clampf((clock-14.84)/7.2,0.,1.)
 var length:=a.distance_to(b)
 for j in 19:
  var q:=fposmod(j*.61803+t*.047,1.)
  if q>front:continue
  var spread2:float=(4.5+sin(.28*t+j*3.)*2.2)*charge*seal
  var pt:=a.lerp(b,q)+side*(1. if j%2 else -1.)*spread2
  if t>133.:
   pt+=Vector2(sin(j*2.)*4.,-5.-4.*sin(j*5.+.8))*(1.-seal)
  if seal<.01:continue
  line(img,pt,pt-axis*minf(q*length,(2.+j%5)*seal),tint(WHITE_ICE,seal))
  if j%4==1:line(img,pt-side*1.4,pt+side*1.4,tint(PALE,seal))
func cast_ice(back:Image,front:Image,t:float,p:Vector2,target:Vector2,foot:Vector2,hit:bool,release:Vector2,body_off:Vector2,live_foot:Vector2=Vector2(INF,INF))->Vector2:
 var pos=p
 var raise=18.*smooth(74,96,t)*(1.-smooth(143,165,t))
 var pf=smooth(69,84,t)*(1.-smooth(153,173,t))
 var radius=22.*smooth(69,87,t)
 floor_ice(back,p,radius+7.,pf,17)
 platform(back,p,raise,radius,pf)
 pos=p-Vector2(0,raise)
 if t<96:
  var q=smooth(77,95,t)
  draw_fx(front,"snowflake-burst",roundi(5+q*16),pos+Vector2(0,8),.36,.8*q)
 if t>=90 and t<BEAM_END_FRAME:
  var aim=(foot if hit else target)+body_off
  polar_stream(front,release+(pos-p),aim,t,hit)
 # Ice forming on ground in a real cast-oriented patch, not a giant strip facing right.
 if t>=96 and t<173:
  var end=foot if hit else target
  var g=smooth(96,124,t)
  var fade=1.-smooth(153,173,t)
  floor_sheet(back,p,p.lerp(end,g),fade)
 # Only an authentic Hit produces the freezing prison and terminal shatter.
 if hit and t>=ICE_HIT_FRAME:
  var ice_t:=shatter_clock(t)
  var q=clampf((ice_t-ICE_HIT_FRAME)/40.,0.,1.)
  var ix=roundi(11+q*104.)
  var a=1.-smooth(170,178,t)
  var spread=smooth(124,138,t)
  var frozen_at=live_foot if live_foot.is_finite() else foot
  floor_ice(back,foot,30.*spread,.82*a,83)
  if ice_t<145:
   # Local plugin-sourced crystal group rises around the hit, keeping its world-up orientation.
   for j in range(4):
    var ang=TAU*j/4.+.6
    var at=frozen_at+Vector2(cos(ang)*20.,sin(ang)*7.)*spread
    draw_fx(back if sin(ang)<0. else front,"ice-crystal",roundi(t+j*9.)%90,at,.50*spread,.76*a*(1.-smooth(143.,145.,ice_t)))
  draw_fx(front,"freeze",ix,frozen_at,1.18,a)
  if ice_t>=147:
   draw_fx(front,"snowflake-burst",roundi(5+(ice_t-147.)*1.8),frozen_at+Vector2(0,12),.75,a*.88)
  if t<137:draw_fx(back,"frost-nova",roundi((t-124)*2.+12),foot,.42,.7*(1.-smooth(132,140,t)))
 return pos

# Cosmetic airborne response at the existing plugin shatter frame; no physics.
static func victim_lift(t:float)->float:
 var ice_t:=shatter_clock(t)
 var u=clampf((ice_t-149.)/15.,0.,1.)
 return 15.*sin(PI*u) if ice_t>149. and ice_t<164. else 0.
