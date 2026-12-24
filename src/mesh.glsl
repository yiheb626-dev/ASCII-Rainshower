in vec3 P,N;
in vec2 U;
flat in vec2 params;
uniform vec4 eye,clockData,band,strike,refl;
uniform sampler2D noiseMap;
out vec4 pixel;
float sat(float v){return clamp(v,0.,1.);}
float rnd(vec2 p){return texture(noiseMap,(floor(p)+.5)/256.).r;}
void main(){
    if(refl.x>.5 && P.y<0.)discard;
    float b=clockData.y;
    float beat=exp(-fract(4.*b)*7.);
    float hit=sat(.4*strike.x+.3*strike.w+.6*beat);
    float finale=smoothstep(142.,155.,b);
    vec3 view=eye.xyz-P;
    float depth=length(view);view/=max(depth,.01);
    int mat=int(params.x+.5);
    float key=params.y;
    float rim=pow(sat(1.-abs(dot(view,N))),3.);
    float lit=abs(dot(N,normalize(vec3(.83,.57,.28))));
    float l=.037+.32*lit+.13*rim,blue=.035;
    float ink=0.;
    if(mat==1){ // galvanized beams
        float d=min(min(fract(U.x*2.),fract(-U.x*2.)),min(fract(U.y*.5),fract(-U.y*.5)));
        l=.08+.72*pow(lit,2.)+.41*rim+step(d,.024)*.64;
        if(b>=13.&&b<25.) l*=1.57;
        l+=step(.93,rnd(P.xz*21.+P.y))*.18;
        blue=.045;
    }else if(mat==2){l=1.22;blue=0.;}
    else if(mat==3){l=1.32;blue=1.;}
    else if(mat==4){ // wet deck, shallow reflections of the lamps
        float x=abs(P.x);
        vec2 grain=texture(noiseMap,P.xz*vec2(.86,.094)).rg;
        float pool=texture(noiseMap,P.xz*vec2(.033,.007)).r;
        float puddle=.5+.5*grain.x;
        float strip=exp(-abs(x-5.95+.25*grain.r)*2.2);
        float sheen=pow(sat(dot(normalize(vec3(.08,-.13,.99)),view)),35.);
        l=.012+.078*pool+.13*grain.x*rim+strip*puddle*(.64+.24*sin(P.z))+.65*sheen*puddle;
        if((x<.081&&fract(P.z/5.)<.57)||abs(x-5.6)<.065)l=.96*grain.y+.4;
        if(fract(P.z*.25)<.012)l*=.14;
        blue=strip*.66;
    }else if(mat==5){ // windows, spandrels and roof
        vec2 a=vec2(P.x+P.z,P.y)/vec2(1.24,1.65);
        vec2 f=fract(a);
        float pane=step(.22,f.x)*step(.22,f.y)*step(f.y,.84);
        float room=rnd(floor(a)+key*381.);
        float row=rnd(vec2(key*757.,floor(a.y)));
        float edge=step(f.x,.035)*.14+step(.962,f.y)*.054;
        float level=smoothstep(.33,.98,room+.21*row);
        l=.014+.086*lit*lit+edge+.048*rim;
        if(abs(N.y)<.7){
            l+=pane*step(.56,room+.19*row)*(.046+.81*pow(level,4.))*(.56+.63*row+.15*hit);
            if(room>.885&&row<.48)blue=.99;
            if(key>.92&&fract(P.y*.075)<.12){l+=.62*(.5+.5*hit);blue=.89;}
        }else l=.05+.1*key+.051*rim;
        l*=1.-finale*.38;
        if(b<33.||b>141.){
            float flood=1.-smoothstep(127.,329.,depth);
            l*=.097+.28*flood;blue*=.44;
        }
    }else if(mat==6){l=.012+.046*lit+.086*rim;ink=1.;blue=0.;}
    else if(mat==7){l=.58+.47*lit+.24*rim+.13*key;ink=1.;blue=.0;}
    else if(mat==8){l=1.14+.29*lit+.25*key;blue=.07;}
    else if(mat==9){l=.21+.79*key;blue=.08;}
    else if(mat==10){l=.0;ink=1.;}
    else if(mat==11){l=.78+.26*lit;blue=.95;ink=1.;}
    else if(mat==12){l=.08+.23*lit+key*.43;blue=.07;ink=1.;}
    else if(mat==13){l=.02+.42*lit+.74*pow(lit,6.);blue=step(.82,key);}
    else if(mat==14){l=.03+.07*lit;blue=.04;}
    else if(mat==15){l=key;blue=step(.79,rnd(vec2(key*910.,1.)));}
    else if(mat==16){l=.023+.075*lit+.49*rim+.68*pow(lit,11.);blue=.92*rim;}
    else if(mat==17){
        float x=fract(P.z*.66+clockData.x*.13);
        float d=fract(P.y+.3);
        l=.61+.42*d+.04*hit;
        l*=1.-.59*step(.5,x)*smoothstep(.43,.92,d);
        // Reflection on each window: a bent funnel of glass and floating towers.
        float y=P.y-(P.x>0.?7.88:10.38);
        float xw=fract(P.z*.071-clockData.x*.52)-.5;
        float axis=.086*sin(y*4.+clockData.x*3.31)+.051*y;
        float radius=.02+.17*pow(max(.0,y+.48),2.);
        float strip=fract(y*5.+xw*4.+clockData.x*3.7);
        float blind=step(.56,fract(P.z*3.1+.24*floor(P.y*13.)+clockData.x*1.7));
        float cylinder=1.-smoothstep(radius,radius+.028,abs(xw-axis));
        l*=1.-cylinder*(.45+.42*strip)-.27*blind;
        l+=.17*step(.7,fract((P.z+P.y)*1.61-clockData.x*9.));
        blue=.08+.68*cylinder;
    }
    else if(mat==18){
        l=.034+.067*key+.076*rim;
        if(key>.34)l+=.21*(1.+hit)*step(.19,fract(U.x*3.9));
        if(key>.71)l+=.41;
        if(key>.92)blue=.77;
        if(U.y>2.68)l=.01;
    }
    if(mat==6&&b>=13.&&b<17.)l+=.31*rim;
    if(b>=85.&&b<97.&&(mat==1||mat==7||mat==8)){
        l*=mat==8?.34:.078;
        blue=0.;
    }
    if(b>=77.&&b<79.){
        if(mat==6)l=.28+.46*rim+.31*lit;
        if(mat==7)l=1.31;
    }
    if(b>=157.&&b<161.){
        if(mat==6||mat==7||mat==12){l=.013+.085*rim+.073*lit;blue=0.;}
        else if(mat==8||mat==2||mat==1){l*=.16;}
        else if(mat==5){l*=.42;}
    }
    if(b>=33.&&b<65.&&mat!=3&&mat!=11){
        float fold=texture(noiseMap,(P.xz+P.y*.44)*.003+vec2(.004,-.006)*clockData.x).g;
        float wave=abs(fract(fold*3.1+.1*sin(P.y*.98+P.x*.37+clockData.x))-.5);
        float stripe=(1.-smoothstep(.016,.18,wave))*.21;
        l+=stripe*exp(-.021*depth)*(.24+.8*hit);
        blue+=stripe*.72;
    }
    float mist=1.-exp(-.0048*max(depth-16.,0.));
    if(b>=85.&&b<97.)mist*=.41;
    l=mix(l,.012+.50*finale,mist*.83);
    float daybreak=smoothstep(141.,145.,b)*(1.-smoothstep(155.,159.,b));
    if(daybreak>0.){
        float newL=l;
        if(mat==5){
            // Hard sided silhouettes with roof parapets and horizontal sunstripes.
            newL=.026+.13*abs(N.z)+.35*smoothstep(.72,.9,N.x);
            if(abs(N.y)>.7)newL=.23+.44*key;
            else newL+=(.078+.19*key)*step(.83,fract(P.y*.18+.24*key));
            newL+=.19*smoothstep(115.,320.,depth);
        }else if(mat==14){
            float z=P.z-48.*sin(P.x*.011)-P.x*.13;
            newL=.03+.34*smoothstep(309.,464.,abs(z));
        }
        else if(mat==4){
            float lamp=1.-smoothstep(0.,.53,abs(clockData.x-213.07-.0056*P.z));
            float lane=step(abs(P.x),.09)*step(fract(P.z*.26),.58);
            newL=.017+.052*rim+lane*.97+lamp*(.27*exp(-abs(abs(P.x)-5.8)*.95)+.11*rim);
        }
        else if(mat==1)newL=.017+.39*lit*lit;
        else if(mat==8||mat==2)newL=.83;
        else if(mat==3)newL=1.37;
        else if(mat==6||mat==10||mat==7&&b>=157.)newL=.008;
        newL=mix(newL,.89,smoothstep(258.,654.,depth));
        if(mat==5&&b<151.){
            float arrive=smoothstep(201.,204.4,clockData.x+.46*key-.006*P.y)*(1.-smoothstep(205.1,207.6,clockData.x));
            newL+=.58*arrive*step(.68,rnd(floor(vec2((P.x+P.z)/1.73,P.y/2.8))));
        }
        l=mix(l,newL,daybreak);
        if(mat==3)blue+=daybreak*.57;
    }
    pixel=vec4(l,blue*(1.-mist*.7),ink,1.);
}
