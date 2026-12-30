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

func flying_launch(img:Image,origin:Vector2,t:float)->void:
 var sheet=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
 # Leading inner white sheet and trailing sweep share ground projection; no body ball.
 for pass_index in range(3):
  var age=t-70.-4.*float(pass_index)
  if age<0. or age>25.:continue
  var u=age/25.
  var r=6.+(64.-float(pass_index)*6.)*(1.-pow(1.-u,1.55))
  var intensity=smooth(0,.13,u)*(1.-smooth(.32,1.,u))*(1.-.21*float(pass_index))
  var color=Color(.92,.96,.97)
  for q in 184:
   var a=float(q)*TAU/184.
   var furrow=sin(a*5.+age*.21)*1.6+cos(a*12.-age*.29)*.93
   var dir=Vector2(cos(a),sin(a)*94./224.)
   var thick=(6.9-1.15*pass_index)*(1.-.75*u)*(.70+.38*pow(.5+.5*sin(a*3.+age*.23),1.6))
   var movement=.63+.37*sin(a*4.-age*.36+1.57)
   for j in range(ceili(thick)+1):
    var k=float(j)/maxf(1.,thick)
    var opacity=intensity*(.19+.72*pow(1.-k,1.4))*movement
    pixel(sheet,Vector2i((origin+dir*(r-furrow-j)).round()),Color(color,opacity))
  for k in range(26):
   var a=rand(452+k*83)*TAU
   var rad=r*(.51+.47*rand(k*33+1))
   var dir=Vector2(cos(a),sin(a)*94./224.)
   var p=origin+dir*rad
   var q=p-dir*(1.2+6.4*rand(61+k))
   line(sheet,p,q,Color(.82,.90,.94,intensity*.36*(.3+rand(k*16))))
 merge(img,sheet,Vector2i.ZERO)

func flying_wake(img:Image,anchor:Vector2,velocity:Vector2,strength:float,phase:float,front:bool=false)->void:
 if strength<.025:return
 var wake=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
 var tangent=velocity.normalized()
 var normal=tangent.orthogonal()
 var c=anchor-Vector2(0,9)
 var white=Color(.93,.99,1.)
 var blue=Color(.57,.78,.91)
 if front:
  # The near surface is a compressed curved arc, not a closed hollow outline.
  for i in range(3):
   var radius=10.+3.15*float(i)
   var begin=-1.11+.18*float(i)
   var end=1.45-.21*float(i)
   for k in range(39):
    var f=float(k)/38.
    var a=lerpf(begin,end,f)
    var fade=pow(sin(f*PI),.57)*strength*(1.-.19*float(i))
    var pt=c+tangent*(cos(a)*(12.+3.15*float(i)))+normal*sin(a)*radius
    pixel(wake,Vector2i(pt.round()),Color(white,fade*.91))
    pixel(wake,Vector2i((pt-tangent).round()),Color(blue,fade*.73))
    if i==0:
     pixel(wake,Vector2i((pt-tangent*2.).round()),Color(white,fade*.62))
     pixel(wake,Vector2i((pt-tangent*3.).round()),Color(blue,fade*.42))
 else:
  # Four distinct air ribbons are advected backwards, then trail out and break up.
  # Three carry most of the brightness next to the actor; the long streaks are mostly transparent.
  var volume_length=83.*strength
  for n in ceili(volume_length):
   var u=float(n)/maxf(1.,volume_length)
   var thick=11.*strength*pow(1.-u,.82)
   var center=c-tangent*(float(n)-3.)+normal*sin(u*PI)*3.5
   for k in range(-ceili(thick),ceili(thick)+1):
    var x=absf(float(k))/maxf(1.,thick)
    if x>1.:continue
    var opacity=(.16+.23*pow(.5+.5*cos(x*5.+u*8.-phase*.46),2))*pow(1.-u,1.4)*strength
    pixel(wake,Vector2i((center+normal*float(k)).round()),Color(blue,opacity))
  for i in range(5):
   var stripe=float(i)
   var reach=(58.+10.5*stripe)*(.70+.30*strength)
   var fan=[-12.,-6.,3.,11.,15.][i]
   var drift=[-5.,3.,-2.1,5.5,-3.5][i]
   var last=Vector2.ZERO
   for k in range(ceil(reach)):
    var u=float(k)/reach
    var life=pow(1.-u,1.37)*strength
    var arrive=smooth(0,.14,u)
    var packet=.61+.39*pow(.5+.5*sin(u*14.-phase*.56+stripe*2.9),1.3)
    var radial=fan*pow(1.-u,.48)+drift*sin(u*PI)+sin(u*7.+phase*.27+stripe)*2.3*u
    var pt=c-tangent*(float(k)-5.)+normal*radial
    var intensity=life*packet*(.75+.52*arrive)
    if i==4:intensity*=.55
    if i==2:intensity*=.78
    if k>0:
     line(wake,last,pt,Color(white if i in [0,2,3] else blue,intensity))
    pixel(wake,Vector2i((pt+normal).round()),Color(blue,intensity*.65))
    if u<.67:pixel(wake,Vector2i((pt+normal*2.).round()),Color(blue,intensity*.51))
    if u<.34:pixel(wake,Vector2i((pt-normal).round()),Color(white,intensity*.51))
    last=pt
  # Tiny streaks have different velocities and never brighten the full outline simultaneously.
  for i in range(11):
   var off=(rand(645+i*27)-.5)*42.
   var n=10.+fmod(rand(922+i*17)*55.+phase*(2.5+.25*float(i%4)),62.)
   var pt=c-tangent*n+normal*off
   line(wake,pt,pt-tangent*(3.+10.*rand(881+i)),Color(blue,strength*(.14+.22*rand(i*655+12))))
 merge(img,wake,Vector2i.ZERO)

func load_assets()->bool:
 for n in ["heavy-landing", "ground-slam"]:
  var path=get_script().resource_path.get_base_dir()+"/"+n
  var im=load_image(path+".png")
  if im.is_empty():return false
  im.convert(Image.FORMAT_RGBA8)
  atlases[n]=im
  info[n]=JSON.parse_string(FileAccess.get_file_as_string(path+".json"))
 return true

func load_image(path:String)->Image:
 var r=load(path) if ResourceLoader.exists(path) else null
 if r is Texture2D:
  var im:Image=r.get_image()
  if im!=null and not im.is_empty():return im
 return Image.load_from_file(path)
