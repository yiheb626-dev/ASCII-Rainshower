// Expanding water crown built from a corrugated double surface and a spray of beads.
void crown(float t,float strength,float phase,V o){
    if(t<0||t>1.8f)return;
    float start=S(0,.08f,t),life=1-S(.18f,.78f,t);
    float swell=.112f+1.02f*sqrtf(t);
    float h=start*life*strength*1.04f;
    V prev[7];
    for(int j=0;j<=256;j++){
        V cur[7];
        float a=j*2*PI/256;
        float amp=.62f+.16f*sinf(5*a+phase+2.8f*t)+.063f*cosf(13*a+.45f-4*t);
        float finger=powf(.5f+.5f*sinf(14*a+.83f*cosf(4*a)+phase),3);
        float r=swell+.041f*sinf(7*a+4*t)+.019f*cosf(9*a+2*t);
        V dir{cosf(a),0,sinf(a)};
        float ridge=(.44f*amp+.17f*finger)*h;
        cur[0]=o+dir*(r+.26f);
        cur[1]=o+dir*(r+.064f)+Y*(ridge*.06f);
        cur[2]=o+dir*(r+.028f)+Y*(ridge*.39f);
        cur[3]=o+dir*(r+.094f+finger*.063f)+Y*ridge;
        cur[4]=cur[3]-dir*.026f-Y*.004f;
        cur[5]=o+dir*(r-.022f)+Y*(ridge*.4f);
        cur[6]=o+dir*(r-.09f);
        if(j)for(int k=0;k<6;k++){
            quad(prev[k],cur[k],cur[k+1],prev[k+1],16,amp);
            if(k==3||k==1)beam(prev[k],cur[k],.015f*h,k==3?2:3);
        }
        copy(cur,cur+7,prev);
    }
    for(int j=0;j<247;j++){
        float a=seed(j+350)*2*PI,vel=seed(j+116)*2.15f;
        float u=t-.027f*seed(j+82);
        float y=u*(.54f+vel-u*2.2f)*strength;
        if(y<=0||u<=0)continue;
        float d=.23f+(.47f+1.19f*seed(j+171))*u;
        V p=o+V{d*cosf(a),y,d*sinf(a)};
        V r=right*(.002f+.028f*powf(seed(j+46),5)),q=down*(.008f+.035f*seed(j+85));
        quad(p-r,p-q,p+r,p+q,j%6?8:3);
    }
}
// The second splash follows the kick by one beat. Use the same points as pool() in optics.
void rainpool(){
    float k=S(4.26f,5.f,b);
    camera({-.19f+.39f*sinf(t*.75f),.93f+.31f*cosf(t*1.7f),-3.19f-.54f*k},{.48f,.49f+.09f*sinf(2*t),0},.83f-.17f*k,.029f*sinf(t*2.f));
    for(int j=0;j<8;j++){
        float a=(b-1-j/2-.25f*(j%2))*240/174;
        if(a<0||a>1.72f)continue;
        V o{-.61f+.81f*sinf(j*2.18f),0,.51f*cosf(j*4.39f)};
        float e=j%2?.67f:1.f;
        crown(a,e,j*.8f,o);
        // Jet after cavity collapse. The top neck pinches off on the way back.
        float rise=S(.135f,.418f,a)*(1-S(.41f,.8f,a))*e;
        V prev[33];
        for(int i=0;i<=18&&rise>.001f;i++){
            float h=i/18.f,z=rise*h*.81f;
            float w=.255f*expf(-4.3f*h)+.026f+.05f*powf(h,7);
            w*=(1-S(.94f,1,h))*(1-.9f*S(.36f,.48f,a)*expf(-120.f*(h-.8f)*(h-.8f)));
            V p=o+V{.084f*z*z,z,.021f*sinf(z*9)};
            for(int k=0;k<=32;k++){
                float r=k*.19634954f;V q=p+(X*cosf(r)+Z*sinf(r))*w;
                if(i&&k)quad(prev[k-1],prev[k],q,p+(X*cosf(r-.19634954f)+Z*sinf(r-.19634954f))*w,16,.42f);
            }
            for(int k=0;k<=32;k++)prev[k]=p+(X*cosf(k*.19634954f)+Z*sinf(k*.19634954f))*w;
        }
    }
    city(0,1,7,4);
}
