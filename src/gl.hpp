#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <GL/gl.h>
#include <GL/glext.h>
#include <cstdio>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <fstream>
#include <filesystem>
using namespace std;
using Byte=unsigned char;
using Bytes=vector<Byte>;
inline void require(bool b,string what){if(!b)throw runtime_error(what);}
inline Bytes readAll(const string& path,size_t n=0){
    ifstream in(path,ios::binary|ios::ate);
    require(in.good(),"Missing file: "+path);
    size_t size=in.tellg();
    require(!n||size==n,"Bad file size: "+path);
    Bytes b(size);in.seekg(0);in.read((char*)b.data(),size);
    require(in.good(),"Cannot read: "+path);
    return b;
}
inline string readText(string path){auto b=readAll(path);return string(b.begin(),b.end());}
#define PROCS(X) \
 X(CREATESHADER,CreateShader) X(SHADERSOURCE,ShaderSource) X(COMPILESHADER,CompileShader) \
 X(GETSHADERIV,GetShaderiv) X(GETSHADERINFOLOG,GetShaderInfoLog) X(ATTACHSHADER,AttachShader) \
 X(CREATEPROGRAM,CreateProgram) X(LINKPROGRAM,LinkProgram) X(GETPROGRAMIV,GetProgramiv) \
 X(GETPROGRAMINFOLOG,GetProgramInfoLog) X(USEPROGRAM,UseProgram) X(DELETESHADER,DeleteShader) \
 X(UNIFORM1I,Uniform1i) X(UNIFORM4F,Uniform4f) X(GETUNIFORMLOCATION,GetUniformLocation) \
 X(ACTIVETEXTURE,ActiveTexture) X(GENFRAMEBUFFERS,GenFramebuffers) X(BINDFRAMEBUFFER,BindFramebuffer) \
 X(CHECKFRAMEBUFFERSTATUS,CheckFramebufferStatus) X(FRAMEBUFFERTEXTURE2D,FramebufferTexture2D) \
 X(BLITFRAMEBUFFER,BlitFramebuffer) X(GENBUFFERS,GenBuffers) X(BINDBUFFER,BindBuffer) \
 X(ENABLEVERTEXATTRIBARRAY,EnableVertexAttribArray) X(VERTEXATTRIBPOINTER,VertexAttribPointer) \
 X(BUFFERDATA,BufferData) X(MAPBUFFER,MapBuffer) X(UNMAPBUFFER,UnmapBuffer)
