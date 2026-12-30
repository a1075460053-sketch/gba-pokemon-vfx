extends RefCounted
const GOLD=Color8(255,211,56)
const LIGHT=Color8(255,251,211)
const AMBER=Color8(208,104,27)
const DARK=Color8(89,47,31)
const W=320
const H=180
var info:Dictionary={}
var atlases:Dictionary={}
var current_frame:int=0
const Ground=preload("ground_projection.gd")
func rand(seed:int)->float:
 var v=sin(float(seed)*127.1+311.7)*43758.5453123
 return v-floor(v)

func smooth(a:float,b:float,x:float)->float:
 var v=clampf((x-a)/(b-a),0.0,1.0)
 return v*v*(3.0-2.0*v)

func merge(dest:Image,src:Image,pos:Vector2i,alpha:float=1.0):
 if alpha<=0.001:return
 var x0=maxi(0,-pos.x)
 var y0=maxi(0,-pos.y)
 var x1=mini(src.get_width(),W-pos.x)
 var y1=mini(src.get_height(),H-pos.y)
 if x1<=x0 or y1<=y0:return
 if alpha<.999:
  src=src.duplicate()
  for yy in range(y0,y1):
   for xx in range(x0,x1):
    var co=src.get_pixel(xx,yy)
    if co.a>0:
     co.a*=alpha
     src.set_pixel(xx,yy,co)
 dest.blend_rect(src,Rect2i(x0,y0,x1-x0,y1-y0),pos+Vector2i(x0,y0))

func rect(img:Image,x:int,y:int,w:int,h:int,c:Color):
 var r=Rect2i(x,y,w,h).intersection(Rect2i(0,0,W,H))
 if r.size.x>0 and r.size.y>0:img.fill_rect(r,c)

func pixel(img:Image,p:Vector2i,c:Color):
 if p.x>=0 and p.x<W and p.y>=0 and p.y<H:img.set_pixelv(p,c)

func line(img:Image,a:Vector2,b:Vector2,c:Color,width:int=1):
 var count=maxi(1,ceili(a.distance_to(b)))
 for k in range(count+1):
  var p=Vector2i(a.lerp(b,float(k)/count).round())
  if width==1:pixel(img,p,c)
  else:rect(img,p.x-width/2,p.y-width/2,width,width,c)

func zap(img:Image,a:Vector2,b:Vector2,seed:int,amp:float=8.0,width:int=2,branch:bool=true):
 var d=b-a
 var l=d.length()
 if l<1:return
 var side=Vector2(-d.y,d.x)/l
 var n=clampi(ceili(l/10),4,14)
 var points:Array[Vector2]=[a]
 for i in range(1,n):
  var u=float(i)/n
  points.append(a.lerp(b,u)+side*(rand(seed+i*17)-.5)*amp*2*sin(PI*u))
 points.append(b)
 for i in range(n):
  line(img,points[i],points[i+1],DARK,width+2)
  line(img,points[i],points[i+1],GOLD,width)
  line(img,points[i],points[i+1],LIGHT,1)
 if branch and n>=4:
  var k=2+int(rand(seed+63)*float(n-3))
  var s=points[k]
  var e=s+d.normalized()*float(8+int(rand(seed+47)*16))+side*(rand(seed+11)-.5)*25.0
  zap(img,s,e,seed+81,amp*.45,1,false)

func ring(img:Image,center:Vector2,rx:float,ry:float,c:Color,part:float=1.0,rotation:float=0.0):
 var count=maxi(12,ceili(rx*6))
 for i in range(count):
  var q=float(i)/count
  if part<.99 and fmod(q*12.0+rotation,1.0)>part:continue
  var a=q*TAU
  pixel(img,Vector2i((center+Vector2(cos(a)*rx,sin(a)*ry)).round()),c)

func draw_fx(img:Image,id:String,index:int,pos:Vector2,scale:float=1.0,alpha:float=1.0,crop_box:Rect2i=Rect2i()):
 var m:Dictionary=info[id]
 var frames:Array=m["frames"]
 index=clampi(index,0,frames.size()-1)
 var f:Dictionary=frames[index]["frame"]
 var pivot:Array=m["meta"]["pixelfx"]["pivot"]
 var r=Rect2i(int(f["x"]),int(f["y"]),int(f["w"]),int(f["h"]))
 var local_pivot=Vector2(float(pivot[0]),float(pivot[1]))
 if crop_box.size.x>0:
  r=Rect2i(r.position+crop_box.position,crop_box.size)
  local_pivot-=Vector2(crop_box.position)
 var im:Image=atlases[id].get_region(r)
 if absf(scale-1)>0.001:im.resize(maxi(1,roundi(im.get_width()*scale)),maxi(1,roundi(im.get_height()*scale)),Image.INTERPOLATE_NEAREST)
 merge(img,im,Vector2i((pos-local_pivot*scale).round()),alpha)

