#pragma once
#include "journey_environment.hpp"
#include "lighting_renderer.hpp"
namespace vy::expedition {
//123 Adapter for the EXISTING native ray-clipped/premultiplied masks. No shaders/FBO.
// Must die before the host's GL context, just like JourneyTerrainGL.
class JourneyLightingGL {
 lighting::Renderer art_;
 struct Painter {
  GLuint boundTexture=0;int mode=-1;
  struct Color {float r,g,b,a;};
  void end(){}
  void rect(double x,double y,double w,double h,Color c){glDisable(GL_TEXTURE_2D);glColor4f(c.r,c.g,c.b,c.a);glBegin(GL_QUADS);glVertex2d(x,y);glVertex2d(x+w,y);glVertex2d(x+w,y+h);glVertex2d(x,y+h);glEnd();}
 };
 public:
 JourneyLightingGL()=default;JourneyLightingGL(const JourneyLightingGL&)=delete;JourneyLightingGL&operator=(const JourneyLightingGL&)=delete;
 ~JourneyLightingGL(){Painter p;art_.destroy(p);}
 struct Stats {uint64_t uploads,rebuilds,draws;std::array<GLuint,3>textures;};
 Stats stats()const{return {art_.uploads,art_.rebuilds,art_.draws,{art_.textures[0].id,art_.textures[1].id,art_.textures[2].id}};}
 static bool groundLamps(const ship::Flight&s,double clock){return s.altitude<.05&&s.gear>.99&&lighting::nightSurface(JourneyEnvironment::hour(clock));}
 template<class Rect>static void fixtures(const ship::Flight&s,double clock,const JourneyVisual::Camera&camera,Rect rect){
  if(!groundLamps(s,clock))return;
  const auto at=camera.point(s.x,s.y);if(at.first< -240||at.first>914)return;
  for(int d:{-1,1})lighting::fixture(lighting::lampMount(s.x,s.y,d,1,s.compression,s.tilt,s.engine(),s.clock),true,[&](double x,double y,double w,double h,const char*c,double a){rect(x+at.first-s.x,y-camera.y,w,h,JourneyEnvironment::rgba(startup::rgb(c),a));});
 }
 void draw(const World&w,const std::vector<float>&crust,const ship::Passenger&e,const eva::Pose&pose,const ship::Flight&s,double clock,bool lamp,const JourneyVisual::Camera&camera,const JourneyPanel::Layout&layout,int width,int height,int drawableW,int drawableH){
  const double hour=JourneyEnvironment::hour(clock);const auto area=lighting::area(w,crust,e,s.free(),hour);
  bool helmet=lamp&&s.visibleEVA()&&area!=lighting::Area::None;
  auto ep=camera.point(e.x,e.y);helmet=helmet&&ep.first>=-lighting::REACH&&ep.first<=674+lighting::REACH&&ep.second>=-lighting::REACH&&ep.second<=445+lighting::REACH;
  const auto at=camera.point(s.x,s.y);bool floods=groundLamps(s,clock)&&at.first>=-240&&at.first<=914;
  if(!helmet&&!floods)return;
  // Raw GL light triangles are not passed through Host::rect, so enforce WORLD clipping here.
  glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_TEXTURE_BIT|GL_CURRENT_BIT|GL_SCISSOR_BIT);
  glMatrixMode(GL_MODELVIEW);glPushMatrix();
  struct Restore {~Restore(){glMatrixMode(GL_MODELVIEW);glPopMatrix();glPopAttrib();}}restore;
  double sx=double(drawableW)/width,sy=double(drawableH)/height;
  int l=int(std::ceil(layout.offsetX*sx)),r=int(std::floor((layout.offsetX+674*layout.scale)*sx));
  int t=int(std::ceil(layout.offsetY*sy)),b=int(std::floor((layout.offsetY+445*layout.scale)*sy));
  glEnable(GL_SCISSOR_TEST);glScissor(l,drawableH-b,std::max(0,r-l),std::max(0,b-t));
  glTranslated(layout.offsetX,layout.offsetY,0);glScaled(layout.scale,layout.scale,1);glEnable(GL_BLEND);
  Painter p;
  if(floods)for(int d:{-1,1})art_.wash(p,w,lighting::lampMount(s.x,s.y,d,1,s.compression,s.tilt,s.engine(),s.clock),1,at.first-s.x,-camera.y);
  if(helmet)art_.helmet(p,w,eva::lens(pose,e.x,e.y),{e.x,e.y-3},e.facing,ep.first-e.x,-camera.y);
 }
};
} // namespace vy::expedition
