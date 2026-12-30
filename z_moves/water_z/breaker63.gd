extends RefCounted
# Horizontal dimensions use lateral battle pixels. Only the footprint is projected.
const G=preload("../z_basin63.gd")
const BLUE=[Color("0b2c68"),Color("094889"),Color("1067b1"),Color("148bd0"),Color("13b4db"),Color("5bdde9"),Color("b0f8ff"),Color("f3ffff")]
static func spray(im:Image,p:Vector2,d:Vector2,n:float,alpha:float):
 var end:=p+d*n
 G.seg(im,p+Vector2.DOWN,end+Vector2.DOWN,Color(BLUE[3],alpha))
 G.seg(im,p,end,Color(BLUE[6],alpha))
 G.px(im,end,Color(BLUE[7],alpha))
static func pool(im:Image,c:Vector2,r:float,k:float,t:float,rot:float,a:float):
 if r<3. or a<.01:return
 # A displaced radial surface. Its logarithmic spiral phase advects towards the
 # drain faster at the core. No persistent circles or vertical billboard layers.
 var rx:=ceili(r*1.09)
 var ry:=ceili(r*.46)
 for y in range(-ry,ry+1):
  for x in range(-rx,rx+1):
   var w:=Vector2(x,y)/G.S
   var angle:=w.angle()-rot
   var q:=w.length()/r
   var h:=q+.025*sin(angle*5.-t*.18)+.024*cos(angle*11.-t*.28)+.019*sin(angle*17.+q*6.+t*.12)
   if h>1.:continue
   var e:=angle-1.66*log(q+.12)-t*.114
   var sweep:=sin(4.*e+.44*sin(9.*e+q*3.))
   var ripple:=sin(9.*e+sin(angle*3.+t*.1)+q*14.-t*.21)
   var rim:=sin(17.*e+q*15.-t*.38)
   var lift:=.71*sweep+.35*ripple+.13*rim
   var grade:=clampi(floori(1.4+q*2.6+k*lift*1.9),0,5)
   if h>.965:grade=6 if ripple>.1 else 4
   elif h>.91 and rim>.15:grade=5
   elif lift>.78 and h>.28:grade=7 if rim>.44 else 6
   elif q<.20 and k>.5:grade=0 if lift<.42 else 1
   G.px(im,c+Vector2(x,y),Color(BLUE[grade],a*(.88+.1*lift)))
static func curl(back:Image,front:Image,c:Vector2,dir:Vector2,r:float,h:float,u:float,delta:float,opacity:float):
 # Travelling breaker. A single cross-section folds inwards, spilling foamy
 # lobes over a shaded water face. Old foam leaves on its local tangent.
 var normal:=dir.orthogonal()
 for j in 125:
  var x:=float(j)/124.
  var z:=sin(PI*x)
  var swirl:=dir.rotated((x-.5)*2.52)
  var swell:=z*(1.+.18*sin(15.*x-u)+.09*sin(31.*x+u))
  var lift:=h*swell
  var v:=swirl*(r*(.92+.05*sin(11.*x-u)))
  var crest:=G.pt(c,v,lift)
  var pic:=front if v.y>0. else back
  var iv:=maxi(2,ceili(lift)+3)
  for i in range(-2,iv):
   var y:=i/float(iv)
   var curl_in:=pow(1.-y,3.)*(.23+.09*sin(22.*x-u))
   var at:=G.pt(c,v*(1.-curl_in)+normal*(1.-y)*delta,lift*(1.-y))
   var facet:=sin(35.*x+y*4.-u)+.6*sin(15.*x+y*6.+u)
   var grade:=clampi(floori(4.6-2.5*y+.8*facet),1,5)
   if i<2+roundi(1.7*sin(47.*x+u)):grade=7 if i<0 or facet>.55 else 6
   if i>=iv-2:grade=4
   var color:=Color(BLUE[grade],opacity*minf(1.,z*7.))
   G.px(pic,at,color)
   G.px(pic,at+Vector2.RIGHT,color)
  if j%7==0:
   var phase:=fposmod(u*.25+float(j)*.637,1.)
   var at:=G.pt(c,v*(.78-.13*phase)+normal*(delta+phase*6.),lift+sin(phase*PI)*7.)
   spray(pic,at,Vector2(.65,-.7),1.+2.*phase,opacity*z*(1.-phase))
