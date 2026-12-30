extends RefCounted
# Horizontal unit = one lateral pixel. Elevation has an independent screen axis.
const S=Vector2(1.,94./224.)
static func pt(p:Vector2,v:Vector2,h:float=0.)->Vector2:return p+v*S-Vector2(0,h)
static func px(im:Image,p:Vector2,c:Color):
 var x:=roundi(p.x)
 var y:=roundi(p.y)
 if x>=0 and y>=0 and x<320 and y<180:im.set_pixel(x,y,c)
static func seg(im:Image,p:Vector2,q:Vector2,c:Color):
 var n:=maxi(1,ceili(p.distance_to(q)*1.3))
 for j in n+1:px(im,p.lerp(q,float(j)/n),c)
static func shard(im:Image,p:Vector2,s:float,a:float,k:float):
 var r:=ceili(s)
 for y in range(-r,r+1):
  for x in range(-r,r+1):
   var w:=Vector2(x,y).rotated(k)
   var d:=maxf(maxf(absf(w.y)*1.37,absf(w.x)),absf(w.x-w.y)*.82)
   if d>s:continue
   var color:=Color("302935") if d>s-.83 else (Color("e9cd95") if y<0 and w.x<.36 else Color("806e67") if y<=0 else Color("51424a"))
   px(im,p+Vector2(x,y),Color(color,a))
static func fracture(back:Image,front:Image,foot:Vector2,caster:Vector2,t:float):
 var a:=1.-smoothstep(18.,30.,t)
 var axis:=((foot-caster)/S).normalized()
 if axis.length()<.1:axis=Vector2.RIGHT
 var size:float=1.-pow(1.-clampf(t/8.,0.,1.),3.)
 var pulse:=1.-smoothstep(0.,7.,t)
 # Inverse project each footprint pixel. Front floor obscures the far
 # scarp. Cracks stay in the floor plane, ejecta alone have height.
 var range_scale:=1.30
 var r:=(6.+size*13.)*1.21
 for y in range(-13,14):
  for x in range(-31,32):
   var local:=Vector2(x,y)/S
   var ang:=local.angle()-axis.angle()
   var band:=local.length()/r-.09*cos(ang*7.+.2)-.05*sin(ang*13.)
   if band>1.09:continue
   var col:=Color("312b37") if band<.77 else Color("64515a")
   if band>.94:col=Color("ac916f") if y>=0 else Color("2d2631")
   elif band>.52 and y<0:col=Color("453745") if sin(ang*14.)<.42 else Color("755c5a")
   var floor_q:=(local-Vector2(0.,r*.42*size)).length()/r
   if band<.92:
    if floor_q<.95:col=Color("282431") if floor_q>.7 else Color("191923")
    else:col=Color("806651") if sin(ang*15.)>.33 else Color("574645")
   if y>0 and band>.78 and band<.93:col=Color("59463b")
   px(back,foot+Vector2(x,y),Color(col.lerp(Color("fff3c2"),pulse),a))
 for i in 13:
  var v:=axis.rotated(TAU*i/13.+.13*sin(i*31.))
  var ray:=v*range_scale*(30.+10.*sin(5.*i)+12.*maxf(0.,v.dot(axis)))
  var p:=pt(foot,v*9.)
  for j in 6:
   var h:=float(j+1)/6.
   var b:=pt(foot,ray*h+v.orthogonal()*sin(23.*i+7.8*j)*(1.5+2.*h))
   var reach:=clampf((size-h)*6.+1.,0.,1.)
   if reach<=0.:break
   b=p.lerp(b,reach)
   if j>0 and h*ray.length()>r*.85:
    if j<4 and absf(v.x)>.45:seg(back,p+Vector2.DOWN,b+Vector2.DOWN,Color(.84,.69,.5,.57*a))
    seg(back,p,b,Color(.14,.12,.18,a))
    if j<3:seg(back,p+Vector2.UP,b+Vector2.UP,Color(.21,.17,.23,a))
    if j==3 and i%2==0:seg(back,b,b+v.rotated(.82)*S*10.*reach,Color(.18,.14,.19,a))
   p=b
  var q:=clampf(t/(14.+(i%4)*4.),0.,1.)
  var at:=v*1.18*(8.+(21.+float(i%5)*3.)*(1.-(1.-q)*(1.-q)))
  var layer:=front if at.y>6. else back
  var pos:=pt(foot,at,sin(q*PI)*(9.+float(i%4)*6.))
  shard(layer,pos,2.2+float(i%3)*.9,a*(1.-smoothstep(.58,1.,q)),i+q*5.)
  if t<8.:
   var tip:=pt(foot,v*1.18*(7.+size*36.),(1.-q)*float(i%3)*7.)
   seg(layer,tip,tip-v*S*11.*pulse,Color(1.,.9,.67,pulse))
   if t<4.:seg(layer,foot,pt(foot,v*(16.+i%3*6.),absf(v.y)*12.),Color(1.,.98,.88,pulse))
 for i in 170:
  var w:=TAU*i/170.
  if sin(w*9.+axis.angle())<-.4:continue
  var h:float=10.+53.*(1.-pow(1.-clampf(t/14.,0.,1.),2.))
  px(back,pt(foot,Vector2.from_angle(w)*h),Color(1.,.95,.81,1.-smoothstep(3.,14.,t)))
