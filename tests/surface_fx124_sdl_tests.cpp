#define VY120_NO_MAIN
#include "local120_tests.cpp"
#include "journey88_sdl_support.hpp"
static std::vector<uint8_t>read123(){glFinish();ck(glGetError()==GL_NO_ERROR,"123 GL0");int w,h;SDL_GL_GetDrawableSize(win82,&w,&h);std::vector<uint8_t>v(size_t(w)*h*4);glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,v.data());return v;}
static std::vector<uint8_t>pixels123(Host82&h){h.draw();return read123();}
static void clear123(){glViewport(0,0,960,540);glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,960,540,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();glDisable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_SCISSOR_TEST);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glClearColor(17/255.f,29/255.f,43/255.f,1);glClear(GL_COLOR_BUFFER_BIT);}

using GL124=expedition::JourneySurfaceFXGL;
static void direct124(){
 World w;w.seed=124;w.cols=w.rows=64;w.tiles.assign(4096,0);w.original=w.tiles;w.surface.assign(64,320);water::Flow lava(w);lava.lava=true;lava.put(10*w.cols+1,8);lava.put(27*w.cols+42,12);lava.put(1*w.cols+63,16);auto layout=expedition::JourneyPanel::Layout::fit(960,540,0);std::array<GLuint,2>ids{};
 {GL124 fx;clear123();fx.draw(lava,0,0,720,0,false,layout,960,540,960,540);auto first=read123();auto st=fx.stats();ids=st.textures;ck(st.uploads==2&&st.tiles>0&&!st.halos,"124 native atlas lazy uploads both POT textures once");
  auto atlas=lava::atlas();int frame=wrapi(int(std::floor(720*1.6)),4)*36;
  for(int y=0;y<8;++y)for(int x=0;x<16;++x){int sy=y<4?frame+32+y:frame+8+y;size_t src=(size_t(sy)*128+16+x)*4,dst=(size_t(539-(168+y))*960+16+x)*4;ck(first[dst]==atlas.data[src]&&first[dst+1]==atlas.data[src+1]&&first[dst+2]==atlas.data[src+2],"124 actual nearest GL atlas texel equals native lip/body raster");}
  clear123();fx.draw(lava,0,0,720,0,false,layout,960,540,960,540);ck(read123()==first&&fx.stats().uploads==2,"124 redraw exact GL pixels without reupload");
  clear123();fx.draw(lava,0,0,720,0,true,layout,960,540,960,540);auto halo=read123();ck(fx.stats().halos>0,"124 native night halo actually emitted");
  size_t changed=0,outside=0;for(int y=0;y<540;++y)for(int x=0;x<960;++x){size_t k=(size_t(539-y)*960+x)*4;bool same=halo[k]==17&&halo[k+1]==29&&halo[k+2]==43;if(x<674&&y<445)changed+=!same;else outside+=!same;}ck(changed>50&&!outside,"124 halo clipped strictly to world excluding panel/status bars");
  auto halos=fx.stats().halos;clear123();fx.draw(lava,0,0,0,0,true,layout,960,540,960,540);fx.draw(lava,0,0,720,1,true,layout,960,540,960,540);read123();ck(fx.stats().halos==halos,"124 day and space do not emit halo");
  clear123();fx.draw(lava,0,0,720.75,0,false,layout,960,540,960,540);ck(read123()!=first&&fx.stats().uploads==2,"124 owner clock changes lava frame without rebuilding atlas");
  lava.put(10*w.cols+1,0);clear123();fx.draw(lava,0,0,720,0,false,layout,960,540,960,540);auto edited=read123();size_t k=(size_t(539-170)*960+20)*4;ck(edited[k]==17&&edited[k+1]==29&&edited[k+2]==43,"124 current removed liquid disappears on redraw, no flow-pointer cache");
  GLint src=0,dst=0;glGetIntegerv(GL_BLEND_SRC,&src);glGetIntegerv(GL_BLEND_DST,&dst);ck(src==GL_SRC_ALPHA&&dst==GL_ONE_MINUS_SRC_ALPHA&&!glIsEnabled(GL_SCISSOR_TEST)&&!glIsEnabled(GL_TEXTURE_2D),"124 GL blend, clip and texture enables restored");
  for(auto size:{std::pair{640,480},std::pair{1200,700}}){auto lay=expedition::JourneyPanel::Layout::fit(size.first,size.second,0);clear123();fx.draw(lava,-1010,0,720,0,true,lay,size.first,size.second,960,540);read123();ck(fx.stats().uploads==2,"124 scaled/letterboxed HiDPI mapping consumes existing atlas");}
 }
 for(auto id:ids)ck(id&&!glIsTexture(id),"124 texture destroyed before context");
}
static void actual124(const fs::path&root){
 ck(fs::create_directory(root),"124 isolated profile");setenv("XDG_DATA_HOME",(root/"data").c_str(),1);setenv("XDG_CONFIG_HOME",(root/"config").c_str(),1);auto state=surface::State::open(Fresh117{}.native());state.clock=720;
 int row=std::clamp(int(state.player.y/16)-3,1,state.world.rows-1),center=wrapi(int(state.player.x/16)+5,state.world.cols);int key=row*state.world.cols+center;
 ck(!state.world.tiles[key],"124 liquid test cell is actual air, no terrain rewrite");state.surfaceWater.put(key,0);state.surfaceLava.put(key,8);state.surfaceLava.lava=true;state.surfaceLava.enabled=true;
 auto j=J88::openInitialSurface(state.save(true,1));fs::create_directory(root/"slot");Repo118 repo((root/"slot").string());repo.save(*j,"");j.reset();expedition::JourneyAudio::Options sound;sound.enabled=false;
 std::string saved;std::array<GLuint,2>ids{};
 {Host82 host(win82,Scene82::resume((root/"slot").string()),sound,mixDefaults,2);auto stable=bytes82(host);auto image=pixels123(host);auto stats=host.surfaceFXStats();ids=stats.textures;
  ck(stats.uploads==2&&stats.tiles>0&&stats.halos>0,"124 actual host consumes same saved liquid, not unused standalone FX");ck(bytes82(host)==stable&&pixels123(host)==image&&host.surfaceFXStats().uploads==2,"124 full host redraw preserves clock, liquids, terrain, receipts and resources byte exact");
  focus82(host,true);neutral82(host);tap82(host,SDL_SCANCODE_F5);neutral82(host);saved=bytes82(host);ck(disk88(root/"slot/journey.vyjourney")==saved,"124 actual F5 persists full current owner");draw82(host,root/"surface124.bmp");ck(bytes82(host)==saved,"124 saved owner not mutated by final full frame");
 }
 for(auto id:ids)ck(id&&!glIsTexture(id),"124 actual host releases fluid atlas before context");
 {Host82 host(win82,Scene82::resume((root/"slot").string()),sound,mixDefaults,2);ck(bytes82(host)==saved,"124 new host resumes full F5 bytes");pixels123(host);ck(bytes82(host)==saved&&host.surfaceFXStats().uploads==2,"124 reloaded liquids rebind native atlas and remain readonly");}
}
int main(int argc,char**argv){SDL_GLContext context=nullptr;try{
 ck(argc>=2,"124 scratch required");fs::path root=fs::absolute(argv[1]);bool smoke=argc>2;ck(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)==0,"124 SDL init");SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);win82=SDL_CreateWindow("Voyager124 surface FX tests",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);ck(win82,"124 window");context=SDL_GL_CreateContext(win82);ck(context,"124 GL14 context");
 if(!smoke)direct124();actual124(root);SDL_GL_DeleteContext(context);context=nullptr;SDL_DestroyWindow(win82);win82=nullptr;SDL_Quit();std::cout<<(smoke?"SURFACE_FX124_SMOKE_PASS":"SURFACE_FX124_SDL_PASS")<<" checks="<<checks<<" GL_ERRORS=0 LOAD_F5_RELOAD=1\n";return 0;
 }catch(const std::exception&e){std::cerr<<"SURFACE_FX124_SDL_FAIL "<<e.what()<<'\n';if(context)SDL_GL_DeleteContext(context);if(win82)SDL_DestroyWindow(win82);SDL_Quit();return 1;}}
