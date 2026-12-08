#define main voyager_application_entry
#include "../src/main.cpp"
#undef main
int main(){try{
 auto root=std::filesystem::temp_directory_path()/("voyager-console59-"+std::to_string(getpid()));std::filesystem::create_directories(root);setenv("XDG_DATA_HOME",root.c_str(),1);setenv("XDG_CONFIG_HOME",root.c_str(),1);
 SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER))throw std::runtime_error(SDL_GetError());
 SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,1);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,4);
 auto win=SDL_CreateWindow("Catalogue console integration059",0,0,960,540,SDL_WINDOW_OPENGL|SDL_WINDOW_HIDDEN);auto gl=SDL_GL_CreateContext(win);if(!gl)throw std::runtime_error(SDL_GetError());
 long checks=0;int frames=0;auto ck=[&](bool b,const char*s){++checks;if(!b)throw std::runtime_error(s);};
 {
 App a;a.win=win;a.ink.init("assets");a.front.init("assets",true);a.config.seed=4;a.newGame();a.front.nav.page=startup::Page::Game;a.front.nav.visible=true;a.blockGameInput=false;
 auto key=[&](SDL_Keycode k,bool repeat=false){SDL_Event e{};e.type=SDL_KEYDOWN;e.key.keysym.sym=k;e.key.repeat=repeat;a.event(e);};
 auto window=[&](Uint8 what){SDL_Event e{};e.type=SDL_WINDOWEVENT;e.window.event=what;a.event(e);};
 auto click=[&](double x,double y,Uint32 id=0){int ww,wh,dw,dh;SDL_GetWindowSize(win,&ww,&wh);SDL_GL_GetDrawableSize(win,&dw,&dh);SDL_Event e{};e.type=SDL_MOUSEBUTTONDOWN;e.button.button=SDL_BUTTON_LEFT;e.button.windowID=id;e.button.x=jr((a.ink.viewX+x*a.ink.viewW/W)*ww/dw);e.button.y=jr((a.ink.viewY+y*a.ink.viewH/H)*wh/dh);a.event(e);};
 auto raw=[&](){auto m=a.snapshot();m.timestamp=1800000000000ll;return serializePrototype(a.world,a.player,a.bag,&m);};
 auto frame=[&](){a.render(-1);++frames;ck(glGetError()==GL_NO_ERROR,"GL1.4 console frame");};
 auto before=raw();auto identity=a.activeIdentity;auto worldWidth=a.world.cols;auto pos=a.player.x;
 key(SDLK_m,true);ck(!a.catalogConsole.open,"opening key repeat cannot open");
 key(SDLK_m);ck(a.catalogConsole.open&&a.catalogConsole.seed==4,"actual keyboard event opens catalogue");ck(a.blockGameInput,"opening fences gameplay");
 for(int i=0;i<90;++i){a.step(1./60,false,false);}
 ck(raw()==before,"modal steps cannot advance or alter complete save");
 auto ix=a.catalogConsole.selected;key(SDLK_DOWN);ck(a.catalogConsole.selected==(ix+1)%a.catalogConsole.ids.size(),"keyboard navigates");
 key(SDLK_i);key(SDLK_k);key(SDLK_F5);key(SDLK_v);key(SDLK_r);ck(!a.packUI.open&&!a.bookUI.open&&!a.settings&&!a.help,"no fallthrough to other UI/actions");ck(raw()==before,"blocked actions cannot alter save");
 ck(!std::filesystem::exists(root/"voyager-native/slot1.vyn"),"no quicksave from console");
 frame();a.ink.capture(win,"qa/catalog-console59-map.bmp");
 size_t yard=0;for(size_t i=0;i<a.catalogConsole.ids.size();++i)if(a.catalogConsole.ids[i]=="S0")yard=i;
 a.catalogConsole.select(yard);key(SDLK_TAB);ck(a.catalogConsole.plan&&a.catalogConsole.station,"yard plan displayed");auto room=a.catalogConsole.room;key(SDLK_PAGEDOWN);ck(a.catalogConsole.room==(room+1)%a.catalogConsole.station->nodes.size(),"real room navigation");
 frame();a.ink.capture(win,"qa/catalog-console59-plan.bmp");
 auto expectedDoor=a.catalogConsole.station->nodes[a.catalogConsole.room].doors[0].to;for(auto c:a.catalogConsole.controls())if(c.command==1000){click(c.box.x+4,c.box.y+4);break;}ck(a.catalogConsole.station->nodes[a.catalogConsole.room].id==expectedDoor,"click follows real plan door without walking player");
 for(size_t i=0;i<a.catalogConsole.ids.size();++i){a.catalogConsole.select(i);key(SDLK_TAB);if(a.catalogConsole.station){ck(a.catalogConsole.station->fortress==(a.catalogConsole.body()!=nullptr),"yard/fortress correct kind");frame();}}
 ck(a.world.cols==worldWidth&&a.player.x==pos&&a.activeIdentity.terrain==identity.terrain&&raw()==before,"selection/plans never install a destination");
 key(SDLK_ESCAPE);ck(!a.catalogConsole.open&&a.blockGameInput,"close consumes escape without pausing");ck(!a.paused,"no pause fallthrough");a.stepGame(1./60,false,false);ck(!a.blockGameInput,"neutral release clears world fence");
 a.ink.begin(win);auto h=survey::Console::hud();click(h.x+5,h.y+5,SDL_GetWindowID(win)+123);ck(!a.catalogConsole.open,"foreign window click cannot open");click(h.x+5,h.y+5);ck(a.catalogConsole.open,"HUD mouse opens");
 auto commands=a.catalogConsole.controls();for(auto c:commands)if(c.command==100){click(c.box.x+4,c.box.y+4);break;}ck(a.catalogConsole.selected==0,"displayed list row mouse selection");
 auto first=a.catalogConsole.selected;SDL_Event wheel{};wheel.type=SDL_MOUSEWHEEL;wheel.wheel.y=-1;a.event(wheel);ck(a.catalogConsole.selected==(first+1)%a.catalogConsole.ids.size(),"mouse wheel navigates");
 SDL_SetWindowSize(win,1100,700);a.ink.begin(win);frame();commands=a.catalogConsole.controls();for(auto c:commands)if(c.command==0){click(c.box.x+5,c.box.y+5);break;}ck(!a.catalogConsole.open,"resized letterboxed click closes same displayed control");a.stepGame(1./60,false,false);
 a.paused=true;key(SDLK_m);ck(!a.catalogConsole.open,"no open while paused");a.paused=false;a.packUI.show();key(SDLK_m);ck(!a.catalogConsole.open&&a.packUI.open,"no open over backpack");a.packUI.close();a.blockGameInput=false;
 key(SDLK_m);window(SDL_WINDOWEVENT_FOCUS_LOST);ck(!a.front.nav.visible&&a.catalogConsole.open,"focus loss reaches frontend");ix=a.catalogConsole.selected;key(SDLK_DOWN);ck(a.catalogConsole.selected==ix,"background cannot navigate");window(SDL_WINDOWEVENT_FOCUS_GAINED);ck(a.front.nav.visible,"focus regain reaches frontend");key(SDLK_ESCAPE);a.stepGame(1./60,false,false);
 // Actual sampled SDL virtual controller, no direct model command as input substitute.
 auto pump=[&](){SDL_PumpEvents();SDL_Event e{};while(SDL_PollEvent(&e))a.event(e);SDL_GameControllerUpdate();};
 auto step=[&](int n=1){for(int i=0;i<n;++i){pump();a.step(1./60,false,false);}};
 int vi=SDL_JoystickAttachVirtual(SDL_JOYSTICK_TYPE_GAMECONTROLLER,6,SDL_CONTROLLER_BUTTON_MAX,0);ck(vi>=0,"virtual controller attach");auto joy=SDL_JoystickOpen(vi);ck(joy,"virtual joystick open");SDL_JoystickSetVirtualAxis(joy,4,-32768);SDL_JoystickSetVirtualAxis(joy,5,-32768);step(3);
 auto button=[&](SDL_GameControllerButton b,bool down){ck(SDL_JoystickSetVirtualButton(joy,b,down)==0,"sampled virtual button");step();};auto tap=[&](SDL_GameControllerButton b){button(b,true);button(b,false);};
 before=raw();button(SDL_CONTROLLER_BUTTON_Y,true);ck(a.catalogConsole.open,"sampled Y opens catalogue");step(30);ck(a.catalogConsole.open,"held opening Y cannot close modal");button(SDL_CONTROLLER_BUTTON_Y,false);
 ix=a.catalogConsole.selected;tap(SDL_CONTROLLER_BUTTON_DPAD_RIGHT);ck(a.catalogConsole.selected==(ix+1)%a.catalogConsole.ids.size(),"sampled Dpad navigation");a.catalogConsole.select(yard);tap(SDL_CONTROLLER_BUTTON_A);ck(a.catalogConsole.plan,"sampled A opens plan");room=a.catalogConsole.room;tap(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);ck(a.catalogConsole.room==(room+1)%a.catalogConsole.station->nodes.size(),"sampled shoulder room selection");
 ck(SDL_JoystickSetVirtualAxis(joy,5,32767)==0,"held trigger");step(5);tap(SDL_CONTROLLER_BUTTON_B);step(3);ck(!a.catalogConsole.open&&!a.drillRun.firing&&!a.controls.sample.buttons[7],"closing fences held trigger");SDL_JoystickSetVirtualAxis(joy,5,-32768);step(2);
 tap(SDL_CONTROLLER_BUTTON_Y);ck(a.catalogConsole.open,"can reopen after release");before=raw();ck(SDL_JoystickDetachVirtual(vi)==0,"virtual disconnect");step(3);ck(!a.catalogConsole.open&&a.paused,"disconnect closes reference and pauses");ck(raw()==before,"disconnect preserves save");SDL_JoystickClose(joy);
 a.paused=false;a.blockGameInput=false;key(SDLK_m);auto record=parsePrototype(raw());a.restoreRecord(record);ck(!a.catalogConsole.open&&!a.catalogConsole.system,"load clears transient console");ck(a.world.cols==worldWidth,"loaded terrain unchanged");a.front.nav.visible=true;a.blockGameInput=false;key(SDLK_m);ck(a.catalogConsole.open,"console usable after real load");
 a.config.seed=7;a.newGame();ck(!a.catalogConsole.open&&!a.catalogConsole.system,"new world invalidates reference");a.front.nav.page=startup::Page::Game;a.front.nav.visible=true;a.blockGameInput=false;key(SDLK_m);ck(a.catalogConsole.seed==7,"new seed actually rebound");a.front.nav.opening.language="en";frame();
 // Destruction still uses production ownership paths.
 a.front.destroy(a.ink);a.art.destroy(a.ink);a.floraTool.destroy();a.lightArt.destroy(a.ink);a.reliefArt.destroy(a.ink);
 }
 SDL_GL_DeleteContext(gl);SDL_DestroyWindow(win);SDL_Quit();std::filesystem::remove_all(root);
 std::cout<<"CONSOLE59_APP_PASS checks="<<checks<<" frames="<<frames<<" GL_ERRORS=0 PC_MOUSE_PAD=1 SAVE24_UNCHANGED=1 NO_TRAVEL=1\n";
}catch(const std::exception&e){std::cerr<<"CONSOLE59_APP_FAIL "<<e.what()<<'\n';return 1;}}