#define DECLARE(u,f) static PFNGL##u##PROC gl##f;
PROCS(DECLARE)
#define LOAD(u,f) gl##f=(PFNGL##u##PROC)wglGetProcAddress("gl"#f);require(gl##f,"OpenGL 3.3 driver required: "#f);
inline HDC initGL(HWND hwnd){
    HDC dc=GetDC(hwnd);
    PIXELFORMATDESCRIPTOR p={};p.nSize=sizeof p;p.nVersion=1;p.iPixelType=PFD_TYPE_RGBA;
    p.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;p.cColorBits=32;
    int fmt=ChoosePixelFormat(dc,&p);
    require(fmt&&SetPixelFormat(dc,fmt,&p),"Pixel format unavailable");
    HGLRC context=wglCreateContext(dc);
    require(context&&wglMakeCurrent(dc,context),"OpenGL context unavailable");
    fprintf(stderr,"Rendering with %s, %s\n",glGetString(GL_RENDERER),glGetString(GL_VERSION));
    PROCS(LOAD)
    auto swap=(BOOL(WINAPI*)(int))wglGetProcAddress("wglSwapIntervalEXT");
    if(swap)swap(1);
    glDisable(GL_DITHER);glDisable(GL_BLEND);glDisable(GL_DEPTH_TEST);
    glPixelStorei(GL_UNPACK_ALIGNMENT,1);
    return dc;
}
const char* vertex=R"(#version 330
void main(){
    vec2 v=vec2((gl_VertexID<<1)&2,gl_VertexID&2);
    gl_Position=vec4(v*2.-1.,0.,1.);
})";
struct Program{
    GLuint id;
    GLuint stage(GLenum type,const string& code){
        GLuint s=glCreateShader(type); const char* p=code.c_str();
        glShaderSource(s,1,&p,nullptr);glCompileShader(s);
        GLint ok; glGetShaderiv(s,GL_COMPILE_STATUS,&ok);
        if(!ok){char msg[8096]={};glGetShaderInfoLog(s,sizeof msg,nullptr,msg);throw runtime_error(msg);}
        return s;
    }
    Program(string name,bool common=true) {
        auto frag=string("#version 330\n")+(common?readText("src/score.glsl"):"")+(name=="rain"?"\n"+readText("src/optics.glsl"):"")+"\n#line 1\n"+readText("src/"+name+".glsl")+(name=="rain"?"\n"+readText("src/monsoon.glsl")+"\n"+readText("src/tremor.glsl"):"");
        auto vs=stage(GL_VERTEX_SHADER,filesystem::exists("src/"+name+".vert")?readText("src/"+name+".vert"):string(vertex)),fs=stage(GL_FRAGMENT_SHADER,frag);
        id=glCreateProgram();glAttachShader(id,vs);glAttachShader(id,fs);glLinkProgram(id);
        GLint ok;glGetProgramiv(id,GL_LINK_STATUS,&ok);
        if(!ok){char msg[4096]={};glGetProgramInfoLog(id,sizeof msg,nullptr,msg);throw runtime_error(msg);}
        glDeleteShader(vs);glDeleteShader(fs);glUseProgram(id);
        int unit=0;
        for(auto s:{"world","letters","alphabet","layoutMap","author","knot","field","film","noiseMap","halo","encoded","typeMask","depthMap","reflection"}){
            glUniform1i(glGetUniformLocation(id,s),unit++);
        }
    }
    void u(const char* name,float a,float b=0,float c=0,float d=0){
        glUniform4f(glGetUniformLocation(id,name),a,b,c,d);
    }
};
GLuint texture(int unit,int w,int h,GLenum type,GLenum layout,const void* data,bool linear=true){
    GLuint t;glGenTextures(1,&t);glActiveTexture(GL_TEXTURE0+unit);glBindTexture(GL_TEXTURE_2D,t);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,linear?GL_LINEAR:GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,linear?GL_LINEAR:GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D,0,type,w,h,0,layout,GL_UNSIGNED_BYTE,data);
    return t;
}
void grey(int unit,const char* file,int w,int h){
    texture(unit,w,h,GL_R8,GL_RED,readAll(file,w*h).data());
}
void logo(int unit,const wchar_t* path){
    Gdiplus::Bitmap bmp(path);int w=bmp.GetWidth(),h=bmp.GetHeight();require(w>0&&h>0,"Missing emblem");
    Gdiplus::Rect rect(0,0,w,h);Gdiplus::BitmapData data;
    require(bmp.LockBits(&rect,Gdiplus::ImageLockModeRead,PixelFormat32bppARGB,&data)==Gdiplus::Ok,"Bad emblem");
    Bytes pixels(w*h);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)
        pixels[y*w+x]=((Byte*)data.Scan0)[data.Stride*y+4*x+1];
    bmp.UnlockBits(&data);
    texture(unit,w,h,GL_R8,GL_RED,pixels.data());
}
struct Surface{
    GLuint fbo;int w,h;
    Surface(int unit,int width,int height,GLenum format=GL_RGBA8):w(width),h(height){
        auto tex=texture(unit,w,h,format,GL_RGBA,nullptr);
        glGenFramebuffers(1,&fbo);bind();
        glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex,0);
        require(glCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE,"Framebuffer failure");
    }
    void bind(){glBindFramebuffer(GL_FRAMEBUFFER,fbo);glViewport(0,0,w,h);}
    void draw(){bind();glDrawArrays(GL_TRIANGLES,0,3);}
};