func branch(img:Image,from:Vector2,dir:Vector2,length:float,seed:int,q:float,a:float,lit:float):
 if q<=0. or a<.01:return
 var here=from
 for n in 6:
  var part=clampf(q*6.-n,0.,1.)
  if part<=0.:break
  var to=here+dir.rotated((rand(seed+37*n)-.48)*1.48)*length/6.*part
  var p=Ground.project(here);var r=Ground.project(to)
  var shadow=Color("211526");shadow.a=a
  var rim=Color("ac774d").lerp(Color("ffca72"),lit)
  rim.a=a*(1.-float(n)*.125)
  if n<4:line(img,p+Vector2.UP,r+Vector2.UP,rim)
  line(img,p,r,shadow,2 if n==0 and length>.115 else 1)
  if n==2:
   var split=dir.rotated(1.02 if seed%2 else -1.15)
   var mid=to+split*length*.21*part
   shadow.a*=.73
   line(img,r,Ground.project(mid),shadow)
   line(img,Ground.project(mid),Ground.project(mid+split.rotated(-.59)*length*.16*part),shadow)
  here=to

func fault_pair(source:Vector2,axis:Vector2,extent:float,j:int,widen:float)->Array:
 var f=float(j)/26.
 var mid=source+axis*extent*f
 var shift=sin(f*PI)*(.017*sin(f*17)+.026*(rand(j*11+79)-.5))
 var width=(.005+.016*f+.013*pow(f,4.))*widen
 var across=axis.orthogonal()
 return [mid+across*(shift-width*(.52+rand(83+j*7))),mid+across*(shift+width*(.46+rand(99+j*3)))]

