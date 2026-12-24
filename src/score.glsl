uniform sampler2D world,letters,field,halo,noiseMap,typeMask,author,knot,depthMap,reflection;
uniform vec4 cut,clockData,band,strike,cue,textBox,eye,ax,ay,az;
out vec4 pixel;
#define T clockData.x
#define B clockData.y
#define F clockData.w
const vec2 aspect=vec2(16./9.,1.);
const vec2 grid=vec2(480,144);
const float pi=3.14159265;
float sat(float x){return clamp(x,0.,1.);}
float S(float a,float b,float x){return smoothstep(a,b,x);}
float gate(float a,float b,float x){return step(a,x)*(1.-step(b,x));}
float bell(float a,float b,float ramp,float t){return S(a,a+ramp,t)*(1.-S(b-ramp,b,t));}
mat2 rot(float a){float c=cos(a),s=sin(a);return mat2(c,s,-s,c);}
float hash(vec2 p){
    vec3 q=fract(p.xyx*vec3(.1031,.1030,.0973));
    q+=dot(q,q.yzx+33.33);
    return fract((q.x+q.y)*q.z);
}
float imp(float x,float decay){return exp(-fract(x)*decay);}
float hit(){return sat(.61*strike.x+.39*strike.w+.43*imp(B*4.,7.));}
float line(float d,float w){return 1.-S(.05*w,w,abs(d));}
float fade(){return S(.05,.85,T)*(1.-S(224.65,226.44,T));}
float logo(){return bell(37.075,40.02,.055,T);}
