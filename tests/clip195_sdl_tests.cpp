// Compiled after literal console182 test (entry renamed) and ReferenceHost195.
#include <chrono>
#include "clip195_rejected.hpp"
static std::vector<uint8_t> pixels195(){glFinish();int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);std::vector<uint8_t>p(size_t(w)*h*4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,p.data());ck(glGetError()==GL_NO_ERROR,"195 GL0 framebuffer");return p;}
static void difference195(const std::vector<uint8_t>&a,const std::vector<uint8_t>&b,const std::string&label){size_t n=0;int worst=0;for(size_t i=0;i<a.size();++i)if(a[i]!=b[i]){++n;worst=std::max(worst,std::abs(int(a[i])-b[i]));}if(n){std::cout<<"DIFF195 "<<label<<" bytes="<<n<<" worst="<<worst<<'\n';int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);int seen=0;for(size_t i=0;i<a.size()&&seen<24;i+=4)if(!std::equal(a.begin()+i,a.begin()+i+4,b.begin()+i)){std::cout<<"PIX "<<(i/4)%w<<","<<h-1-int((i/4)/w)<<" old="<<int(a[i])<<","<<int(a[i+1])<<","<<int(a[i+2])<<" new="<<int(b[i])<<","<<int(b[i+1])<<","<<int(b[i+2])<<"\n";++seen;}}ck(a==b,"195 full framebuffer identical to194");}
template<class Old,class New>static std::pair<double,double> paired195(Old old,New current,int count){
 using Clock=std::chrono::steady_clock;std::array<double,5>a{},b{};
 auto measure=[&](auto draw){auto start=Clock::now();for(int n=0;n<count;++n){draw();glFinish();}return std::chrono::duration<double,std::milli>(Clock::now()-start).count()/count;};
 for(int r=0;r<5;++r){if(r%2){b[r]=measure(current);a[r]=measure(old);}else{a[r]=measure(old);b[r]=measure(current);}}
 std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());return {a[2],b[2]};
}
template<class Old,class New>static void compareClip195(const char*label,double left,double top,double right,double bottom,int logicalW,int logicalH,Old before,New after,bool candidate=false){
 int dw,dh;SDL_GL_GetDrawableSize(win82,&dw,&dh);
 auto setup=[&](){glViewport(0,0,dw,dh);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,logicalW,logicalH,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();glDisable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_SCISSOR_TEST);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glClearColor(.11f,.19f,.27f,.37f);glClear(GL_COLOR_BUFFER_BIT);glScissor(7,13,dw-15,dh-21);};
 setup();const GLdouble planes[4][4]={{1,0,0,-left},{-1,0,0,right},{0,1,0,-top},{0,-1,0,bottom}};for(int n=0;n<4;++n){glClipPlane(GL_CLIP_PLANE0+n,planes[n]);glEnable(GL_CLIP_PLANE0+n);}before();auto old=pixels195();for(int n=0;n<4;++n)glDisable(GL_CLIP_PLANE0+n);
 setup();if(candidate){expedition::JourneyWorldClipGL clip(left,top,right,bottom,logicalW,logicalH,dw,dh);ck(clip.screen()==bool(expedition::ScreenClip::integral(left,top,right,bottom,logicalW,logicalH,dw,dh)),"195 real scope follows CPU integral selector");after();clip.finish();clip.finish();}
 else{for(int n=0;n<4;++n){glClipPlane(GL_CLIP_PLANE0+n,planes[n]);glEnable(GL_CLIP_PLANE0+n);}after();for(int n=0;n<4;++n)glDisable(GL_CLIP_PLANE0+n);}
 auto current=pixels195();if(candidate){size_t bytes=0;int worst=0;for(size_t i=0;i<old.size();++i)if(old[i]!=current[i]){++bytes;worst=std::max(worst,std::abs(int(old[i])-current[i]));}std::cout<<"REJECTED195_SCISSOR bytes="<<bytes<<" worst="<<worst<<"\n";}else difference195(old,current,label);GLint box[4];glGetIntegerv(GL_SCISSOR_BOX,box);ck(!glIsEnabled(GL_SCISSOR_TEST)&&box[0]==7&&box[1]==13&&box[2]==dw-15&&box[3]==dh-21,"195 restores inherited scissor box/enabled and finish idempotent");for(int n=0;n<4;++n)ck(!glIsEnabled(GL_CLIP_PLANE0+n),"195 matches old plane disabled exit");
}
static void clipMicro195(){
 // Arbitrary affine geometry and alpha, including a simulated high-DPI viewport.
 GLuint tex=0;glGenTextures(1,&tex);glBindTexture(GL_TEXTURE_2D,tex);std::array<uint8_t,16*16*4>image{};for(size_t i=0;i<image.size();i+=4){image[i]=uint8_t(i*17);image[i+1]=uint8_t(i*31);image[i+2]=uint8_t(i*53);image[i+3]=std::array<uint8_t,5>{0,1,127,254,255}[(i/4)%5];}glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,16,16,0,GL_RGBA,GL_UNSIGNED_BYTE,image.data());glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
 for(int k=0;k<12;++k){int logicalW=k>=8?480:960,logicalH=k>=8?270:540;double edge=k%3==0?.25:k%3==1?0:.5;double l=20+edge,t=18+edge,r=logicalW-20-edge,b=logicalH-18-edge;
  auto draw=[&](){glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,tex);glColor4d(1,1,1,.79);glPushMatrix();glTranslated(logicalW*.5,logicalH*.5,0);glRotated((k-5)*7.13,0,0,1);glBegin(GL_QUADS);glTexCoord2d(.0123,.0271);glVertex2d(-logicalW*.7,-logicalH*.8);glTexCoord2d(.9137,.0271);glVertex2d(logicalW*.7,-logicalH*.8);glTexCoord2d(.9137,.9793);glVertex2d(logicalW*.7,logicalH*.8);glTexCoord2d(.0123,.9793);glVertex2d(-logicalW*.7,logicalH*.8);glEnd();glPopMatrix();glDisable(GL_TEXTURE_2D);};
  compareClip195("195 rotated nearest alpha and integer/fractional DPI",l,t,r,b,logicalW,logicalH,draw,draw,true);
 }
 glDeleteTextures(1,&tex);
 World w;w.seed=195;w.cols=w.rows=64;w.tiles.assign(4096,0);w.original=w.tiles;w.surface.assign(64,320);std::vector<float>crust(64,320);auto layout=expedition::JourneyPanel::Layout::fit(960,540,0).world();expedition::JourneyVisual::Camera camera{337,0,w.width()};
 expedition::JourneyCloudsGL clouds;expedition::ReferenceClouds195 oldClouds;expedition::JourneyClouds::Weather weather;weather.intensity=.85;weather.wind=-27;
 for(double clock:{0.,31.25,720.}){BiomeMix mix;mix.a=BIO_TEMPLATE;mix.b=BIO_DESERT;mix.t=.3;compareClip195("195 actual clouds parent UI",0,0,960,540,960,540,[&](){oldClouds.draw(w.seed,mix,713,clock,0,0,weather,2,layout,960,540,960,540);},[&](){clouds.draw(w.seed,mix,713,clock,0,0,weather,2,layout,960,540,960,540);});}
 water::Flow lava(w);lava.lava=true;for(int row:{1,3,25,27,29})for(int col:{0,1,20,41,42,63})lava.put(row*w.cols+col,8+col%9);expedition::JourneySurfaceFXGL fx;expedition::ReferenceFX195 oldFx;
 for(bool glow:{false,true})for(double cx:{-1010.,0.,650.})compareClip195("195 actual lava and halo parent UI",0,0,960,540,960,540,[&](){oldFx.draw(lava,cx,0,720.75,0,glow,layout,960,540,960,540);},[&](){fx.draw(lava,cx,0,720.75,0,glow,layout,960,540,960,540);});
 ship::Passenger eva;eva.x=650;eva.y=280;eva.facing=1;eva::Pose pose;pose.direction=1;ship::Flight ship;ship.x=360;ship.y=320;ship.phase="outside";ship.altitude=0;ship.gear=1;expedition::JourneyLightingGL lights;expedition::ReferenceLight195 oldLights;
 for(double clock:{0.,720.}){compareClip195("195 actual helmet boots floods parent UI",0,0,960,540,960,540,[&](){oldLights.draw(w,crust,eva,pose,ship,clock,true,camera,layout,960,540,960,540);},[&](){lights.draw(w,crust,eva,pose,ship,clock,true,camera,layout,960,540,960,540);});compareClip195("195 actual solar exposure parent UI",0,0,960,540,960,540,[&](){expedition::ReferenceLight195::solar(.3,clock,0,layout,960,540,960,540);},[&](){expedition::JourneyLightingGL::solar(.3,clock,0,layout,960,540,960,540);});}
 expedition::JourneyVisual visual,oldVisual;expedition::JourneyHarvestGL harvest;expedition::ReferenceHarvest195 oldHarvest;
 for(int direction:{-1,1})for(double age:{0.,.12,.24,.4}){expedition::JourneyHarvestFX fx;for(int x:{0,200,650}){generation::Tree tree;tree.kind="roble";tree.x=x;tree.y=320;tree.height=71;tree.width=44;tree.phase=2;tree.variant=.5;tree.cut=1;fx.tree(tree,false,direction);fx.falls[fx.treeCount-1].age=age;}
  compareClip195("195 actual sibling tree sections parent UI",0,0,960,540,960,540,[&](){oldHarvest.draw(fx,oldVisual,w,camera,layout,960,540,960,540,3.5,18);},[&](){harvest.draw(fx,visual,w,camera,layout,960,540,960,540,3.5,18);});
 }
 ck(harvest.sectionsDrawn==oldHarvest.sectionsDrawn&&harvest.sectionsDrawn>4,"195 sibling sections not progressively intersected or omitted");
 std::cout<<"CLIP195_MICRO_PASS exact_frames=21 rejected_candidate_frames=12 GL_ERRORS="<<glGetError()<<'\n';
}

