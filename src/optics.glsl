// A ray entering and exiting a water sphere. Looking through the ball inverts
// the projected stage. The specular line and caustic come from different lights.
vec2 bead(vec2 uv,vec2 look,float phase){
    float r2=dot(uv,uv);
    if(r2>1.)return vec2(0.);
    float z=sqrt(1.-r2);
    vec3 v=vec3(0,0,1);
    vec2 tilt=.102*vec2(sin(phase+uv.y*4.),cos(.81*phase+uv.x*3.))*z;
    vec3 normal=normalize(vec3(uv+tilt,-z));
    vec3 d=refract(v,normal,.751);
    vec3 back=normal-2.*d*dot(normal,d);
    vec3 ray=refract(d,-back,1.332);
    vec2 q=look+ray.xy*1.06;
    q=vec2(.5)+q/aspect;
    vec4 w=texture(world,clamp(q,vec2(.001),vec2(.999)));
    if(T>=173.87&&T<178.035){w.r*=2.23;w.g*=1.4;}
    if(T<7.){
        // The skyline appears inverted across the lower half of the convex surface.
        vec2 city=ray.xy*vec2(9.7,1.64);
        city.y+=.29+sin(city.x*.51)*.12;
        float id=floor(city.x);
        float h=.14+.56*hash(vec2(id,17.));
        float tower=gate(.03,h,city.y);
        float lights=step(.41,hash(floor(city*vec2(4.,18.))))*step(.46,fract(city.x*5.4));
        float rail=line(city.y-.054,.039);
        w.r+=.46*rail+tower*(.094+.91*lights)+.67*line(city.y-h,.019);
        w.g+=.69*tower*step(.78,hash(vec2(id,6.)));
    }
    float rim=pow(1.-z,2.);
    vec3 h=reflect(v,normal);
    vec3 sun=normalize(vec3(-.63,-.83,-.12));
    float b=max(dot(sun,h),0.);
    float glare=2.4*pow(b,62.)+.65*pow(b,7.);
    float caustic=S(.1,.86,dot(normal,vec3(.34,.95,0.)));
    float flare=line(z-.42+.095*sin(uv.x*5.+phase),.21)*caustic;
    float light=.018+.093*(1.-z)+1.6*rim+glare+1.86*flare;
    light+=.31*line(z-.58,.054)*sat(-uv.x-uv.y)+.53*line(z-.28,.14);
    light+=(1.-rim)*(.032+1.29*w.r+.27*caustic*(1.-w.a));
    return vec2(light,max(w.g,.81*caustic*(.41+flare)));
}

