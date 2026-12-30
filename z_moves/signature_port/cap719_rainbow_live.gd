extends RefCounted
# Presentation-only adaptation of the established MIT PixelFX jagged-arc algorithm
# (electric_v4_live.hpp / lightning/_lib.js). No UVs and no length-based sprite scaling.
# Each arc is independently reconstructed in final 320x180 pixel coordinates.
const COLORS=[Color8(255,36,54),Color8(255,126,19),Color8(255,226,32),Color8(79,255,56),Color8(37,240,255),Color8(58,111,255),Color8(213,56,255)]
var rng=RandomNumberGenerator.new()
var last:Dictionary={}
func jagged(a:Vector2,b:Vector2,bow:float,seed:int)->PackedVector2Array:
 rng.seed=seed
 var d=b-a
 var n=-d.normalized().orthogonal()
 var count=clampi(ceili(d.length()/6.),6,42)
 var p=PackedVector2Array([a])
 for j in range(1,count):
  var t=float(j)/float(count)
  var envelope=sin(PI*t)
  var curve=bow*envelope
  var sharp=rng.randf_range(-2.9,2.9)*envelope
  p.append(a.lerp(b,t)+n*(curve+sharp))
 p.append(b)
 return p
func put(im:Image,p:Vector2i,c:Color):
 if p.x<0 or p.y<0 or p.x>=320 or p.y>=180:return
 im.set_pixelv(p,im.get_pixelv(p).blend(c))
func line(im:Image,a:Vector2,b:Vector2,col:Color,alpha:float,rad:int,white:bool=false):
 var p=Vector2i(a.round());var q=Vector2i(b.round());var dx=absi(q.x-p.x);var dy=-absi(q.y-p.y);var sx=1 if p.x<q.x else -1;var sy=1 if p.y<q.y else -1;var err=dx+dy
 while true:
  if rad>=1:
   for oy in range(-rad,rad+1):
    for ox in range(-rad,rad+1):
     if ox*ox+oy*oy>rad*rad:continue
     var op=alpha*(.12 if rad==3 else .65)
     if white:op=alpha
     var c=col;c.a=op
     put(im,p+Vector2i(ox,oy),c)
  else:
   var c=col;c.a=alpha;put(im,p,c)
  if p==q:break
  var e=2*err
  if e>=dy:err+=dy;p.x+=sx
  if e<=dx:err+=dx;p.y+=sy
func poly(im:Image,pts:PackedVector2Array,col:Color,alpha:float,rad:int):
 for i in range(pts.size()-1):line(im,pts[i],pts[i+1],col,alpha,rad)
# A leader advances over a clipped prefix of the *whole* seeded jagged arc.
# The receiver can move each tick, but a late sample never grows a whole new beam.
func segment(pts:PackedVector2Array,u:float,v:float)->PackedVector2Array:
 var result=PackedVector2Array()
 var n=pts.size()-1
 if v<=u:return result
 var a=clampf(u,0.,1.)*n
 var b=clampf(v,0.,1.)*n
 for j in range(floori(a),mini(n,ceili(b))):
  if result.is_empty():result.append(pts[j].lerp(pts[j+1],a-j))
  result.append(pts[j].lerp(pts[j+1],minf(1.,b-j)))
 return result
func corona(im:Image,center:Vector2,f:int,gain:float)->void:
 if gain<.01:return
 var gold=Color("ffbf30")
 for i in 5:
  var a=.033*f+TAU*i/5.
  var r=10.+2.4*sin(f*.31+i*1.4)
  var head=center+Vector2.from_angle(a)*r
  var tip=center+Vector2.from_angle(a+.86)*(r+1.5)
  var arc=jagged(head,tip,1.2,9917+i*91+int(f/3))
  poly(im,arc,gold,gain*.8,1)
  poly(im,arc,Color("fffbbc"),gain,0)
  if i%2==0:
   var end=head+Vector2.from_angle(a)*float(2+(f+i)%5)
   line(im,head,end,gold,.85*gain,0)
func render(im:Image,a:Vector2,b:Vector2,frame:int):
 if frame<87 or frame>151:return
 var f=float(frame)
 var L=a.distance_to(b)
 if L<2.:return
 var grow=clampf((f-86.)/28.,0.,1.)
 var tail=smoothstep(138.,152.,f)
 var alpha=1.-smoothstep(141.,152.,f)
 var bow=clampf(sqrt(L)*2.22,6.,21.)
 var paths:Array=[]
 var tips:Array=[]
 for k in 7:
  var phase=int(frame/3)
  var seed=719002+k*7717+phase*137
  var bend=(float(k)-3.)/3.*bow
  var arc=jagged(a,b,bend,seed)
  var lag=absf(k-3.)*.055
  var q=clampf((grow-lag)/(1.-lag),0.,1.)
  var head=q*(.66+.34*q)
  var s=segment(arc,tail,head)
  paths.append(s)
  if s.size()<2:continue
  poly(im,s,COLORS[k],alpha*.38,3)
  if head<1.:tips.append([s[-1],k])
 for k in 7:
  var p:PackedVector2Array=paths[k]
  if p.size()<2:continue
  poly(im,p,COLORS[k],alpha,1)
  poly(im,p,Color(1.,1.,.93),alpha*.90,0)
  if p.size()>5 and (frame+k)%4!=0:
   var j=clampi(int(p.size()*(.30+.07*((frame+k)%5))),2,p.size()-3)
   var tangent=p[j-1].direction_to(p[j+1])
   var tip=p[j]+tangent.rotated(-.97 if k<3 else .97)*float(4+(frame+k)%5)
   poly(im,jagged(p[j],tip,1.3,7190+phase_seed(frame,k)),COLORS[k],alpha*.76,1)
 for tip in tips:
  var c:Vector2=tip[0]
  line(im,c,c,COLORS[tip[1]],alpha,3)
  line(im,c,c,Color.WHITE,alpha,1,true)
 last={"source":a,"endpoint":paths[3][-1] if not paths[3].is_empty() else a,"desired":b,"alpha":alpha,"frame":frame,"grow":grow,"span":L}
func phase_seed(f:int,k:int)->int:return (f/2)*131+k*971
