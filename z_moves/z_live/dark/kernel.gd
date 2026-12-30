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

# Anime reference: a purple-red spiral sphere forms, then the deployed
# black mass has a ragged coronal surface, dark interior and red central focus.
# No flat outlined disc, no fullscreen texture.

func eclipse_mass(img:Image,c:Vector2,r:float,t:float,strength:float):
 if r<.7 or strength<.01:return
 var extent=r*1.6+3
 for y in range(maxi(0,int(c.y-extent)),mini(H,int(c.y+extent)+1)):
  for x in range(maxi(0,int(c.x-extent)),mini(W,int(c.x+extent)+1)):
   var v=(Vector2(x,y)-c)/r
   var a=v.angle()
   var d=v.length()
   var k=a-t*.085
   var edge=1.0+.075*sin(k*7)+.047*cos(k*13+.4*sin(t*.14))+.044*sin(k*21)
   var twist=sin(4*a+9*d-t*.22+2.1*sin(k*3))
   var turbulent=.5+.5*sin(9*k+3*d+t*.19)
   var dist=d-edge
   var col=Color8(6,3,14)
   var opacity=0.0
   if dist<=0:
    # Nearly black interior, with asymmetric maroon/violet circulation visible just below the rim.
    opacity=.99
    col=Color8(9,3,16)
    if d>.52 and twist>.18:col=Color8(24,5,29)
    if d>.73 and twist>.35:col=Color8(48,6,31)
    if d>.86 and turbulent>.62:col=Color8(66,7,33)
    if d<.36:
     var pulse=.10+.035*sin(t*.3)
     if d<.32:col=Color8(36,3,12)
     if d<.24:col=Color8(64,4,13)
     if d<.15+ pulse*.25:col=Color8(121,5,14)
     if d<.075+pulse*.24:col=Color8(238,31,20)
   elif dist<.075+.040*turbulent:
    col=Color8(220,33,42) if turbulent>.5 else Color8(148,12,52)
    if twist>.66 and turbulent>.60:col=Color8(251,84,50)
    opacity=.93
   elif dist<.29+.10*turbulent:
    col=Color8(145,11,50) if twist>.0 else Color8(99,17,65)
    opacity=clampf(1-dist/(.31+.10*turbulent),0,1)*.8
   elif dist<.56:
    col=Color8(113,13,51)
    opacity=(1-dist/.56)*.24
   if opacity>0:
    img.set_pixel(x,y,img.get_pixel(x,y).lerp(col,opacity*strength))

# Independent material parcels fall toward the focus; each trail is sampled
# from the actual prior positions. Radial distance decreases monotonically.
# Rotation increases near the horizon, then trails are swallowed by the dark mass.

func parcel(c:Vector2,r:float,q:float,angle:float,turn:float,span:float)->Vector2:
 var radial=2+(r+span-2)*(1-pow(q,1.7))
 var theta=angle+turn*(q*q*q+.18*q)
 return c+Vector2(cos(theta)*radial,sin(theta)*radial*.85)

func accrete(img:Image,c:Vector2,r:float,t:float,amount:float,front:bool):
 if amount<.01 or r<2:return
 var layer=Image.create_empty(W,H,false,Image.FORMAT_RGBA8)
 for j in range(33):
  var life=21.0+13*rand(j*19+4)
  var q=fposmod(t+rand(j*19+9)*life,life)/life
  var a=TAU*rand(j*17+21)
  var turn=.46+.88*rand(j*11+8)
  var span=19+29*rand(j*31+8)
  var at=parcel(c,r,q,a,turn,span)
  var rad=(at-c).length()
  if rad<r*.92:continue
  var near=at.y>c.y
  if near!=front:continue
  var strength=amount*smooth(0,.07,q)*(1-smooth(.78,.99,q))
  if strength<.04:continue
  var prev=at
  for i in range(1,6):
   var old_q=maxf(0,q-i*.065)
   var past=parcel(c,r,old_q,a,turn,span)
   var tint=Color8(248,167,72) if i<3 else Color8(191,54,45)
   if j%5==0 and i<3:tint=Color8(255,217,139)
   tint.a=strength*(1-i*.09)
   line(layer,prev,past,tint,2 if j%5==0 and i<3 else 1)
   prev=past
  # Sparse dark-red matter flecks under a gold edge, accelerating inward.
  if j%3==0:
   var p=Vector2i(at.round())
   var color=Color8(243,92,43);color.a=strength
   rect(layer,p.x,p.y,2,2,color)
 # A few stronger gold streams carry the original anime's converging-ray cue.
 for j in range(12):
  var life=17.0+9*rand(j*29+7)
  var q=fposmod(t+rand(j*21+2)*life,life)/life
  var a=TAU*rand(j*47+9)+.09*sin(t*.14+j)
  var span=36+16*rand(j*17+9)
  var turn=.16+.39*rand(j*11+11)
  var at=parcel(c,r,q,a,turn,span)
  if (at-c).length()<r*1.03 or ((at.y>c.y)!=front):continue
  var prev=parcel(c,r,maxf(0,q-.33),a,turn,span)
  var mid=prev.lerp(at,.55)
  var alpha=amount*smooth(0,.13,q)*(1-smooth(.76,.98,q))
  var co=Color8(235,82,37);co.a=alpha*.75
  var hi=Color8(253,188,91);hi.a=alpha
  line(layer,prev,mid,co,1)
  line(layer,mid,at,hi,2)
 merge(img,layer,Vector2i.ZERO)
# Recolor only the real PixelFX explosion component, keeping its original alpha,
# frame progression, shape and pivot. Hot center as in anime collapse.

func collapse_fx(img:Image,index:int,pos:Vector2,scale:float,alpha:float):
 if alpha<=.001:return
 var id="dark-explosion"
 var m:Dictionary=info[id]
 var frames:Array=m["frames"]
 var f:Dictionary=frames[clampi(index,0,frames.size()-1)]["frame"]
 var p:Array=m["meta"]["pixelfx"]["pivot"]
 var im:Image=atlases[id].get_region(Rect2i(int(f["x"]),int(f["y"]),int(f["w"]),int(f["h"])))
 im.resize(maxi(1,roundi(im.get_width()*scale)),maxi(1,roundi(im.get_height()*scale)),Image.INTERPOLATE_NEAREST)
 for y in range(im.get_height()):
  for x in range(im.get_width()):
   var co=im.get_pixel(x,y)
   if co.a<.01:continue
   var v=maxf(co.r,maxf(co.g,co.b))
   var hot=Color8(18,4,12) if v<.22 else Color8(111,11,26) if v<.43 else Color8(216,45,31) if v<.72 else Color8(253,130,45) if v<.91 else Color8(255,234,158)
   hot.a=co.a
   im.set_pixel(x,y,hot)
 merge(img,im,Vector2i((pos-Vector2(float(p[0]),float(p[1]))*scale).round()),alpha)

func load_assets()->bool:
 for n in ["z-eclipse-vortex", "dark-explosion"]:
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
