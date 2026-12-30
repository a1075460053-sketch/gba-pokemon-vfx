extends RefCounted
# Screen-space tangent basis. Axial depth d is measured back from the cutting tip.
const RAMP=[Color("16243b"),Color("314364"),Color("4d6589"),Color("718fb1"),Color("9abdd5"),Color("c8e0ec"),Color("e3faff"),Color("ffffff")]
const LIGHT=Color("fffee7")
const HEAT=Color("ffaf46")
const BLUE=Color("85dcff")

func shine(g,im,at,w):
 if w<1:return
 g.line(im,at-Vector2(w+1,0),at+Vector2(w+1,0),BLUE)
 g.line(im,at-Vector2(0,w),at+Vector2(0,w),RAMP[6])
 g.line(im,at-Vector2(w*.62,0),at+Vector2(w*.62,0),RAMP[7])
 g.rect(im,roundi(at.x)-1,roundi(at.y)-1,3,3,RAMP[7])

func auger(g,img,center,axis,side,t):
 var tip=center+axis*39.
 var spin=TAU*(t-83)*.22
 var length=50.+18.*g.smooth(83,103,t)
 var sweep=(.23+.77*g.smooth(100,114,t))*(1.-g.smooth(121,131,t))
 var shell=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 # Perspective-section of a helical cutter. One continuous thread, deep undercut,
 # narrow bevel on the cutting side and a cold reflection across the entire hub.
 for y in range(-46,47):
  for x in range(-50,51):
   var offset=Vector2(x,y)
   var d=39.-offset.dot(axis)
   var v=offset.dot(side)
   if d<0. or d>length:continue
   var f=d/length
   var radius=1.+20.*f
   var sy=v/radius
   if absf(sy)>1.:continue
   var thread=fposmod(d*.33+spin+asin(sy)*2.15,TAU)/TAU
   var tooth=1.-g.smooth(.21,.97,thread)
   var contour=radius-(1.-tooth)*(1.+f*2.5)
   if d>length-4.:contour=radius
   if absf(v)>contour:continue
   var s=v/contour
   var level=3 if s>.62 else (1 if s>.31 else (4 if s>.12 else (5 if s>-.29 else (6 if s>-.72 else 3))))
   if absf(s+.5-.07*cos(spin+d*.1))<.09:level=7
   if s>.76:level=5
   if thread<.10:level=7 if s<.22 else 5
   elif thread<.17:level+=1
   elif thread>.9:level=0 if s>.07 else 1
   elif thread>.70:level-=2
   elif thread>.47:level-=1
   if d>length-4.:
    if d<length-3. or d>length-1.:level=1
    elif s<.36:level+=1
   if contour-absf(v)<1.:level=1 if s>0 else 5
   if d<4:level=7 if s<=.2 else 4
   g.pixel(shell,Vector2i((center+offset).round()),RAMP[clampi(level,0,7)])
 # Receding swarf follows rotating lip at the base.
 for i in 3:
  var a=spin+i*TAU/3.
  var last=Vector2.ZERO
  for k in 25:
   var u=k/24.
   var radius=22.+u*4.
   var b=a-u*.88
   var q=tip-axis*(length-3.+u*7.-cos(b)*5.)+side*radius*sin(b)
   if k and (cos(b)>.15 or absf(sin(b))>.86):
    g.line(shell,last,q,Color(.77,.95,1.,(1.-u)*.92))
   last=q
 for i in 14:
  var u=fposmod((t-83)*.092+g.rand(i+31),1.)
  var r=(1 if i%2 else -1)*(11.+13.*g.rand(i*31+4))
  var pt=tip-axis*(length*(.46+u*.81))+side*r*(.73+u*.32)
  var tail=pt-axis*(6.+g.rand(i)*23.)*sweep
  g.line(shell,pt,tail,Color(.55,.78,1.,sin(u*PI)*.55*sweep))
  g.line(shell,pt,pt.lerp(tail,.35),Color(.89,.98,1.,sin(u*PI)*.85*sweep))
 g.merge(img,shell,Vector2i.ZERO)
 for i in 2:
  var h=fposmod((t-83)*.064+i*.43,1.)
  var d=length*((.58 if i==0 else 1.)-.37*h)
  shine(g,img,tip-axis*d-side*(.6+12.*d/length),roundi(pow(sin(PI*h),6.)*(3.+i)))
 g.draw_fx(img,"spin-slash",int(t-83)%20,center+Vector2(0,11),.47,.72)

