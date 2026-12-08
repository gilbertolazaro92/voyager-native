// Reuse the complete082 SDL integration route without copying its oracle/harness.
#define main journey82_regression_main
#include "journey82_tests.cpp"
#undef main
#include <limits>
using Visual83=expedition::JourneyVisual;
static void cpu83(){
 ck(!Visual83::glyph(' '),"spaces remain blank, never replacement question marks");ck(Visual83::glyph('A')==startup::glyph('A',true),"reuse native UI glyph");ck(Visual83::glyph(0x1f680)==startup::glyph('?',true),"unsupported scalar has one visible fallback");
 ck(Visual83::codepoints("a\xc3\xb3\xf0\x9f\x9a\x80")==std::vector<uint32_t>({'a',0xf3,0x1f680}),"UTF8 decoded into complete scalars");
 for(auto bad:{std::string("\xc0\xaf"),std::string("\xed\xa0\x80"),std::string("\xf4\x90\x80\x80"),std::string("\xe2\x82"),std::string("\x80")}){auto cp=Visual83::codepoints(bad+"Z");ck(cp.back()=='Z',"malformed UTF8 never swallows following ASCII");for(auto ch:cp)ck(ch=='?'||ch=='Z',"invalid sequence replaced safely");}
 for(size_t cols=1;cols<=107;++cols)for(size_t rows=1;rows<=4;++rows){auto out=Visual83::lines(std::string(512,'x'),cols,rows);ck(out.size()==rows,"wrapped text bounded rowcount");for(auto&line:out)ck(line.size()<=cols,"wrapped text bounded columns");ck(out.back().back()=='.',"truncation is visible, not silent");}
 ck(Visual83::lines("a\nb\nc",10,3)==std::vector<std::vector<uint32_t>>({{'a'},{'b'},{'c'}}),"explicit line breaks");ck(Visual83::lines("abc",0,3).empty()&&Visual83::lines("abc",3,0).empty(),"empty text viewport");
 ck(Visual83::integer(1e12)=="1000000000000"&&Visual83::integer(std::numeric_limits<double>::infinity())=="--","instrument numeric bounds avoid int overflow");
 for(double x:{0.,1.,4095.,4096.,-1.})for(double vx:{-1e12,-300.,0.,300.,1e12})for(double vy:{-1e12,0.,1e12}){
  auto c=Visual83::cameraAt(x,200,vx,vy,4096);auto p=c.point(wrap(x,4096),200);ck(c.x>=0&&c.x<4096,"camera center wrapped");ck(p.first>=289&&p.first<=385&&p.second>=265&&p.second<=335,"lookahead bounded at extreme legal velocities");
  auto shifted=Visual83::cameraAt(x+4096,200,vx,vy,4096);ck(shifted.x==c.x&&shifted.y==c.y,"camera seam invariant");
 }
 bool invalid=false;try{Visual83::cameraAt(0,0,0,0,0);}catch(...){invalid=true;}ck(invalid,"invalid camera rejected");
 auto c=Visual83::cameraAt(4090,200,0,0,4096);ck(std::abs(c.point(4,200).first-347)<1e-9,"wrapped nearby actor is10pixels away, not4090");
 auto spriteCheck=[](Visual83::Sprite&sprite,const Raster&expected){
  Raster expanded(expected.w,expected.h);for(auto&s:sprite.spans){ck(s.x>=0&&s.y>=0&&s.w>0&&s.x+s.w<=expected.w&&s.y<expected.h,"span in native sprite bounds");for(int x=s.x;x<s.x+s.w;++x){auto k=(size_t(s.y)*expected.w+x)*4;expanded.data[k]=s.rgba>>24;expanded.data[k+1]=s.rgba>>16;expanded.data[k+2]=s.rgba>>8;expanded.data[k+3]=s.rgba;}}
  for(size_t i=0;i<expected.data.size();i+=4){ck(expanded.data[i+3]==expected.data[i+3],"span alpha exact");if(expected.data[i+3])for(int k=0;k<3;++k)ck(expanded.data[i+k]==expected.data[i+k],"span native color exact");}
 };
 Visual83 visual;ship::GroundPose ground{};for(size_t i=0;i<ground.deck.size();++i)ground.deck[i]={-38-58*i/12.,-24+24*i/12.};ship::CabinPose cabin;visual.shipImage(ground,cabin,1,true);
 ship::CabinCompositor independent;auto expected=ship::render(ground,false,320,320,140,128,1,true,&independent.get(cabin),1);spriteCheck(visual.vessel,expected);
 auto revision=visual.vessel.revisions;visual.shipImage(ground,cabin,1,true);ck(visual.vessel.revisions==revision,"same ship pose reuses raster/spans");
 cabin.hatch=0;cabin.pilot=1;cabin.lights=true;visual.shipImage(ground,cabin,0,false);startup::Canvas canvas(320,320);canvas.image(independent.get(cabin),14,9);spriteCheck(visual.vessel,canvas.r);ck(visual.vessel.revisions>revision,"cabin change invalidates presentation cache");
 eva::Pose pose;pose.direction=-1;pose.walk=.7;pose.phase=1.2;visual.evaImage(pose);spriteCheck(visual.actor,eva::model(pose));revision=visual.actor.revisions;visual.evaImage(pose);ck(visual.actor.revisions==revision,"EVA cache stable at same pose");
}
static std::vector<uint8_t>pixels83(Host82&h){h.draw();glFinish();ck(glGetError()==GL_NO_ERROR,"visual83 GL1.4 no errors");int w=0,he=0;SDL_GL_GetDrawableSize(win82,&w,&he);std::vector<uint8_t>p(size_t(w)*he*4);glReadPixels(0,0,w,he,GL_RGBA,GL_UNSIGNED_BYTE,p.data());return p;}
int main(int argc,char**argv){int result=0;SDL_GLContext gl=nullptr;try{
 cpu83();if(argc>1&&std::string(argv[1])=="--cpu"){std::cout<<"JOURNEY83_CPU_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;}
 ck(journey82_regression_main(argc,argv)==0,"entire082 SDL integration regression PASS");win82=nullptr;
 auto evidence=fs::path(argc>1?argv[1]:"qa/visual83-evidence");auto root=fs::path("qa/visual83-temp-"+std::to_string(getpid()));fs::create_directories(root);
 ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"SDL83 initialized");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
 win82=SDL_CreateWindow("Voyager083 visual QA",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"visual83 window");gl=SDL_GL_CreateContext(win82);ck(gl,"visual83 GL1.4 context");
 for(int version=24;version<=29;++version){auto dir=root/std::to_string(version);fs::create_directory(dir);Host82 host(win82,Scene82::create(dir.string(),doorstep(native(version))));host.pump();focus82(host,true);neutral82(host);
  auto before=bytes82(host);auto token=host.scene().controller().view();auto pixels=pixels83(host);auto again=pixels83(host);ck(pixels==again,"same owner repeated draw is pixel-stable");ck(bytes82(host)==before&&host.scene().controller().view().dirty==token.dirty,"render/caches do not tick or dirty the owner");
  auto guide=Visual83::guidance(host.scene().controller().journey(),host.scene().panel());ck(guide.find("embarcar")!=std::string::npos,"nearby free EVA contextual boarding guidance");
  for(auto size:std::vector<std::pair<int,int>>{{320,180},{1024,768},{1280,540},{960,540}}){SDL_SetWindowSize(win82,size.first,size.second);host.pump();neutral82(host);auto image=pixels83(host);ck(bytes82(host)==before,"resizing/drawing preserves exact record");if(size.first==1024){int w=0,he=0;SDL_GL_GetDrawableSize(win82,&w,&he);ck(image[0]==5&&image[1]==8&&image[2]==13,"letterbox stays clear of world/UI drawing");}}
  if(version==25)draw82(host,evidence/"presentation83.bmp");
  focus82(host,false);auto panel=host.scene().panel();ck(Visual83::guidance(host.scene().controller().journey(),panel).find("Sin foco")!=std::string::npos,"focus safety guidance");panel.state.blocked=true;ck(Visual83::guidance(host.scene().controller().journey(),panel).find("Disco bloqueado")!=std::string::npos,"blocked storage guidance overrides gameplay");panel.confirming=true;ck(Visual83::guidance(host.scene().controller().journey(),panel).find("Recuperacion")!=std::string::npos,"destructive confirmation guidance priority");
 }
 fs::remove_all(root);std::cout<<"JOURNEY83_SDL_GL_PASS checks="<<checks<<" nativeVersions=6 resizeCases=24 REUSED_NATIVE_ART=1 OWNER_NO_MUTATION=1 PHYSICAL_DEVICES_NOT_TESTED=1 pointerBits="<<sizeof(void*)*8<<'\n';
 }catch(const std::exception&e){std::cerr<<"JOURNEY83_FAIL "<<e.what()<<'\n';result=1;}
 if(gl)SDL_GL_DeleteContext(gl);if(win82)SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();return result;
}
