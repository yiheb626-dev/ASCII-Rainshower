// Graphics are composed at the scene sampling rate. No vector element is drawn
// over the printed film. A cut carries onset, shot index, progress and camera.
float cutRibbon(vec2 q,float spin,float width,float gap){
    q=rot(spin)*q;
    float ix=floor(q.y/gap);
    float depth=hash(vec2(ix,cut.y));
    float offset=(depth-.5)*1.7;
    return line(fract(q.y/gap)-.5,width*(.34+.66*depth))*line(q.x+offset,.62+depth);
}
vec2 notation(vec2 p,vec2 v){
    float u=cut.z,r=length(p),a=atan(p.y,p.x);
    float burst=exp(-14.*cut.x);
    float slant=hash(vec2(17.,cut.y))*3.14;
    int index=int(cut.y+.1);
    float pulse=imp(B*4.,6.);
    float angle=slant+u*.4;
    if(B>=73.&&B<77.){
        vec2 z=rot((B-73.)*.87)*p;
        float radius=.12+.42*fract(B);
        float arc=line(length(z*vec2(1.,1.7))-radius,.012)*(1.-S(.4,.7,abs(z.x)));
        float parts=step(.47,fract(a*2.9+T));
        float dash=cutRibbon(z,.54,.35,.11)*pulse;
        v.x+=arc*(.6+parts)+dash;
        v.y=max(v.y,parts*dash);
    }
    if(cut.w>0.){
        // Short exposures of the curved blueprint of the bridge.
        vec2 z=rot(angle)*p;
        vec2 d=abs(z);
        float ring=line(r-.14-.84*u,.009+.047*burst);
        float chords=line(d.y-.25*d.x*d.x-.092*u,.009+.018*pulse);
        float bars=cutRibbon(z,1.56,.41,.064);
        float section=gate(.12,.59,d.x)*gate(.04,.21,d.y);
        float staff=step(.8,fract(49.*a+2.*u))*line(r-.29,.068);
        float white=(index%4==0?chords*1.3+ring:index%4==1?bars+section:index%4==2?ring+staff:staff+chords);
        float blue=(index%2==0?bars:chords+.4*ring);
        if(logo()>.0){white*=.27;blue*=.17;}
        v.x+=burst*(white+.38*blue);
        v.y=max(v.y,sat(blue*burst));
        if(index%3==1&&u>.79&&logo()==0.){
            float negate=step(.8,fract(3.7*z.x+.48*floor(13.*z.y)-4.*u));
            v.r=mix(v.r,1.-sat(v.r),negate);
        }
        if(cut.w>=24.){
            // Interrupted striped masks and moving glass shutters.
            float slit=fract(z.x*6.+u*2.);
            float pane=fract(z.y*3.5-.77*u);
            float skip=step(.53,slit);
            float blocks=abs(skip-step(.44,pane));
            float diag=step(.55,fract((z.y+z.x*1.14)*12.-4.*u));
            float tunnel=min(1.,step(.14,fract(r*4.-u))*line(r-.16-.23*u,.17));
            float cell=cut.w==24.?diag:cut.w==25.?blocks:mix(diag,blocks,tunnel);
            float band=S(.04,.13,abs(z.y-.08))*gate(.08,.57,r);
            v.x=mix(v.x,cell,band*.88);
            v.x=mix(v.x,1.-sat(v.x),step(.79,slit));
            v.y=max(v.y,step(.96,pane));
        }
    }
    if(T>=103.17&&T<105.53){
        float t=fract(B*2.);
        vec2 s=rot(floor(B*2.)*1.17+.29*t)*p;
        float gap=line(s.x+.78-1.56*t,.076+.15*imp(2.*B,4.));
        v.r=mix(v.r,1.-sat(v.r),gap*.92);
        float iris=line(length(s*vec2(1.2,1.))-.137-.53*t,.018);
        v.x+=iris*step(.25,fract(a*1.7));
    }
    if(T>=25.55&&T<29.){
        vec2 d=p+vec2(.02,.123);
        float a=atan(d.y,d.x)+6.*length(d)-T*2.4;
        float front=line(d.y+.011*sin(a*4.)+.09,.045);
        v.x+=front*.59*S(.19,.88,abs(d.x))*pow(.5+.5*cos(a*6.),2.);
    }
    if(T>=43.72&&B<32.){
        float u=S(43.72,44.218,T);
        float spoke=step(.82,hash(vec2(floor(171.*a),4.)));
        float ring=line(r-.614*(1.-u)-.071,.021);
        v*=1.-.81*u;
        v.x+=u*(spoke*S(.031,.33,r)+ring);
        v=liquidLens(p,vec2(0),.162-.083*u,v,T*12.,.77+.45*sin(19.*T),-1.31*u);
    }
    if(T>=125.95&&T<128.22){
        float x=(T-125.95)/2.27;
        vec2 z=rot(2.17*x)*p;
        float wall=z.y+.39*sin(z.x*5.+T*3.21)+.061*cos(z.x*21.-T*2.7);
        float soft=1.-S(.05,.27,abs(wall));
        float rim=line(wall,.014)+.57*line(abs(wall)-.031,.017);
        v.x=mix(v.x,1.-sat(v.x),soft)+1.38*rim;
        v.y=max(v.y,rim*step(.1,z.x));
        v=spray(p,2.8*x,4.+4.*x,.81,v);
    }
    if(T>=131.97&&T<135.66){
        vec2 q=rot(.42+T*.49)*p;
        float key=floor(q.y*112.);
        float speed=hash(vec2(key,3.));
        float trail=fract(q.x*(1.+speed)+T*(2.+4.*speed));
        float stream=pow(trail,5.)*step(.68,speed);
        v.x+=stream*(.87+.33*pulse);
        v.y=max(v.y,stream*step(.92,speed));
    }
    if(B>=105.&&T<153.18){
        float edge=exp(-15.*cut.x);
        vec2 q=rot(.48+cut.y*1.32)*p;
        float w=.074+.28*edge;
        float mask=line(q.x+.79-2.14*cut.z,w);
        v.x=(v.x+.033)*(1.+.18*pulse+.18*hit());
        v.x=mix(v.x,1.-sat(v.x),.68*mask);
        v.x+=edge*line(q.y+.16*sin(q.x*6.+T),.012);
    }
    if(B>=129.&&B<145.){
        float light=S(188.84,195.1,T);
        v.x=mix(v.x,1.18*(1.-S(.11,.72,v.x)),light);
        if(T>194.68){
            float x=pow(S(194.68,200.08,T),1.85);
            float wave=fract(B*2.);
            float pulse=imp(4.*B,7.);
            float pin=hash(vec2(floor(a*81.),4.));
            float front=(.95-.77*wave)*(1.-.94*x);
            float lines=step(.79,pin)*S(.21,.87,fract(4.*r+wave+pin));
            float spike=pow(.5+.5*cos(a*48.+.64*sin(T*4.7)),22.);
            float dash=step(.64,fract(a*13.+wave));
            float arc=line(r-front,.01+.025*(1.-x))*dash;
            float centre=line(r-.11*(1.-x),.017+.041*pulse);
            float foil=spike*(1.-S(.3,.87,r));
            float inside=1.-S(.24*(1.-x),1.36*(1.-x)+.13,r);
            v.x*=1.-.95*x;
            v.x+=((foil+lines+arc)*(.81+.67*pulse)*inside+centre)*S(194.7,195.32,T);
            float flight=1.-S(199.76,200.08,T);
            float hitRing=line(r-1.16*flight,.006+.015*flight);
            v.x+=hitRing*(.82+.76*pulse)+.49*step(.924,pin)*S(.06,.63,r)*flight;
            v.y=max(v.y*(1.-x),arc*inside);
            v*=1.-S(199.98,200.075,T);
        }
    }
    return v;
}
float sunrise(vec2 p,float t){
    // A widening tear in a layered cloud shelf. Light breaks into a sparse
    // fan of fine shafts and broad diffused veils.
    vec2 d=p-vec2(.185+.068*sin(t*.66),-.197+.037*sin(t*.91));
    float r=length(d);
    float theta=atan(d.x,d.y+.024);
    float c=fbm(p*vec2(3.1,8.4)-vec2(.24,.053)*t);
    float g=fbm(p*vec2(1.6,5.1)+vec2(.25,.11)*t+1.8*c);
    float hole=r-.042-.013*t+.47*(c-.51)+.31*(g-.5);
    float shelf=S(-.04,.08,hole);
    float cl=.16+.59*g+.21*c-.31*shelf+.17*S(-.1,.37,p.y);
    float slot=fbm(vec2(11.7*theta-.57*t,18.+.08*t));
    float thin=fbm(vec2(53.*theta-.8*t,.19*t));
    float rays=pow(S(.22,.78,slot),2.)+.39*S(.5,.77,thin);
    float sun=1.11*exp(-r*6.2)+1.-S(.036,.041,r);
    return cl+sun+1.41*rays*S(-.13,.014,d.y)*exp(-1.11*r)+.35*line(hole,.059);
}
