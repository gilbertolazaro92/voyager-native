#define main voyager_ui205_wrapped
#include "../src/main.cpp"
#undef main
#include <fstream>
namespace fs=std::filesystem;
static int checks205=0;
static std::string config205(const Config&c){std::ostringstream o;o<<c.seed<<"/"<<c.planetType<<"/"<<c.planetExtra<<"/"<<c.catalogStart<<c.catalogIolite<<c.catalogWatch<<c.catalogProbe<<"/"<<c.catalogBody<<"/"<<c.quality<<"/"<<c.fps<<"/"<<c.zoom<<"/"<<c.resolution;for(auto v:c.levels)o<<"/"<<v;return o.str();}

static void ck205(bool ok,const char*s){++checks205;if(!ok)throw std::runtime_error(s);}
static void key205(App&a,SDL_Keycode key){SDL_Event e{};e.type=SDL_KEYDOWN;e.key.windowID=SDL_GetWindowID(a.win);e.key.keysym.sym=key;a.event(e);e.type=SDL_KEYUP;a.event(e);}
static void header205(startup::Frontend&f,const std::string&oracle){
 auto actual=f.title();startup::Canvas expected(480,270);f.pack.draw(expected,"titleSky");auto l=startup::StartupConsole::fit(480,270,f.nav.page==startup::Page::Play?6:7);
 startup::uiText(expected,oracle,l.m+8,22,"#d6d6bc");
 int changed=0;startup::Canvas empty(480,270);f.pack.draw(empty,"titleSky");
 for(int y=22;y<30;++y)for(int x=l.m+8;x<l.m+8+int(oracle.size())*6;++x)for(int k=0;k<4;++k){auto i=(size_t(y)*480+x)*4+k;ck205(actual.r.data[i]==expected.r.data[i],"205 actual title uses exact independent original motto glyphs/position");changed+=actual.r.data[i]!=empty.r.data[i];}
 ck205(changed>40,"205 glyph comparison is nonempty");ck205(startup::StartupConsole::width(oracle)+8<l.left,"205 bilingual motto fits left of menu");
}
int main(int argc,char**argv){SDL_GLContext gl=nullptr;SDL_Window*win=nullptr;try{
 ck205(argc==3,"205 evidence and original text table args");auto root=fs::absolute(argv[1]);fs::create_directories(root);std::ifstream in(argv[2]);std::string es,en;std::getline(in,es);std::getline(in,en);ck205(es=="Descubre el universo"&&en=="Discover the universe","205 independent original texts loaded");
 ck205(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_GAMECONTROLLER)==0,"205 actual SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win=SDL_CreateWindow("Voyager205 title",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck205(win,"205 actual window");gl=SDL_GL_CreateContext(win);ck205(gl,"205 actual GL14");
 {App a;a.win=win;a.ink.init("assets");a.front.init("assets",false);a.front.nav.visible=true;
 auto configBefore=config205(a.config);
 for(bool spanish:{true,false}){a.front.nav.opening.language=spanish?"es":"en";const auto&text=spanish?es:en;
  for(auto p:{startup::Page::Title,startup::Page::Play})for(bool reduced:{false,true}){a.front.change(p);a.front.presentation.reducedTitle=reduced;header205(a.front,text);auto direct=a.front.title(true);ck205(direct.r.w==480&&direct.r.h==270,"205 frozen title uses same logical geometry");}
  a.front.change(startup::Page::Film);a.front.nav.time=0;auto canvas=a.front.render();ck205(a.front.cachedFilmMenu.r.data==a.front.title(true).r.data,"205 intro background cache invalidates on language and uses current motto");
  a.front.change(startup::Page::Title);for(auto wh:{std::pair{480,272},std::pair{800,450},std::pair{960,540}}){SDL_SetWindowSize(win,wh.first,wh.second);a.render(-1);a.ink.present(win);glFinish();ck205(glGetError()==GL_NO_ERROR,"205 title real GL supported resolutions");a.ink.capture(win,(root/((spanish?"es-":"en-")+std::to_string(wh.first)+".bmp")).string());}
  key205(a,SDLK_RETURN);ck205(a.front.nav.page==startup::Page::Play,"205 Enter title still opens PLAY");key205(a,SDLK_ESCAPE);ck205(a.front.nav.page==startup::Page::Title,"205 Escape PLAY still returns to title");
  a.front.settingsUI.page=startup::SettingsPage::Graphics;a.front.settingsUI.focus=6;auto cfg=a.config;cfg.quality=5;auto before=config205(cfg);auto settings=a.front.settingsUI.render(cfg,false,spanish);ck205(before==config205(cfg),"205 settings draw is read-only");ck205(settings.r.w==480,"205 original preset screen renders");a.front.drawCanvas(a.ink,settings);a.ink.present(win);glFinish();ck205(glGetError()==GL_NO_ERROR,"205 actual graphics settings GL0");a.ink.capture(win,(root/(spanish?"graphics-es.bmp":"graphics-en.bmp")).string());
 }
 ck205(config205(a.config)==configBefore,"205 rendering/navigation never changes config");ck205(std::string(qualities[5].id)=="supremo"&&std::string(qualityLabel(5))=="original","205 preset display changes without changing stable ID");
 expedition::Pause202 pause;pause.page=expedition::Pause202::Page::Graphics;Config cfg;cfg.quality=5;auto before=config205(cfg);ck205(pause.rows(cfg,false,true)[0].label=="Calidad: original","205 journey pause exposes same Original preset");ck205(config205(cfg)==before,"205 pause label is read-only");
 a.front.destroy(a.ink);if(a.gameInitialized)a.art.destroy(a.ink);a.floraTool.destroy();a.reliefArt.destroy(a.ink);a.lightArt.destroy(a.ink);a.ink.destroyFrame();glDeleteTextures(1,&a.ink.tex);
 }
 SDL_GL_DeleteContext(gl);gl=nullptr;SDL_DestroyWindow(win);win=nullptr;SDL_Quit();std::cout<<"UI205_TITLE_APP_PASS checks="<<checks205<<" GL_ERRORS=0\n";return 0;
 }catch(const std::exception&e){std::cerr<<"UI205_TITLE_APP_FAIL "<<e.what()<<'\n';if(gl)SDL_GL_DeleteContext(gl);if(win)SDL_DestroyWindow(win);SDL_Quit();return 1;}}
