float ascii(int c,vec2 f){
    return texture(letters,(vec2(c%16,c/16)+f)/vec2(16,8)).r;
}
int code(float l,vec2 g,float r){
    if(l<.017)return 32;
    if(length(g)>.205&&l<.77){
        if(abs(g.x)>abs(g.y)*1.8)return l>.46?72:124;
        if(abs(g.y)>abs(g.x)*1.8)return l>.40?61:45;
        return g.x*g.y>0.?47:92;
    }
    if(l<.071)return 46;
    if(l<.134)return r<.5?58:39;
    if(l<.23)return r<.65?43:126;
    if(l<.36)return r<.5?42:120;
    if(l<.54)return r<.5?111:88;
    if(l<.77)return r<.5?79:37;
    return r<.45?64:r<.8?35:77;
}
float emblem(vec2 p){
    float a=T-37.10;
    if(a<0.||gate(1.215,1.26,a)+gate(1.334,1.365,a)>.5)return 0.;
    float opening=1.-S(0.,.24,a);
    float shift=bell(1.10,1.58,.165,a);
    float end=S(2.44,2.94,a);
    float t=atan(p.y,p.x);
    p-=end*.83*vec2(cos(t),sin(t))*(.83+.36*hash(floor(p*vec2(187.,102.))));
    p=rot(.44*end)*(p/(1.214+opening*.81+.11*imp(B*4.,11.)));
    p.x+=shift*.32*(hash(vec2(floor(p.y*107.),F))-.5);
    p.y+=opening*.31*(hash(vec2(floor(p.x*153.),7.))-.5);
    bool b=a>1.25;
    vec2 u=b?p/.266*vec2(.797,.859)+vec2(.512,.565):p/.34*vec2(.638,.811)+vec2(.496,.549);
    if(any(lessThan(u,vec2(0)))||any(greaterThan(u,vec2(1))))return 0.;
    return b?1.-S(.15,.78,texture(knot,u).r):S(.31,.72,texture(author,u).r);
}
// A 3x4 terminal face for the finest captions. Each occupied cell still prints a character.
float mini(int c,vec2 f){
    int n=c==0?0x5bfd:c==1?0x5f7d:c==2?0x7bef:c==3?0x5fed:c==4?0x7b6f:0x5bed;
    // Microtype uses tight 3 x 4 cells with four printed rows per glyph.
    int k=int(f.x*3.)+3*min(3,int(f.y*4.));
    return float((n>>k)&1);
}
void main(){
    vec2 px=gl_FragCoord.xy;
    vec2 uv=px/vec2(3840.,2160.);
    vec2 p=(uv-.5)*aspect;
    ivec2 id=ivec2(uv*grid);
    vec2 cc=(vec2(id)+.5)/grid;
    vec4 data=texelFetch(field,id,0);
    float l=data.r,blue=data.g,seed=hash(vec2(id));
    vec2 g=vec2(textureOffset(field,cc,ivec2(1,0)).r-textureOffset(field,cc,ivec2(-1,0)).r,
                textureOffset(field,cc,ivec2(0,1)).r-textureOffset(field,cc,ivec2(0,-1)).r);
    float m=ascii(code(l,g,seed),fract(uv*grid));
    vec3 glow=texture(halo,uv).rgb;
    vec3 electric=vec3(.078,.142,1.);
    vec3 paper=mix(vec3(.58,.61,.68),vec3(1.),S(.08,.58,l));
    vec3 col=mix(paper,electric,sat(blue))*(m*(.25+.95*sqrt(l))+.071*l+.29*S(.54,1.10,l));
    col+=vec3(.004,.006,.011)+(.13*glow.r+.13*glow.b)*vec3(.79,.835,1.)+glow.g*electric*.29;

    if(cue.x>=0.||logo()>0.){
        bool mark=logo()>0.;
        bool large=mark||((cue.y<.42||cue.x==20.)&&cue.x!=23.);
        vec2 size=mark?vec2(7,11):large?vec2(5,8):vec2(3,4);
        vec2 cell=floor(px/size);
        vec2 q=(cell+.5)*size/vec2(3840.,2160.);
        float coverage=mark?emblem((q-.5)*aspect):texture(typeMask,uv).r;
        float r=hash(cell);
        float wave=.5+.5*sin(.17*cell.x+.23*cell.y-6.*T);
        int printCode=wave>.86?(r>.48?64:38):(r>.77?56:r>.57?35:r>.31?77:87);
        vec2 f=fract(px/size);
        float ink=large?ascii(printCode,(f-.5)*vec2(.96,.76)+.5):mini(int(5.99*r),f);
        if(mark&&coverage>.09){
            // A soft neighbourhood suppresses single-cell chatter on the inverse stencil.
            float tone=glow.r*.73+glow.b*.18+l*.19;
            float inv=step(.541+.06*blue,tone);
            float k=S(.085,.53,coverage)*logo();
            float glyph=0.52+.48*min(1.,ink*3.);
            col=mix(col,vec3(mix(glyph,1.-glyph,inv)),k);
        }else if(!mark&&coverage>.012){
            float weight=large?min(1.,ink*2.12):.48+.52*ink;
            float dark=step(157.,B)*(1.-step(161.,B))+gate(69.,73.,B);
            if(cue.x==23.)dark=0.;
            float alpha=cue.x==23.?S(.462,.545,cue.y):1.;
            col=mix(col,vec3(mix(weight,1.-weight,dark)),alpha*S(.014,.52,coverage));
        }
    }
    pixel=vec4(col*fade(),1.);
}
