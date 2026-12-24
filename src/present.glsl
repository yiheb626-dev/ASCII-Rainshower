// Integrate the output footprint in the window. Exactly one texel at native 4K.
uniform sampler2D film;
uniform vec4 box;
out vec4 pixel;
void main(){
    vec2 coord=(gl_FragCoord.xy-box.xy)/box.zw;
    vec2 uv=vec2(coord.x,1.-coord.y);
    vec2 stepSize=1./vec2(3840.,2160.);
    if(box.z>=3839.){pixel=texture(film,uv);return;}
    if(box.z>=1120.){
        vec2 d=.25/box.zw;
        pixel=.25*(texture(film,uv+d)+texture(film,uv-d)+texture(film,uv+vec2(d.x,-d.y))+texture(film,uv+vec2(-d.x,d.y)));
        return;
    }
    vec4 sum=vec4(0);
    for(int i=0;i<4;i++)for(int j=0;j<4;j++)sum+=texture(film,uv+(vec2(i,j)-1.5)*.25/box.zw);
    pixel=sum*(1./16.);
}