func thrust(g,img,age,foot,axis,side,alpha):
 # Keep the original impact plate and exposure. Rotate thrust around the foot,
 # while the contact shadow and ground debris stay horizontal.
 var plate=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 g.draw_fx(plate,"thrust",int(age),Vector2(109,89),.81,1.)
 var rotated=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 for y in range(-92,93):
  for x in range(-150,101):
   var v=Vector2(x,y)
   var src=Vector2i(roundi(160.+v.dot(axis)),roundi(90.+v.dot(side)))
   if src.x<0 or src.x>=320 or src.y<0 or src.y>=180:continue
   var c=plate.get_pixelv(src)
   if c.a>0:g.pixel(rotated,Vector2i(foot+v),c)
 g.merge(img,rotated,Vector2i.ZERO,alpha)
 g.draw_fx(img,"heavy-landing",int(age),foot,.91,alpha)

func draw(g,img,p,foot,pos,t):
 if t<83 or t>=157:return
 var axis=(foot-p).normalized()
 var side=Vector2(-axis.y,axis.x)
 var center=pos-Vector2(0,11)
 var hit=foot-Vector2(0,11)
 if t<135:auger(g,img,center,axis,side,t)
 if t>=131:thrust(g,img,t-131.,foot,axis,side,1.-g.smooth(151,173,t))
 # Start compact friction sparks only once the tip physically reaches the target.
 if t<107 or (t<131 and (foot-pos).length()>40.):return
 var chips=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
 for i in 63:
  var start=131.+6.*g.rand(i*48+7)
  if i<20:start=120.+i*.5
  var a=t-start
  var life=8.+g.rand(9+i*75)*10.
  if a<0. or a>life:continue
  var u=a/life
  var v=(1 if i%2 else -1)*(.17+g.rand(i+29)*1.31)
  if i%4==1:v+=PI
  var dir=axis*cos(v)+side*sin(v)
  var reach=(22.+g.rand(i+2)*47.)*(.50 if i<20 else 1.)
  var head=hit+dir*(3.+reach*(u*(2.-u)))+Vector2(0,15.*u*u)
  var tail=head-dir*(1.-u)*(3.+g.rand(i+17)*13.)
  var warm=i%3!=1
  var col=HEAT if warm else BLUE
  col.a=1.-g.smooth(.58,1.,u)
  g.line(chips,tail,head,col)
  if u<.62:g.line(chips,tail.lerp(head,.47),head,LIGHT if warm else RAMP[7],2 if i%5==1 else 1)
  if i%8==2 and u<.79:
   var d=Vector2.from_angle(i+u*7.)
   g.line(chips,head-d*2.,head+d*2.,RAMP[1],3)
   g.line(chips,head-d*2.,head+d*2.,RAMP[6])
 var blast=1.-g.smooth(131,140,t)
 if t>=131 and blast>0.:
  for i in 11:
   var d=Vector2.from_angle(TAU*i/11.+.1)
   var end=hit+d*(18.+g.rand(i+44)*30.)*blast
   g.line(chips,hit,end,BLUE if i%2 else HEAT)
   g.line(chips,hit,hit.lerp(end,.71),RAMP[7],2)
  shine(g,chips,hit,roundi(12.*blast))
 g.merge(img,chips,Vector2i.ZERO)
