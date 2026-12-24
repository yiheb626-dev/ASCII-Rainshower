// An estuary cuts through two staggered street grids. One central boulevard
// leads to the suspension bridge. Rooftops, setbacks and lights share each lot.
float river(float x){return 48*sinf(x*.011f)+.13f*x;}
void city(float fold=0,float rebuild=1,int width=15,int rows=10){
    for(int s:{-1,1})for(int j=0;j<rows;j++)for(int i=-width;i<=width;i++){
        int h=(s+1)*14002+(i+48)*72+j;
        if(i==0||j==5)continue;
        float x=i*16.f,z=s*(130+17*j)+river(x);
        if(abs(i)>5)z-=s*(20+18*seed(h+81));
        if((rig==8||rig==9)&&dot({x,0,z},eye)>.43f*dot(eye,eye))continue;
        float k=seed(h+421);
        float H=5+12*seed(h+3)+powf(seed(h+552),2.3f)*(j==0?25:65);
        float w=8+6*seed(h+641),d=9+5*seed(h+48);
        float tilt=fold*sinf(x*.021f)*1.22f;
        float settle=200.09f+.0063f*fabsf(x)+.34f*k+.034f*j;
        float homeX=x,homeZ=z;
        float drifting=t>199.99f&&t<204.31f?1-S(settle,settle+1.62f,t):0.f;
        tilt+=drifting*(k-.5f)*2.65f;
        float floatY=(1-rebuild+drifting)*(54+94*seed(h+12));
        x+=drifting*(90*seed(h+7)-45);
        z+=drifting*(130*seed(h+16)-65);
        V p{x,floatY,z},ux=spin(X,tilt,Z),uy=spin(Y,tilt,Z);
        if(fold>.001f){
            V pivot{0,floatY,0};
            p=pivot+spin(p-pivot,tilt*.54f,Z);
        }
        block(p+uy*(H*.5f-.49f),ux*w,uy*(H+1),Z*d,5,k);
        if(t>=200.08f&&t<204.92f&&j<6){
            // Beams draw the destination volume before the floors pick up the light.
            float depart=S(settle+.94f,settle+2.06f,t);
            float outline=(1-depart)*S(settle-.47f,settle+.49f,t);
            V foot{homeX,.45f,homeZ};
            if(outline>.01f)for(float edge:{-1.f,1.f}){
                V corner=foot+X*(edge*w*.52f)+Z*(s<0?d*.51f:-d*.51f);
                beam(corner,corner+Y*(H*S(settle-.44f,settle+.83f,t)),.23f*outline,8);
            }
            for(int tier=0;tier<6;tier++){
                float bind=settle+.067f*tier+.13f*seed(h+tier*22);
                float wave=1-S(bind,bind+1.42f,t);
                if(wave<.003f)continue;
                float shift=wave*(9+34*seed(27+h+tier));
                float turn=wave*(seed(h+tier)-.5f)*2.4f;
                V a=spin(X,turn,Y),c=spin(Z,turn,Y);
                V level=foot+Y*(H*(tier+.43f)/6.f+shift)+a*(wave*(tier%2?9.f:-9.f));
                block(level,a*(w+.38f),Y*(.35f+.47f*wave),c*(d+.39f),tier==2?3:2,k);
                if(j<3){
                    for(int pane=0;pane<4;pane++){
                        float offset=(pane-1.5f)*w*.215f;
                        V midpoint=level+a*offset+c*((s<0?1:-1)*(d*.51f+(pane+1)*wave*2));
                        block(midpoint,a*(.172f*w),Y*(.12f*H),c*.12f,pane==2?1:18,seed(h+pane+53*tier));
                    }
                }
            }
        }
        if(j<4||H>41){
            block(p+uy*(H+1.25f),ux*(w*.66f),uy*2.45f,Z*(d*.58f),1,k);
            if(k>.47f){
                beam(p+uy*H,p+uy*(H+8),.26f,8);
                beam(p+uy*(H+8),p+uy*(H+8.73f),.45f,k>.79f?3:2);
            }
            if(k>.77f)beam(p-ux*(w*.51f)+Z*(d*.51f),p-ux*(w*.51f)+Z*(d*.51f)+uy*H,.28f,3);
        }
    }
}
void banks(){
    for(float s:{1.f,-1.f})for(int k=-42;k<42;k++){
        float x=8*k;
        V a{x,.4f,river(x)+s*(fabsf(x)>80?81.f:112.f)};
        V c{x+8,.4f,river(x+8)+s*(fabsf(x+8)>80?81.f:112.f)};
        panel(a,c-a,Z*(s*244),14);
        beam(a,c,.57f,8);beam(a+Y*.56f,c+Y*.56f,.27f,3);
        for(int i=0;i<2;i++){
            float h=1.1f+i*1.56f;
            beam(a+Y*h+Z*(s*15),c+Y*h+Z*(s*15),.37f,1);
        }
        if(k%2==0){
            beam(a,a+Y*3.57f,.24f,1);
            beam(a+Y*3.57f,a+Y*3.98f,.46f,2);
        }
    }
}
void skyline(){city();banks();}

