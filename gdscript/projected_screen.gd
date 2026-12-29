extends RefCounted
# Cylindrical section in battle ground coordinates. u follows the ground tangent;
# z is vertical, never foreshortened by 94/224. The two faces share one mesh.
const AXES=Vector2(224,94)
static func dot_at(img:Image,p:Vector2,c:Color):
    var x:=roundi(p.x)
    var y:=roundi(p.y)
    if x>=0 and y>=0 and x<320 and y<180:img.set_pixel(x,y,c)
# root and body offset are logical pixels; delta uses ground coordinates.
# 113 = Light Screen, 115 = Reflect. Returns back/front Images.
static func render(move_id:int,root:Vector2,delta:Vector2,body_offset_y:float,t:float,T:float,age:float)->Array:
    if move_id not in [113,115] or T<=0.:return []
    var n:=delta.normalized() if delta.length()>.001 else Vector2.RIGHT
    var tan2:=Vector2(-n.y,n.x)
    var light:=move_id==113
    var u0:=clampf(t/T,0.,1.)
    var fade:=1.-smoothstep(.455,.80,age)
    var rise:=smoothstep(.12,1.,u0)
    var flash:=0. if age<0 else 1.-smoothstep(0.,.19,age)
    var amp:=fade*(.24+.76*rise)
    if fade<=.001:return []
    var height:=clampf(-body_offset_y*1.4+15.,24.,35.)
    var span:float=(15.5 if light else 16.5)*(.16+.84*smoothstep(.05,.91,u0))*(1.+.085*flash)
    var reach:=clampf(delta.length()*.48,.066,.141)*(.89+.11*rise+.05*flash)
    # Build the distant edge first. The near facet hides the far one on an edge-on view.
    var back:=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
    var front:=Image.create_empty(320,180,false,Image.FORMAT_RGBA8)
    var rim:=Color("ffa7cc") if light else Color("61d6ff")
    var gleam:=Color("fff8cf") if light else Color("d7ffff")
    var shade:=Color("ad538c") if light else Color("256bbb")
    var body:=Color("ff96d4") if light else Color("5cbbf8")
    var count:=ceili(span*5.)
    for j in count+1:
        var u:float=(2.*j/count-1.)*(1. if tan2.y>=0. else -1.)
        var a:=absf(u)
        var bulge:float=6.6*(u*u if light else a*.82+u*u*.18)
        var base:Vector2=root+AXES*(n*(reach-bulge/224.)+tan2*(span*u/224.))
        var img:=front if base.y>=root.y else back
        var bevel:=maxf(0.,a-.78)*15. if light else 6.*a
        var h:float=height*(.1+.90*rise)*(1.+.07*flash)
        var foot:=base.y-1.-bevel*.55
        var top:=base.y-h+bevel
        var dissolve:=smoothstep(.50,.81,age)
        var lo:=top+(foot-top)*dissolve*.43
        var hi:=foot-(foot-top)*dissolve*.38
        if hi-lo<1.:continue
        var v0:=1. if u*n.x<0. else .70
        for y in range(roundi(lo),roundi(hi)+1):
            var v:float=(y-lo)/maxf(1.,hi-lo)
            var edge:=minf(hi-y,y-lo)
            var stripe:=fposmod(v+.23*u+t*1.87,1.)
            var ink:=body.lerp(gleam,.28*(1.-v)+flash*.44)
            var alpha:=.19+.20*v0+.16*flash
            if stripe<.094 or (stripe>.146 and stripe<.18):ink=gleam;alpha+=.24
            if not light:
                var cellx:=fposmod(u*2.5+.5,1.)-.5
                var celly:=fposmod(v*3.+.5*floorf(u*2.5+.5),1.)-.5
                if absf(cellx)*.76+absf(celly)>.67:ink=gleam;alpha+=.18
            if a>.95 or edge<.78:ink=gleam if v<.4 or a>.95 else rim;alpha=.98
            elif edge<1.65 or a>.88:ink=rim;alpha=.87
            elif a<.032 or (light and absf(a-.66)<.025):ink=gleam;alpha=.63
            if v>.88 and a<.86 and edge>1.6:ink=shade
            ink.a=clampf(alpha*amp,0.,1.)
            dot_at(img,Vector2(base.x,y),ink)
        if j%2==0:dot_at(img,Vector2(base.x,base.y),Color(rim,.55*amp))
        if (j==0 or j==count or j==count/2) and hi-lo>3.:
            var star:=Vector2(base.x,lerpf(hi,lo,fposmod(t*1.9+j*.091,1.)))
            for k in range(-2,3):
                dot_at(img,star+Vector2(0,k),Color(gleam,amp))
                if abs(k)<2:dot_at(img,star+Vector2(k,0),Color(gleam,amp))
    return [back,front]
