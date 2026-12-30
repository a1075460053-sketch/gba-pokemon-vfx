extends RefCounted
# The source plate and pivot are immutable. All material features are in rock space.
var plate:Image
const INK=Color("301d2c")
const UMBER=Color("623035")
const RUST=Color("a25231")
const CLAY=Color("cf7940")
const SUN=Color("ffc570")
const HOT=Color("ffedaf")

func poly(im:Image,points:Array,col:Color):
 var lo=im.get_height();var hi=0
 for p in points:
  lo=mini(lo,floori(p.y));hi=maxi(hi,ceili(p.y))
 for y in range(maxi(0,lo),mini(im.get_height(),hi+1)):
  var xs:Array[float]=[]
  for i in points.size():
   var p:Vector2=points[i];var q:Vector2=points[(i+1)%points.size()]
   if (p.y<=y and q.y>y) or (q.y<=y and p.y>y):
    xs.append(lerpf(p.x,q.x,(y-p.y)/(q.y-p.y)))
  xs.sort()
  for i in range(0,xs.size()-1,2):
   for x in range(maxi(0,ceili(xs[i])),mini(im.get_width(),1+floori(xs[i+1]))):im.set_pixel(x,y,col)

func material(g):
 var src:Image=g.atlases["z-rock-mass"].get_region(Rect2i(0,0,128,110))
 plate=src.duplicate()
 var ramp=[INK,Color("61303a"),Color("93503a"),Color("bb6c40"),Color("e29a59"),Color("ffda8b")]
 for y in range(1,109):
  for x in range(1,127):
   var r=roundi(src.get_pixel(x,y).r*255)
   if r<1:continue
   var k=0 if r<60 else 1 if r<130 else 2 if r<164 else 3 if r<195 else 4 if r<230 else 5
   var s=x+128*y
   var bedding=sin((y+.32*x)*.71+sin(x*.19)*.8)+.55*sin(y*1.9-x*.21)
   var col:Color=ramp[k]
   if k>0:
    if bedding>.88:col=col.lerp(ramp[k-1],.41)
    if bedding<-.95:col=col.lightened(.09)
    if src.get_pixel(x,y-1).r+.13<src.get_pixel(x,y).r:col=col.lerp(SUN,.63)
    if src.get_pixel(x,y+1).r<.25:col=col.darkened(.42)
    if g.rand(s)>.965:col=col.darkened(.22)
   plate.set_pixel(x,y,col)
 # Split faces follow the existing eight blocks, no new outer silhouette.
 for path in [[26,33,36,35,40,40,46,41,44,48],[39,39,36,45,34,46],[85,16,81,26,77,29,78,36,69,40],[78,33,88,37,91,41],[51,45,56,52,54,56,60,58,66,66],[55,53,62,52,66,49],[82,56,77,60,78,64,74,67],[93,50,95,54,91,60],[25,75,31,80,30,85],[60,69,63,74,61,79,67,84,65,90],[61,79,55,80],[95,68,97,77,92,81,94,87],[99,75,104,74]]:
  for i in range(0,path.size()-2,2):
   var a=Vector2(path[i],path[i+1]);var b=Vector2(path[i+2],path[i+3])
   g.line(plate,a+Vector2.RIGHT,b+Vector2.RIGHT,SUN)
   g.line(plate,a,b,UMBER)
 for y in 110:
  for x in 128:
   if src.get_pixel(x,y).a<.5:plate.set_pixel(x,y,Color.TRANSPARENT)

func shard(g,layer:Image,pt:Vector2,r:float,seed:int,turn:float,bright:float):
 var corners=[]
 for i in 6:
  var n=Vector2.from_angle(TAU*i/6.+turn+seed)
  corners.append(pt+n*r*Vector2(1.,.85)*(.72+.48*g.rand(seed+73*i)))
 poly(layer,corners,UMBER)
 for i in 6:
  var a=corners[i];var b=corners[(i+1)%6]
  var c=CLAY if (a.y+b.y)<pt.y*2 else RUST if a.x<pt.x else UMBER
  poly(layer,[a,b,pt+Vector2(.16,-.17)*r],c.lerp(SUN,bright*.52))
  g.line(layer,a,b,SUN if (a.y+b.y)<pt.y*2.-.48*r else INK)

