// Twin towers. The crown of the road is y=8, the estuary is y=0.
constexpr float deck=8.f;
float cable(float z){
    z=fabsf(z);
    if(z<=68)return 13.f+31.f*(z/68)*(z/68);
    float q=sat((z-68)/88);return 44-35*q-21*q*(1-q);
}
void pier(float z){
    box({0,.35f,z},{22,2.35f,6.4f},1);
    for(float x:{-7.f,7.f}){
        box({x,22,z},{2.2f,44,2.85f},1);
        box({x,44,z},{2.51f,2.3f,3.1f},0);
        box({x,45.35f,z},{.44f,.5f,.44f},3);
        for(float side:{-1.f,1.f}){
            box({x,22.5f,z+side*1.45f},{1.41f,41,.066f},14);
            beam({x+.67f,1,z+side*1.54f},{x+.67f,44,z+side*1.54f},.133f,2);
            for(int j=0;j<10;j++){
                float y=2+j*4.45f;
                box({x,y,z+side*1.52f},{1.18f,.19f,.12f},j%4==0?3:8);
            }
        }
        for(int k=0;k<4;k++){
            float y=6+12*k;
            box({x,y,z},{2.45f,.41f,3.1f},0);
        }
    }
    for(float y:{5.6f,19.f,39.f,43.f}){
        box({0,y,z},{14,1.3f,2.66f},1);
        for(float sign:{-1.f,1.f}){
            beam({-6,y-.69f,z+sign*1.38f},{6,y-.69f,z+sign*1.38f},.17f,2);
            beam({-5.88f,y-3.75f,z+sign},{-3.38f,y-.58f,z+sign},.44f,1);
            beam({5.88f,y-3.75f,z+sign},{3.38f,y-.58f,z+sign},.44f,1);
        }
    }
    for(int i=0;i<6;i++){
        float x=-6+2*i;
        beam({x,39,z},{x+1,43,z},.27f,8);
        beam({x+1,43,z},{x+2,39,z},.27f,8);
    }
}
void bridge(float broken=0,bool towers=true){
    // Phase depends only on the score. A seek into a memory sees the same wreck.
    float crack=S(29.04f,33.84f,t);
    broken=crack*(1-S(204.f,210.3f,t));
    if(towers)for(int side:{-1,1}){
        size_t base=batch.size();float z=side*68.f;
        pier(z);
        float k=side==1?.48f:0;
        float fall=S(30.32f+k,34.1f+k,t)*(1-S(204.11f+k,206.5f+k,t));
        if(fall>0){
            float up=S(204.11f,205.1f,t);
            V axis=unit(V{.31f,0,float(side)}),hinge{0,1,z};
            for(size_t i=base;i<batch.size();i++){
                Vertex& v=batch[i];float tier=S(8,43,v.p.y);
                float split=fall*S(31.5f,33.f,t)*(1-S(204.1f,206.1f,t));
                v.p=hinge+spin(v.p-hinge,fall*1.07f+.27f*tier*split,axis);
                v.p.y-=fall*4.8f*(1-up);
                if(t>=204.1f){
                    float brace=S(204.26f+k,205.74f+k,t);
                    v.p.y+=sinf(PI*brace)*tier*3.08f;
                    float current=1-S(0,4.3f,fabsf(v.p.y-22.f*(t-204.55f-k)));
                    if(current>.42f&&v.mat==1)v.mat=current>.71f?2:3;
                }
                v.n=spin(v.n,fall*1.07f,axis);
            }
        }
    }
    float loose=S(29.12f,32.9f,t)*(1-S(210.4f,213.93f,t));
    for(float s:{-1.f,1.f}){
        float x=s*6.9f;
        for(int j=-78;j<78;j++){
            float z=2*j;
            float cut=S(0,1,loose*(1.4f+seed(478+j)*.6f));
            float front=210.39f+fabsf(z+4)*.0155f+.17f*(s+1);
            float stitch=t>=210.38f?S(front,front+.57f,t):1.f-cut;
            if(stitch<.02f&&(abs(j)<28||seed(173+j)>.22f))continue;
            auto link=[&](float v){
                float k=(1.f-stitch)*S(0,26,155-fabsf(v));
                return V{x+s*k*(11+5*sinf(.12f*v+t*3)),cable(v)*(1-.71f*k)+k*(9+3*cosf(v*.12f+t*3)),v};
            };
            V a=link(z),c=link(z+2);
            if(stitch<1&&t>=210.38f){
                beam(a,c,.87f*(1-stitch)+.26f,2);
                for(int k=-2;k<=2;k++){
                    float curl=sinf(PI*stitch)*k;
                    V w{.37f*s*curl,.29f*curl,0};
                    beam(a+w,c+w*.64f,.076f,k?8:3);
                }
            }
            beam(a,c,.32f,1);
            beam(a+Y*.15f,c+Y*.15f,.123f,8);
            beam(a-X*(.39f*s),c-X*(.39f*s),.137f,3);
            if(j%2==0){
                V tip{x,deck,z};
                float apart=(1-stitch)*seed(j+278)*27;
                if(t>=210.38f){
                    float pin=S(front+.16f,front+.64f,t);
                    tip=L(a,tip,pin);
                    if(pin<.01f)continue;
                    apart*=.11f;
                }
                tip=tip+V{s*apart,apart*(seed(j+5)-.46f),-apart*.48f};
                beam(a,tip,.106f,j%10==0?3:8);
                beam(a-X*(s*.18f),tip-X*(s*.18f),.057f,1);
            }
        }
    }
    for(int j=-39;j<39;j++){
        float z=4*j;
        V mid{0,deck-.24f,z+2};
        float key=seed(j+100);
        float snap=29.05f+fabsf(z)*.021f;
        float land=206.26f+.0208f*(94.f-fabsf(z))+.37f*key;
        if(abs(j)<3)land+=.49f;
        float looseDeck=S(snap,snap+1.52f,t)*(1-S(land,land+1.49f,t));
        float f=looseDeck*S(0,30,99-fabsf(z));
        float flight=t<200?t:200+.54f*(t-200);
        float tail=(.21f+.79f*seed(86+j));
        float a=key*6.28318f;
        V axis=unit({sinf(a),key-.5f,cosf(a)});
        float sweep=S(30,34,t);
        float angle=a+sweep*flight*(.46f+.29f*tail);
        V orbit{cosf(angle)*(11+38*tail),11+tail*54+6*cosf(angle*2),sinf(angle)*(11+38*tail)-z};
        V blast{cosf(a)*27,34*tail,-17+34*seed(j+30)};
        mid=mid+L(blast,orbit,sweep)*f;
        if(t>204&&t<210.6f){
            mid.y+=sinf(f*PI)*7.2f;
            float ring=sat((t-land-1.39f)*3.1f);
            mid.y-=.136f*sinf(ring*2*PI)*(1-ring);
        }
        axis=spin(axis,angle,Y);
        V r=spin(X,f*4,axis),y=spin(Y,f*4,axis),d=spin(Z,f*4,axis);
        auto P=[&](float x,float h,float dz){return mid+r*x+y*h+d*dz;};
        float locked=S(land+1.23f,land+1.75f,t);
        float assemble=t>204&&t<210.55f?(1-locked)*S(land-.17f,land+.84f,t):0;
        block(mid+y*(1.95f*assemble),r*14.4f,y*.48f,d*3.99f,4,key);
        if(assemble>.01f){
            for(int i=-2;i<=2;i++){
                V a=P(2.86f*i,1.91f*assemble,-1.94f);
                beam(a,a+d*3.88f,.22f*assemble,i==0?3:2);
                beam(a-y*(assemble*1.84f),a,.147f*assemble,8);
            }
        }
        for(float s:{-1.f,1.f}){
            float x=s*7.15f;
            float glow=1-S(0,.34f,fabsf(t-213.07f-.0056f*z));
            beam(P(x,.13f,-2),P(x,.13f,2),.21f+glow*.79f,glow>.18f?3:8);
            beam(P(x,-2.46f,-2),P(x,-2.46f,2),.26f,1);
            beam(P(x,-2.38f,-2),P(x,-.16f,0),.15f,8);
            beam(P(x,-.16f,0),P(x,-2.38f,2),.15f,8);
            beam(P(x,-2.43f,-2),P(x,-.22f,-2),.2f,1);
            for(float h:{.53f,1.18f})beam(P(x,h,-2),P(x,h,2),.069f,h>1?8:1);
            for(float dz:{-2.f,0.f})beam(P(x,.1f,dz),P(x,1.2f,dz),.083f,8);
            if((j+40)%3==0){
                V foot=P(6.48f*s,.22f,-2),top=foot+y*4.32f,cap=top-r*(1.15f*s)+y*.33f;
                beam(foot,top,.117f,1);beam(top,cap,.114f,8);
                float ignition=1-S(0,.43f,fabsf(t-213.07f-.0056f*z));
                beam(cap,cap-r*(s*.94f),.142f+.55f*ignition,2);
                if(ignition>.02f){
                    V c=cap-r*(s*.47f);
                    beam(c-r*ignition*1.47f,c+r*ignition*1.47f,.14f,2);
                    beam(c-y*ignition,c+y*ignition,.12f,3);
                }
                beam(cap-y*.22f,cap-y*.22f-r*(s*.82f),.052f,3);
            }
        }
        if(j%6==0&&abs(j)>18){
            box({0,2.92f,z},{3.4f,6.2f,2.83f},1);
            box({0,5.13f,z},{14.3f,.69f,3.2f},0);
        }
    }
}
// Longitudinal tie wires snap in a chain, each with its own velocity and torsion.
void wires(float amount,float age,int n=92){
    for(int i=0;i<n;i++){
        float a=seed(i+374)*6.283f,r=.09f+seed(i+34)*.91f;
        V w=right*cosf(a)+down*sinf(a);
        V up=down*cosf(a)-right*sinf(a);
        float depth=2+seed(i+160)*18;
        float f=frac(age*(.26f+.43f*r)+seed(i+71));
        V base=eye+forward*depth+w*(depth*(.04f+.77f*f*f))+up*(.34f*sinf(age*3+a)*depth);
        int mat=i%8==0?3:(i%4==0?10:9);
        V last;
        for(int k=0;k<=8;k++){
            float x=(k-4)*.21f;
            V p=base+up*(depth*x*r)+w*(depth*.11f*(cosf(x*5+age*3+a)+x*x))+forward*(depth*.41f*x);
            if(k)beam(last,p,depth*(.00086f+seed(i+3)*.0038f)*amount,mat,.36f+.6f*seed(i+501));
            last=p;
        }
    }
}
void splinters(int n,float phase,float size){
    for(int i=0;i<n;i++){
        float a=seed(i+8)*6.283f+.27f*phase;
        float r=seed(i+179),k=seed(i+3982);
        float z=.1f+frac(seed(i+471)-phase*(.14f+k*.17f))*8;
        V dir=right*cosf(a)+down*sinf(a),lift=down*cosf(a)-right*sinf(a);
        V p=eye+forward*z+dir*(.25f+2.48f*r)+lift*(sinf(phase*1.18f+a)*.45f);
        V u=spin(lift,phase*(1.8f+r)+a,dir);
        float w=size*(.02f+.26f*powf(k,5));
        w=min(w,z*.24f+.012f);
        if(b>129&&b<137)w*=.74f;
        if(i%5==0)quad(p-dir*w,p+u*w,p+dir*w*1.13f,p-u*w*.75f,i%11?2:3);
        else tri(p+dir*w*.78f,p-u*w*.36f,p-dir*w*(1.58f+3*r)+u*w*.25f,i%13==0?3:(i%3==0?10:13),k);
    }
}