func ground_surface(img:Image,src_screen:Vector2,dst_screen:Vector2,t:float):
 if t<97. or t>=174.:return
 var source=Ground.unproject(src_screen)
 var dest=Ground.unproject(dst_screen)
 var axis=(dest-source).normalized()
 var span=(dest-source).length()
 var layer=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
 var progress=smooth(97,123,t)
 var fade=1.-smooth(148,174,t)
 var pulse=smooth(119,124,t)*(1.-smooth(125,137,t))
 var widen=smooth(96,117,t)*fade
 for i in 26:
  var q=clampf(progress*26.-i,0.,1.)
  if q<=0.:break
  var s=fault_pair(source,axis,span,i,widen)
  var r=fault_pair(source,axis,span,i+1,widen)
  var a=Ground.project(s[0]);var b=a.lerp(Ground.project(r[0]),q)
  var c=Ground.project(s[1]);var d=c.lerp(Ground.project(r[1]),q)
  if i>1 and i%3!=0:
   var n=1 if i%2 else 0
   branch(layer,s[n],axis.orthogonal()*(1. if n else -1.)+axis*.22,.032+.045*rand(87+i),i*68+31,q,.84,pulse)
  var gleam=maxf(pulse*float(i)/26.,1.-smooth(0.,4.,progress*26.-i))
  var stone=Color("905336").lerp(Color("f6ab52"),gleam)
  var under=Color("261625").lerp(Color("fc7536"),gleam*.79)
  var dir=Vector2(0,1.35+rand(i*51)*1.44)
  ground_polygon(layer,[a,b,d+dir,c+dir],under)
  ground_polygon(layer,[a,b,b.lerp(d,.47)+dir*.42,a.lerp(c,.47)+dir*.42],stone.darkened(.15+.35*rand(153+i)))
  line(layer,a,b,Color("d59d66").lerp(Color("fff5a0"),gleam))
  line(layer,c+dir,d+dir,Color("4b3030"))
  if gleam>.38:line(layer,a.lerp(c,.6),b.lerp(d,.6),Color("ffbd49"))
  if i%4==3:
   var k=Vector2(0,2.+3.*rand(i*77))*q
   ground_polygon(layer,[c+dir,d+dir,c+dir+k],stone.darkened(.18))
   line(layer,c+dir,d+dir,Color("d29961"))
 if t>=119.:
  var rise=smooth(119,127,t)*(1.-smooth(152,174,t))
  var rim:Array[Vector2]=[]
  var deep:Array[Vector2]=[]
  var skirt:Array[Vector2]=[]
  for j in 24:
   var u=Vector2.from_angle(float(j)*TAU/24.+.10*rand(j*35))
   var r=(.091+.054*rand(431+j*35)+(.021 if j%3==0 else .0))*rise
   var p=dest+u*r
   rim.append(Ground.project(p))
   deep.append(Ground.project(dest+u*r*.57,-5.*rise))
   skirt.append(Ground.project(dest+u*(r+(.018+.036*rand(j*81))*rise)))
   if j%2==0:
    var growth=smooth(119.+j%4,129.+j%6,t)
    branch(layer,dest+u*.07*rise,u,.084+.118*rand(23+j*81),151+j*31,growth*rise,1.,pulse)
  var core=Color("19111f").lerp(Color("ed6321"),pulse)
  ground_polygon(layer,rim,core)
  for j in 14:
   var r=rand(185+j*43)
   var pt=Ground.project(dest+Vector2.from_angle(j*2.4)*(.022+.066*r)*rise,-3.*rise)
   var col=Color("382035").lerp(Color("774335"),r).lerp(Color("ffb748"),pulse)
   var s=(1.8+r*4.3)*rise
   ground_polygon(layer,[pt-Vector2(s,0),pt-Vector2(.2*s,s*.64),pt+Vector2(s,.12*s),pt+Vector2(0,s*.42)],col)
   line(layer,pt-Vector2(s,0),pt-Vector2(.2*s,s*.64),col.lightened(.11))
  for j in 24:
   var k=(j+1)%24
   var value=rand(819+j*79)
   var top=Color("935735").lerp(Color("e6ae6e"),value)
   if j%4!=1:
    ground_polygon(layer,[rim[j],rim[k],skirt[k],skirt[j]],top.darkened(.34))
    line(layer,skirt[j],rim[j],Color("382635"))
   if j>=12:
    var face=Color("4a2631").lerp(Color("ac613d"),value)
    ground_polygon(layer,[rim[j],rim[k],deep[k],deep[j]],face.lerp(Color("ff9842"),pulse*.85))
    line(layer,rim[j],deep[j],Color("3a2024"))
   elif j%2==0:
    line(layer,rim[j],rim[j].lerp(deep[j],.45),Color("75412d"))
   line(layer,rim[j],rim[k],top.lerp(Color("ffe780"),pulse))
   if pulse>.2:line(layer,deep[j],deep[k],Color("ffdb69"))
 if pulse>.01:
  for j in 13:
   var seed=89+j*33
   var u=Vector2.from_angle((j+rand(seed)*.53)*TAU/13.)
   var origin=Ground.project(dest+u*.057)
   var end=Ground.project(dest+u*(.08+.12*rand(seed+10))*pulse, (6.+24.*rand(seed+35))*pulse)
   var w=Vector2(2.9*pulse,0.)
   ground_polygon(layer,[origin-w,end,origin+w],Color(1.,.57,.18,.85*pulse))
   line(layer,origin,origin.lerp(end,.74),Color(1.,.95,.65,pulse))
 merge(img,layer,Vector2i.ZERO,fade)

func ground_polygon(img:Image,points:Array,color:Color):
 var ylo=H
 var yhi=0
 for p in points:
  ylo=mini(ylo,floori(p.y))
  yhi=maxi(yhi,ceili(p.y))
 for y in range(maxi(0,ylo),mini(H,yhi+1)):
  var intersections:Array[float]=[]
  for i in points.size():
   var a:Vector2=points[i];var b:Vector2=points[(i+1)%points.size()]
   if (a.y<=y and b.y>y) or (b.y<=y and a.y>y):
    intersections.append(lerpf(a.x,b.x,(y-a.y)/(b.y-a.y)))
  intersections.sort()
  for i in range(0,intersections.size()-1,2):
   var x0=clampi(ceili(intersections[i]),0,W);var x1=clampi(floori(intersections[i+1]),0,W-1)
   for x in range(x0,x1+1):pixel(img,Vector2i(x,y),color)