func draw(g,img:Image,foot:Vector2,t:float):
 if t<82 or t>=173:return
 if plate==null:material(g)
 var grow=g.smooth(82,103,t)
 var fall=clampf((t-113)/16,0,1)
 var anchor=foot+Vector2(0,-62*(1-fall*fall))
 var scale=.42+grow*.81
 var age=t-129.
 if t<133:
  var shadow=Image.create_empty(100,25,false,Image.FORMAT_RGBA8)
  for y in 25:
   for x in 100:
    var rad=Vector2((x-50.)/49.,(y-12.)/11.).length()
    if rad<grow:shadow.set_pixel(x,y,Color(.07,.05,.09,(.22+.27*fall+.11*(1.-rad))*grow))
  g.merge(img,shadow,Vector2i(foot)-Vector2i(50,12))
  var shell=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
  for i in 29:
   var u=fposmod((t-82)*.056+g.rand(99+i*71),1.)
   var signx=1 if i%2 else -1
   var x=signx*(36.+16.*g.rand(i*31+7)+10.*(1.-u))*scale
   var y=-8.-g.rand(i*91)*34.+u*35.
   var pt=anchor+Vector2(x,y)
   var r=(.7+2.35*g.rand(i*41))*sin(u*PI)*grow
   if fall>.02:
    g.line(shell,pt,pt+Vector2(-signx*1.,-fall*(5.+15.*g.rand(i+2))),Color(1.,.78,.46,.67*fall))
   if r>=.95:shard(g,shell,pt,r,i,u*4.,fall)
  g.merge(img,shell,Vector2i.ZERO,1.-g.smooth(128,132,t))
  var tex=plate.duplicate()
  tex.resize(roundi(128*scale),roundi(110*scale),Image.INTERPOLATE_NEAREST)
  g.merge(img,tex,Vector2i((anchor-Vector2(64,98)*scale).round()),1.-g.smooth(129,133,t))
 if age<0:return
 var force=1.-g.smooth(0,8,age)
 var end=1.-g.smooth(151,173,t)
 # Preserve the project's expanding slam and its point of contact; warm its dust.
 var slam=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 g.draw_fx(slam,"ground-slam",int(age),foot,1.05,1.)
 var box=slam.get_used_rect()
 for y in range(box.position.y,box.end.y):
  for x in range(box.position.x,box.end.x):
   var c=slam.get_pixel(x,y)
   if c.a<.01:continue
   var l=c.v
   var tint=UMBER.lerp(CLAY,clampf((l-.09)*1.45,0.,1.)) if l<.78 else SUN.lerp(HOT,(l-.78)*4.55)
   tint.a=c.a*(.84 if l<.8 else .99)
   slam.set_pixel(x,y,tint)
 g.merge(img,slam,Vector2i.ZERO,end)
 var fragments=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 for i in 21:
  var dir=Vector2.from_angle(TAU*i/21+g.rand(i*38)*.25)*Vector2(1.,.42)
  var head=foot+dir*(22+g.rand(i*8)*39)*(1.-force*.31)
  var tail=foot+dir*5.
  if force>.05:
   poly(fragments,[tail,head-Vector2(0,force*g.rand(i*39)*19),tail+Vector2(1,4)],Color(1.,.67,.22,force))
  if i%3==0:
   var a=foot+dir*7.;var b=foot+dir*18.+Vector2(3,1)
   g.line(fragments,a,b,INK,2)
   g.line(fragments,b,foot+dir*32.,UMBER)
 for i in 44:
  var u=(age-g.rand(901+i)*3.)/(16.+g.rand(i*77+1)*14.)
  if u<=0. or u>=1.:continue
  var v=g.rand(101+i*83)
  var off=Vector2((v-.5)*(26.+122.*u),-(13.+g.rand(i*27+3)*45.)*4.*u*(1.-u)+sin(i*77.)*8.*u)
  var r=(1.55+5.8*pow(g.rand(i*91),3.))*(1.-g.smooth(.76,1.,u))
  if r>.73:shard(g,fragments,foot+off,r,i,u*5.*signf(v-.5),force)
 g.merge(img,fragments,Vector2i.ZERO,end)
