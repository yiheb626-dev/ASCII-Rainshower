// Lattice pylons and ceramic insulators. Vanishing point is a strong accent.
void pylon(V foot,float size,int mat=1){
    auto P=[&](float x,float y,float z){return foot+V{x,y,z}*size;};
    auto bar=[&](V p,V q,float w,int m){beam(p,q,w*size,m);};
    auto radius=[](float h){return 1.f+5.6f*powf(1-sat(h/44.f),2.3f);};
    for(int j=0;j<12;j++){
        float y=j*3.5f,y2=y+3.5f;
        float w=radius(y),v=radius(y2);
        for(int s:{-1,1})for(int a:{-1,1}){
            V p=P(w*s,y,w*a),q=P(v*s,y2,v*a);
            bar(p,q,.28f,mat);bar(p,P(-v*s,y2,v*a),.103f,j%5?mat:8);
            bar(p,P(v*s,y2,-v*a),.106f,mat);
            if(j%2==0){
                bar(p,P(0,y,w*a),.136f,mat);
                bar(p,P(w*s,y,0),.136f,mat);
            }
        }
    }
    for(int s:{-1,1}){
        bar(P(s,42,s),P(0,47,0),.24f,mat);
        bar(P(s,42,-s),P(0,47,0),.24f,mat);
        for(int j=0;j<3;j++){
            float y=21+8*j,span=(j==2?9.f:12.5f)*s;
            V tip=P(span,y,0);
            for(int r:{-1,1}){
                bar(P(0,y,r),tip,.27f,mat);bar(P(0,y+3,r),tip,.25f,mat);
            }
            for(int k=0;k<6;k++){
                float f=k/6.f;
                bar(P(f*span,y,0),P(span*(k+1)/6.f,y+3*(1-(k+1)/6.f),0),.113f,mat);
                bar(P(f*span,y,0),P(f*span,y+3*(1-f),0),.1f,mat);
            }
            bar(tip,tip-Y*(2.49f*size),.27f,8);
            for(int i=0;i<6;i++){
                V p=tip-Y*((.53f+.31f*i)*size);
                bar(p-X*(.31f*size),p+X*(.31f*size),.15f,i==1?3:8);
            }
        }
    }
    bar(P(0,46,0),P(0,48,0),.56f,3);
}
void lines(float phase,float offset=0,int quality=1){
    for(int k=-4;k<6;k++){
        float z=k*61;
        float chaos=(t>=116&&t<=144||t>=178&&t<=200)?1:0;
        size_t base=batch.size();
        pylon({offset,0,z},1,quality);
        if(chaos>0){
            float a=.71f*sinf(k*.97f+t*2);
            V foot{offset,0,z};
            for(size_t n=base;n<batch.size();n++){
                auto &v=batch[n];v.p=foot+spin(v.p-foot,a,Z);v.n=spin(v.n,a,Z);
            }
        }
        if(k==5)continue;
        for(int j=0;j<3;j++)for(int side:{-1,1}){
            float y=18.51f+j*8,x=offset+side*(j==2?9.f:12.5f);
            V last;
            for(int i=0;i<=26;i++){
                float f=i/26.f;
                float theta=phase*4.f+.11f*z+.42f*j+3.f*f;
                V pos{x+.19f*sinf(theta)*sinf(f*PI),y-(22+3.2f*cosf(theta))*f*(1.f-f),z+f*61};
                if(chaos)pos=V{offset,0,pos.z}+spin(pos-V{offset,0,pos.z},.71f*sinf((k+f)*.97f+t*2),Z)+V{sinf(theta),cosf(theta),0}*(6*sinf(f*PI));
                if(chaos&&j==2&&i==11&&abs(k)<=1)branch(pos,pos+V{float(-side*13),6*cosf(theta),12},.35f,72+k*8,.34f+hit,1);
                int mat=(frac((z+f*61)*.007f-phase*.64f+.4f*j)>.68f)?3:(j==0?8:1);
                if(i)beam(last,pos,.144f,mat);
                last=pos;
            }
        }
    }
}
void windFarm(){
    for(int k=-2;k<=2;k++)for(int i=-2;i<3;i++){
        float x=(i==0?23.f:i*53.f)+seed(i+16*k+36)*15.f,z=74.f+42*k;
        float h=24+seed(i+64*k+769)*16;
        V root{x,h,z},r=spin(X,-.42f+.6f*seed(k+37),Y);
        V v=unit(cross(Y,r));
        V top=root+v*2;
        beam({x,0,z},root,.94f,1);
        block(root,r*1.8f,Y*1.6f,v*3.8f,1);
        for(int j=0;j<3;j++){
            float a=2.094395f*j+1.14f*t+26*seed(i*16+k);
            V d=r*cosf(a)+Y*sinf(a),u=r*sinf(a)-Y*cosf(a);
            V tip=top+d*14.1f+u*.95f;
            quad(top,top+d*3.16f-u*.97f,tip,top+d*3.8f+u*.51f,7);
            beam(tip,tip-d*2,.38f,3);
        }
    }
}
