#include "cuts.hpp"
// Continuous wind field. All heights share the same bent centreline, with
// faster flow at the throat and a wide upper wall of centrifuged wreckage.
V centre(float y){return {y*(.07f+.12f*sinf(.062f*y+t*1.7f)),y,5*cosf(.05f*y-t)};}
V vortexPoint(float y,float angle,float shell,float growth){
    float r=3.65f+growth*(.14f*y+.000084f*y*y*y);
    float a=angle+y*.066f-4.12f*logf(1+y*.048f);
    r*=shell*(1+.054f*sinf(5*a+y*.074f-t*3.2f)+.046f*cosf(a*2+7*t));
    return centre(y)+V{cosf(a),0,sinf(a)}*r;
}
void vortex(float power=1,float amount=1){
    float velocity=(t>170?-1.f:1.f);
    for(int i=0;i<int(304*amount);i++){
        float key=seed(i+417),s=seed(19+i);
        float h=frac(key+.062f*t)*106;
        float shell=.77f+seed(9+i)*.45f;
        float a=2*PI*s+t*velocity*(1.45f+.51f*key);
        float w=.134f+3.21f*powf(seed(103+i),4);
        int mat=i%16==2?3:(i%4<2?10:(i%6==0?2:9));
        float arc=1.07f+4.51f*seed(199+i);
        V last{},edge{};
        for(int j=0;j<=24;j++){
            float k=j/24.f,y=h+(k-.5f)*(9+21*s);
            float v=a+velocity*arc*k;
            V p=vortexPoint(y,v,shell,power);
            V u=p+Y*(sinf(PI*k)*w*min(1.f,y*.22f)*(.85f+.42f*hit));
            if(j&&y>1.5f){
                quad(last,edge,u,p,mat,key*.81f);
                if(i%6==0)beam(last,p,.095f,i%24?2:3);
            }
            last=p;edge=u;
        }
    }
    // Parallel girders, torn sheets, glass and short lengths of deck railing.
    for(int i=0;i<int(1310*amount);i++){
        float r=seed(i+2791),k=seed(i+772);
        float h=101*frac(seed(i+884)+t*(.049f+.051f*k));
        float a=6.28f*r+t*velocity*(1.41f+.58f*k);
        float shell=.7f+1.64f*powf(seed(i+198),2);
        V p=vortexPoint(h,a,shell,power);
        V d=unit(vortexPoint(h+.17f,a+.044f,shell,power)-p);
        V u=spin(unit(cross(Y,d)),a*3,d);
        float w=(.135f+2.37f*powf(k,5))*(.52f+.48f*power);
        if(i%17==0){
            for(int j=0;j<5;j++){
                V at=p+d*((j-2)*w);
                beam(at,at+d*w,.12f,1);beam(at+u*w,at+u*w+d*w,.117f,2);
                beam(at,at+u*w+d*w,.136f,j==2?3:8);
                beam(at+u*w,at+d*w,.092f,1);
            }
        }else if(i%5==0)block(p,d*w*2,u*w,cross(d,u)*.2f,13,r);
        else tri(p+u*w*.5f,p-d*w*1.17f,p+d*w*1.81f-u*w*.23f,i%14==0?3:i%3==0?10:2);
    }
    if(hit>.32f){
        float y=33+36*seed(int(b*4));
        V p=vortexPoint(y,t*2,1.05f,power);
        branch(p+V{29,55,-11},p,.54f,int(2*b),hit,1);
    }
}
void glassCity(float age){
    for(int side:{-1,1})for(int i=0;i<17;i++)for(int j=0;j<15;j++)for(int k=0;k<3;k++){
        int id=900*side+i*83+j*3+k+2997;
        V base{side*(12+17*seed(id-k-j*3)),j*4.f,i*12.f-65+4*k};
        float q=seed(557+id);
        float f=S(0,.7f,age+.18f*q-.42f*j/15.f);
        V p=base+(V{(q-.5f)*97,22*cosf(q*56),108*seed(351+id)}+base*(-.69f))*f;
        if(dot(p-eye,p-eye)<62.f)continue;
        V axis=unit({q,.27f,.77f-q});
        V a=spin(X,5*f,axis),h=spin(Y,5*f,axis),c=cross(a,h);
        block(p,a*3.8f,h*3.9f,c*3.87f,5,q);
        if(id%3==0)beam(p+a*2+h*2,p+a*2+h*2+c*1.92f,.38f,id%11==0?3:2);
        if(f>.12f&&id%4==0)beam(p,L(base,p,.62f),.087f,id%8?2:3);
    }
}
template<size_t N> void montage(const Edit (&list)[N],int act){
    int id=0;
    while(id+2<N&&t>=list[id+1].at)id++;
    editAge=max(0.f,t-list[id].at);
    float k=travel=sat(editAge/(list[id+1].at-list[id].at));
    editId=id;
    char shot=list[id].rig;
    rig=shot-'a'+1;
    float u=.68f*k+.32f*(1-powf(1-k,4));
    float rev=(id%2?-1.f:1.f)*(act==2?-1:1);
    float accent=expf(-19*editAge);
    float zoom=.58f+.054f*hit+.043f*accent;
    float grow=act==0?S(28.84f,37.3f,t):1.14f;
    float h=t*.51f+rev*.51f*u;
    V arm{cosf(h),0,sinf(h)};
    switch(shot){
    case 'a':{
        float z=id==0?-152+68*u:-93+61*u;
        camera({1.83f*rev,9.03f+2*u,z},{-1,10+3*u,z+29},zoom,.23f*rev*(1-u));
        bridge();skyline();break;}
    case 'b':
        camera({-21+8*u,1,-84+36*u},{0,27,-66+18*u},.46f+.08f*k,.49f-k);
        bridge();skyline();break;
    case 'c':{
        float z=id==3?-53+62*u:19+37*u;
        camera({rev*(8.2f+2*u),cable(z)+1.7f,z},{6.91f*rev,cable(z+16),z+16},zoom,rev*(.37f+1.79f*u));
        bridge();skyline();break;}
    case 'd':
        camera({12-7*u,47+17*u,73+14*u},{0,14,39},.63f,2.47f+1.87f*u);
        bridge();skyline();splinters(260,t,.51f);break;
    case 'e':
        camera({42-17*u,10+23*u,-30+41*u},{0,13,0},.71f,.26f-.67f*u);
        bridge();skyline();wires(.72f,t,39);splinters(680,t,.48f);break;
    case 'f':
        camera({-17+8*u,16+28*u,-93+14*u},{0,28,-66},.52f,rev*(.17f+.87f*u));
        bridge();skyline();wires(.69f,t,49);break;
    case 'g':
        camera({-6+24*u,19-13*u,-56+22*u},{0,15,7},.46f,rev*1.64f*u);
        bridge();vortex(grow,.65f);wires(.84f,t,29);break;
    case 'h':case 'i':{
        bool wide=shot=='h';float radius=wide?172-28*u:110-28*u;
        V p=arm*radius+Y*(wide?51+17*u:9+11*u);
        camera(p,{0,wide?51.f:38.f,0},wide?.89f:.59f,rev*(wide?.073f:.26f)*(1-u*1.5f));
        if(wide)city(0,1,10,3);else skyline();bridge();vortex(grow);break;}
    case 'j':
        camera(centre(8+25*u)+V{.75f,0,1},{.17f,86,1.56f},.48f+.18f*u,h+rev*u*2.6f);
        vortex(grow);splinters(470,t,.39f);break;
    case 'k':
        camera({7+9*u,129-52*u,-2.45f},{0,5,0},zoom,rev*(1.12f+1.31f*u));
        bridge();vortex(grow);break;
    case 'l':
        camera(arm*(41-17*u)+Y*(39+17*u),{0,32,0},.47f,rev*(2.8f+u*.73f));
        vortex(grow);bridge();wires(.56f,t,55);break;
    case 'm':
        camera({3-5*u,17+u*18,-66+47*u},{0,23,12},zoom,rev*u*3.1f);
        vortex(grow,.64f);bridge();splinters(1390,2.5f*t,.73f);break;
    case 'o':{
        float z=18-58*u;
        camera({9+4*u,32+4*u,z},{-4,30,z+9},.63f,rev*(.3f+2.48f*u));
        train(-3,28,21+47*u);vortex(1,.51f);break;}
    case 'p':case 'q':case 'r':{
        float z=-58+66*u;
        float f=sat((t-119.83f)*.58f);
        if(shot=='p')camera({.31f,6+9*u,z},{0,28,44},zoom,rev*u*.91f);
        if(shot=='q')camera({0,49-33*u,21},{9,6,-19},zoom,1.81f+rev*u);
        if(shot=='r')camera({7-13*u,29,z},{0,29,z+24},.47f,rev*(1.51f+1.65f*u));
        if(t<122.3f)glassCity(f);else{
            district(1.97f+u,1.f-u,.58f,43);arch(18,1.12f-u,3.87f);
        }break;}
    case 'u':case 'v':case 'w':{
        float z=-105+68*u;
        if(shot=='u')camera({6*rev,14+19*u,z},{0,30,z+56},zoom,.41f*rev*u);
        if(shot=='v')camera({-19,27+18*u,-38+27*u},{1,22,-1},.51f,.47f+1.14f*u);
        if(shot=='w')camera({12-21*u,67,-16},{0,8,-1},zoom,2.49f-2*u);
        lines(t);lines(t,49);lines(t,-49);windFarm();wires(.76f,t,23);break;}
    case 'n':case 's':
        camera({0,27,16},{1,46,63},.91f-.53f*u,rev*.52f*(1-u));
        flock(43,t,1);
        tern(eye+forward*(3+9*u)+right*(1.2f-2*u),unit(forward-right*.38f),1.13f,t*3.7f,rev*u*.81f,1);
        if(shot=='s')windFarm();break;
    default:
        camera({0,33,-48+42*u},{0,35,19},zoom,h);
        arch(18,1.-u,4.f);gust(t,390,2.71f);
    }
    if(act==0&&b<25.f)surge();
    if(act==2&&b>141) {splinters(1490,-t*1.77f,.47f);wires(.87f,-t,53);}
}