static func crown(back:Image,front:Image,pos:Vector2,t:float):
 var q:=clampf(t/31.,0.,1.)
 var fade:=1.-smoothstep(.54,1.,q)
 var rise:=clampf(q*2.8,0.,1.)
 var bloom:=sin(PI*pow(q,.65))
 var impulse:=1.-smoothstep(.04,.30,q)
 # Hollow concave sheets split into independent, falling tips.
 for j in range(180):
  var ang:=TAU*j/180.
  var v:=Vector2.from_angle(ang)
  var h:=minf(pos.y-5.,26.+8.*sin(ang*9.+.35)+5.*sin(ang*13.)+6.*sin(ang*4.))*bloom
  var r:float=(9.+rise*23.)*(1.+.1*cos(7.*ang))
  var pic:=front if v.y>0. else back
  var n:=ceili(h*1.35)
  for k in n:
   var x:=k/float(n)
   if q>.33 and x<(q-.33)*(1.1+.5*sin(ang*11.)):continue
   var at:=G.pt(pos,v*(r*(.56+.47*x*x)),x*h)
   var grade:=clampi(int(2.6+2.5*x+sin(7.*ang+x*3.)+impulse*3.),2,7)
   if k>=n-3:grade=7
   G.px(pic,at,Color(BLUE[grade],fade*(.71+.29*x)))
   G.px(pic,at+Vector2.RIGHT,Color(BLUE[grade],fade*(.71+.29*x)))
 for j in 59:
  var v:=Vector2.from_angle(j*2.39996)
  var u:=clampf(q*(1.+(j%8)*.05),0.,1.)
  var z:=minf(pos.y-4.,21.+39.*absf(sin(j*9.8)))
  var r:=19.+42.*absf(sin(j*14.))
  var p:=G.pt(pos,v*(4.+u*r),4.*u*(1.-u)*z)
  var vel:=(v*G.S*r+Vector2(0,4.*z*(2.*u-1.))).normalized()
  var pic:=front if v.y>.0 else back
  if u<1.:spray(pic,p,vel,1.+(1.-u)*float(j%8),fade)
  if j<15 and impulse>.0:
   G.seg(front,pos-Vector2(0,9),pos-Vector2(0,9)+v*impulse*(25.+j%3*7.),Color(BLUE[7],impulse))
static func surge(back:Image,front:Image,p:Vector2,dst:Vector2,strike:Vector2,t:float,hit:bool):
 var dir:=((dst-p)/G.S).normalized()
 if dir.length()<.5:dir=Vector2.RIGHT
 var run:=smoothstep(73.,104.,t)
 var fill:=smoothstep(77.,111.,t)
 var grip:=smoothstep(93.,120.,t)
 var collapse:=smoothstep(128.,144.,t)
 var fade:=1.-smoothstep(151.,175.,t)
 var c:=p.lerp(dst,run)
 var radius:=5.+fill*52.+5.*sin((t-92.)*.17)*grip
 var rot:=dir.angle()
 pool(back,c,radius*(1.-.29*collapse+.18*smoothstep(144.,161.,t)),grip,t,rot,fade*smoothstep(73.,81.,t))
 if t<110.:
  curl(back,front,c,dir,9.+run*20.,sin(PI*clampf((t-73.)/37.,0.,1.))*22.,t*.37,1.,1.-smoothstep(98.,110.,t))
 # Two unequal wall crests pull inwards and finally collide at the event.
 for j in 2:
  var angle:=rot+t*.113+j*PI
  var v:=Vector2.from_angle(angle)
  var grow:=smoothstep(87.+j*5.,113.+j*5.,t)
  var h:=grow*(1.-collapse)*(39.-j*8.)*minf(1.,(c.y-6.)/62.)
  if h>.2:curl(back,front,c,v,radius*(.86-.59*collapse),h,t*.43+j,3.,grow*(1.-collapse))
 if t>=143. and hit:crown(back,front,strike,t-143.)