int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 ck(argc>=3,"195 fresh scratch + reference include required");auto root=fs::absolute(argv[1]);ck(fs::create_directory(root),"195 fresh evidence");bool smoke=argc>3;setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);setenv("XDG_DATA_HOME",(root/"data").c_str(),1);
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"195 SDL");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Renderer195 comparison",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);gl=SDL_GL_CreateContext(win82);ck(gl,"195 GL14");SDL_GL_SetSwapInterval(0);
 if(!smoke)clipMicro195();
 expedition::JourneyAudio::Options sound;sound.enabled=false;int frames=0;
 for(int kind=0;kind<(smoke?1:11);++kind){
  Config config;config.seed=kind==1?54321:12345;config.planetType=kind==1?"garden":kind==2?"scorched":"normal";
  auto native=kind==0?surface::FreshOrigin{12345,""}.native():surface::freshNative(config);auto j=kind<3?J88::openInitialSurface(native):fixture182(kind-3);auto dir=root/("world"+std::to_string(kind));save182(dir,*j);auto raw=expedition::JourneyArchive::encode(*j);auto disk=disk88(dir/"journey.vyjourney");
  auto newScene=Scene82::resume(dir.string()),oldScene=Scene82::resume(dir.string());auto*ns=newScene.get();auto*os=oldScene.get();Host82 h(win82,std::move(newScene),sound,mixDefaults,1);expedition::ReferenceHost195 ref(win82,std::move(oldScene),sound,mixDefaults,1);
  for(auto size:std::vector<std::pair<int,int>>{{960,540},{640,480},{1024,600},{641,481},{1366,768},{800,480}}){SDL_SetWindowSize(win82,size.first,size.second);SDL_PumpEvents();SDL_Event resize{};resize.type=SDL_WINDOWEVENT;resize.window.windowID=SDL_GetWindowID(win82);resize.window.event=SDL_WINDOWEVENT_SIZE_CHANGED;resize.window.data1=size.first;resize.window.data2=size.second;h.event(resize);ref.event(resize);
   for(bool pause:{false,true}){ns->pause(pause);os->pause(pause);for(int pass=0;pass<2;++pass){ref.draw();auto before=pixels195();h.draw();auto after=pixels195();difference195(before,after,std::to_string(kind)+"-"+std::to_string(size.first)+"-"+std::to_string(pause));++frames;}}
  }
  ck(bytes82(h)==raw&&disk88(dir/"journey.vyjourney")==disk,"195 drawing/resize/pause preserves model and disk");auto stats=h.renderStats193();ck(stats.batches>0&&stats.quads>0,"195 real renderer uses optimized array path");
  if(kind==0&&!smoke){SDL_SetWindowSize(win82,960,540);SDL_PumpEvents();SDL_Event resize{};resize.type=SDL_WINDOWEVENT;resize.window.windowID=SDL_GetWindowID(win82);resize.window.event=SDL_WINDOWEVENT_SIZE_CHANGED;resize.window.data1=960;resize.window.data2=540;h.event(resize);ref.event(resize);ns->pause(false);os->pause(false);for(int n=0;n<8;++n){ref.draw();h.draw();}glFinish();auto times=paired195([&](){ref.draw();},[&](){h.draw();},12);double oldMs=times.first,newMs=times.second;auto hot=h.renderStats193();std::cout<<"RENDER195_BENCH renderer="<<glGetString(GL_RENDERER)<<" reference194_ms="<<oldMs<<" current195_ms="<<newMs<<" ratio="<<oldMs/newMs<<" batches="<<hot.batches<<" quads="<<hot.quads<<'\n';}
 }
 SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();auto own=checks;
 std::string dest=(root/"reg182").string();char*args[]={argv[0],dest.data(),argv[2]};checks=0;ck(console182_regression195(smoke?3:2,args)==0,"195 original182 save/load/route/input regression");checks=own;
 std::cout<<(smoke?"RENDER195_SMOKE_CASES_PASS":"RENDER195_SDL_PASS")<<" checks="<<checks<<" differential_frames="<<frames<<" GL_ERRORS=0\n";return 0;
 }catch(const std::exception&e){std::cerr<<"RENDER195_SDL_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
