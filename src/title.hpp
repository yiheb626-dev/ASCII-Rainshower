// Build once from the live scene. Rendering the same frame on seek is independent
// of traversal order. A monotone map in x limits crossings during convergence.
struct Title{
    Program glyph{"morph",false};
    GLuint id=0;
    int count=0;
    void prepare(Surface& field,Surface& mask){
        vector<float> src(480*144*4);
        field.bind();glReadPixels(0,0,480,144,GL_RGBA,GL_FLOAT,src.data());
        Bytes dst(W*H);
        mask.bind();glReadPixels(0,0,W,H,GL_RED,GL_UNSIGNED_BYTE,dst.data());
        struct Point{float x,y,l,b;};
        vector<Point> origins,goals;
        for(int x=0;x<480;x++)for(int y=0;y<144;y++){
            auto c=src.data()+4*(y*480+x);
            if(c[0]>.021f)origins.push_back({8*x+4.f,15*y+7.5f,c[0],c[1]});
        }
        for(int x=0;x<W-2;x+=3)for(int y=0;y<H;y+=4){
            int peak=0;
            for(int j=0;j<4;j++)for(int k=0;k<3;k++)
                peak=max(peak,int(dst[(y+j)*W+x+k]));
            if(peak>78)goals.push_back({x+1.5f,y+2.f,0,0});
        }
        require(goals.size()>180&&origins.size()>800,"Empty title transition");
        vector<Point> data;data.reserve(12*origins.size());
        size_t last=goals.size();
        for(size_t i=0;i<origins.size();i++){
            auto from=origins[i];
            size_t index=i*goals.size()/origins.size();
            Point to=goals[index];
            to.l=stage::seed(i+487);to.b=index!=last?1.f:0.f;
            last=index;
            for(int v=0;v<6;v++){data.push_back(from);data.push_back(to);}
        }
        count=data.size()/2;
        glGenBuffers(1,&id);glBindBuffer(GL_ARRAY_BUFFER,id);
        glBufferData(GL_ARRAY_BUFFER,data.size()*sizeof(Point),data.data(),GL_STATIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER,0);
    }
    void print(){
        glBindBuffer(GL_ARRAY_BUFFER,id);
        for(int i=0;i<2;i++){
            glEnableVertexAttribArray(i);
            glVertexAttribPointer(i,4,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)(size_t(i)*16));
        }
        glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);
        glDrawArrays(GL_TRIANGLES,0,count);glDisable(GL_BLEND);
        glBindBuffer(GL_ARRAY_BUFFER,0);
    }
};
