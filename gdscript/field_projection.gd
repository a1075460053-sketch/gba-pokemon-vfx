extends RefCounted
# Local pixel-space basis from the live camera. Ground, airborne, and focal
# motions have separate coordinates; no texture transforms or collision tests.
var im:Image
func dot_at(p:Vector2,c:Color):
    var x:=roundi(p.x)
    var y:=roundi(p.y)
    if x>=0 and x<320 and y>=0 and y<180:im.set_pixel(x,y,c)
func streak(a:Vector2,b:Vector2,c:Color):
    var n:=maxi(1,ceili(a.distance_to(b)*1.2))
    for j in n+1:dot_at(a.lerp(b,float(j)/n),c)
func glint(p:Vector2,r:int,c:Color):
    for i in range(-r,r+1):
        dot_at(p+Vector2(0,i),c)
        if abs(i)<=maxi(1,r-1):dot_at(p+Vector2(i,0),c)
func oval(p:Vector2,x:Vector2,y:Vector2,phase:float,a:float,h:float):
    var size:=ceili(8.*maxf(x.length(),y.length()))
    for j in size:
        var t:=TAU*j/size
        var k:=sin(t*2.-phase)
        if k<-.75:continue
        var e:=x*cos(t)+y*sin(t)
        var q:=p+e
        var f:=a*(.75+.25*k)
        var ink:=Color("7530bc").lerp(Color("cc54e7"),h)
        var bright:=Color("74edff").lerp(Color("ff9ce9"),h)
        dot_at(q+e.normalized()*1.3,Color(ink,f*.8))
        dot_at(q,Color(bright,f))
        if k>.56:dot_at(q-e.normalized(),Color(Color("fff3ff"),f))
func focus(src:Vector2,end:Vector2,l:float,u:float,age:float,heavy:bool):
    var d:=src.direction_to(end)
    var side:=d.orthogonal()
    if age<0.:
        # A transverse refraction wave travels before impact; orthogonal
        # currents tighten round the focal point only for the stronger cast.
        for j in (4 if heavy else 3):
            var v:float=clampf(u*1.34-.14*j,0.,1.)
            var f:float=minf(smoothstep(0.,.12,v),1.-smoothstep(.80,1.,v))
            if f<=0.:continue
            var p:=src.lerp(end,v)
            var rad:=float(4.+(11. if heavy else 7.)*sin(PI*v))
            oval(p,d*rad*.37,side*rad,l*12.-j,f,1. if heavy else .24)
        if heavy:
            var q:=smoothstep(.24,1.,u)
            for i in 2:
                var e:=Vector2.from_angle(l*3.5+i*1.76)
                var r:float=26.-16.*q
                oval(end,e*r,e.orthogonal()*r*.61,l*9.+i*1.5,q*.94,float(i))
        if u<.65:
            var lens:=smoothstep(.0,.28,u)*(1.-smoothstep(.32,.65,u))
            glint(src,3,Color(1.,.8,1.,lens))
        return
    var t:=clampf(age/(.49 if heavy else .36),0.,1.)
    var a:=1.-smoothstep(.23,1.,t)
    if a<=0.:return
    var r:float=5.+(21. if heavy else 12.)*(1.-pow(1.-t,3.))
    for j in (3 if heavy else 2):
        var e:=d.rotated((1.3 if heavy else .45)*j+t*1.4)
        oval(end,e*r,e.orthogonal()*r*(.4+.13*j),l*14.+j,a,1.-.42*j)
    if t<.26:glint(end,roundi(11.*(1.-t/.26)),Color(1.,.95,1.,a))
    for i in (11 if heavy else 6):
        var e:=d.rotated(2.39996*i+t*.58)
        var p:=end+e*r*(1.+.37*sin(i*21.))
        streak(p,p-e*(1.-t)*4.,Color(.91,.47,1.,a))
        if i%3==0:glint(p,1,Color(1.,.95,1.,a))
func chip(p:Vector2,r:float,theta:float,alpha:float):
    var n:=ceili(r+1)
    for y in range(-n,n+1):
        for x in range(-n,n+1):
            var v:=Vector2(x,y)/r
            var w:=v.rotated(theta)
            var edge:float=maxf(maxf(absf(w.x)*1.09,absf(w.y)*1.2),maxf(absf(w.x+.82*w.y)*.8,absf(w.y-.75*w.x)*.87))
            if edge>1.:continue
            var c:Color
            if edge>1.-.95/r:c=Color("493948")
            elif v.y+.32*v.x<-.36:c=Color("ffe0a7") if edge>.65 else Color("e0ad78")
            elif w.y-.37*w.x>0.:c=Color("8a554b") if v.x+v.y>.36 else Color("aa7057")
            else:c=Color("c38962") if w.x>-.23 else Color("795054")
            dot_at(p+Vector2(x,y),Color(c,alpha))
func avalanche(foot:Vector2,u:float,age:float,success:bool):
    # Even on a miss rocks fall to the locked ground. The contact fracture
    # and warm debris spray require a real damage event.
    for i in [3,0,2,4,1]:
        var j:float=[-1.,.2,-.55,.65,1.][i]
        var r:float=[5.,9.,6.,7.,4.][i]
        var base:=foot+Vector2(j*17.,cos(2.7*i)*3.)
        var lead:float=[.12,.0,.085,.16,.03][i]
        var fall:=clampf((u-lead*2.3)/(1.-lead*2.3),0.,1.)
        if fall<=0.:continue
        var t:=clampf((age-lead*.52)/.24,0.,1.)
        var a:=smoothstep(0.,.12,fall)*(1.-smoothstep(.16,.89,t))
        if a<=0.:continue
        var h:=float((42.+i*3.)*(1.-fall*fall))
        var pos:=base+Vector2(j*(h*.14+6.*t),-h-r*.68-6.*sin(PI*t))
        for x in range(-roundi(r),roundi(r)+1):dot_at(base+Vector2(x,0),Color(.23,.15,.19,.47*a*fall))
        if h>2. and fall>.43:
            for k in [-1.,1.]:
                var pt:=pos+Vector2(r*.58*k,-r*.5)
                streak(pt,pt+Vector2(j*1.2,-9.*fall),Color(.98,.85,.61,.72*a))
        chip(pos,r*(1.-.56*t),j+fall*1.7+t*4.,a)
    if not success or age<0.:return
    var q:=clampf(age/.5,0.,1.)
    var a:=1.-smoothstep(.41,1.,q)
    for i in 19:
        var dir:=Vector2.from_angle(i*2.39996)
        var dist:=float((12.+(i%7)*4.)*(1.-pow(1.-q,3.)))
        var p:=foot+dir*Vector2(1.,.38)*dist
        if i%2==0:
            p.y-=sin(PI*q)*(9.+(i%5)*3.)
            chip(p,1.6+float(i%3)*.51,i+q*5.,a)
        else:
            var side:=Vector2(dir.x,dir.y*.38)
            streak(p-side*7.*(1.-q),p,Color(1.,.83,.52,a))
            dot_at(p+Vector2.UP,Color(1.,1.,.87,a))
# 94 = Psychic, 157 = Rock Slide. Inputs are logical pixels.
# age < 0 before the hit; success is the host's actual hit receipt.
func render(move_id:int,source:Vector2,target:Vector2,foot:Vector2,elapsed:float,progress:float,age:float,success:bool)->Image:
    im=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
    if move_id==94:
        if age<0. or success:focus(source,target,elapsed,progress,age,true)
    elif move_id==157:
        avalanche(foot,progress,age,success)
    return im