static func lagoon(back:Image,foot:Vector2,t:float):
 var fade:=1.-smoothstep(151.,176.,t)
 var rad:float=6.+53.*smoothstep(80.,109.,t)
 for y in range(-27,28):
  for x in range(-64,65):
   var w:=Vector2(x,y)/S
   var ang:=w.angle()
   var r:=w.length()/rad+.04*sin(ang*7.+t*.19)+.03*sin(ang*4.-t*.16)
   if r>=1.:continue
   var c:=Color("813589")
   if r>.93:c=Color("e996ff") if y<0 else Color("4d265c")
   elif sin(r*26.+t*.35+ang*2.)>.68:c=Color("b552c4")
   elif r<.61:c=Color("572568")
   px(back,foot+Vector2(x,y),Color(c,.9*fade))
 for i in 17:
  var q:=fposmod(t*.036+i*.43,1.)
  var p:=pt(foot,Vector2.from_angle(i*2.4)*(.52+.35*sin(i*7.))*rad,q*q*9.)
  for j in 14:
   var v:=Vector2.from_angle(j*TAU/14.)
   px(back,p+v*(1.+q*2.1),Color(.96,.68,1.,fade*(1.-q)))
static func bloom(back:Image,front:Image,p:Vector2,t:float,hit:bool):
 for i in 46:
  var h:=clampf((t-91.-float(i%16)*1.7)/57.,0.,1.)
  if h<=0. or h>=1.:continue
  var u:=Vector2.from_angle(i*2.39996+h*(2.6+float(i%4)*.6))
  var q:=smoothstep(0.,.85,h)
  var r:=lerpf(48.+sin(i*11.)*17.,7.,q)
  var v:=pt(p,u*r,sin(h*PI)*(13.+float(i%6)*6.))
  var pic:=back if u.y<0. else front
  var fade:=sin(PI*h)
  var color:=Color("ff90c6") if i%3==0 else Color("fff695") if i%3==1 else Color("ccff8b")
  var d:=Vector2.from_angle(i+t*.17)
  seg(pic,v-d*1.7,v+d*1.7,Color(color,fade))
  px(pic,v+d.orthogonal(),Color(1.,1.,.95,fade))
 if hit and t>=129.:
  var a:=1.-smoothstep(147.,165.,t)
  for j in 14:
   var u:=Vector2.from_angle(j*TAU/14.)
   var pos:=pt(p,u*(10.+smoothstep(129.,151.,t)*48.),sin(PI*clampf((t-129.)/36.,0.,1.))*(7.+(j%4)*8.))
   seg(front,pos-Vector2(2,0),pos+Vector2(2,0),Color(1.,.97,.49,a))
   seg(front,pos-Vector2(0,3),pos+Vector2(0,3),Color(1.,1.,.92,a))
