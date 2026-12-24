// Each gull has articulated upper arm, elbow and primary feathers. Use the same
// flight phase to bank the body and to turn the outer tips on upstrokes.
void tern(V p,V dir,float scale,float phase,float roll,int dark){
    float coast=S(.16f,.79f,sinf(phase*.23f+scale));
    float dive=S(.66f,1.f,cosf(.37f*phase+.14f*roll));
    float climb=S(.45f,.97f,sinf(.29f*phase+1.7f));
    dir=unit(dir+Y*(.36f*climb-.31f*dive));
    roll+=.23f*sinf(.41f*phase)+.43f*dive;
    V up=Y;
    V a=spin(unit(cross(up,dir)),roll,dir),lift=cross(dir,a);
    auto P=[&](float x,float y,float z){return p+(a*x+lift*y+dir*z)*scale;};
    int side=dark?10:2,under=dark?14:1,wing=dark?6:7;
    V nose=P(0,.038f,.46f),keel=P(0,-.126f,.03f),stern=P(0,.013f,-.33f);
    for(float s:{-1.f,1.f}){
        V root=P(s*.082f,0,.09f),clav=P(0,.079f,.153f);
        tri(nose,root,keel,side);tri(nose,clav,root,wing);
        tri(root,stern,keel,under);tri(root,stern,clav,side);
        tri(stern,P((.18f+.06f*fabsf(roll))*s,.08f-.1f*dive,-.65f),P(0,.025f,-.235f),wing);
        float f=L(sinf(phase),.25f+.13f*s,coast)-.34f*dive;
        float g=L(.87f*sinf(phase-1.12f),-.32f,coast)-dive*.64f;
        f+=.34f*climb;
        f+=s*roll*.14f;

        V lastFront,lastRidge,lastBack;
        // Sweep a cambered section out from the shoulder. The carpal joint
        // leads the feather tips, and pronation follows the downstroke.
        for(int j=0;j<=17;j++){
            float u=j/17.f,delta=sin(PI*u);
            float spread=u*(1-.36f*dive*u);
            float span=1.22f*spread*(1-.12f*f*f);
            float rise=.64f*f*u+.53f*(g-f)*u*u+.094f*delta+.042f*climb;
            float depth=.397f*(1-.16f*u-.84f*powf(u,3));
            float sweep=.092f+.115f*delta-.42f*powf(u,4)-dive*.43f*u*u;
            float twist=.096f*(1-u)+.083f*cosf(phase-.8f)*u;
            V front=P(s*span,rise,sweep),back=P(s*span,rise-twist,sweep-depth);
            V ridge=L(front,back,.34f)+lift*(.041f*delta*scale);
            if(j){
                quad(lastFront,front,ridge,lastRidge,wing);
                quad(lastRidge,ridge,back,lastBack,j>=13?under:side);
                if(j>=6){
                    V tip=back+(a*(s*.031f)-dir*(.082f+.048f*u)-lift*(.012f*u))*scale;
                    tri(lastBack,back,tip,j>13?under:side);
                }
                if(scale>1.f&&j<14)beam(lastFront,front,scale*.012f,8);
            }
            lastFront=front;lastRidge=ridge;lastBack=back;
        }
    }
    tri(P(-.039f,.037f,.37f),P(.039f,.037f,.37f),P(0,.02f,.578f),under);
}
void flock(int count,float time,int dark,float span=1){
    // Three depth planes, each with two gently offset arms and a leader.
    int n=min(count,34);
    for(int i=0;i<n;i++){
        int group=i/12,j=i%12;
        float s=j==0?0.f:j%2?-1.f:1.f;
        float r=float((j+1)/2),v=seed(53+i);
        float z=6+6*group+1.49f*r;
        float a=time*(.44f+.065f*group)+3.74f*group;
        float x=span*((.46f-.06f*group)*sinf(a)+r*s*.101f+.025f*v);
        float y=-.23f+.181f*group+r*.023f+.063f*sinf(a*2+x*4)+.022f*v;
        y+=(.064f*(1-S(.0f,.24f,fabsf(x))))*(group==1?-1.f:1.f);
        V p=eye+(forward+(right*x+down*y)*(1/focal))*z;
        float size=z*(.042f-.007f*group)*(.92f+.21f*v)/(focal*(1+.26f*r));
        V dir=unit(forward+right*(cosf(a)*1.76f)+Y*(.24f*sinf(a+r*.5f)));
        tern(p,dir,size,t*(4.58f+.94f*v)+3*v,-.5f*sinf(a+r*.2f),dark);
    }
}
void gust(float age,int count,float stretch){
    for(int i=0;i<count;i++){
        float v=seed(i+721);
        float z=.79f+28*seed(i+182);
        float x=frac(seed(i+357)+age*(.17f+.41f*v));
        float y=(seed(i+853)-.5f)*1.5f+.19f*sinf(2.9f*age+14*x+34*v);
        V p=eye+forward*z+(right*(x*3-1.5f)+down*y)*z;
        V r=spin(right,sinf(x*14+t*2)*.47f,forward);
        V w=spin(down,t*3.8f+v*101,r);
        float size=.009f+.087f*powf(v,6);
        V a=p-r*(size*stretch),q=p+r*(size*stretch);
        tri(a,p+w*size*.47f,q,i%17?2:3);
        tri(a,p-w*size*.39f,q,13,v);
    }
}
void arch(float radius,float height,float spinRate){
    // Luminous windows peel off the buildings. The last rows shear into a spiral.
    for(int i=0;i<1400;i++){
        float a=(i%56)*.11219974f+t*.21f;
        float z=(i/56)*3.9f-45;
        float s=seed(i+67);
        float f=sat(height*s*1.5f);
        if(f>.89f&&i%2)continue;
        V axis=unit({s,.72f,s-.5f});
        float phase=a+spinRate*z*.044f;
        V d{cosf(phase),sinf(phase),0},u{-d.y,d.x,0};
        V p=d*(radius+19*f)+Y*35+Z*z+X*(f*18.f);
        V A=spin(u,8*f,axis),H=spin(Z,5*f,axis);
        float w=radius*.074f;
        panel(p,A*w,H*2.78f,s>.967f?3:18,s);
    }
}
void windCity(float q){
    float x=.23f*drive(q)+.77f*q;
    if(q<4){
        float f=x*.25f,z=-126+123*f;
        camera({1+1.9f*cosf(x),27+15*f,z},{0,31+13*f,z+31},.61f+.082f*hit,-.71f+.89f*f);
        district(1.f-.68f*f,.08f*f,1.f,87);
        gust(x,360,1.67f);cableWay(3,2);
    }else if(q<8){
        float f=(x-4)*.25f,z=-48+71*f;
        camera({1.34f*sinf(x*2),35+1.4f*cosf(x),z},{0,35,z+21},.6f+.086f*hit,.47f+3.8f*f);
        arch(11.2f,1.4f*S(.06f,1.f,f),.44f+f);
        gust(x,895,1.34f);
    }else if(q<12){
        float f=(x-8)*.25f;
        camera({154-98*f,17+111*f,47-72*f},{0,39+65*f,-39-37*f},.74f,.25f-.32f*f);
        city(.24f*f,.94f-.44f*f,15,12);bridge();
        gust(x,int(580*(1-S(.45f,.96f,f))),1.71f);flock(38,q,0);
        if(f>.35f){
            V p=eye+forward*(4.38f+2*f)+right*(11*f-8.52f)+down*(.33f-.72f*f);
            tern(p,unit(forward+right*.67f+Y*.44f),1.19f,t*4.3f,-.44f+.61f*f,0);
        }
    }else{
        float f=(x-12)*.25f;
        camera({48-30*f,146+63*f,-38+87*f},{0,132+139*f,48+133*f},.69f,-.097f+.22f*sinf(x*1.5f));
        city(.63f,.26f+.34f*f);flock(64,q,1);
        V p=eye+forward*(3.7f+2.8f*f)+right*(2.52f-5.4f*f)+down*(.52f*sinf(f*6));
        tern(p,unit(forward-right*.31f),1.22f,t*4,.56f*sinf(2*x),1);
    }
}
void skyfall(float q){
    float x=.18f*drive(q)+q*.82f;
    if(q<4){
        float f=.25f*x;
        camera({0,26,-56+113*f},{28-49*f,27+13*f,57+17*f},.74f,.39f+.72f*f);
        flock(91,q*.6f,1);
        V p=eye+forward*(5.46f-2.38f*f)+right*(1.77f-3.8f*f)+down*(1.35f*cosf(f*4));
        tern(p,unit(forward+right*.33f),1.4f,t*3.9f,-.63f*cosf(x),1);
    }else if(q<8){
        float f=(x-4)*.25f;
        camera({0,123,29},{21,224-175*f,140},.68f,-.47f+1.01f*f);
        flock(132,q*.67f,1,1.6f);
        gust(x,270,1.3f);
        for(int i=0;i<4;i++){
            V p=eye+forward*(5.8f+i*2.61f)+right*(-4.32f+8.3f*f-i*1.78f)+down*(1.17f*cosf(f*6+i));
            tern(p,unit(forward+right*1.21f+Y*(.41f-.89f*f)),1.14f,t*(3.94f+.14f*i),.38f+.5f*sinf(f*5+i),1);
        }
    }else{
        float f=(x-8)*.25f;
        camera({48-39*f,113-69*f,112-67*f},{1,31,14},.73f-.28f*f,2*f+.15f);
        city(.1f,1.f-.21f*f);
        bridge(.98f*(1-S(.1f,1,f)));splinters(530,x*.43f,.56f*(1-f));wires(1.11f-.38f*f,x,53);wires(3.83f,x*.62f,12);gust(x,88,1.45f);
    }
}