func shale(img:Image,world:Vector2,width:float,height:float,h:float,seed:int,focus:Vector2):
 var p=Ground.project(world,h)
 var tilt=(rand(seed+395)-.5)*width*.68
 var lean=Vector2(tilt+clampf((world.x-focus.x)*15.,-1.,1.)*height*.34,-height)
 var crown:Array[Vector2]=[]
 var base:Array[Vector2]=[]
 var facets=7
 var turn=rand(seed+27)*1.9
 for i in facets:
  var direction=Vector2.from_angle(float(i)*TAU/facets+turn)
  var delta=direction*Vector2(width,width*94./224.)*(.73+.34*rand(seed*15+i*91))
  crown.append(p+delta*.85+lean*lerpf(.73,1.06,rand(seed+i*18)))
  base.append(p+delta)
 var ink=Color("331f2d")
 var top=Color("ca8148").lerp(Color("ffcf85"),rand(seed*367)*.78)
 var lit=smooth(119,124,current_frame)*(1.-smooth(126,138,current_frame))
 top=top.lerp(Color("ffed9c"),lit*.62)
 for i in facets:
  var k=(i+1)%facets
  var b=base[i];var d=base[k]
  if (b.y+d.y)*.5<p.y:continue
  var u=crown[i];var v=crown[k]
  var light=clampf(.52+(p.x-(b.x+d.x)*.5)/width*.46+.21*(rand(i*89+seed)-.5),0.,1.)
  var face=Color("522c32").lerp(Color("c3773e"),light)
  var frac=.34+.17*rand(seed+i*8)
  var m=u.lerp(b,frac);var n=v.lerp(d,frac+.12)
  ground_polygon(img,[u,v,d,b],face)
  ground_polygon(img,[m,n,d,b],face.darkened(.25))
  ground_polygon(img,[b,b.lerp(d,.74),m],ink.lerp(face,.36))
  line(img,u,b,ink)
  line(img,b,d,ink)
  if height>8.:
   line(img,m,n,face.lightened(.12))
   if i%2==0:line(img,m,m.lerp(d,.52),ink)
 ground_polygon(img,crown,top.darkened(.17))
 for i in facets:
  var k=(i+1)%facets
  var u=crown[i];var v=crown[k]
  if i%3==0:ground_polygon(img,[u,v,p+lean*.91],top)
  line(img,u,v,top.lightened(.22) if u.y<v.y else top.darkened(.39))
  if width>6. and i%3==1:
   var tip=u.lerp(p+lean,.47)
   line(img,u,tip,Color("81503a"))
   line(img,tip,tip.lerp(v,.26),Color("81503a"))

func ground_ridges(img:Image,foot:Vector2,t:float,near_side:bool):
 if t<117. or t>=161.:return
 var center:Vector2=Ground.unproject(foot)
 var volume=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
 var shapes:Array=[]
 for i in 11:
  var angle=i*TAU/11+.43*rand(421+i)
  var edge=Vector2.from_angle(angle)
  var start=117.+floorf(8.*rand(i*91+71))
  var opened=smooth(start,start+7.,t)
  var age=opened*(1.-smooth(start+13.,start+36.,t))
  if age<.05:continue
  var outward=smooth(start,start+27.,t)
  var at=center+edge*(.052+.057*rand(i*29+14)+.051*outward)
  if (Ground.depth(at)>Ground.depth(center))!=near_side:continue
  shapes.append([at,age,opened,i])
 shapes.sort_custom(func(a,b):return Vector2(a[0]).y<Vector2(b[0]).y)
 for item in shapes:
  var i=int(item[3]);var a=float(item[1]);var open=float(item[2])
  var w=6.+rand(i*17+14)*9.
  var height=a*(7.+rand(87+i*37)*23.)
  if i in [1,6,8]:height*=1.28
  if near_side:height*=lerpf(.36,.78,smooth(.02,.106,absf(Vector2(item[0]).x-center.x)))
  else:height*=1.09
  var h=a*(1.1+rand(71+i*421)*4.6)
  var slab=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
  shale(slab,item[0],w*open,height,h,i+41,center)
  merge(volume,slab,Vector2i.ZERO,minf(1.,1.9*a))
 merge(img,volume,Vector2i.ZERO)

# Ground-hugging rock flour. Angular lobes stay near the bases of the slabs.

