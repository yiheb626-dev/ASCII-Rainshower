// The witness is 1.92 m tall. Back at -Z. All cloth is evaluated at score time.
// A profile consists of height, horizontal radii, and the centre in the XZ plane.
struct Ring{float y,x,z,dx=0,dz=0;};
void witness(V origin,float turn=0,float size=1,float lift=0){
    bool head=false;
    float breath=.0086f*sinf(4.56f*b)+.0039f*sinf(9.11f*b);
    auto P=[&](V p){
        if(head){
            const V pivot{0,1.476f,0};
            float angle=-.46f*lift+.017f*sinf(t*2.28f);
            p=spin(spin(p-pivot,angle,X),.04f*sinf(1.1f*t)-lift*.137f,Y)+pivot;
        }
        float k=S(.67f,1.42f,p.y);
        p=p+V{breath*.78f,.48f*breath,.012f*sinf(1.33f*t)+.033f*lift}*k;
        p.x*=head?.956f:.86f;p.z*=head?.96f:.895f;
        p.y+=.102f*sat(p.y/.92f)+.048f*S(.93f,1.46f,p.y);
        return origin+spin(p*size,turn,Y);
    };
    auto joint=[&](V a,V b,float width,int mat){
        beam(P(a),P(b),width*size,float(mat));
    };
    auto surface=[&](initializer_list<Ring> rings,int mat,int n=12,bool cloth=false){
        V prev[33],next[33];int row=0;
        for(auto r:rings){
            for(int i=0;i<=n;i++){
                float a=2*PI*i/n;
                V p{r.dx+r.x*cosf(a),r.y,r.dz+r.z*sinf(a)};
                if(cloth){
                    float strength=sat((1.06f-p.y)*2.78f);
                    float wave=sinf(t*6.84f+a*4+p.y*6);
                    p.y-=strength*(.061f+.032f*sinf(a+.18f)+.019f*wave);
                    p=p+V{.046f+.012f*wave,.03f*wave+.026f*cosf(7*a+t*4),.028f*wave-.024f}*(strength*strength);
                }
                next[i]=P(p);
            }
            if(row>0)for(int i=0;i<n;i++)
                quad(prev[i],prev[i+1],next[i+1],next[i],float(mat),sinf(i*1.35f));
            copy(next,next+n+1,prev);row++;
        }
    };
    for(float s:{-1.f,1.f}){
        float x=.103f*s;
        surface({{.004f,.061f,.119f,x,.038f},{.035f,.063f,.124f,x,.034f},{.091f,.055f,.08f,x,.013f},{.145f,.045f,.054f,x}},6);
        joint({x-.052f,.024f,-.074f},{x+.052f,.024f,-.074f},.016f,8);
        surface({{.08f,.053f,.061f,x},{.14f,.062f,.065f,x},{.32f,.061f,.072f,x*.97f},
             {.47f,.079f,.082f,x*.88f,.014f},{.54f,.071f,.078f,x*.91f,.013f},{.73f,.091f,.092f,x*.84f},
             {.91f,.098f,.093f,x*.72f},{.99f,.08f,.104f,x*.70f}},6);
        joint({x+.051f*s,.099f,-.023f},{x*1.46f,.46f,-.028f},.009f,8);
        joint({x*1.46f,.46f,-.028f},{x*1.78f,.82f,-.018f},.012f,8);
    }
    surface({{.76f,.223f,.159f},{.80f,.226f,.153f},{.89f,.197f,.141f},{1.06f,.164f,.112f},
          {1.23f,.183f,.121f},{1.338f,.214f,.115f},{1.387f,.177f,.098f},{1.424f,.082f,.085f}},7,20,true);
    for(float s:{-1.f,1.f}){
        float hand=.257f*s+.031f*sinf(t*2.67f+s)+.009f*sinf(t*6.22f);
        surface({{.852f,.049f,.062f,hand},{.891f,.056f,.067f,hand},{1.032f,.066f,.075f,.235f*s,-.006f},
           {1.102f,.071f,.079f,.23f*s},{1.287f,.077f,.082f,.187f*s},{1.348f,.055f,.075f,.165f*s},{1.389f,.005f,.012f,.151f*s}},7);
        surface({{.728f,.018f,.026f,hand,.031f},{.765f,.032f,.047f,hand,.021f},{.83f,.032f,.041f,hand},{.875f,.031f,.031f,hand}},6);
        joint({hand-.045f,.88f,-.046f},{hand+.045f,.88f,-.046f},.012f,6);
        joint({.146f*s,1.28f,-.083f},{.17f*s,.89f,-.089f},.011f,12);
        joint({.13f*s,1.22f,-.098f},{.163f*s,.87f,-.094f},.007f,6);
    }
    surface({{1.32f,.146f,.132f,0,-.021f},{1.413f+.012f*sinf(t*3.86f),.173f,.151f,0,-.014f},{1.482f,.127f,.123f},{1.5f,.078f,.083f}},12,16);
    surface({{1.398f,.076f,.079f},{1.532f,.070f,.071f}},6);
    // A black bob cut, asymmetric fringe and a white cheek caught in the storm.
    head=true;
    float bow=.021f-.082f*lift;
    surface({{1.468f,.024f,.027f,0,.083f},{1.493f,.052f,.059f,0,.059f},{1.522f,.092f,.104f,0,.024f},{1.582f,.112f,.118f,0,.027f},
             {1.654f,.112f,.114f,0,.018f},{1.704f,.076f,.102f}},7,20);
    for(float s:{-1.f,1.f}){
        tri(P({0,1.592f,.137f}),P({0,1.546f,.157f}),P({s*.038f,1.541f,.128f}),7);
        joint({s*.074f,1.522f,.097f},{s*.043f,1.536f,.126f},.005f,12);
        joint({s*.071f,1.57f,.129f},{s*.113f,1.583f,.084f},.009f,10);
        joint({s*.089f,1.577f,.112f},{s*.097f,1.568f,.105f},.012f,10);
        joint({s*.013f,1.509f,.128f},{s*.034f,1.508f,.126f},.005f,6);
    }
    surface({{1.461f,.086f,.081f,0,-.045f},{1.505f,.126f,.113f,0,-.029f},
        {1.605f,.145f,.14f,0,-.019f},{1.68f,.139f,.146f,0,bow*.09f},
        {1.74f,.101f,.111f},{1.766f,.049f,.068f},{1.774f,.002f,.002f}},6,22);
    for(int i=0;i<32;i++){
        float phi=i*.19634954f;
        float k=seed(i+901);
        V start{.141f*cosf(phi),1.66f,.151f*sinf(phi)};
        V e{-.03f*sinf(phi),0,.03f*cosf(phi)};
        V tip=start+V{.024f+.027f*sinf(t*5+phi*4)*k,-.102f-.115f*k+.059f*max(0.f,sinf(phi)),-.016f};
        tri(P(start-e),P(start+e),P(tip),6);
    }
    // Tapered, wind-drawn locks around the nape. Tips trail the crown.
    for(int k=0;k<23;k++){
        float q=seed(k+1293),a=(k-11)*.139f;
        V r{.152f*sinf(a),1.657f,-.14f*cosf(a)};
        V n{.022f*cosf(a),.0f,.022f*sinf(a)};
        V h=r+V{.027f*sinf(a),-.142f,-.024f-.031f*lift};
        V tip=h+V{.045f+.068f*sinf(t*4.6f+3*a)*q,-.119f*q,.027f-.131f*lift+.052f*sinf(t*4+3*a)};
        quad(P(r-n),P(h-n*.72f),P(h+n*.73f),P(r+n),6);
        tri(P(h-n*.72f),P(tip),P(h+n*.73f),6);
        if(k%6==0)joint(r+n,h,.0037f,12);
    }
    joint({-.09f,1.707f,-.101f},{-.132f,1.645f,-.064f},.011f,8);
    head=false;
    surface({{1.403f,.119f,.129f},{1.45f,.135f,.132f},{1.482f,.092f,.103f}},11,18);
    // Two tapered scarf ends. Velocity and curvature increase towards the hem.
    for(int j=0;j<2;j++){
        V a,c;
        for(int i=0;i<=38;i++){
            float u=i/38.f;
            float phase=u*8.75f-5.41f*t+.9f*j;
            V q{.061f+u*(j?.79f:1.34f),1.444f-.16f*u+.19f*u*u+(.043f+.077f*u)*sinf(phase)*S(0,.24f,u),
                -.126f-(.36f+.72f*lift)*u+.051f*sinf(u*9.64f-t*3.7f)*u};
            V e{.007f,.051f*cosf(phase*.68f),.033f*sinf(phase*.68f)};
            e=e*((1-.46f*u)*(j?.69f:1.f));
            if(i)quad(P(a),P(c),P(q+e),P(q-e),11);
            if(i&&i%3!=0)joint(a,q-e,.008f,2);
            a=q-e;c=q+e;
        }
    }
}
