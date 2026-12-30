extends RefCounted
const GOLD=Color8(255,211,56)
const LIGHT=Color8(255,251,211)
const AMBER=Color8(208,104,27)
const DARK=Color8(89,47,31)
const W=320
const H=180
var atlases:Dictionary={}
var info:Dictionary={}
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

func draw_flower_field(img:Image,frame:int,p:Vector2,target:Vector2):
 # 30 original-source flower instances grow in a travelling front; y-sorted ground anchors and perspective scale.
 for row in range(5):
  for col in range(9):
   var j=row*9+col
   var x=40+col*28+int((rand(j*11+2)-.5)*26)
   var y=75+row*16+int((rand(j*17+9)-.5)*18)
   var lag=int(absf(x-p.x)*.14+rand(j*9+8)*7)
   var k=(frame-69-lag)*2
   if k<0:continue
   var idx=mini(58,k) if frame<150 else mini(95,58+(frame-150)*2)
   var a=1-smooth(160,178,frame)
   draw_fx(img,"z-bloom-flower",idx,Vector2(x,y),.20+.04*row+.14*rand(j*3+7),a)

func load_assets()->bool:
 for n in ["z-bloom-flower", "holy-pillar", "plasma-explosion", "leaf-storm"]:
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
