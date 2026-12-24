// Branching arc strokes. Each new strike gets a separate 3D channel, held
// through the return stroke and then allowed to die back into the wires.
void branch(V from,V to,float radius,int seedBase,float amt,int branches){
    float distance=sqrtf(dot(from-to,from-to));
    V axis=unit(to-from);
    V u=unit(cross(axis,X)),v=cross(axis,u);
    V p=from;
    int n=branches?64:22;
    for(int i=1;i<=n;i++){
        float f=float(i)/n;
        float spread=distance*.103f*sinf(f*PI);
        float x=0,y=0;
        for(int j=1;j<=32;j*=2){
            float t=f*j;
            int k=int(t)+j*231+seedBase;
            x+=(L(seed(k),seed(k+1),frac(t))-.5f)/sqrtf(j);
            y+=(L(seed(k+179),seed(k+180),frac(t))-.5f)/sqrtf(j);
        }
        V q=L(from,to,f)+(u*x+v*y)*spread;
        float width=radius*(.43f+seed(seedBase+i+283)*.81f)*amt;
        if(branches){
            beam(p+Z*.063f,q+Z*.063f,width*2.56f,3);
            beam(p-forward*.23f,q-forward*.23f,width,2);
            if(i%11==3){
                float angle=seed(i+seedBase+632)*6.28f;
                V d=axis*.69f+u*cosf(angle)+v*sinf(angle);
                branch(p,p+d*(distance*(.093f+.12f*seed(i+seedBase))),radius*.42f,seedBase+382+i,amt,0);
            }
        }else beam(p,q,width,i%4?2:3);
        p=q;
    }
}
void surge(){
    float age=b>=129?b-129:b-17;
    float rev=b>=129?-1:1;
    float strike=frac(2*age);
    int h=int(age*2);
    // A runner travels from each anchor to the saddle and into the centre span.
    if(age<6){
        for(float s:{-1.f,1.f}){
            V p;
            for(int j=0;j<=53;j++){
                float z=rev*(-110+226*frac(age+(s>0?.23f:.0f)))-j*1.1f*rev;
                V q{7.31f*s,cable(z)+.12f,z};
                float wid=(1-j/54.f)*(.58f+.25f*hit);
                if(j){
                    beam(p,q,wid,3);beam(p+Y*.29f,q+Y*.29f,wid*.55f,2);
                }
                p=q;
            }
        }
    }
    if(age>=3.9f&&age<8.1f&&strike<.665f){
        float power=(1-S(.15f,.67f,strike))*(.73f+.27f*cosf(strike*19));
        float s=h%2?1.f:-1.f;
        V tip{7*s,45.2f,-68*s};
        branch(tip+V{16*s,83,13},tip,.83f,h*213,power,1);
        if(h>=11){
            V end{-s*6.92f,44,68*s};
            branch(tip,end,.62f,h*51,power*.85f,1);
        }
    }
}
