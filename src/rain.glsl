float n(vec2 p){return texture(noiseMap,(p+.5)/256.).r;}
float fbm(vec2 p){
    float v=.0,a=.51;
    for(int i=0;i<7;i++){v+=a*n(p);p=mat2(1.63,-1.22,1.22,1.63)*p+7.67;a*=.49;}
    return v;
}
vec2 rainField(vec2 p){
    // y increases down the film. Rotation of the camera never inverts gravity.
    float x=T;
    bool reverse=T>=156.;
    float dir=reverse?-1.:1.;
    float force=gate(129.,145.,B);
    float breeze=.094+.079*sin(T*.67)+.097*gate(17.,32.,B);
    float density=.29+.20*bell(45.8,89.7,1.,T)+.13*gate(17.,32.,B);
    // More open sky and a clear rail corridor. Keep long streaks at full opacity.
    float clearAir=bell(44.7,84.50,.69,T);
    density*=1.-.55*clearAir;
    if(T>=156.)density=.27;
    vec2 sum=vec2(0.);
    for(int i=0;i<5;i++){
        float k=float(i);
        float spin=force*(.75*sin((B-129.)*2.1+k)*length(p));
        vec2 q=rot(spin)*(p+vec2((breeze+.014*k)*p.y,0.));
        float cols=336.*exp(-.48*k);
        float col=floor(q.x*cols);
        float speed=(.44+.5*hash(vec2(col,21.+k)))*(.96+.58*k);
        vec2 uv=vec2(q.x*cols,(q.y-dir*x*speed)*(7.5-1.37*k))+vec2(0.,15.27*k);
        vec4 v=texture(noiseMap,(floor(uv)+.5)/256.);
        if(v.x>density*(1.-.145*k)*(1.-.067*k*clearAir))continue;
        vec2 d=fract(uv)-vec2(.5,.5);
        float tail=(.087+.34*v.w)*(.74+.13*k);
        float phase=dir*d.y/tail;
        float width=(.51-.103*k)*(.83+.31*v.z);
        float value=line(d.x,width)*S(-1.,.04,phase)*(1.-S(.015,.14,phase));
        if(k>=3.){
            vec2 head=d*vec2(cols<65.?8.:7.,47.-5.*k);
            value+=.66*(1.-S(.13,1.,length(head)));
            if(k==4.&&v.y>.62)value+=.58*line(length(head*vec2(.92,.72))-.89,.34);
        }
        value*=.39+.42*v.w+.34*k;
        sum+=value*vec2(1.,step(.78,v.z));
    }
    return sum;
}
// Light scattered along the edges of a bank of low clouds.
// Weather layers
float sky(vec3 ray,vec2 p,float day){
    vec2 q=ray.xz/(.29+abs(ray.y))*1.36+vec2(.061*T,-.043*T);
    float u=fbm(q+vec2(3.,1.));
    float f=fbm(q+2.*u);
    float cloud=S(.32,.77,f+.19*u);
    float contour=line(f+.19*u-.69,.056);
    float horizon=exp(-abs(ray.y)*4.5);
    float moon=dot(ray,normalize(vec3(-.78,.26,.62)));
    float sun=.74*pow(max(.0,moon),17.)+.87*S(.984,.986,moon);
    float bright=.035+.34*horizon+.14*day+sun;
    float light=bright*(1.-cloud*.93)+contour*bright*.6;
    light+=day*(.63+.35*horizon)*(.55+.65*cloud)+.046*u;
    return light;
}
vec4 land(vec2 uv){
    vec2 d=vec2(1./1440.,1./576.)*.82;
    vec4 a=texture(world,uv+d),c=texture(world,uv-d);
    vec4 e=texture(world,uv+vec2(d.x,-d.y)),f=texture(world,uv-vec2(d.x,-d.y));
    vec4 g=texture(world,uv);
    vec4 avg=(a+c+e+f+2.*g)/6.;
    vec4 peak=max(g,max(max(a,c),max(e,f)));
    avg.rg=mix(avg.rg,peak.rg,vec2(.32,.61));
    return avg;
}
float water(vec3 ray,vec2 uv,float dist,float day,out float cobalt){
    vec3 pos=eye.xyz+ray*dist;
    vec2 xz=pos.xz;
    float ripple=fbm(xz*vec2(.59,2.52)+vec2(.46,.87)*T);
    float y=(ripple-.48)*(.075+.11*abs(ray.y));
    vec2 jitter=vec2((n(xz*2.+T)-.5)*.014,y);
    vec4 mirrored=texture(reflection,uv+jitter);
    float spec=pow(sat(1.-abs(dot(normalize(vec2(.82,-.55)),normalize(ray.xz)))*1.54),14.);
    if(B>=85.&&B<101.){
        float f=sin(4.*xz.y+xz.x*.27+.95*T);
        vec4 flatSea=texture(reflection,uv+vec2(0.,.008*(ripple-.5)));
        cobalt=flatSea.g;
        float reflection=mix(.046+.24*day,flatSea.r,flatSea.a);
        return reflection*(.75+.43*ripple)+.04*max(f,0.)+.14*S(.6,.81,ripple);
    }
    if(B>=129.&&B<157.){
        float light=S(141.,145.,B)*(1.-S(155.,157.,B));
        float h=.26+.18*ripple+.72*light;
        vec4 reflectionSample=texture(reflection,uv+vec2(0.,.006*(ripple-.5)));
        float channelZ=xz.y-48.*sin(.011*xz.x)-.13*xz.x;
        cobalt=0.;
        if(light>.0){
            vec2 flow=vec2((xz.x-6.*T)*.046,channelZ*.29);
            float drift=fbm(flow*.48+.12*fbm(flow));
            float glint=line(drift-.53,.019);
            float wake=1.-S(.0,.095,abs(drift-.39));
            float cityFade=S(330.,419.,abs(channelZ));
            float edge=1.-S(59.,108.,abs(channelZ));
            float trail=.065+.22*wake-.23*glint;
            h-=trail*light*edge;
            h=mix(h,.39+.12*drift+.21*S(445.,502.,dist),cityFade*light);
            cobalt=.19*light*glint;
        }
        float coast=reflectionSample.a*S(.5,.9,abs(ray.y));
        float shimmer=.51*spec*pow(ripple,3.);
        cobalt=max(cobalt,reflectionSample.g*.54);
        if(B<137.)h*=.49;
        if(B>=137.&&B<144.)h*=.67;
        return max(.01,h+shimmer-.14*coast-.27*reflectionSample.a*(1.-light));
    }
    float under=.053+day*.6+.72*spec;
    float l=mix(under,mirrored.r,mirrored.a);
    l*=.32+1.18*S(.27,.68,ripple);
    l+=.65*S(.62,.79,ripple)*(.28+.82*spec);
    cobalt=mirrored.g+.54*S(.62,.78,ripple);
    return l;
}
// Backlit stratocumulus. Near layers cast a penumbra on successive shells.
float cloudBreak(vec3 dir,vec2 p,float a){
    vec2 c=dir.xy/(abs(dir.z)+.74);
    vec2 sun=vec2(.35*cos(a*.67),-.18+.13*sin(a*.35));
    vec2 toLight=p-sun;
    float dist=length(toLight);
    float x=atan(toLight.y,toLight.x);
    float streak=fbm(vec2(x*13.,.13*T));
    float radiance=.37+.51*exp(-1.4*dist)+.61*exp(-5.*dist)+1.2*line(dist-.076,.014);
    radiance+=.85*(1.-S(.071,.078,dist));
    float daze=.0;
    float shift=fbm(p*.86+float(5)+.011*T);
    for(int i=0;i<6;i++){
        float layer=float(i);
        vec2 q=p*vec2(1.54,2.77)+c*.74+vec2(shift,.71*shift);
        q=q*(.89+.25*layer)+vec2(.17*T,0.)*(1.+layer*.18)+13.2*layer;
        float v=fbm(q)+.16*fbm(q*2.+7.)-.049*layer;
        float shade=S(.52,.68,v);
        float edge=1.-S(.0,.042,abs(v-.62));
        radiance=mix(radiance,.031+.12*shade+.18*sat(1.-dist),shade);
        daze=mix(daze,edge*.38,shade);
    }
    return radiance+daze+pow(streak,3.)*.66*sat(1.-dist);
}
float sunrise(vec2 p,float t);
vec2 notation(vec2 p,vec2 v);
vec2 tremor(vec2 p,vec2 bg);
void main(){
    vec2 uv=gl_FragCoord.xy/grid,p=(uv-.5)*aspect;
    float drive=hit(),sub=B*4.;
    float second=gate(129.,145.,B);
    float run=gate(17.,32.,B)+second;
    float urgent=gate(29.,32.,B);
    float attack=imp(sub,5.1);
    float seed=hash(vec2(floor(p.y*47.),floor(T*27.)));
    float tearing=step(.875,seed)*drive*run;
    vec2 q=p;
    q.x+=(seed-.932)*tearing*1.23;
    q/=1.+run*.067*attack;
    vec2 look=q/aspect+.5;
    vec3 dl=az.xyz*eye.w+ax.xyz*q.x+ay.xyz*q.y;
    vec3 ray=normalize(dl);
    float inverse=gate(81.,114.,B);
    float day=.85*S(140.,145.,B);
    day+=.59*S(131.,136.,B)*(1.-S(136.,139.,B));
    day+=.57*bell(81.,90.,2.,B)+.73*bell(90.,98.,1.,B)+.48*bell(100.,105.,1.,B);
    day+=.57*bell(104.65,113.02,.48,B);
    float l=sky(ray,q,day);
    if(B>=85.&&B<101.){
        vec2 pos=q-vec2(.42*cos(B*.84),-.065+.18*sin(B*.49));
        float dist=length(pos);
        float radius=.154+.03*drive+.071*cos(B*1.54);
        float flash=gate(89.,97.,B);
        float disc=(1.-S(radius,radius+.008,dist));
        float halo=exp(-3.*dist);
        l+=halo*.45;
        l=mix(l,mix(1.4,.011,flash),disc);
        l+=.85*line(dist-radius-.018,.01);
    }
    if(B>=89.&&B<97.)l=mix(l,.81+.17*ray.y,.33);
    if((B>=21.&&B<25.)||(B>=133.&&B<137.)){
        float pulse=imp(2.*B,8.)+.33*imp(B*4.,11.);
        l+=pulse*(.58+.26*max(.0,ray.y));
    }
    if(B>57.&&B<77.){
        float mask=S(57.,61.,B)*(1.-S(72.,76.97,B));
        l=mix(l,cloudBreak(ray,q,B-61.),mask);
    }
    if(B>=53.&&B<57.)l*=.07;
    if((cut.w==8.||cut.w==9.||cut.w==7.)&&T<195.){
        float haze=fbm(p*vec2(3.1,12.)+vec2(T*.49,-T*.31));
        float veil=.25+1.42*S(.14,.78,haze+.17*p.y)+.15*attack;
        l=mix(l,veil,.91);
    }
    if(T>=128.22&&T<130.42)l=cloudBreak(ray,p,T-128.2);
    if(T>211.91&&B<161.)l=mix(l,sunrise(p,T-211.91),S(211.91,214.51,T));
    float blue=0.;
    vec4 geo=land(look);
    float distanceZ=.04/max(.000005,1.00002-texture(depthMap,look).r);
    float shore=abs(eye.y)*length(dl)/max(.0001,-dl.y);
    if(gate(53.,73.,B)<.5&&ray.y<-.003&&eye.y>0.&&shore<(B>=144.&&B<155.?940.:480.)&&shore<distanceZ*length(dl)/eye.w){
        float tint=.0;
        float sea=water(ray,look,shore,day,tint);
        l=mix(sea,l,B>=144.&&B<155.?S(510.,940.,shore):S(280.,480.,shore));
        blue=tint;
        if(shore+1.<distanceZ*length(dl)/eye.w)geo*=0.;
    }
    l=l*(1.-geo.a)+geo.r;
    blue=max(blue*(1.-geo.a),geo.g);
    vec2 rainData=rainField(p);
    float rain=rainData.x;
    float clearing=1.-.92*S(147.,159.,B);
    float dropPower=(.91-.49*run)*(1.-geo.b*.79)*clearing;
    if(B>=79.&&B<81.)dropPower*=.12;
    if(B>=60.&&B<73.)dropPower*=.73;
    l+=rain*dropPower;
    blue=max(blue,sat(rainData.y*dropPower*2.3));
    if(T>12.58&&T<12.655||T>12.823&&T<12.868)l=1.-sat(l*1.56);
    if(B>=53.&&B<57.){
        l+=.47*line(length(q)-(.16+.53*fract(B)),.007)*(1.-fract(B));
    }
    if(B>=57.&&B<73.){
        l-=rain*.215;
        blue*=.46;
    }
    if(B>=69.&&B<73.){
        float v=B-69.;
        float wav=sin(v*4.+p.x*6.)*.024;
        float belt=abs(p.y+.042+wav+.15*sin(v)*p.x);
        float z=exp(-11.*belt);
        l=mix(l,1.23-.98*sat(l)+z*.43,S(.0,.4,v)*(1.-geo.a));
        if(belt<.009)blue=.91;
        float thread=line(belt-.024,.007);
        l+=.63*thread;
        float rib=line(length(q+vec2(.17*sin(B),.0))-.087-.37*fract(B),.009);
        l=mix(l,.03,step(.68,fract(q.x*11.-v))*rib);
    }
    if(B<5.){
        vec2 pond=pool(p,ray,shore,geo,rain);
        float k=S(4.81,5.,B);
        l=mix(pond.r,l,k);blue=mix(pond.g,blue,k);
    }
    if(B>=14.75&&B<17.){
        float backLight=exp(-dot(p+vec2(.28,.17),p+vec2(.28,.17))*5.4);
        l+=(.55+.32*sin(2.*p.y+T*.83))*backLight*(1.-geo.a);
    }
    if(B>=77.&&B<79.){
        float r=length(p);
        float fan=atan(p.y,p.x);
        float thread=pow(.5+.5*cos(173.*fan+8.*B),42.);
        l=geo.r+(.037+.28*thread)*exp(-r*4.)+.22*rain;
        blue=geo.g;
    }
    if((B>16.&&B<25.)||(B>=129.&&B<137.)){
        l*=1.04+.27*drive;
        float a=atan(p.y,p.x);
        float r=length(p);
        float streak=texture(noiseMap,vec2(floor(a*108.),floor(14.*r-27.*B))*.00390625).r;
        l+=step(.96,streak)*S(.16,.81,r)*(.26+.6*attack);
    }
    if(run>0.){
        float blank=gate(.74,.91,fract(sub))*step(.50,hash(vec2(floor(sub),2.)))*(1.-.71*second);
        l*=1.-blank*.74;
        if(fract(sub)<.082&&mod(floor(sub),4.)==1.)l=1.-sat(l*1.47);
        blue=max(blue,tearing*.29);
    }
    if(B>=81.&&B<105.){
        float staccato=gate(97.,104.5,B);
        float x=fract(sub);
        float punch=imp(sub,7.);
        if(B<82.)l+=1.18*exp(-(B-81.)*13.);
        float strobes=gate(.56,.89,x)*staccato*step(.64,hash(vec2(floor(sub),8.)));
        l*=1.+.17*drive+.26*punch;
        l=mix(l,1.-sat(1.24*l),strobes);
        if(B>=97.&&B<101.)l*=.59+.67*imp(sub,3.);
    }
    vec2 liquid=optics(p,vec2(l,blue));
    l=liquid.x;blue=liquid.y;
    if(second>.5){
        float x=B-129.;
        float k=fract(B*4.);
        float thin=gate(8.,15.8,x);
        float punch=imp(B*4.,5.8);
        float blast=imp(B,15.)+.31*imp(B*2.,10.);
        l*=1.+.27*blast+.37*punch+.25*drive;
        float edge=abs(length(p)-.91*fract(2.*B));
        l+=.57*line(edge,.009)*(1.-fract(2.*B))*drive;
        float splice=step(.58,hash(vec2(79.,floor(sub))))*gate(.56,.89,k)*(1.-thin);
        if(x<.277)l+=1.11*exp(-12.*x);
        if(splice>0.)l=1.-sat(l);
        if(x>14.79)l*=1.-S(15.23,16.,x);
    }
    if(urgent>.5){
        float cell=fract(8.*B);
        float cut=gate(29.5,30.,B)+gate(30.75,31.,B);
        float flash=step(cell,.24)*step(.67,hash(vec2(floor(8.*B),12.)));
        float v=max(cut,flash);
        float w=S(.58,.95,fract(4.*B))*gate(31.,32.,B);
        l=mix(l,1.-sat(l*1.72),v)*(1.-w);
        l+=w*line(p.y,.003+abs(sin(T*33.))*.012);
    }
    if(B>=33.&&B<65.){
        float x=B-33.;
        float k=fract(sub);
        float a=imp(sub,6.5)*(.48*drive+.52*strike.x);
        float spot=pow(sat(1.-.69*length(p)),2.);
        l+=a*(.41*spot+.86*l)+.056*sin(p.x*8.+p.y*3.+T);
        if(B<33.27)l+=1.6*exp(-x*16.);
        if((x>=3.75&&x<4.)||(x>=7.75&&x<8.)||(x>=15.50&&x<15.86)){
            if(mod(floor(k*4.),3.)==1.)l=1.-sat(l*1.6);
            else l*=.31;
        }
    }
    if(B>=145.&&B<157.){
        float light=imp(B,7.1);
        float a=1.-S(145.,151.,B);
        l+=1.29*exp(-9.*(B-145.));
        l*=1.+.24*light;
        blue*=1.-.4*a;
    }
    if(B>=156.&&B<161.){
        float wash=.83*S(156.1,158.9,B);
        if(geo.a>.84&&geo.b<.2&&distanceZ>13.&&p.y<.15)
            l=mix(l,max(l,.47),wash);
    }
    if(T>=156.&&B<129.){l+=.55*rain;blue=max(blue,sat(rainData.y));}
    if(B<161.){
        vec2 graphic=notation(p,vec2(l,blue));
        l=graphic.x;blue=graphic.y;
    }
    if(T>212.23&&T<214.09){
        float scan=exp(-9.*abs(T-213.08));
        float pulse=line(p.y-.088,.003+.018*scan);
        l+=pulse*scan*(.38+1.34*exp(-abs(p.x)*5.));
        blue=max(blue,.76*scan*pulse);
    }
    if(T>214.&&B<161.){
        // Light reflected from the distant bank just grazes the deck.
        vec2 d=p-vec2(.185+.068*sin((T-211.91)*.66),-.197+.037*sin((T-211.91)*.91));
        float angle=atan(d.x,d.y+.014);
        float sunlit=sat(sin(19.*angle+T*.84)*.51+sin(13.*angle+2.)*.48);
        float edge=line(d.y-.27+.21*d.x,.007);
        float diffraction=(.37*pow(sunlit,3.)+.064)*S(.09,.26,d.y)*(1.-S(.31,.84,length(d)))*(1.-geo.b);
        l+=diffraction+.43*edge*(1.-geo.a);
        blue=max(blue,.45*edge*(1.-geo.a));
    }
    if(T>=153.18&&T<156.){
        vec2 skin=tremor(p,vec2(l,blue));
        l=skin.x;blue=skin.y;
    }
    if(T>=204.1&&T<214.6&&geo.a<.24&&ray.y<-.015){
        vec2 pos=eye.xz+ray.xz*shore;
        for(int i=-1;i<2;i+=2){
            float d=length(pos-vec2(0.,float(i)*68.));
            float rad=(T-204.39-.27*float(i))*16.;
            if(rad>.0){
                float wake=(line(d-rad,2.3)+.56*line(d-.87*rad,.92))*(1.-S(33.,93.,rad));
                float echo=length(pos-vec2(0.,i*19.))-(T-209.14)*21.;
                wake+=.47*line(echo,1.5)*(1.-S(211.,214.,T));
                l*=1.-wake*.66;blue=max(blue,wake*.81);
            }
        }
    }
    if(cue.x>=0.&&cue.x!=23.){
        float enter=1.-S(.33,.59,cue.y);
        float a=enter;
        vec2 focus=textBox.xy;
        vec2 off=abs(p-focus);
        float width=max(textBox.z*.012,textBox.w*.008)+.095;
        float shade=exp(-pow(off.x/width,3.)-pow(off.y/.077,2.))*(1.-enter);
        float silhouette=texture(typeMask,uv).r;
        vec2 foot=vec2(.0021,.0037);
        for(int k=0;k<10;k++){
            vec2 o=vec2(cos(k*.62832),sin(k*.62832))*foot;
            silhouette+=.8*texture(typeMask,uv+o).r+.37*texture(typeMask,uv+o*2.2).r;
        }
        float glyph=1.-exp(-1.08*silhouette);
        shade*=.73;
        if(B>=114.&&B<129.)shade*=.05;
        if(B<5.)shade*=.5;
        if(B>=77.&&B<79.)shade*=.38;
        float opacity=S(.0,.12,cue.z)*S(.0,.125,cue.y);
        float tint=max(max(.95*shade,(B<5.?.21:.64)*enter)*opacity,.96*glyph);
        if(cue.x==20.){
            float band=1.-S(.118,.245,abs(p.y));
            tint=max(.98*glyph,(.22+.48*band)*opacity);
        }
        float dark=gate(157.,161.,B)+gate(69.,73.,B);
        l=mix(l,dark*1.28,tint);
        blue*=1.-tint;
    }
    if(B>=161.){float left=.48*(1.-S(.0,.104,cue.y));l*=left;blue*=left;}
    float aperture=.381+.067*run*attack;
    float matte=1.-S(aperture-.009,aperture+.001,abs(p.y));
    l*=matte;
    pixel=vec4(clamp(l,0.,1.4),sat(blue)*matte,-1,0);
}
