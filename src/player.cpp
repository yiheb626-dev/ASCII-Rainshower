#include "gl.hpp"
#include <xaudio2.h>
#include <chrono>
#include <io.h>
#include <fcntl.h>
#include <random>
extern "C" {
__declspec(dllexport) DWORD NvOptimusEnablement=1;
__declspec(dllexport) int AmdPowerXpressRequestHighPerformance=1;
}
using Clock=chrono::steady_clock;
constexpr int W=3840,H=2160,Frames=6797;
constexpr double duration=Frames/30.0;
constexpr float zero=.080f,bar=240.f/174;
struct Cue {float start,end;int line;float x,y;};
const Cue script[]={
    {1,3,22,.424,-.132},{3,5,21,.424,-.132},
    {5,6,0,-.14,-.08},{6,7,1,.12,-.083},{7,8,2,-.07,-.09},{8,9,3,0,-.085},
    {9,12,20,0,0},
    {49,53,0,-.18,-.09},{53,57,1,.18,.11},{57,61,2,-.12,.14},{61,65,3,.14,-.12},
    {68,70,4,0,0},{73,75,5,.12,.03},{75,77,6,-.05,.04},{77,79,7,0,-.232},
    {81,85,4,0,.21},{85,89,5,-.23,-.03},{89,93,6,.085,.10},{93,97,7,0,-.10},
    {113.042,118,8,.09,-.055},{118,122,9,-.09,.06},{122,126,10,.12,-.055},{126,129,11,-.12,.06},
    {137,139,12,0,.04},{139,141,13,-.15,.14},{141,143,14,.362,-.12},{143,145,15,.035,.16},
    {152,153,16,.07,-.03},{153,155,17,-.045,.05},{155,157,18,0,.12},{157,161,19,.389,.102},
    {161,163.9,23,0,0}
};
#include "stage.hpp"
#include "title.hpp"
struct Renderer{
    Title title;
    Program mesh{"mesh",false},type{"type",false},scene{"rain"},light{"glow",false},ink{"ink"},convert{"pack",false};
    Surface field{6,480,144,GL_RGBA16F},halo{9,240,72,GL_RGBA16F},film{7,W,H},yuv{10,W/4,H*3/2};
    Surface world{0,1440,576,GL_RGBA16F},lake{13,960,384,GL_RGBA16F},mask{11,W,H,GL_R8};
    vector<float> score=vector<float>(40783*8);
    float widths[24][2];
    Renderer(){
        memcpy(score.data(),readAll("assets/score.f32",score.size()*4).data(),score.size()*4);
        ifstream meta("assets/lengths.txt");
        for(auto& a:widths)meta>>a[0]>>a[1];
        require(meta.good(),"Bad caption metrics");
        auto zbuf=[&](Surface& surface,int slot){
        surface.bind();
        glActiveTexture(GL_TEXTURE0+slot);
        GLuint dep;glGenTextures(1,&dep);glBindTexture(GL_TEXTURE_2D,dep);
        glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT24,surface.w,surface.h,0,GL_DEPTH_COMPONENT,GL_UNSIGNED_INT,nullptr);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
        glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,dep,0);
        require(glCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE,"depth buffer");
        };
        zbuf(world,12);zbuf(lake,14);
        texture(3,64,48,GL_RGBA32F,GL_RGBA,nullptr,false);
        glTexSubImage2D(GL_TEXTURE_2D,0,0,0,64,48,GL_RGBA,GL_FLOAT,readAll("assets/layout.f32",64*48*16).data());
        grey(1,"assets/type.r8",256,240);
        grey(2,"assets/alphabet.r8",4096,4096);
        logo(4,L"assets/silentroom.png");logo(5,L"assets/knot.png");
        Bytes random(256*256*4);mt19937 gen(3713);
        for(auto& n:random)n=gen()%256;
        texture(8,256,256,GL_RGBA8,GL_RGBA,random.data());
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
        // Capture the last complete bridge composition and the final typeset mask.
        double before=(ceil((zero+161.*bar)*60.)-1.)/60.;
        frame(before);
        mask.bind();glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(type.id);
        type.u("clockData",223.5f,162,0,13410);
        type.u("cue",23,1,3,161);
        type.u("textBox",0,0,widths[23][0],widths[23][1]);
        glEnable(GL_BLEND);glBlendFunc(GL_ONE,GL_ONE);
        glDrawArrays(GL_TRIANGLES,0,6*128);glDisable(GL_BLEND);
        title.prepare(field,mask);
    }
    void frame(double seconds,bool pack=false){
        auto e=score.data()+clamp(int(seconds*180+.5),0,40782)*8;
        float b=(float(seconds)-zero)/bar;
        Cue cue{0,0,-1,0,0};for(auto q:script)if(b>=q.start&&b<q.end)cue=q;
        auto setup=[&](Program& p){
            glUseProgram(p.id);
            p.u("clockData",seconds,b,0,floor(seconds*60.0+.0001));
            p.u("band",e[0],e[1],e[2],e[3]);p.u("strike",e[4],e[5],e[6],e[7]);
            p.u("cue",float(cue.line),(b-cue.start)*bar,(cue.end-b)*bar,cue.start);
            int i=max(0,cue.line);
            p.u("textBox",cue.x,cue.y,widths[i][0],widths[i][1]);
        };
        mask.bind();glClearColor(0,0,0,0);glClear(GL_COLOR_BUFFER_BIT);
        if(cue.line>=0){
            setup(type);glEnable(GL_BLEND);glBlendFunc(GL_ONE,GL_ONE);
            glDrawArrays(GL_TRIANGLES,0,6*128);glDisable(GL_BLEND);
        }
        world.bind();glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        setup(mesh);drawWorld(seconds,b,e,mesh,lake);
        setup(scene);cameraUniforms(scene);field.draw();
        glUseProgram(light.id);halo.draw();
        setup(ink);film.draw();
        if(cue.line==23&&(b-161)*bar<.56){
            setup(title.glyph);title.print();
        }
        if(pack){glUseProgram(convert.id);yuv.draw();}
        require(glGetError()==GL_NO_ERROR,"OpenGL error in film pass");
    }
};
struct Sound{
    IXAudio2* engine=nullptr;
    IXAudio2MasteringVoice* master=nullptr;
    IXAudio2SourceVoice* voice=nullptr;
    WAVEFORMATEX format{WAVE_FORMAT_PCM,2,44100,176400,4,16,0};
    Bytes pcm;
    double base=0; bool paused=true;float volume=1;
    Clock::time_point mark;
    Sound(bool mute){
        CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        if(mute)return;
        pcm=readAll("assets/sound.pcm",Frames*1470*4);
        require(SUCCEEDED(XAudio2Create(&engine,0,XAUDIO2_DEFAULT_PROCESSOR))&&
            SUCCEEDED(engine->CreateMasteringVoice(&master)),"Audio output unavailable. Use --silent for silent playback.");
    }
    void seek(double t){
        if(voice){voice->DestroyVoice();voice=nullptr;}
        int sample=clamp(int(t*44100+.5),0,Frames*1470-1);
        base=sample/44100.;mark=Clock::now();
        if(!master)return;
        require(SUCCEEDED(engine->CreateSourceVoice(&voice,&format,0,1)),"Voice unavailable");
        XAUDIO2_BUFFER buf={};buf.Flags=XAUDIO2_END_OF_STREAM;buf.pAudioData=pcm.data()+4*sample;
        buf.AudioBytes=pcm.size()-4*sample;
        require(SUCCEEDED(voice->SubmitSourceBuffer(&buf)),"PCM queue failed");
        voice->SetVolume(volume);if(!paused)voice->Start();
    }
    double now(){
        if(voice){
            XAUDIO2_VOICE_STATE s={};voice->GetState(&s);
            if(!s.BuffersQueued&&!paused)return duration;
            return base+s.SamplesPlayed/44100.;
        }
        return base+(paused?0.:chrono::duration<double>(Clock::now()-mark).count());
    }
    void toggle(){
        if(voice){if(paused)voice->Start();else voice->Stop();}
        else {base=now();mark=Clock::now();}
        paused=!paused;
    }
    ~Sound(){
        if(voice)voice->DestroyVoice();
        if(master)master->DestroyVoice();
        if(engine)engine->Release();
        CoUninitialize();
    }
};
bool quit=false,redraw=true;
LRESULT CALLBACK proc(HWND h,UINT m,WPARAM a,LPARAM b){
    if(m==WM_CLOSE||m==WM_DESTROY){quit=true;return 0;}
    if(m==WM_SIZE||m==WM_PAINT)redraw=true;
    if(m==WM_ERASEBKGND)return 1;
    return DefWindowProcW(h,m,a,b);
}
void toggleFull(HWND h){
    static RECT rect; static bool full=false;
    if(!full){
        GetWindowRect(h,&rect);MONITORINFO mi{sizeof mi};GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST),&mi);
        auto r=mi.rcMonitor;SetWindowLongW(h,GWL_STYLE,WS_POPUP|WS_VISIBLE);
        SetWindowPos(h,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);
    }else{
        SetWindowLongW(h,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);
        SetWindowPos(h,HWND_TOP,rect.left,rect.top,rect.right-rect.left,rect.bottom-rect.top,SWP_FRAMECHANGED);
    }
    full=!full;
}
void show(HWND h,HDC dc,Renderer& r,double start,bool silent,double test){
    Program display("present",false);
    Sound audio(silent);r.frame(start);glFinish();
    audio.seek(start);
    if(!test)ShowWindow(h,SW_SHOW);
    audio.toggle();
    const double jump[]={0,23.52,37.05,45.5,67.55,106.25,144.81,177.91,199.98};
    double prev=-1;int count=0;
    while(!quit){
        MSG msg;
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
            auto key=msg.wParam;
            if(msg.message==WM_KEYDOWN){
                bool repeat=(msg.lParam & (1<<30))!=0;
                if(repeat&&(key==VK_SPACE||key=='F'||key==VK_F11||key==VK_RETURN))continue;
                if(key==VK_ESCAPE||key=='Q')quit=true;
                if(key=='F'||key==VK_F11||key==VK_RETURN)toggleFull(h);
                if(key==VK_SPACE)audio.toggle();
                if(key==VK_OEM_COMMA||key==VK_OEM_PERIOD){
                    if(!audio.paused)audio.toggle();
                    int frame=clamp(int(round(audio.now()*60))+(key==VK_OEM_PERIOD?1:-1),0,Frames*2-1);
                    audio.seek(frame/60.+1e-8);
                }
                if(key==VK_LEFT||key==VK_RIGHT)audio.seek(audio.now()+(key==VK_LEFT?-5:5));
                if(key>='1'&&key<='9')audio.seek(jump[key-'1']);
                if(key=='R'||key==VK_HOME)audio.seek(0);
                if(key==VK_DOWN||key==VK_UP){
                    audio.volume=clamp(audio.volume+(key==VK_DOWN?-.05f:.05f),0.f,1.f);
                    if(audio.voice)audio.voice->SetVolume(audio.volume);
                }
            }
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        double t=audio.now();if(t>=duration||quit||(test&&t>=start+test))break;
        if(t==prev&&!redraw){Sleep(2);continue;}
        prev=t;redraw=false;count++;
        r.frame(t);
        RECT rc;GetClientRect(h,&rc);int w=rc.right,hh=rc.bottom;
        int tw=min(w,hh*16/9),th=tw*9/16,x=(w-tw)/2,y=(hh-th)/2;
        glBindFramebuffer(GL_FRAMEBUFFER,0);glClearColor(0,0,0,1);glClear(GL_COLOR_BUFFER_BIT);
        if(tw>0&&th>0){
            glViewport(x,y,tw,th);glUseProgram(display.id);
            display.u("box",float(x),float(y),float(tw),float(th));
            glDrawArrays(GL_TRIANGLES,0,3);
            if(test&&count==1){
                Bytes shown(size_t(tw)*th*4);
                glReadBuffer(GL_BACK);
                glReadPixels(x,y,tw,th,GL_RGBA,GL_UNSIGNED_BYTE,shown.data());
                require(glGetError()==GL_NO_ERROR,"Window readback failed");
                int lo=255,hi=0;
                for(size_t j=1;j<shown.size();j+=4){
                    lo=min(lo,int(shown[j]));hi=max(hi,int(shown[j]));
                }
                fprintf(stderr,"Window %dx%d: channel range %d..%d\n",tw,th,lo,hi);
                if(t>1.2&&t<224.0)require(hi-lo>5,"Unexpected blank window");
            }
        }
        SwapBuffers(dc);
    }
    fprintf(stderr,"Playback: %d frames, clock %.3f\n",count,prev);
}
void selftest(Renderer& r) {
    Sound audio(false);
    audio.seek(37.18);audio.volume=0;audio.voice->SetVolume(0);audio.toggle();
    Sleep(220);audio.toggle();Sleep(35);
    double a=audio.now();Sleep(55);double b=audio.now();
    require(a>37.21&&a<38.4&&abs(b-a)<.001,"Pause check failed");
    audio.seek(109.06);require(abs(audio.now()-109.06)<.001,"Seek while paused failed");
    audio.toggle();Sleep(158);
    require(audio.now()>109.08,"Resume failed");
    audio.seek(177.96);Sleep(130);require(audio.now()>177.98,"Seek during playback failed");
    audio.toggle();
    auto frame=[&](double t) {
        r.frame(t);Bytes a(W*H*4);
        glReadPixels(0,0,W,H,GL_RGBA,GL_UNSIGNED_BYTE,a.data());return a;
    };
    for(double sec : {1.95,3.12,8.23,25.52,37.82,38.83,67.98,89.66,110.89,147.71,154.77,155.47,156.12,160.33,179.13,204.25,218.32,222.45,222.68,224.1}){
        auto x=frame(sec);r.frame(sec+5.02);r.frame(sec-3.13);auto y=frame(sec);
        require(x==y,"Seek is not deterministic");
        fprintf(stderr,"%.3f s identical after random access\n",sec);
    }
    fprintf(stderr,"XAudio2 and seek tests passed\n");
}
void exportVideo(Renderer& r,int fps,int start,int count){
    const int size=W*H*3/2;
    GLuint ids[3];glGenBuffers(3,ids);
    for(auto id:ids){glBindBuffer(GL_PIXEL_PACK_BUFFER,id);glBufferData(GL_PIXEL_PACK_BUFFER,size,nullptr,GL_STREAM_READ);}
    auto begin=Clock::now();
    for(int i=0;i<count+2;i++){
        if(i<count){
            r.frame((i+start)/double(fps),true);
            glBindBuffer(GL_PIXEL_PACK_BUFFER,ids[i%3]);glReadPixels(0,0,W/4,H*3/2,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
        }
        if(i>=2){
            glBindBuffer(GL_PIXEL_PACK_BUFFER,ids[(i-2)%3]);void* ptr=glMapBuffer(GL_PIXEL_PACK_BUFFER,GL_READ_ONLY);
            require(ptr,"Readback failed");size_t n=fwrite(ptr,1,size,stdout);glUnmapBuffer(GL_PIXEL_PACK_BUFFER);
            require(n==size,"Video encoder stopped reading");
        }
        if(i>0&&(i%240==0||i==count+1))fprintf(stderr,"%d/%d  %.1f fps\n",min(i,count),count,i/chrono::duration<double>(Clock::now()-begin).count());
    }
}
int main(int argc,char** argv){
    bool live=argc==1||string(argv[1]).substr(0,2)=="--";
    try{
        SetProcessDPIAware();
        wchar_t path[MAX_PATH];GetModuleFileNameW(NULL,path,MAX_PATH);
        filesystem::current_path(filesystem::path(path).parent_path());
        _setmode(_fileno(stdout),_O_BINARY);
        ULONG_PTR token;Gdiplus::GdiplusStartupInput si;
        Gdiplus::GdiplusStartup(&token,&si,nullptr);
        WNDCLASSW wc={};wc.style=CS_OWNDC;wc.lpfnWndProc=proc;wc.hInstance=GetModuleHandleW(NULL);wc.lpszClassName=L"Rainshower";
        wc.hCursor=LoadCursor(NULL,IDC_ARROW);RegisterClassW(&wc);
        int w=min(1600,GetSystemMetrics(SM_CXSCREEN)*4/5);RECT rect{0,0,w,w*9/16};
        AdjustWindowRect(&rect,WS_OVERLAPPEDWINDOW,FALSE);
        HWND h=CreateWindowW(wc.lpszClassName,L"驟雨の狭間   /   RAINSHOWER   /   V3.1     ·      Silentroom",WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,CW_USEDEFAULT,rect.right-rect.left,rect.bottom-rect.top,nullptr,nullptr,wc.hInstance,nullptr);
        HDC dc=initGL(h);Renderer r;
        if(!live&&string(argv[1])=="test")selftest(r);
        else if(!live&&string(argv[1])=="video"&&argc==5){
            exportVideo(r,atoi(argv[2]),atoi(argv[3]),atoi(argv[4]));
        }else if(!live&&string(argv[1])=="inspect"){
            Program inspect("inspect",false);
            Surface proxy(15,240,135);
            int start=argc>2?atoi(argv[2]):0;
            int end=argc>3?atoi(argv[3]):Frames*2;
            int step=argc>4?max(1,atoi(argv[4])):1;
            Bytes data(240*135*4);
            for(int i=start;i<end;i+=step){
                r.frame(i/60.);
                glUseProgram(inspect.id);proxy.draw();
                glReadPixels(0,0,240,135,GL_RGBA,GL_UNSIGNED_BYTE,data.data());
                require(fwrite(data.data(),1,data.size(),stdout)==data.size(),"Write failed");
            }
        }else if(!live&&string(argv[1])=="frames"){
            Bytes rgba(W*H*4);
            for(int i=2;i<argc;i++){
                r.frame(atof(argv[i]));glReadPixels(0,0,W,H,GL_RGBA,GL_UNSIGNED_BYTE,rgba.data());
                require(fwrite(rgba.data(),1,rgba.size(),stdout)==rgba.size(),"Write failed");
            }
        }else{
            bool silent=false;double start=0,test=0;
            for(int i=1;i<argc;i++){
                string arg=argv[i];
                if(arg=="--silent")silent=true;
                if(arg=="--start"&&i+1<argc)start=clamp(atof(argv[++i]),0.,duration-.1);
                if(arg=="--check"&&i+1<argc){test=atof(argv[++i]);live=false;}
            }
            show(h,dc,r,start,silent,test);
        }
        Gdiplus::GdiplusShutdown(token);return 0;
    }catch(exception& e){
        fprintf(stderr,"Rainshower: %s\n",e.what());
        if(live)MessageBoxA(NULL,e.what(),"Rainshower",MB_ICONERROR);
        return 1;
    }
}
