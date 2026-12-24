#version 330
layout(location=0) in vec3 pos;
layout(location=1) in vec3 norm;
layout(location=2) in vec4 data;
uniform vec4 eye,ax,ay,az,refl;
out vec3 P,N;
out vec2 U;
flat out vec2 params;
void main(){
    vec3 v=pos-eye.xyz;
    v.y-=refl.x*2.*pos.y;
    float z=dot(v,az.xyz);
    gl_Position=vec4(dot(v,ax.xyz)*1.125*eye.w,dot(v,ay.xyz)*2.*eye.w,z*1.00004-.08,z);
    P=pos;N=norm;U=data.xy;params=data.zw;
}
