// Long axial streets with broken overhead transit. Along each street an entire
// block can hinge up until it faces its opposite. Work in road-local coordinates.
void highrise(V base,V a,V y,V z,float w,float h,float d,int key,bool detail=true){
    float k=seed(key+273);
    bool needle=k>.83f;
    V ux=a*w,uz=z*d,H=y*h;
    block(base+H*.5f,ux,H,uz,5,k);
    if(!detail)return;
    V roof=base+H;
    block(roof+y*.18f,ux*1.015f,y*.36f,uz*1.02f,k>.81f?2:1,k);
    block(roof+y*(.7f+2*k),ux*.62f,y*(1.4f+4*k),uz*.59f,14,k);
    for(int s:{-1,1}){
        V p=base+ux*(.508f*s)+uz*.51f;
        beam(p,p+H,.31f,1);
        if(k>.42f)beam(p-uz*.06f,p+H-uz*.06f,.097f,k>.73f?3:8);
    }
    if(k>.54f){
        beam(roof,roof+y*11,.22f,1);
        beam(roof+y*11,roof+y*11.61f,.34f,3);
    }
    // Open floors, billboard frames and laced maintenance towers.
    if(t>6.98f&&t<107.f&&k>.27f&&k<.76f){
        V inward=a*(base.x<0?1.f:-1.f);
        V at=base+inward*(w*.506f)+y*(h*.34f);
        int floors=3+int(k*6);
        for(int i=0;i<floors;i++){
            V p=at+y*(i*2.79f);
            V front=p+inward*1.52f;
            block(front-inward*.74f,inward*1.6f,y*.116f,uz*.82f,1);
            for(int side:{-1,1}){
                V pole=front+uz*(.39f*side);
                beam(pole,pole+y*2.79f,.11f,8);
                beam(pole,front+y*2.79f,.106f,1);
            }
        }
        if(k>.54f){
            V p=roof+inward*(w*.37f);
            for(int i=-2;i<3;i++){
                V a=p+uz*(.19f*i);
                beam(a,a+y*7,.21f,1);
                beam(a-inward*2,a+y*5,.15f,8);
            }
            block(p+inward*.11f+y*4.8f,inward*.27f,y*4.6f,uz*.81f,14);
            for(int i=0;i<9;i++){
                V bar=p+inward*.28f+uz*((i-4)*.078f)+y*3.02f;
                beam(bar,bar+y*(.7f+seed(key+i)*2.84f),.34f,i%4?2:3);
            }
        }
    }
    if(needle){
        for(int i=0;i<3;i++){
            float scale=.75f-.22f*i;
            block(roof+y*(4.4f+i*8),ux*scale,y*8,uz*scale,5,k);
            beam(roof+y*((i+1)*8+.4f)-ux*(scale*.5f),roof+y*((i+1)*8+.4f)+ux*(scale*.5f),.28f,3);
        }
        beam(roof+y*24,roof+y*41,.43f,8);beam(roof+y*39,roof+y*44,.52f,3);
    }
    if(k<.25f){
        for(int i=0;i<6;i++){
            V p=base-ux*.52f+uz*(i*.179f-.455f);
            beam(p,p+H,.197f,i==3?3:1);
        }
    }
}
void district(float fold=0,float lift=0,float spread=0,int pattern=12){
    // Keep the central 19 m open so the low tracking shot has room.
    for(int s:{-1,1}){
        for(int j=-19;j<=19;j++){
            float z=j*19.f;
            if(fabsf(eye.z-z)>410)continue;
            if(j%7==0)continue;
            for(int i=0;i<5;i++){
                int key=(s+2)*12700+(j+33)*117+i+pattern;
                float k=seed(key),w=10+6*k,d=10+8*seed(key+472);
                float h=9+12*k+(i<2?53:112)*powf(seed(key+3),1.86f);
                float g=.7f+.32f*seed(key+72);
                float tilt=fold*s*g;
                V a=spin(X,tilt,Z),y=spin(Y,tilt,Z);
                V p=X*(s*(12+spread))+a*(s*(19*i+.5f*w))+y*(lift*(13+53*k))+Z*z;
                // Keep every upper corner clear of the travelling lens. 
                float end=(k>.0f?4.f:0.f)+(seed(key+273)>.83f?25.f:0.f);
                float extent=abs(a.x)*w*.5f+max(0.f,-s*y.x*(h+end));
                p.x+=s*max(0.f,8.3f+extent-s*p.x);
                highrise(p,a,y,Z,w,h,d,key,i<2||k>.8f);
            }
        }
    }
}
void cableWay(float drift,int density=1){
    for(int j=-17;j<=17;j+=density){
        int k=j+128;float z=19*j;
        float h=11+seed(k+412)*16;
        V prev;
        for(int i=0;i<3;i++){
            for(int l=0;l<=10;l++){
                float c=(l-5)*.2f;
                V p{17*c,h+2.1f*i+(3+drift)*c*c+drift*.61f*sinf(c*5.f+t*1.7f+z),z+2.36f*sinf(1.77f*z)*c+i-.6f*c*c};
                if(l)beam(prev,p,.087f,i==1&&j%4==0?3:1);
                prev=p;
            }
        }
    }
}
// Trestle railway. Train windows are individual bays, the light bar is continuous.
void rail(float y,float x,float length=305){
    for(int s:{-1,1}){
        V a{x+s*1.45f,y+.21f,-length};
        beam(a,a+Z*(2*length),.107f,s==1?3:8);
    }
    for(int j=-13;j<13;j++){
        float z=j*23.f;
        V mid{x,y,z};
        box(mid,{4.52f,.4f,22.93f},14);
        for(float s:{-1.f,1.f}){
            V p=mid+X*(2.26f*s);
            beam(p-Z*11.49f,p+Z*11.5f,.185f,8);
            beam(p-Y*1.47f-Z*11.49f,p-Y*1.47f+Z*11.5f,.29f,1);
            for(int i=0;i<6;i++){
                V a=p+Z*(i*3.83f-11.49f);
                beam(a,a-Y*1.47f+Z*1.916f,.117f,1);beam(a-Y*1.47f+Z*1.916f,a+Z*3.833f,.117f,1);
            }
        }
        if(j%2==0){
            box({x,y*.5f,z},{1.47f,y,1.6f},1);
            beam(mid-X*2,mid-X*2+Y*5.9f,.17f,1);
            beam(mid-X*2+Y*5.9f,mid+X*.4f+Y*5.74f,.106f,8);
            beam(mid+Y*5.74f-Z*23,mid+Y*5.74f+Z*23,.083f,1);
        }
    }
}
void train(float x,float y,float z){
    for(int j=0;j<8;j++){
        V p{x,y+1.98f,z-j*15.7f};
        size_t base=batch.size();
        box(p,{3.41f,3.09f,15.37f},14);
        box(p+Y*1.57f,{3.22f,.22f,15.13f},1);
        box(p-Y*1.63f,{2.6f,.14f,13},10);
        for(float s:{-1.f,1.f}){
            V face=p+X*(1.712f*s);
            for(int i=0;i<10;i++)
                box(face+Z*(i*1.49f-6.7f)+Y*.33f,{.033f,1.044f,1.24f},seed(j*12+i+6)>.24f?17:1);
            beam(face-Y*.58f-Z*7.62f,face-Y*.58f+Z*7.62f,.25f,3);
            beam(face-Y*1.33f-Z*7.62f,face-Y*1.33f+Z*7.62f,.13f,8);
            beam(face+Y*1.52f-Z*7.62f,face+Y*1.52f+Z*7.62f,.12f,2);
            if(!j)box(p+Z*7.73f+X*(s*1.17f)-Y*.61f,{.62f,.46f,.12f},2);
        }
        if(!j){
            box(p+Z*7.72f+Y*.32f,{2.89f,1.29f,.1f},1);
            box(p+Z*7.79f+Y*1.24f,{1.23f,.19f,.1f},3);
        }
        if((t>=118&&t<135)||(t>=178&&t<200)){
            float v=t*2.1f+.57f*j;
            float tilt=1.98f+.81f*cosf(v)+.21f*j;
            V shift{5*sinf(v),4*cosf(v),j*(-1.87f)};
            auto transform=[&](V a){return spin(spin(a,tilt,Z),.33f*sinf(v),X);};
            for(size_t k=base;k<batch.size();k++){
                auto &a=batch[k];a.p=p+shift+transform(a.p-p);a.n=transform(a.n);
            }
        }
    }
}
void trainMist(float x,float y,float z,float dir){
    for(int i=0;i<970;i++){
        float v=seed(i+72),r=seed(i+352);
        float travel=frac(t*(.49f+.62f*r)+v);
        V p{x+dir*(2+2.16f*travel*r),y+.31f+travel*travel*r*3.7f,z+8-128*v-14*travel};
        V q=p-Z*(.21f+2.41f*r)+X*(dir*.23f)+Y*(.1f*r);
        beam(p,q,.014f+.047f*r,i%14==0?3:9,(1-travel)*.67f);
    }
}
void commute(float phase,float d=0){
    rail(8,-6);train(-6,8,phase);
    rail(5.5f,6);train(6,5.5f,-phase+113+d);
    if(t>45.6f&&t<67.7f){
        trainMist(-6,8,phase,1);trainMist(6,5.5f,-phase+113+d,-1);
    }
}
void canal(float q){
    float a=q+.36f*(drive(q)-q);
    if(q<4){
        float f=.25f*a,z=213*f-124;
        float roll=PI*(1-S(.17f,.87f,f))+.28f*sinf(9*f);
        float y=54-51*S(.0f,.94f,f);
        camera({1.7f*sinf(f*7),y,z},{-.8f,y-14+14*f,z+24},.55f+.11f*hit,roll);
        district(.64f*(1-f));cableWay(.65f);commute(-135+254*f);
    }else if(q<6){
        float f=.5f*(a-4);
        float z=69-104*f;
        camera({1,9+2*f,z},{-6,9.7f,z-12+17*f},.72f+.06f*hit,-.23f+.42f*f);
        district();commute(15+112*f);cableWay(0);
    }else if(q<8){
        float f=.5f*(a-6);
        float z=-106+222*f;
        camera({1.48f*cosf(f*8),1.04f+8*f*f,z},{0,4+8*f,z+21},.56f+.07f*hit,.28f*cosf(9*f));
        district();commute(46+149*f);cableWay(.69f);
    }else if(q<12){
        float f=(a-8)*.25f;
        float z=116-176*f;
        camera({sinf(a)*3,11+41*f,z},{-2,21+47*f,z-24},.51f+.15f*hit,3.28f*f+.3f*sinf(12*f));
        district(1.53f*S(0,1,f));commute(-204+389*f);cableWay(3*f);
        splinters(250,f,.43f);
    }else{
        float f=(a-12)*.25f;
        float z=-98+127*f;
        camera({1.46f*cosf(a*4),53-38*f,z},{0,51-38*f,z+15},.51f+.14f*hit,3.29f+3.f*S(.22f,.95f,f));
        district(1.42f-.67f*f,.09f*f);cableWay(4);
        wires(.43f,a*.81f,51);splinters(430,a,.37f);
    }
}
