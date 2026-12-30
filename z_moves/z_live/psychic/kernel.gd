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

func polyfill(img:Image,points:Array,co:Color):
 var ymin=H;var ymax=0
 for p in points:ymin=mini(ymin,roundi(p.y));ymax=maxi(ymax,roundi(p.y))
 for y in range(maxi(0,ymin),mini(H,ymax+1)):
  var xs:Array[float]=[]
  for i in range(points.size()):
   var a:Vector2=points[i];var b:Vector2=points[(i+1)%points.size()]
   if (a.y<=y and b.y>y) or (b.y<=y and a.y>y):xs.append(lerpf(a.x,b.x,(y-a.y)/(b.y-a.y)))
  xs.sort()
  for i in range(0,xs.size()-1,2):
   var x0=clampi(ceili(xs[i]),0,W);var x1=clampi(floori(xs[i+1])+1,0,W)
   if x1>x0:rect(img,x0,y,x1-x0,1,co)

func star(img:Image,center:Vector2,r:float,rot:float):
 var pts:Array=[]
 for i in range(10):
  var a=rot+float(i)*PI/5
  pts.append(center+Vector2(cos(a),sin(a))*r*(1 if i%2==0 else .45))
 polyfill(img,pts,Color8(255,217,114))
 for i in range(10):line(img,pts[i],pts[(i+1)%10],Color8(255,249,225),2)

func field(img:Image,where:Vector2,r:float,amount:float,t:float,palette:Color):
 if amount<.01:return
 var old:Image=img.duplicate()
 for yy in range(maxi(0,int(where.y-r*.72)),mini(H,int(where.y+r*.72)+1)):
  for xx in range(maxi(0,int(where.x-r)),mini(W,int(where.x+r)+1)):
   var v=Vector2((xx-where.x)/r,(yy-where.y)/(r*.72))
   var rad=v.length()
   if rad>=1.0:continue
   var edge=pow(maxf(0,1-rad*rad),.65)*amount
   var sweep=sin(rad*25-t*.4+v.angle()*1.8)
   var off=Vector2(-v.y,v.x)*sweep*5*edge
   var q=Vector2i(clampi(roundi(xx+off.x),0,W-1),clampi(roundi(yy+off.y),0,H-1))
   var a=old.get_pixel(xx,yy).lerp(old.get_pixelv(q),edge)
   var b=Color(palette.r,palette.g,palette.b,1)
   img.set_pixel(xx,yy,a.lerp(b,(.09+.13*maxf(0,sweep))*edge))
# Directional vortex streaks: each parcel has a finite birth, inward acceleration,
# increasing angular velocity and a tail at its earlier (larger radius) position.

func streams(img:Image,center:Vector2,r:float,t:float,alpha:float,front:bool):
 if r<6 or alpha<.02:return
 for j in range(42):
  var u=rand(j*11+12)
  var life=21.0+12.0*rand(j*11+15)
  var age=fposmod(t+rand(j*23+11)*life,life)
  var q=age/life
  var rr=r+(r*.94+12*rand(j*17+6))*(1-pow(q,1.43))
  var a=TAU*rand(j*17+3)+.044*t+3.2*q*q
  var near=sin(a)>.04
  if near!=front:continue
  var past=maxf(0,q-.16)
  var prev_r=r+(r*.94+12*rand(j*17+6))*(1-pow(past,1.43))
  var prev_a=a-(3.2*(q*q-past*past)+.095)
  var pp=center+Vector2(cos(prev_a)*prev_r,sin(prev_a)*prev_r*.63)
  var at=center+Vector2(cos(a)*rr,sin(a)*rr*.63)
  var co=Color8(224,60,91) if j%4==0 else Color8(253,133,44)
  var bright=Color8(254,211,114) if j%3==0 else Color8(255,150,58)
  co.a=alpha*(.34+.6*pow(q,.7));bright.a=alpha*(.40+.45*q)
  # split the arc into an inner tip and weaker outer wake; no radial beams/whole screen.
  var tip=pp.lerp(at,.67)
  line(img,pp,tip,co,1)
  line(img,tip,at,bright,2 if j%7==0 else 1)

# Broad uneven psychic compression fronts with a refracting colored ridge.

func pulse_fringe(img:Image,center:Vector2,t:float,start:float):
 var dt=t-start
 if dt<0 or dt>25:return
 var radius=8+52*smooth(0,22,dt)
 var intensity=smooth(0,4,dt)*(1-smooth(14,25,dt))
 if intensity<.01:return
 var r=radius+9
 for yy in range(maxi(0,int(center.y-r*.85)),mini(H,int(center.y+r*.85)+1)):
  for xx in range(maxi(0,int(center.x-r)),mini(W,int(center.x+r)+1)):
   var v=Vector2(xx-center.x,(yy-center.y)/.70)
   var a=v.angle()
   var phase=radius+2.4*sin(a*5-dt*.3)+1.8*cos(a*9+dt*.24)
   var delta=absf(v.length()-phase)
   var cut=.65+.35*sin(a*3+dt*.2)
   if delta>7 or cut<.34:continue
   var co=Color8(106,83,214) if sin(a*2-dt*.1)>.0 else Color8(177,48,214)
   if delta<2.4:co=Color8(239,185,255) if sin(a*7+dt*.25)>.2 else Color8(144,199,254)
   var opacity=(1-delta/7)*intensity*(.55+cut*.3)
   img.set_pixel(xx,yy,img.get_pixel(xx,yy).lerp(co,opacity))

func load_assets()->bool:
 for n in ["rune-circle", "mana-burst", "blunt-hit"]:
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
