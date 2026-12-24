uniform sampler2D field;
out vec4 pixel;
void main(){
    vec2 q=gl_FragCoord.xy/vec2(240,72);
    vec3 l=vec3(0);
    for(int y=-4;y<=4;y++)for(int x=-4;x<=4;x++){
        vec2 p=vec2(x,y);float w=exp(-dot(p,p)*.19);
        vec2 o=p/vec2(380,116);
        l.xy+=w*texture(field,q+o).xy;
        l.z+=w*texture(field,q+o*4.).r;
    }
    pixel=vec4(l*.061,1);
}
