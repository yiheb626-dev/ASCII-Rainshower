// Four submerged memories. These stages are lit and projected into the surface
// of the drop by optics.glsl. No letter geometry is in the underwater pass.
void adrift(float age){
    if(age<4){
        float f=age*.25f;
        camera({-1.75f+2.2f*f,9.2f,-2.4f},{0,8.97f,0},.63f,-.08f+.17f*f);
        bridge();box({0,7.8f,0},{2,.4f,1.5f},1);witness({0,8.02f,0});
    }else if(age<8){
        float f=(age-4)*.25f;
        camera({1.27f,10.27f,-29+14*f},{-6,10.32f,-18+8*f},.74f,-.14f);
        district();commute(-33+95*f);
    }else if(age<12){
        float f=(age-8)*.25f;
        camera({0,12,5},{.1f,12,16},.83f,-.15f+.31f*f);
        flock(83,age,0);
        tern({.56f-f,11.84f+.41f*f,8.68f},unit(Z+X*.4f),1.36f,t*3.89f,sinf(age*1.81f)*.52f,0);
    }else{
        float f=(age-12)/3.f;
        camera({48+17*f,8-4*f,-73+62*f},{0,16,1},.78f,.23f-.54f*f);
        bridge();skyline();
    }
}
void suburbs(){
    for(int s:{-1,1})for(int i=-34;i<=34;i++)for(int j=0;j<9;j++){
        if((abs(i)<=11 && j<7)||j==4||i%7==0)continue;
        int key=5530+s*6710+i*116+j;
        float x=i*22.f;
        float z=river(x)+s*(130+27*j);
        float k=seed(key);
        V p{x,0,z};
        highrise(p,X,Y,Z,13+6*k,10+48*powf(k,3.f),15,key,false);
    }
    for(int s:{-1,1}){
        for(int k=-67;k<67;k++){
            float x=12*k;
            V a{x,.26f,river(x)+s*98},c{x+12,.26f,river(x+12)+s*98};
            panel(a,c-a,Z*(s*371),14);beam(a,c,1.31f,8);beam(a+Z*(s*5.f),c+Z*(s*5.f),1.6f,3);
            if(k%3==0)beam(a,c+Z*(s*200.f),.73f,1);
        }
    }
    // Ferries leave paired wakes on the calm water.
    for(int i=0;i<5;i++){
        float sign=i%2?1.f:-1.f;
        float x=(i-2)*145.f+sign*(6.f*(t-206)+27.f);
        float z=river(x)+23.f*sign-6.f;
        V a=unit(X+Z*(.53f*cosf(.011f*x)+.13f))*sign;
        V r=cross(a,Y);
        V mid{x,.87f,z};
        block(mid,a*15.2f,Y*1.6f,r*4.7f,10);
        block(mid+Y*1.54f,a*9.4f,Y*1.53f,r*3.52f,1);
        tri(mid+r*2.4f+a*7,mid-r*2.4f+a*7,mid+a*10,10);
        for(float s:{-1.f,1.f}){
            V prev=mid+r*(2.41f*s)+a*2;
            for(int j=1;j<=16;j++){
                float u=j/16.f;
                float wave=.35f*sinf(high*1.24f+19.f*u+t*4.3f);
                V q=mid+r*(s*(2.6f+wave+u*7))-a*(36.f*u)-Y*.67f;
                beam(prev,q,.69f*(1-u)+.26f,14);
                prev=q;
            }
            beam(mid+Y*1.46f+r*(s*2)-a*3,mid+Y*1.46f+r*(s*2)+a*4,.58f,3);
        }
    }
    for(int x:{-302,302,-540,540}){
        float z=river(float(x));
        box({float(x),6,z},{9.4f,1.41f,269},1);
        beam({x-4.75f,7,z-134},{x-4.75f,7,z+134},1.2f,2);
        beam({x+4.75f,7,z-134},{x+4.75f,7,z+134},1.2f,3);
        for(int j=-4;j<=4;j++)box({float(x),3,z+26*j},{7.5f,6,1.36f},1);
    }
}
void turbulent(float q){
    int idx=int(q*2);float k=frac(q*2);
    if(idx<3){
        float z=-125+91*q;
        camera({8*cosf(q*4),14+12*q,z},{0,28,z+43},.57f,.6f-1.31f*q);
        lines(t);gust(t,280,1.14f);
    }else if(idx<5){
        camera({-3+6*k,21,17},{23,31,55},.61f,idx==3?k*.69f:2.42f+k);
        windFarm();district(.31f,.41f,1.f);wires(.47f,t,32);
    }else{
        camera({0,22,-36+16*k},{1,21,23},.6f,2.34f*q);
        arch(13,1-k,q);lines(t);splinters(490,t,.63f);
    }
}
void collapse(float q){
    float f=q/8;
    float a=t*.45f;
    if(q<2){
        camera({6*cosf(8*q),24,-72+53*q},{0,36,36},.58f,4*q);
        lines(t);vortex(1,.7f);
    }else if(q<4){
        camera({71*cosf(a),114-30*(q-2),71*sinf(a)},{0,22,0},.61f,a);
        city(1.f,.78f);bridge();vortex(1,.68f);
    }else if(q<6){
        camera({26*sinf(a),25,37*cosf(a)},{0,29,0},.46f,2.32f*q);
        glassCity(1);vortex(1,.41f);wires(.86f,q,57);
    }else{
        float velocity=powf(1-(q-6)*.5f,3);
        camera({19+48*velocity,12+43*velocity,-69-49*velocity},{0,21,0},.78f-.34f*velocity,.84f*velocity);
        bridge();city(.43f,.71f);
        vortex(.26f+.66f*velocity,.15f+.57f*velocity);
    }
    splinters(int(1440*(1-f)),t*1.93f,.73f);
}
// The last six bars of percussion stay in motion. Each cut follows two beats.
void lull(){
    if(b>=111){
        float x=sat((t-153.18f)/1.82f);
        camera({-32+9*x,27-4*x,31-3*x},{9,24,1},.78f+.52f*x,-.12f+.22f*x);
        bridge();city(.23f,.72f);return;
    }
    int shot=int((b-105)*2);
    float k=frac((b-105)*2);
    editId=shot;editAge=k*120.f/174.f;travel=k;
    float f=.64f*k+.36f*(1-powf(1-k,3));
    float kick=expf(-16*editAge);
    float z=.59f+.073f*hit+.046f*kick;
    switch(shot){
    case 0:
        camera({4+2*f,9.34f+4*f,-143+46*f},{0,11,-50},z,.24f-.41f*f);
        break;
    case 1:
        camera({-31+16*f,5+18*f,-94+18*f},{0,17,-52},z,.23f+.79f*f);
        break;
    case 2:
        camera({75-34*f,22+29*f,-17-21*f},{1,34,0},z,-.22f-.32f*f);
        break;
    case 3:
        camera({4,101-47*f,-4-15*f},{1,11,0},z,1.61f+f*1.56f);
        break;
    case 4:
        camera({-84+46*f,17+7*f,32},{0,28,2},.7f,.18f-.46f*f);
        break;
    case 5:
        camera({17+9*f,43-22*f,-51+37*f},{0,25,15},z,.55f+2.39f*f);
        break;
    case 6:
        camera({-19+6*f,4+9*f,-89+42*f},{0,33,7},.53f,-.47f+.66f*f);
        break;
    case 7:
        camera({81-26*f,89-24*f,54-39*f},{0,21,5},z,.22f-.67f*f);
        break;
    case 8:
        camera({0,16+24*f,-9},{0,74,10},.56f,f*1.82f);
        break;
    case 9:
        camera({-9-21*f,33-14*f,-34-26*f},{0,24,0},.61f,.53f-.91f*f);
        break;
    case 10:
        camera({-54+26*f,21+7*f,42},{-1,24,4},.62f+.14f*k,-.17f+.21f*f);
        break;
    default:
        camera({-33+5*f,23+3*f,28},{7,24,0},.71f+.27f*f,.2f-.22f*f);
    }
    bridge();city(.28f+.14f*sinf(t),.83f);
    if(shot==3||shot==5||shot==8)vortex(.56f,.39f);
    if(shot==1||shot==6||shot==9)wires(1.21f,t,37);
    if(shot==2||shot==7)flock(18,t,1);
    if(shot<10)splinters(225,t*1.14f,.47f);
}
void ascent(float age){
    // All move boundaries coincide with score subdivisions. The support,
    // cross-ties, sling and road surface have separate settling times.
    if(age<1.5f){
        float u=age/1.5f;
        camera({-106+57*u,199-66*u,-19-25*u},{44-31*u,42,-165},.72f,.23f-.21f*u);
    }else if(age<3){
        float u=(age-1.5f)/1.5f;
        camera({56-47*u,29-19*u,-59-24*u},{-13,37-13*u,-157},.69f,-.19f+.26f*u);
    }else if(age<5){
        float u=(age-3)*.5f;
        camera({-41+18*u,1.7f+17*u,-108+6*u},{0,9+21*u,-68},.66f,-.18f+.29f*u);
    }else if(age<6.5f){
        float u=(age-5)/1.5f;
        camera({64-29*u,29-19*u,-19-26*u},{0,10,-25+20*u},.61f,-.17f+.27f*u);
    }else if(age<7.5f){
        float u=age-6.5f;
        camera({12.3f+6*u,11.8f+7*u,-23+13*u},{0,8,3},.64f,.15f-.23f*u);
    }else if(age<9){
        float u=(age-7.5f)/1.5f;
        camera({-13-11*u,12+28*u,-9-34*u},{3,15+13*u,-3-39*u},.63f,-.12f+.19f*u);
    }else if(age<10){
        float u=age-9;
        camera({1.28f*sinf(2*u),9.43f+3*u,-87+56*u},{0,10+3*u,18},.64f,.075f-.14f*u);
    }else if(age<11){
        float u=age-10;
        camera({-104-65*u,98+127*u,-62+93*u},{58,9,18},.74f,-.17f+.14f*u);
        suburbs();flock(23,age,1);
    }else{
        float u=age-11;
        camera({72-21*u,38-19*u,-81+21*u},{0,17+11*u,23},.72f,.065f-.09f*u);
        flock(29,age,1);
        tern(eye+forward*(4.6f+5*u)+right*(2.9f-6*u)+down*(.87f-.97f*u),unit(forward-right*.53f),1.07f,t*4.1f,.45f*sinf(3*u),1);
    }
    bridge();skyline();
}
