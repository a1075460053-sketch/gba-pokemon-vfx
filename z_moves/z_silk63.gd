extends RefCounted
# Visual reconstruction of the verified BugZ-Real-Bound-Wrap footage.
# No position, response, or immobilization is written to the simulation.
static func play(k,back:Image,front:Image,t:float,p:Vector2,lock:Vector2,live:Vector2,body:Vector2,mouth:Vector2,hit:bool,preview:bool)->Dictionary:
 # Keep 118 pinned to Hit. Use more of both available time windows.
 if t<118.:t=lerpf(82.,118.,(t-71.)/47.)
 else:t=118.+(t-118.)*.82
 var valid:=live.is_finite() and (hit or preview)
 var dest:=live if valid else lock
 var foot:=dest
 var caster:=p
 var source:=mouth if mouth.is_finite() else p+Vector2(0,-9)
 var lead:=p.direction_to(dest)
 var side:=1. if lead.x>=0. else -1.
 if hit and valid:
  # The actor and shell use one displayed foot, even through native knockback.
  var lift:=smoothstep(120.,134.,t)*(1.-smoothstep(140.,155.,t))
  foot.y-=minf(32.,dest.y-31.)*lift
  caster=p.lerp(foot-Vector2(side*13.,3.),smoothstep(122.,136.,t)*(1.-smoothstep(141.,158.,t)))
 var at:=foot+body
 var h:=clampf(-body.y+8.,16.,22.)
 var w:=h*.85
 var u:=smoothstep(87.,112.,t)
 if t>=82. and t<122. and (t<118. or hit):
  var end:=at+Vector2(cos(t*.78)*w*.71,h*(.94-u*1.79)) if valid else at
  var q:=smoothstep(82.,91.,t)
  var tail:=smoothstep(115.,122.,t)
  for strand in 5:
   var a:=source.lerp(end,tail)
   for j in range(1,21):
    var r:=lerpf(tail,q,j/20.)
    var pt:=source.lerp(end,r)+Vector2(0.,sin(PI*r)*(sin(r*9.+t*.5+strand*2.)*2.+.7*strand))
    k.line(front,a,pt,Color("d9e8d9") if strand%2 else Color("fffceb"))
    a=pt
 if t>=89. and t<142. and valid:
  for y in range(-ceili(h),ceili(h)+1):
   var v:=float(y)/h
   if v<1.-u*2.:continue
   var r:=w*sqrt(maxf(0.,1.-v*v))*(1.-.095*cos(6.*v))
   for x in range(-floori(r),floori(r)+1):
    var s:=x/maxf(1.,r)
    var thread:=sin(y*2.25+s*s*2.+.56*s+sin(y*11.)*.6)
    var c:=Color("a4b4a3") if thread<-.33 else Color("dbe7cf") if s>.36 else Color("f9fff0")
    if absf(s)>.9:c=Color("b5c6ac")
    k.pixel(front,Vector2i(at.round())+Vector2i(x,y),c)
  for j in 7:
   var v:=fposmod(j/7.+t*.017,1.)
   if v>u:continue
   var r:=w*(.55+.56*sin(v*PI))
   for i in 90:
    var ang:=TAU*i/90.
    var z:=at+Vector2(cos(ang)*r,(1.-v*2.)*h+sin(ang)*2.3+cos(ang)*2.2)
    k.pixel(front if ang<PI else back,Vector2i(z.round()),Color("fcfff1"))
 if hit and valid:
  if t>=118. and t<131.:k.draw_fx(front,"blunt-hit",int(t-118.),lock,.63,.85)
  if t>=118. and t<147.:
   var crush:=smoothstep(118.,128.,t)
   for j in 15:
    var axis:=Vector2.from_angle(j*2.4)*Vector2(1.,.42)
    var radius:=crush*(15.+float(j%4)*5.)
    k.line(back,lock+axis*4.,lock+axis*radius,Color(.25,.18,.24,1.-smoothstep(130.,147.,t)))
  if t>=132. and t<145.:
   var off:=Vector2(21.*side,19.)*smoothstep(132.,138.,t)
   k.line(front,at-off,at+off,Color("80bc42"),5)
   k.line(front,at-off,at+off,Color("f8ffba"),2)
   k.draw_fx(front,"spin-slash",int(t-132),at+Vector2(0,11),.77,1.)
  if t>=140. and t<166.:
   var q:=clampf((t-140.)/25.,0.,1.)
   var r:float=7.+41.*(1.-pow(1.-q,3.))
   var a:=1.-smoothstep(.26,.94,q)
   for j in 23:
    var v:=Vector2.from_angle(2.39996*j)
    var end:=at+v*r*(.78+.22*sin(j*14.))
    k.line(front,end-v*12.*(1.-q),end,Color(.78,1.,.35,a),2)
    k.pixel(front,Vector2i(end.round()),Color(1.,1.,.99,a))
   k.ring(front,at,r,r*.94,Color(.99,1.,.76,a))
   k.ring(front,at,r*1.2,r*.36,Color(.86,1.,.61,a))
   if t<151.:k.draw_fx(front,"blunt-hit",int(t-140.),at+Vector2(0,12),1.05,a)
 return {"caster_display":caster,"target_display":foot}
