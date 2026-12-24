// Last free droplet suspended from a broken strand of the cable.
float hang(float x){
    return -.179+.165*x-.083*x*x+.066*sin(2.2*x-.67)+.009*cos(T*7.+3.*x);
}
vec2 cableDew(vec2 p,vec2 v){
    float a=sat((T-153.18)/1.82);
    float zoom=1.+1.88*S(.06,1.,a);
    vec2 q=(p+vec2(.19,.18))/zoom+vec2(0,hang(0));
    q.x+=.54*(1.-S(.0,.88,a));
    float d=q.y-hang(q.x);
    float braid=sin(428.*q.x+124.*d+.14*sin(T*8.));
    float thick=.009+.0025*braid;
    v*=.92-.48*S(.39,.96,a);
    v.x=mix(v.x,.044+.19*braid+.63*line(d+.006,.0035),line(d,thick*1.75));
    v.x+=line(d+.012,.0022)*(.78+.21*braid);
    v.y=max(v.y,.87*line(d-.006,.003));
    for(int i=-8;i<=8;i++){
        float x=float(i)*.071+.036*sin(float(i)*7.);
        if(i==0)continue;
        float f=T*8.+i;
        float r=.003+.011*hash(vec2(i,42.));
        v=liquidLens(q,vec2(x,hang(x)+r+.005),r,v,f,1.13+.12*sin(f),.04*cos(f));
    }
    float k=S(.66,.97,a);
    float release=sat((a-.909)/.091);
    vec2 main=vec2(.002*cos(T*4.)+.014*release*release,hang(0)+.013+.009*k+.116*release*release);
    float w=.009*(1.-S(.901,.973,a));
    if(q.y>hang(0)&&q.y<main.y&&w>.0001){
        float d=line(q.x,w*(.19+.81*pow(abs(2.*(q.y-hang(0))/(main.y-hang(0))-1.),1.67)));
        v.x=max(v.x,d);
    }
    v=liquidLens(q,main,.0165,v,T*6.,.98+.15*sin(13.*T)+.73*k-.5*release,.14+.21*release);
    return v;
}
vec2 route(float k){
    return vec2(-.136+.234*k+.033*sin(3.14*k),-.088+.235*k-.041*sin(3.14*k));
}
vec2 tremor(vec2 p,vec2 bg){
    if(T<155.)return mix(bg,cableDew(p,bg),S(153.18,153.36,T));
    // Projected head with the crown closer to camera. The face is left blank.
    float f=clamp(F-9300.,.0,59.);
    float age=f/60.;
    vec2 h=rot(.30)*(p-vec2(-.064,-.082));
    h.x-=.011*sin(age*1.77);
    vec2 v=.043*bg;
    vec2 u=h/vec2(.318,.347);
    u.x*=1.+.34*max(u.y,0.);
    float cheek=dot(u,u);
    float below=h.y-.275+.47*h.x*h.x;
    float fold=below+.064*cos(7.*h.x-1.7*age)+.042*sin(h.x*8.+below*18.);
    float collar=gate(.021,.178,fold)*gate(-.43,.62,h.x);
    v.x+=.24*line(below-.089,.025);
    v.x+=collar*(.23+.71*line(fold-.081,.064)+.12*cos(fold*123.));
    v.y=max(v.y,collar*.96);
    float neck=gate(.08,.31,h.y)*gate(-.165,.14,h.x);
    v=mix(v,vec2(.073,.03),neck);
    float fill=.37+.21*(1.-cheek)+.21*h.x;
    fill+=.18*S(.14,.28,h.x+.49*h.y);
    fill+=.17*line(cheek-.973,.036);
    v=mix(v,vec2(fill,.035),1.-S(.975,1.016,cheek));
    // Each taper has two wind modes and an independent leading highlight.
    for(int i=-22;i<=22;i++){
        float fi=float(i),x=fi/22.,side=sign(x);
        float r=hash(vec2(fi,17.));
        float reach=.275+.209*r+.32*S(.58,1.,abs(x));
        float k=sat((h.y+.44)/reach);
        float drift=(.037*sin(5.*age+fi)+.127)*k*k;
        float arc=x*(.151+.29*k-.124*k*k)+drift-.101*(1.-k);
        arc+=.089*sin(4.1*k+2.*x)*k+.02*side*k;
        float width=(.009+.057*r)*pow(1.-k,.84);
        float dx=h.x-arc;
        float mask=(1.-S(width*.8,width+.005,abs(dx)))*(1.-S(.94,1.,k));
        float shine=.041+.14*line(k-.41-.07*sin(x*6.),.099)+.28*line(dx+width*.83,.002);
        v=mix(v,vec2(shine*.47,.12),mask);
    }
    // From impact, through contact-angle hysteresis to sliding and necking.
    float flight=1.-sat(f/5.);
    float press=exp(-pow(abs(f-5.7)/1.67,2.));
    float swell=S(10.,25.,f);
    float fall=pow(sat((f-25.)/23.),1.65);
    float k=.082*swell+.918*fall;
    float leave=sat((f-48.)/11.);
    float separate=leave*.48+.52*leave*leave;
    vec2 c=mix(route(k),vec2(.147,.217),separate)-vec2(.068,.123)*flight;
    float join=S(.47,.59,k);
    float r=.026+.004*join-.004*leave;
    float angle=.48+.22*sin(3.14*k);
    float stretch=1.04+.46*flight-.51*press+.18*swell+.26*fall+.19*sin(leave*6.28);
    float wet=0.;
    for(int i=0;i<40;i++){
        float w=float(i)/39.;
        if(k<w)continue;
        float radius=.0032+.0063*hash(vec2(i,1.));
        float streak=line(length(p-route(w)),radius)*exp(-4.3*(k-w)-leave*.98);
        wet=max(wet,streak);
    }
    v.x*=1.-wet*.98;v.x+=.34*line(wet-.26,.125);
    if(k<.63)v=liquidLens(p,route(.565),.0104,v,2.19,1.06,.4);
    if(f>46.){
        v=liquidLens(p,route(1.),.0092,v,4.3,1.17,.33);
        vec2 d=rot(.61)*(p-route(1.));
        float tail=line(d.x,.013*(1.-S(.44,.86,leave))+.0003)*gate(.0,.086*separate,d.y);
        v.x+=tail*.59;
    }
    vec2 w=rot(angle)*(p-c)/r;
    w*=vec2(sqrt(stretch),1./stretch);
    w.x*=1.-(.21+.28*swell)*w.y;
    w.x+=.099*w.y*w.y;
    w*=1.+.093*sin(3.*atan(w.y,w.x)+age*21.);
    float d=length(w);
    if(d<1.43){
        float spec=line(length(w-vec2(-.31+.15*sin(age*11.),-.28)),.32);
        float l=.021+.18*S(.03,.82,d)+1.63*spec+1.28*line(d-.88,.145);
        l+=.91*line(d-.66,.17)*S(.01,.41,w.y);
        vec2 pearl=vec2(l,.87*S(.32,.63,w.y));
        v.x+=.44*line(d-1.08,.22);
        v=mix(v,pearl,1.-S(.96,1.1,d));
    }
    return v;
}
