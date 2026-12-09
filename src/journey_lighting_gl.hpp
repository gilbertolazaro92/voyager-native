#pragma once
#include "journey_work_rig.hpp"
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
 static bool groundLamps(const ship::Flight&s,double clock,double daylight=1){return JourneySolarLight::workTarget(daylight,s,JourneyEnvironment::hour(clock),{});}
 template<class Rect>static void fixtures(const ship::Flight&s,double clock,const JourneyVisual::Camera&camera,Rect rect,double daylight=1,double travel=-1){
  bool on=groundLamps(s,clock,daylight);if(travel<0)travel=on?1:0;
  if(!JourneySolarLight::outsideHull(s,{})||travel<=0)return;
  bool lit=JourneyWorkRig::amount(on,travel)>.1;
  const auto at=camera.point(s.x,s.y);if(at.first< -240||at.first>914)return;
  for(int d:{-1,1})lighting::fixture(lighting::lampMount(s.x,s.y,d,travel,s.compression,s.tilt,s.engine(),s.clock),lit,[&](double x,double y,double w,double h,const char*c,double a){rect(x+at.first-s.x,y-camera.y,w,h,JourneyEnvironment::rgba(startup::rgb(c),a));});
 }
 static void solar(double factor,double clock,double space,const JourneyPanel::Layout&layout,int width,int height,int drawableW,int drawableH){
  auto e=JourneySolarLight::exposure(factor,JourneyEnvironment::hour(clock),space);if(e.mode==JourneySolarLight::Exposure::Mode::None)return;
  glPushAttrib(GL_ENABLE_BIT|GL_COLOR_BUFFER_BIT|GL_TEXTURE_BIT|GL_CURRENT_BIT|GL_SCISSOR_BIT);
  glMatrixMode(GL_MODELVIEW);glPushMatrix();
  double sx=double(drawableW)/width,sy=double(drawableH)/height;
  int l=int(std::ceil(layout.offsetX*sx)),r=int(std::floor((layout.offsetX+674*layout.scale)*sx));
  int t=int(std::ceil(layout.offsetY*sy)),b=int(std::floor((layout.offsetY+445*layout.scale)*sy));
  glEnable(GL_SCISSOR_TEST);glScissor(l,drawableH-b,std::max(0,r-l),std::max(0,b-t));
  glDisable(GL_TEXTURE_2D);glEnable(GL_BLEND);glTranslated(layout.offsetX,layout.offsetY,0);glScaled(layout.scale,layout.scale,1);
  double red=e.color.r/255.,green=e.color.g/255.,blue=e.color.b/255.;
  if(e.mode==JourneySolarLight::Exposure::Mode::Screen){glBlendFunc(GL_ONE,GL_ONE_MINUS_SRC_COLOR);glColor4d(red*e.alpha,green*e.alpha,blue*e.alpha,1);}
  else{glBlendFunc(GL_DST_COLOR,GL_ZERO);glColor4d(1-e.alpha+red*e.alpha,1-e.alpha+green*e.alpha,1-e.alpha+blue*e.alpha,1);}
  glBegin(GL_QUADS);glVertex2d(0,0);glVertex2d(674,0);glVertex2d(674,445);glVertex2d(0,445);glEnd();
  glPopMatrix();glPopAttrib();
 }
 void draw(const World&w,const std::vector<float>&crust,const ship::Passenger&e,const eva::Pose&pose,const ship::Flight&s,double clock,bool lamp,const JourneyVisual::Camera&camera,const JourneyPanel::Layout&layout,int width,int height,int drawableW,int drawableH,double daylight=1,double travel=-1){
  const double hour=JourneyEnvironment::hour(clock);const auto area=JourneySolarLight::area(w,crust,e,s,hour,daylight,{});
  bool helmet=lamp&&s.visibleEVA()&&area!=JourneySolarLight::Area::None;
  auto ep=camera.point(e.x,e.y);helmet=helmet&&ep.first>=-lighting::REACH&&ep.first<=674+lighting::REACH&&ep.second>=-lighting::REACH&&ep.second<=445+lighting::REACH;
  const bool on=groundLamps(s,clock,daylight);if(travel<0)travel=on?1:0;
  const double amount=JourneyWorkRig::amount(on,travel);
  const auto at=camera.point(s.x,s.y);bool floods=JourneySolarLight::outsideHull(s,{})&&amount>0&&at.first>=-240&&at.first<=914;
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
  if(floods)for(int d:{-1,1})art_.wash(p,w,lighting::lampMount(s.x,s.y,d,travel,s.compression,s.tilt,s.engine(),s.clock),amount,at.first-s.x,-camera.y);
  if(helmet)art_.helmet(p,w,eva::lens(pose,e.x,e.y),{e.x,e.y-3},e.facing,ep.first-e.x,-camera.y);
 }
};
} // namespace vy::expedition