func fault_dust(img:Image,center:Vector2,t:float,near:bool):
 if t<122. or t>157.:return
 var cloud=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
 for j in 20:
  var seed=81*j+129
  var dir=Vector2.from_angle(TAU*(j+rand(seed)*.6)/20.)
  var u=(t-122.-rand(seed+75)*6.)/(16.+11.*rand(seed+68))
  if u<=0. or u>=1.:continue
  var p=center+dir*(.075+(.088+.12*rand(seed+5))*(1.-pow(1.-u,2)))
  if (Ground.depth(p)>Ground.depth(center))!=near:continue
  var density=smooth(0,.18,u)*(1.-smooth(.37,1.,u))
  for k in 3:
   var under=Ground.project(p+dir.orthogonal()*(k-1)*.022,1.+4.*u+rand(seed+k*27)*4.)
   var w=(3.+rand(seed+49+k)*4.7)*(.56+u)*sqrt(density)
   var pts=[]
   for n in 8:
    pts.append(under+Vector2.from_angle(n*TAU/8.)*Vector2(w,w*.72)*(.67+rand(127*j+k*29+n)*.5))
   var col=Color("85523c").lerp(Color("dfaf70"),rand(seed+39*k))
   col.a=density*(.72 if not near else .54)
   ground_polygon(cloud,pts,col)
   if j%3==0:line(cloud,pts[5],pts[6],Color(.96,.79,.54,col.a))
 merge(img,cloud,Vector2i.ZERO)

func ground_fragments(img:Image,src_screen:Vector2,dst_screen:Vector2,t:float,near:bool):
 if t<100. or t>=162.:return
 var source=Ground.unproject(src_screen)
 var dest=Ground.unproject(dst_screen)
 var axis=(dest-source).normalized()
 var chips=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
 var burst=smooth(119,124,t)*(1.-smooth(124,131,t))
 for j in 75:
  var seed=734+j*95
  var k=rand(241+j*183)
  var trail=j<23
  # Invert the advancing smoothstep so each splinter leaves a newly split seam.
  var launch=97.+26.*(.5-sin(asin(1.-2.*k)/3.)) if trail else 121.+6.*rand(817+j*39)
  var duration=(11. if trail else 16.)+(9. if trail else 15.)*rand(seed+7)
  var u=(t-launch)/duration
  if u<=0. or u>=1.:continue
  var dir=axis.rotated((rand(seed)-.5)*TAU*.71) if trail else Vector2.from_angle(rand(seed)*TAU)
  var dist=(.029+.078*rand(seed+31) if trail else .087+.191*rand(seed+31))*u
  var p=source.lerp(dest,k)+dir*dist if trail else dest+dir*(dist+.048)
  if (Ground.depth(p)>Ground.depth(dest))!=near:continue
  var h=(4.+13.*rand(seed+21) if trail else 11.+38.*rand(seed+21))*4.*u*(1.-u)
  var center=Ground.project(p,h)
  var a=1.-smooth(.77,1.,u)
  var w=(1.+rand(seed+35)*(1.45 if trail else 3.4))*(.67+.33*a)
  var col=Color("ffbd65").lerp(Color("ffedab"),burst)
  col.a=a
  if j%3==0:
   var pts=[]
   for n in 5:
    pts.append(center+Vector2.from_angle(n*TAU/5.+seed+u*4.)*w*(.6+.56*rand(n+seed)))
   ground_polygon(chips,pts,Color(.53,.30,.185,a))
   ground_polygon(chips,[pts[1],pts[2],pts[3],center],Color(.26,.14,.17,a))
   line(chips,pts[3],pts[4],col)
  else:
   var p0=center-Vector2(dir.x*dist*224.,dir.y*dist*94.-h)*.08
   if u<.38:line(chips,p0,center,Color(.85,.46,.22,.63*(1.-u/.38)))
   pixel(chips,Vector2i(center.round()),col)
   if j%4==1:pixel(chips,Vector2i(center.round())+Vector2i.DOWN,Color(.66,.34,.22,a))
 merge(img,chips,Vector2i.ZERO)

func load_assets()->bool:
 return true

func load_image(path:String)->Image:
 var r=load(path) if ResourceLoader.exists(path) else null
 if r is Texture2D:
  var im:Image=r.get_image()
  if im!=null and not im.is_empty():return im
 return Image.load_from_file(path)
