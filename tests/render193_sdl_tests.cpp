// Compiled after literal console182 test (entry renamed) and ReferenceHost193.
#include <chrono>
static std::vector<uint8_t> pixels193(){glFinish();int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);std::vector<uint8_t>p(size_t(w)*h*4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,p.data());ck(glGetError()==GL_NO_ERROR,"193 GL0 framebuffer");return p;}
static void difference193(const std::vector<uint8_t>&a,const std::vector<uint8_t>&b,const std::string&label){size_t n=0;int worst=0;for(size_t i=0;i<a.size();++i)if(a[i]!=b[i]){++n;worst=std::max(worst,std::abs(int(a[i])-b[i]));}if(n){std::cout<<"DIFF193 "<<label<<" bytes="<<n<<" worst="<<worst<<'\n';int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);int seen=0;for(size_t i=0;i<a.size()&&seen<24;i+=4)if(!std::equal(a.begin()+i,a.begin()+i+4,b.begin()+i)){std::cout<<"PIX "<<(i/4)%w<<","<<h-1-int((i/4)/w)<<" old="<<int(a[i])<<","<<int(a[i+1])<<","<<int(a[i+2])<<" new="<<int(b[i])<<","<<int(b[i+1])<<","<<int(b[i+2])<<"\n";++seen;}}ck(a==b,"193 full framebuffer identical to192");}
static void primitives193(){
 using Batch=expedition::JourneyRectBatchGL;
 int ww,hh;SDL_GL_GetDrawableSize(win82,&ww,&hh);glViewport(0,0,ww,hh);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,ww,hh,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glDisable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_SCISSOR_TEST);
 auto setup=[&](){glClearColor(.11f,.19f,.27f,.37f);glClear(GL_COLOR_BUFFER_BIT);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glShadeModel(GL_SMOOTH);glColor4ub(1,2,3,4);};
 auto immediate=[](double x,double y,double w,double h,uint32_t c){glColor4ub(c>>24,(c>>16)&255,(c>>8)&255,c&255);glBegin(GL_QUADS);glVertex2d(x,y);glVertex2d(x+w,y);glVertex2d(x+w,y+h);glVertex2d(x,y+h);glEnd();};
 // Different fractional coordinates, overlap, zero alpha, repeated capacity flushes.
 for(int k=0;k<8;++k){
  double l=11.+k*.137,t=15.+k*.273,r=ww-19.177,b=hh-23.741;
  const GLdouble planes[4][4]={{1,0,0,-l},{-1,0,0,r},{0,1,0,-t},{0,-1,0,b}};
  for(int n=0;n<4;++n){glClipPlane(GL_CLIP_PLANE0+n,planes[n]);glEnable(GL_CLIP_PLANE0+n);}
  auto geometry=[&](auto rect){for(int n=0;n<8250;++n){uint32_t a=n<8200?255:std::array<uint32_t,5>{0,1,127,254,255}[n%5];uint32_t c=(uint32_t(n*11817)&0xffffff00u)|a;rect((n*31)%(ww+80)-30.+k*.17,(n*17)%(hh+80)-30.+k*.23,3.7+n%17,2.3+n%13,c);}rect(-300.,-300.,2.,2.,0x193a7d00u);};
  setup();geometry(immediate);auto old=pixels193();GLfloat oldColor[4];glGetFloatv(GL_CURRENT_COLOR,oldColor);
  GLfloat guard[16]{};
  glVertexPointer(2,GL_FLOAT,0,guard);glColorPointer(4,GL_FLOAT,0,guard);glNormalPointer(GL_FLOAT,0,guard);
  if(k%2){glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_COLOR_ARRAY);glEnableClientState(GL_NORMAL_ARRAY);glClientActiveTexture(GL_TEXTURE1);glTexCoordPointer(2,GL_FLOAT,0,guard);glEnableClientState(GL_TEXTURE_COORD_ARRAY);}
  else{glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glClientActiveTexture(GL_TEXTURE0);}
  Batch batch;batch.bounds(l,t,r,b);setup();batch.begin();geometry([&](double x,double y,double w,double h,uint32_t c){batch.rect(x,y,x+w,y+h,c);});batch.end();auto now=pixels193();difference193(old,now,"primitive-fraction-alpha-cap");
  GLint shade;glGetIntegerv(GL_SHADE_MODEL,&shade);ck(shade==GL_SMOOTH&&glIsEnabled(GL_BLEND),"193 restores shade/blend");
  GLfloat color[4];glGetFloatv(GL_CURRENT_COLOR,color);ck(std::equal(color,color+4,oldColor),"193 restores last current color even clipped alpha zero");
  ck(bool(glIsEnabled(GL_VERTEX_ARRAY))==bool(k%2)&&bool(glIsEnabled(GL_COLOR_ARRAY))==bool(k%2)&&bool(glIsEnabled(GL_NORMAL_ARRAY))==bool(k%2),"193 restores inherited client array enables");
  void*pointer=nullptr;glGetPointerv(GL_VERTEX_ARRAY_POINTER,&pointer);ck(pointer==guard,"193 restores client vertex pointer");glGetPointerv(GL_COLOR_ARRAY_POINTER,&pointer);ck(pointer==guard,"193 restores client color pointer");
  GLint active;glGetIntegerv(GL_CLIENT_ACTIVE_TEXTURE,&active);ck(active==(k%2?GL_TEXTURE1:GL_TEXTURE0),"193 restores client texture unit");if(k%2)ck(glIsEnabled(GL_TEXTURE_COORD_ARRAY),"193 restores secondary texture array");for(int n=0;n<4;++n)ck(glIsEnabled(GL_CLIP_PLANE0+n),"193 restores clip planes");
 }
 glDisableClientState(GL_VERTEX_ARRAY);glDisableClientState(GL_COLOR_ARRAY);glDisableClientState(GL_NORMAL_ARRAY);glClientActiveTexture(GL_TEXTURE1);glDisableClientState(GL_TEXTURE_COORD_ARRAY);glClientActiveTexture(GL_TEXTURE0);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
 for(int n=0;n<4;++n)glDisable(GL_CLIP_PLANE0+n);
 // Unmodified sprite path: independent spans oracle, including rotated alpha.
 Rng random(193);for(int k=0;k<24;++k){Raster raw(37,29);for(size_t p=0;p<raw.data.size();p+=4){uint32_t n=uint32_t(random.next()*4294967296.);raw.data[p]=uint8_t((n%4)*61);raw.data[p+1]=uint8_t((n%3)*71);raw.data[p+2]=uint8_t((n%5)*43);raw.data[p+3]=std::array<uint8_t,5>{0,1,127,254,255}[n%5];size_t row=p/(37*4),col=(p/4)%37;if(row%3)std::copy_n(raw.data.data()+p-37*4,4,raw.data.data()+p);else if(col%2)std::copy_n(raw.data.data()+p-4,4,raw.data.data()+p);}expedition::JourneyVisual::Sprite sprite;sprite.set(std::move(raw));double x=29.5+k*.131,y=41.125+k*.17,scale=std::array<double,6>{.6666667,1.,1.4243323442,2.,.9495548961,3.125}[k%6];auto transform=[&](){glPushMatrix();if(k>=12){glTranslated(x,y,0);glRotated((k-18)*7.13,0,0,1);glTranslated(-x,-y,0);}};setup();transform();for(const auto&s:sprite.spans)immediate(x+s.x*scale,y+s.y*scale,s.w*scale,scale,s.rgba);glPopMatrix();auto old=pixels193();setup();transform();sprite.draw(immediate,x,y,scale);glPopMatrix();difference193(old,pixels193(),"unchanged-original-sprite-path-including-rotations");}
 glDisable(GL_BLEND);ck(glGetError()==GL_NO_ERROR,"193 microcases GL0");
}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;try{
 ck(argc>=3,"193 fresh scratch + reference include required");auto root=fs::absolute(argv[1]);ck(fs::create_directory(root),"193 fresh evidence");bool smoke=argc>3;setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);setenv("XDG_DATA_HOME",(root/"data").c_str(),1);
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"193 SDL");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Renderer193 comparison",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);gl=SDL_GL_CreateContext(win82);ck(gl,"193 GL14");SDL_GL_SetSwapInterval(0);
 if(!smoke)primitives193();
 expedition::JourneyAudio::Options sound;sound.enabled=false;int frames=0;
 for(int kind=0;kind<(smoke?1:11);++kind){
  Config config;config.seed=kind==1?54321:12345;config.planetType=kind==1?"garden":kind==2?"scorched":"normal";
  auto native=kind==0?surface::FreshOrigin{12345,""}.native():surface::freshNative(config);auto j=kind<3?J88::openInitialSurface(native):fixture182(kind-3);auto dir=root/("world"+std::to_string(kind));save182(dir,*j);auto raw=expedition::JourneyArchive::encode(*j);auto disk=disk88(dir/"journey.vyjourney");
  auto newScene=Scene82::resume(dir.string()),oldScene=Scene82::resume(dir.string());auto*ns=newScene.get();auto*os=oldScene.get();Host82 h(win82,std::move(newScene),sound,mixDefaults,1);expedition::ReferenceHost193 ref(win82,std::move(oldScene),sound,mixDefaults,1);
  for(auto size:std::vector<std::pair<int,int>>{{960,540},{640,480},{1024,600}}){SDL_SetWindowSize(win82,size.first,size.second);SDL_PumpEvents();ns->resize(size.first,size.second);os->resize(size.first,size.second);
   for(bool pause:{false,true}){ns->pause(pause);os->pause(pause);for(int pass=0;pass<2;++pass){ref.draw();auto before=pixels193();h.draw();auto after=pixels193();difference193(before,after,std::to_string(kind)+"-"+std::to_string(size.first)+"-"+std::to_string(pause));++frames;}}
  }
  ck(bytes82(h)==raw&&disk88(dir/"journey.vyjourney")==disk,"193 drawing/resize/pause preserves model and disk");auto stats=h.renderStats193();ck(stats.batches>0&&stats.quads>0,"193 real renderer uses optimized array path");
  if(kind==0&&!smoke){SDL_SetWindowSize(win82,960,540);SDL_PumpEvents();ns->resize(960,540);os->resize(960,540);ns->pause(false);os->pause(false);for(int n=0;n<8;++n){ref.draw();h.draw();}glFinish();using Clock=std::chrono::steady_clock;auto time=[&](auto&host){auto t=Clock::now();for(int n=0;n<40;++n){host.draw();glFinish();}return std::chrono::duration<double,std::milli>(Clock::now()-t).count()/40;};double oldMs=time(ref),newMs=time(h);auto hot=h.renderStats193();std::cout<<"RENDER193_BENCH renderer="<<glGetString(GL_RENDERER)<<" reference192_ms="<<oldMs<<" current193_ms="<<newMs<<" ratio="<<oldMs/newMs<<" batches="<<hot.batches<<" quads="<<hot.quads<<'\n';}
 }
 SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();auto own=checks;
 std::string dest=(root/"reg182").string();char*args[]={argv[0],dest.data(),argv[2]};checks=0;ck(console182_regression193(smoke?3:2,args)==0,"193 original182 save/load/route/input regression");checks=own;
 std::cout<<(smoke?"RENDER193_SMOKE_CASES_PASS":"RENDER193_SDL_PASS")<<" checks="<<checks<<" differential_frames="<<frames<<" GL_ERRORS=0\n";return 0;
 }catch(const std::exception&e){std::cerr<<"RENDER193_SDL_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
