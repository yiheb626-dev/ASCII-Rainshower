// 16x16-bin proxy, plus a nearest-surface metric independent of exposure and titles.
// 240 x 135. Each 4K tile is integrated at 64 locations via bilinear taps.
uniform sampler2D film,depthMap;
out vec4 pixel;
void main(){
    vec2 base=floor(gl_FragCoord.xy)*16.;
    vec3 c=vec3(0.);
    for(int i=0;i<8;i++)for(int j=0;j<8;j++)
        c+=texture(film,(base+vec2(i,j)*2.+1.)/vec2(3840,2160)).rgb;
    vec2 uv=gl_FragCoord.xy/vec2(240,135);
    float d=.04/max(1.00002-texture(depthMap,uv).r,.00001);
    pixel=vec4(c/64.,clamp(d*.25,0.,1.));
}
