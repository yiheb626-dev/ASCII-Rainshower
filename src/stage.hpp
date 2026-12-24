#pragma once
#include "gl.hpp"
namespace stage {
constexpr float PI=3.14159265f;
struct V{
    float x=0,y=0,z=0;
    V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
    V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
    V operator*(float t)const{return {x*t,y*t,z*t};}
};
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
V unit(V a){return a*(1.f/sqrtf(.0000001f+dot(a,a)));}
V X{1,0,0},Y{0,1,0},Z{0,0,1};
float L(float x,float y,float v){return x+(y-x)*v;}
V L(V x,V y,float v){return x+(y-x)*v;}
float sat(float x){return clamp(x,0.f,1.f);}
float S(float a,float b,float v){float q=sat((v-a)/(b-a));return q*q*(3-2*q);}
float frac(float t){return t-floorf(t);}
float seed(uint32_t h){h^=h>>16;h*=0x7feb352dU;h^=h>>15;h*=0x846ca68bU;h^=h>>16;return (h&0xffffff)/16777216.f;}
float t,b,hit,bass,high,editAge,editId,travel,rig;
V eye,right,down,forward;float focal;
void camera(V p,V target,float zoom,float roll=0){
    eye=p;forward=unit(target-p);
    V R=unit(cross(Y,forward)),D=unit(cross(R,forward));
    right=R*cosf(roll)+D*sinf(roll);down=D*cosf(roll)-R*sinf(roll);focal=zoom;
}
void cameraUniforms(Program& program){
    auto send=[&](const char* name,V v,float a=0){program.u(name,v.x,v.y,v.z,a);};
    program.u("cut",editAge,editId,travel,rig);send("eye",eye,focal);send("ax",right);send("ay",down);send("az",forward);
}
struct Vertex{V p,n;float u,v,mat,key;};
vector<Vertex> batch;
void panel(V p,V a,V c,float material,float key=0){
    V n=unit(cross(a,c));float w=sqrtf(dot(a,a)),h=sqrtf(dot(c,c));
    Vertex x{p,n,0,0,material,key},y{p+a,n,w,0,material,key},z{p+a+c,n,w,h,material,key},s{p+c,n,0,h,material,key};
    batch.insert(batch.end(),{x,y,z,x,z,s});
}
void block(V mid,V a,V h,V d,float material,float key=0){
    V p=mid-(a+h+d)*.5f,q=mid+(a+h+d)*.5f;
    panel(p,a,h,material,key);panel(p,d,h,material,key);panel(p,a,d,material,key);
    panel(q,a*(-1),h*(-1),material,key);panel(q,d*(-1),h*(-1),material,key);panel(q,a*(-1),d*(-1),material,key);
}
void box(V mid,V size,float mat,float key=0){block(mid,X*size.x,Y*size.y,Z*size.z,mat,key);}
void beam(V a,V c,float w,float mat,float key=0){
    V v=c-a;V e=unit(cross(v,eye-a))*w;
    panel(a-e*.5f,e,v,mat,key);
}
void tri(V a,V b,V c,float mat,float key=0){
    V n=unit(cross(b-a,c-a));
    batch.insert(batch.end(),{{a,n,0,0,mat,key},{b,n,1,0,mat,key},{c,n,0,1,mat,key}});
}
void quad(V a,V b,V c,V d,float mat,float key=0){
    tri(a,b,c,mat,key);tri(c,d,a,mat,key);
}
V spin(V v,float angle,V axis){return v*cosf(angle)+cross(axis,v)*sinf(angle)+axis*(dot(v,axis)*(1-cosf(angle)));}
void stageFrame();
void drawWorld(double second,float measure,const float* e,Program& program,Surface& lake){
    t=float(second);b=measure;bass=e[0];high=e[3];hit=sat(e[4]*.51f+e[7]*.36f+.36f*expf(-frac(4*b)*7.f));
    batch.clear();batch.reserve(240000);stageFrame();cameraUniforms(program);
    if(batch.empty())return;
    static GLuint vbo=0;if(!vbo)glGenBuffers(1,&vbo);
    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,batch.size()*sizeof(Vertex),batch.data(),GL_STREAM_DRAW);
    for(int i=0;i<3;i++){glEnableVertexAttribArray(i);glVertexAttribPointer(i,i==2?4:3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(const void*)(size_t(i)*sizeof(V)));}
    glEnable(GL_DEPTH_TEST);
    program.u("refl",0);glDrawArrays(GL_TRIANGLES,0,batch.size());
    lake.bind();glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    program.u("refl",1);glDrawArrays(GL_TRIANGLES,0,batch.size());glDisable(GL_DEPTH_TEST);
    glBindBuffer(GL_ARRAY_BUFFER,0);
}
#include "story.hpp"
}
using stage::cameraUniforms;
using stage::drawWorld;
