uniform sampler2D film;
out vec4 pixel;
vec3 rgb(ivec2 p){return texelFetch(film,p,0).rgb;}
vec2 uv(ivec2 p){
    vec3 c=(rgb(p)+rgb(p+ivec2(1,0))+rgb(p+ivec2(0,1))+rgb(p+ivec2(1,1)))*.25;
    return vec2(dot(c,vec3(-.114572,-.385428,.5)),dot(c,vec3(.5,-.454153,-.045847)))*(224./255.)+128./255.;
}
float y(ivec2 p){return dot(rgb(p),vec3(.2126,.7152,.0722))*(219./255.)+16./255.;}
void main(){
    ivec2 p=ivec2(gl_FragCoord.xy)*ivec2(4,1);
    if(p.y<2160)pixel=vec4(y(p),y(p+ivec2(1,0)),y(p+ivec2(2,0)),y(p+ivec2(3,0)));
    else{p.y=(p.y-2160)*2;pixel=vec4(uv(p),uv(p+ivec2(2,0)));}
}
