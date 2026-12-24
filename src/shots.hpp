#include "splash.hpp"
// Camera paths in measures. The road, collar and pendent share one wind direction.
void prologue(){
    if(b<5){rainpool();}
    else if(b<9){
        float f=(b-5)*.25f;
        camera({20+9*f,.36f+2.15f*f*f,-85+77*f},{3,5+11*f,30},.7f-.18f*f,-.09f+.15f*f);
        bridge();skyline();
    }else if(b<13){
        float f=(b-9)*.25f;
        camera({117-78*f,5+14*f,60-114*f},{0,12,0},.64f+.07f*f,.076f-.15f*f);
        bridge();skyline();
    }else if(b<14){
        float f=b-13;
        camera({-.85f,1.36f+4*f*f,-48+21*f},{-6,7,-31+34*f},.63f,-.2f+.4f*f);
        district();commute(-46+81*f);cableWay(.85f);
    }else if(b<14.75f){
        float f=(b-14)/.75f;
        camera({.8f,4+13*f,-29+13*f},{2,48,2-25*f},.49f,1.02f-.76f*f);
        district(.12f);cableWay(1.95f,2);
    }else{
        if(b<15.25f){
            float f=(b-14.75f)*2;
            camera({.23f+.57f*f,8.24f+.88f*f,-.87f},{0,8.34f+1.1f*f,0},.81f,.28f-.45f*f);
        }else if(b<16.25f){
            float f=b-15.25f;
            camera({-1.76f+1.31f*f,9.33f,-1.72f-.89f*f},{.34f,9.31f,0},.9f,.12f-.17f*f);
        }else{
            float f=(b-16.25f)/.75f;
            camera({.51f+.43f*f,9.5f,-2.46f+8.3f*f*f},{.21f,9.6f,5+28*f},.69f,-.11f+.24f*f);
        }
        bridge();skyline();witness({0,8.02f,0});
    }
}
void threshold(){
    float f=(b-77)*.5f;
    if(b<79){
        float d=1.45f+4.15f*f+7.f*f*f;
        V p{.29f*f,8.61f+1.3f*f*f,-d};
        camera(p,{0,8.93f,0},.69f+.053f*hit,.04f-.05f*f);
        float w=.62f+.28f*f;
        quad({-w,8,.18f},{w,8,.18f},{w*4.5f,8,-21},{-w*4.5f,8,-21},2);
        for(float s:{-1.f,1.f}){
            for(int i=0;i<18;i++){
                V pt{w*s,8.f,0};
                float a=seed(41+i)*.4f;
                beam(pt+V{a*s,0,0},pt+V{s*(8+14*a),-a*6,-21},(i%2?.019f:.057f)*(.41f+f),i%4?8:3);
            }
        }
        witness({0,8.012f,0});
    }else if(b<80){
        f=b-79;
        camera({.18f,8.9f,-4+3.1f*f},{0,9.07f,0},.66f,1.6f*drive(f));
        bridge();box({0,7.6f,0},{2,.8f,2},1);
        witness({0,8.012f,0});
        splinters(560,f*2,.45f*S(0,.31f,f)*(1-S(.4f,1,f)));
    }else{
        f=b-80;
        camera({.1f,8.88f,-2.75f-.32f*f},{0,8.9f,0},.81f,-.073f+.11f*f);
        bridge();witness({0,8.012f,0});
    }
}
void coda(){
    float f=sat((b-157)*.25f);
    float a=-.32f-.41f*f,d=3.55f+1.18f*f;
    V p{0,8.98f,0};
    {
        camera(p+V{sinf(a),-.12f-.03f*f,-cosf(a)}*d,p+V{cosf(a),.047f,sinf(a)}*(.34f*d),.85f,.013f);
        witness({0,8.012f,0},-.1f,1,.8f);bridge();skyline();
    }
}