// Nonlinear coordinates for a free liquid interface. Stretch, slosh, and higher modes
// are independent. The same coordinates bend both the outline and the refracted image.
vec2 dropUV(vec2 p,float a,float stretch,float lean){
    vec2 q=rot(lean)*p;
    q*=vec2(sqrt(stretch),1./stretch);
    q.x+=.073*q.y*q.y*sin(a*1.32);
    float ang=atan(q.y,q.x);
    q*=1.+.078*sin(3.*ang+a)+.044*cos(4.*ang-.7*a)+.033*sin(2.*ang+1.56*a);
    q.x*=1.-(.112+.084*cos(a))*q.y;
    return q;
}
vec2 liquidLens(vec2 p,vec2 center,float r,vec2 bg,float phase,float stretch,float lean){
    vec2 raw=(p-center)/r;
    if(dot(raw,raw)>8.)return bg;
    vec2 q=dropUV(raw,phase,stretch,lean);
    float d=length(q);
    if(d>1.22)return bg;
    vec2 surface=bead(q,vec2(.047*sin(phase),.019*cos(phase)),phase);
    float edge=line(d-.948,.094);
    return mix(bg+.21*line(d-.986,.18)*vec2(.86,.03),surface+vec2(.33*edge,0),1.-S(.93,1.018,d));
}
vec2 project(vec3 p){
    vec3 d=p-eye.xyz;
    return vec2(dot(d,ax.xyz),dot(d,ay.xyz))*eye.w/max(.05,dot(d,az.xyz));
}
float wave(vec2 q,float age,float e){
    float rad=length(q)+.017*sin(5.*q.y-2.1*T)*sin(4.*q.x+.49*T)+.006*cos(q.x*19.+3.*q.y);
    float phase=rad-(.062+2.47*sqrt(max(0.,age)))*e;
    float v=phase/(.075+.085*age);
    return sin(2.77*v+.41*sin(13.*rad+q.x*5.))*exp(-abs(v)*.29)*S(.0,.06,age)*(1.-S(.37,2.32,age));
}
vec2 pool(vec2 p,vec3 ray,float shore,vec4 geo,float rain){
    vec2 point=eye.xz+ray.xz*shore;
    float slope=.0,tilt=.0,cavity=0.;
    vec2 col=vec2(.011,.02);
    float outflow=S(4.33,5.,B);
    for(int i=0;i<8;i++){
        float a=(B-1.-floor(float(i)/2.)-.25*float(i%2))*240./174.;
        vec3 o=vec3(-.61+.81*sin(i*2.18),0,.51*cos(i*4.39));
        if(a<0.||a>2.32||ray.y>=-.001)continue;
        float e=i%2==0?1.:.81;
        vec2 q=point-o.xz;
        float strength=wave(q,a,e);
        slope+=strength+.37*wave(q,max(.0,a-.26),.82*e);
        tilt+=strength*normalize(q).x;
        cavity+=exp(-16.*dot(q,q))*sin(a*17.)*(1.-S(.09,.31,a));
        // Secondary rings at the mathematically predicted splashdown points.
        for(int k=0;k<10;k++){
            float angle=k*.628+float(i);
            float delay=.5+.23*cos(angle*4.+i);
            float tm=a-delay;
            if(tm>.0&&tm<.82)
                slope+=.23*wave(q-(.28+delay)*vec2(cos(angle),sin(angle)),tm*2.1,.22)*(1.-S(.1,.82,tm));
        }
    }
    if(ray.y<-.001){
        vec2 look=p/aspect+.5;
        float refl=texture(reflection,look+vec2(tilt*.06,slope*.18)).r;
        float beam=.076*pow(max(.0,cos(.84*point.x)),12.);
        col.x=(.39*abs(slope)+.21*abs(tilt)+.49*max(.0,cavity)+beam+refl*(.19+.66*outflow)+.47*S(.44,.88,slope))*(1.-S(8.,29.,shore));
        col.y=.136+.65*S(.15,.72,-slope);
    }
    col=col*(1.-geo.a)+geo.rg;
    col.r+=rain*(.15+.24*outflow);
    col*=S(.51,1.,B)*.98;
    for(int i=0;i<8;i++){
        float a=(B-1.-floor(float(i)/2.)-.25*float(i%2))*240./174.;
        if(a< -1.69||a>1.14)continue;
        float e=i%2==0?1.:.67;
        vec3 o=vec3(-.61+.81*sin(i*2.18),0,.51*cos(i*4.39));
        if(a<.051){
            float u=max(.0,-a);
            float stretch=(1.02+.46*exp(-4.*u)+.163*sin(14.*a+i))*(1.-.69*S(0.,.046,a));
            float h=.18*e+3.44*u+2.43*u*u;
            vec2 c=project(o+vec3(.086*sin(3.*a),h,0.));
            float r=.155*e*eye.w/dot(o-eye.xyz,az.xyz);
            if(i==0){
                float f=S(-.84,.0,a);
                c=mix(vec2(-.11+.065*sin(3.*a),-.124+.032*sin(6.*a)),c*vec2(1.,0.)+vec2(.0,mix(-.19,project(o).y-r,exp(8.*a))),f);
                r+=.171*(1.-f);
            }
            c.y+=.031*S(-.018,.04,a);
            col=liquidLens(p,c,r*(1.+.22*S(-.02,.04,a)),col,T*6.21+i,stretch,.09*sin(5.*a));
            if(u<.49)col=liquidLens(p,c-vec2(.006,r*(stretch+.48)),r*.198,col,T*8.,1.54,.04);
        }
        if(a>.426&&a<1.04){
            float d=a-.426;
            vec2 c=project(o+vec3(.064+d*.42,(.738+.87*d-3.47*d*d)*e,0.));
            col=liquidLens(p,c,.023*e,col,T*14.,1.+.22*sin(d*19.),-.16);
        }
        if(a>0.)for(int k=0;k<10;k++){
            float angle=k*.628+float(i);
            float delay=.5+.23*cos(angle*4.+i);
            if(a>delay)continue;
            vec3 pos=o+vec3(cos(angle)*(.28+a),a*(delay-a)*6.5,sin(angle)*(.28+a));
            col=liquidLens(p,project(pos),.008+.004*cos(4.*angle),col,T*9.+k,1.26,.21*sin(angle));
        }
    }
    return col;
}
vec2 spray(vec2 p,float a,float time,float spread,vec2 base){
    float nearest=12.;
    vec2 center=vec2(0.);
    vec2 hitPos=vec2(0.);
    float phase=0.;
    for(int i=0;i<148;i++){
        vec4 v=texture(noiseMap,(vec2(i+4,76.)+.5)/256.);
        vec2 pos=(v.xy-.5)*vec2(6.4,3.92);
        pos.y+=a*(v.z-.63)*1.8;
        float z=.16+mod(8.*v.z-time*(1.+v.w*.44),8.);
        vec2 c=rot(a*.63)*pos*spread/z;
        vec2 q=(p-c)*z;
        float radius=(.012+.194*pow(v.w,2.8))*(1.+.06*sin(a+v.z*41.));
        if(dot(q,q)<2.58*radius*radius&&z<nearest){
            vec2 form=dropUV(q/radius,v.z*6.28+a+T*3.7,1.04+.17*sin(T*4.+v.z*6.28+a),v.z*6.28+a);
            if(dot(form,form)>1.)continue;
            nearest=z;
            center=c;
            hitPos=q/radius;
            phase=v.z*6.28+a;
        }
    }
    if(nearest<10.){
        vec2 li=bead(dropUV(hitPos,phase+T*3.7,1.04+.17*sin(T*4.+phase),phase),center*.46,phase);
        li.x+=.28*line(length(dropUV(hitPos,phase+T*3.7,1.04+.17*sin(T*4.+phase),phase))-1.,.26);
        return mix(base,li,(1.-.55*S(2.,7.,nearest))*S(.01,.13,li.r));
    }
    return base;
}
// Smooth union in object space. A single meniscus pinches into several daughter drops.
// The lobes separate along the force vector while the sum of their volumes stays fixed.
vec2 neck(vec2 p,vec2 center,float r,float turn,float phase,float f,int mode,vec2 bg){
    vec2 q=rot(turn)*(p-center)/r;
    if(dot(q,q)>75.)return bg;
    float split=S(.08,.79,f);
    float move=split*.79+f*f*f*2.71;
    float d=10.;vec2 sampleN=vec2(0.);
    for(int k=0;k<5;k++){
        float n=float(k);
        float w=(k==0?.716:k==1?.641:k==2?.594:k==3?.466:.398);
        float angle=(mode<2?pi*float(k%2)+.23*sin(n*8.+f):n*1.2566);
        if(mode==3)angle+=move*.53;
        vec2 v=vec2(cos(angle),sin(angle));
        float mag=mode<2?(k==0?.12:k==1?.83:k==2?.97:k==3?1.61:1.93):(.73+.32*sin(n*7.5+mode));
        if(k==0&&mode>=2)mag=.13;
        vec2 pos=move*mag*v;
        pos.y+=f*f*.39*sin(n*27.+mode);
        float size=mix(1.,w,S(.0,.43,f));
        if(k>0)size*=S(.0,.34,f);
        if(size<.004)continue;
        vec2 u=dropUV((q-pos)/size,phase+n,1.+.15*sin(phase*1.22+n)-.21*sin(f*pi),.14*sin(n*3.));
        float g=(length(u)-1.)*size;
        float sm=.03+.43*(1.-S(.32,.74,f));
        float h=sat(.5+.5*(d-g)/sm);
        sampleN=mix(sampleN,u,h);
        d=mix(d,g,h)-sm*h*(1.-h);
    }
    if(d>.11)return bg;
    vec2 normal=rot(-turn)*sampleN;
    normal*=min(.999/max(length(normal),.001),1.);
    vec2 li=bead(normal,vec2(.012*sin(phase),0),phase);
    li.x+=.66*line(d+.043,.066);
    return mix(bg+vec2(.16*line(d,.084),0.),li,1.-S(-.025,.014,d));
}
vec2 memory(vec2 p,vec2 original){
    int i=T<162.84?0:T<168.356?1:T<173.87?2:3;
    float start=i==0?156.:i==1?162.84:i==2?168.356:173.87;
    float stop=i==0?162.84:i==1?168.356:i==2?173.87:178.011;
    float a=T-start,x=(T-start)/(stop-start),s=i%2==0?1.:-1.;
    float phase=2.48*T+i;
    float f=S(stop-1.46,stop,T);
    vec2 c=vec2(-s*(.18+.045*sin(phase*.54)),-.017+.032*sin(phase*.87));
    vec2 bg=spray(p,a*.39,a*.3,1.84,original*.036)*.27;
    float intro=S(0.,i==0?.42:.48,a);
    float r=.251+.014*cos(phase);
    if(i==0){c=mix(vec2(.147,.217),c,intro);r=mix(.026,r,intro);}
    else c=mix(vec2(-1.22*s,-.08),c,intro);
    float turn=i==0?1.51:i==1?.058:i==2?.19:-.37;
    if(i==3)turn-=1.22*f;
    bg=neck(p,c,r,turn,phase,f,i,bg);
    for(int k=1;k<6;k++){
        float n=float(k);
        float a=.49*phase+4.2*n;
        vec2 satellite=c+vec2(.38*cos(a),.285*sin(a))*(1.+.17*n);
        bg=liquidLens(p,satellite,.019+.012*sin(n*12.+x),bg,phase+n,1.+.15*cos(a),a);
    }
    return bg;
}
vec2 driftingGlass(vec2 p,vec2 base){
    int mode=T<162.84?-1:T<168.356?0:T<173.87?1:T<178.01?2:3;
    float start=mode==0?162.84:mode==1?168.356:mode==2?173.87:178.01;
    float life=(T-start)/.61;
    if(mode<0||life<0.||life>1.)return base;
    float s=mode%2==0?1.:-1.;
    float phase=2.48*start+mode;
    vec2 c=vec2(-s*(.18+.045*sin(phase*.54)),-.017+.032*sin(phase*.87));
    float turn=mode==0?1.51:mode==1?.058:mode==2?.19:-1.59;
    float angle=mode==0?1.51:mode==1?-.31:mode==2?1.2:1.01;
    vec2 velocity=vec2(cos(angle),-sin(angle));
    float r=.251+.014*cos(phase);
    c+=r*(1.82*life+3.36*life*life)*velocity;
    return neck(p,c,r,turn+life*.31,phase+life*2.,1.,mode,base);
}
vec2 breach(vec2 p,vec2 worldColor,float x){
    vec2 q=rot(.56*x+sin(x*4.)*.16)*p;
    float a=atan(q.y,q.x),r=length(q);
    float theta=a+sin(a*5.+3.*x)*.086;
    float spool=S(.04,.89,x);
    float ink=.3*sin(theta*12.-7.*x)+.26*cos(3.*theta+6.*x);
    ink+=.64*texture(noiseMap,vec2(a*4.+x,r*12.-x*15.)/256.).x;
    float iris=r-.087-.48*x*x+ink*.26;
    float flake=S(.0,.023,iris)*S(.23,.53,ink);
    float slashes=step(.904,fract(q.y*6.+q.x*.94+1.8*x));
    float filament=line(sin(21.*a+sin(2.6*a+r*6.+T)),.038)*S(.067,.42,r);
    vec2 col=worldColor*(.29+.49*flake);
    col.r+=flake*(.71+slashes)+filament*.73;
    if((x>.29&&x<.39)||(x>.67&&x<.805))col.r=1.-sat(col.r);
    for(int i=0;i<72;i++){
        vec4 seed=texture(noiseMap,(vec2(i,31)+.5)/256.);
        float z=1.42*seed.w-x;
        if(z<.0)continue;
        float angle=seed.y*6.28+.42*x;
        vec2 c=vec2(cos(angle),sin(angle))*(.017+.39*seed.x*seed.x)/(.1+z);
        vec2 d=q-c;
        float size=(.004+.033*seed.z*seed.z)/(.22+z);
        if(length(d)>size*3.6)continue;
        vec2 u=dropUV(d/size,angle+12.*x,.68+.69*seed.x,angle);
        float v=length(u);
        if(v>1.24)continue;
        float ring=line(v-.88,min(.51,.17+.004/size));
        float spec=line(length(u+vec2(.18,.11))-.73,.10);
        float hollow=step(.49,seed.y+sin(x*11.)*.23);
        col.r=mix(col.r,mix(1.-sat(col.r),1.,.12)*mix(1.,ring+.38*spec,hollow),1.-S(.92,1.13,v));
        if(seed.x>.84)col.g=.98;
    }
    return col;
}
vec2 optics(vec2 p,vec2 scene){
    if(B>=32.&&B<33.){
        float x=B-32.;
        vec2 c=breach(p,scene,x);
        if(x>.78)c=neck(p,vec2(.08,-.01),.09+1.35*S(.78,1.,x),.21,T*8.,.17,2,c);
        return c;
    }
    if(B>=79.&&B<80.){
        float x=B-79.;
        vec2 v=spray(p,x*2.7,x*6.4,.83,scene*.23);
        vec2 c=mix(scene,v,S(.018,.13,x));
        c=mix(c,breach(p,c,x),.72*bell(.0,.74,.21,x));
        c.r+=1.14*exp(-x*21.);
        return c;
    }
    if(B>=80.&&B<81.){
        float x=B-80.;
        float a=.16*floor(6.*x)+.04*x;
        vec2 bg=spray(p,2.7+a*.09,6.41+.1*a,.82,scene*.032)*.31;
        float f=S(.69,1.,x);
        vec2 u=neck(p,vec2(.023*cos(a*6.),0.),.263+.019*sin(T*8.4)+f*.69,-1.3,T*3.8,f,2,bg);
        if(x>.89)u=mix(u,breach(p,u,x),S(.89,1.,x));
        return u;
    }
    if(T>=156.&&B<129.)return driftingGlass(p,memory(p,scene));
    if(B>=129.&&B<131.)return driftingGlass(p,spray(p,-(B-129.)*1.74,-(B-129.)*3.7,.78,scene));
    return scene;
}
