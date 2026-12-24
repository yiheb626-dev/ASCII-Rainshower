#version 330
uniform vec4 clockData, cue, textBox;
uniform sampler2D layoutMap;
out vec2 atlas;
flat out float pulse;
float h(float v){return fract(sin(v*43.472)*2815.524);}
float S(float a,float b,float x){return smoothstep(a,b,x);}
void main(){
    int id=gl_VertexID/6;
    int i=id%64, line=id/64;
    vec4 data=texelFetch(layoutMap,ivec2(i,int(cue.x)*2+line),0);
    if(data.x<.5){gl_Position=vec4(-3.,0.,0.,1.);return;}
    vec2 quad[6]=vec2[6](vec2(0),vec2(1,0),vec2(1),vec2(0),vec2(1),vec2(0,1));
    vec2 v=quad[gl_VertexID%6];
    atlas=(vec2(mod(data.x,16.),floor(data.x/16.))+v)/16.;
    float seed=float(id)+cue.w*53.;
    float f=h(seed+.52), g=h(seed+11.);
    float order=mod(cue.w,3.)<.5?1.-data.z:data.z;
    float lag=(line==0?.0:.093)+order*.09+.045*f;
    float age=cue.y-lag;
    float leave=1.-S(0.,.084+.086*g,cue.z);
    if(cue.x==23.){age=1.;leave=0.;}
    float punch=1.-S(.303,.519,age);
    if(cue.y+cue.z<1.4)punch=1.-S(.26,.455,age);
    float approach=1.-S(0.,.169+.045*g,age);
    bool title=cue.x==20.||cue.x==23.;
    bool credit=cue.x==21.||cue.x==22.;
    if(cue.x==20.)punch=1.;
    float target=title?.0251:credit?.0182:.0223;
    float sub=title?.0139:credit?.0128:clockData.y<65.?.0119:.0152;
    float peak=title?.154:credit?.100:.091;
    float w=min(peak,1.42/textBox.z);
    float em=mix(target,w,punch);
    float span=line==0?em:mix(sub,min(.038,1.37/textBox.w),punch);
    vec2 anchor=textBox.xy;
    if(cue.x==20.)anchor=vec2(0.);
    if(cue.x==23.)anchor=vec2(0.);
    vec2 pos=mix(anchor,vec2(0.),punch)+vec2(data.y*span,line==1?em*.68:-em*.45);
    if(cue.x>=8.&&cue.x<12.){
        float side=mod(cue.x,2.)<1.?1.:-1.;
        float count=cue.x==8.?11.:cue.x==11.?8.:cue.x==10.?10.:9.;
        float col=step(count,float(i));
        float k=float(i)-count*col;
        float len=col<.5?count:data.w-count;
        vec2 vertical=vec2(side*.495-col*.045,(k-(len-1.)*.5)*.030+col*.022);
        if(line==1)vertical=vec2(-side*.163+data.y*sub,.333);
        pos=mix(vertical,pos,punch);
    }
    if(cue.x<20.&&textBox.z>13.8){
        const int split[20]=int[20](10,6,6,4,6,6,11,9,8,9,10,8,7,10,8,8,7,9,5,5);
        float start=float(split[int(cue.x)]);
        float row=step(start,float(i));
        float len=mix(start,data.w-start,row);
        float scale=min(.102,1.16/max(start,data.w-start));
        vec2 attack=vec2((float(i)-start*row-.5*(len-1.))*scale*1.1,(row-.87)*scale*1.14);
        if(line==1){
            scale=min(.038,1.4/textBox.w);
            attack=vec2(data.y*scale,.137);
        }
        pos=mix(pos,attack,punch);
        span=mix(span,scale,punch);
    }
    float angle=mod(float(i*3+line*2)+cue.w,8.)*.78539816+.24*(g-.5);
    vec2 dir=vec2(cos(angle),sin(angle));
    pos+=dir*(approach*1.94-leave*leave*(cue.x==20.?.26:.92));
    float impact=sin(31.*age)*exp(-max(0.,age-.13)*14.);
    pos+=dir*impact*.012;
    float tilt=(f-.5)*1.45*(approach+.17*impact);
    float z=1.+approach*1.48+max(0.,.38-age)*(.63+f*.74)+.22*leave;
    pos+=mat2(cos(tilt),sin(tilt),-sin(tilt),cos(tilt))*(v-.5)*(256./174.)*span*z;
    pulse=(age>0.&&cue.z>.0?1.:0.)*(1.-leave);
    if(age>.048&&age<.238&&h(floor(age*48.)+seed*7.)>.69)pulse*=.08;
    if(cue.x==20.&&age<.56)pos.x+=(f-.5)*.034*step(.58,h(floor(age*28.)));
    gl_Position=vec4(pos*vec2(1.125,2.),0,1);
}
