#include "../src/journey_text.hpp"
#include <array>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <limits>
using vy::expedition::JourneyText;
using Span=std::array<double,4>;
int checks=0;
void ck(bool b,const char*m){++checks;if(!b)throw std::runtime_error(m);}
std::vector<Span>draw(const JourneyText&t,const std::vector<uint32_t>&s,double x=20,double y=20,JourneyText::Clip clip={0,0,960,540}){std::vector<Span>out;t.draw(s,x,y,clip,[&](double a,double b,double c,double d){out.push_back({a,b,c,d});});return out;}
int main(){try{
 for(int ww:{320,480,640,641,800,960,1024,1366,1920})for(int wh:{180,272,360,480,540,600,768})for(int dpi:{1,2}){
  double scale=std::min(ww/960.,wh/540.),ox=(ww-960*scale)/2,oy=(wh-540*scale)/2;
  JourneyText t(scale,ox,oy,ww,wh,ww*dpi,wh*dpi);ck(t.valid(),"valid presentation metrics");ck(t.compact()==(scale*dpi<1.-1e-9),"physical DPI selects correct font");ck(t.advance()>=6.-1e-8,"advance cannot contract");
  std::vector<uint32_t>chars;for(auto c:std::string("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .,:;-/+!?()"))chars.push_back(c);for(auto c:{0xc1u,0xc9u,0xcdu,0xd3u,0xdau,0xdcu,0xd1u})chars.push_back(c);
  auto spans=draw(t,chars);ck(!spans.empty(),"all sizes paint text");
  for(auto v:spans){ck(v[0]>=0&&v[1]>=0&&v[0]+v[2]<=960+1e-7&&v[1]+v[3]<=540+1e-7,"logical clip enforced");if(t.compact()){
    for(auto a:{t.ox+v[0]*t.sx,t.oy+v[1]*t.sy,v[2]*t.sx,v[3]*t.sy})ck(std::abs(a-std::round(a))<1e-7,"compact physical edges and extents integral");ck(v[2]*t.sx>=1-1e-7&&v[3]*t.sy>=1-1e-7,"no disappearing subpixel compact strokes");}}
  auto clipped=draw(t,chars,20,20,{20,20,72,18});for(auto v:clipped)ck(v[0]>=20-1e-8&&v[1]>=20-1e-8&&v[0]+v[2]<=92+1e-8&&v[1]+v[3]<=38+1e-8,"never leaks into next action row");
 }
 // Independent exact reference glyph spans at native/larger presentation sizes.
 for(double scale:{1.,1.25,2.})for(const auto&g:vy::startup::uiGlyphs){JourneyText t(scale,0,0,960,540,960,540);auto got=draw(t,{g.ch});std::vector<Span>expected;for(int n=0;n<g.count;++n){auto v=vy::startup::uiSpans[g.offset+n];expected.push_back({20.+v.x,20.+v.y,double(v.w),1});}ck(got==expected,"original5x7 font spans preserved exactly");}
 JourneyText small(2./3,0,0,640,360,640,360);ck(small.compact()&&std::abs(small.advance()-6)<1e-8,"640 has four physical pixel advance");
 ck(std::string(JourneyText::bitmap('A'))=="010101111101101","hand-authored A contract");ck(std::string(JourneyText::bitmap('0'))=="111101101101111","hand-authored zero contract");
 ck(std::string(JourneyText::bitmap('N'))!=JourneyText::bitmap('M')&&std::string(JourneyText::bitmap('W'))!=JourneyText::bitmap('M'),"distinct compact narrow letters");
 for(const auto&g:vy::startup::uiGlyphs){auto bits=JourneyText::bitmap(g.ch);ck(std::strlen(bits)==15,"every fallback/compact glyph has bounded3x5 map");for(int n=0;n<15;++n)ck(bits[n]=='0'||bits[n]=='1',"only bitmap pixels");}
 for(auto c:{0xc1u,0xc9u,0xcdu,0xd3u,0xdau,0xdcu,0xd1u}){auto plain=draw(small,{JourneyText::base(c)});auto accent=draw(small,{c});ck(accent!=plain&&accent.size()>plain.size(),"Spanish diacritic has visible additional strokes");ck(draw(small,{c+32})==accent,"lowercase accented letters retain diacritic");}
 auto truncated=draw(small,{'A','B','C','D','E','F','G','H'},20,20,{20,20,30,18});auto dots=draw(small,{'A','B','.','.','.'},20,20,{20,20,30,18});ck(truncated==dots,"overlong labels visibly end in ellipsis");
 auto nan=std::numeric_limits<double>::quiet_NaN();for(JourneyText bad:{JourneyText(0,0,0,640,360,640,360),JourneyText(nan,0,0,640,360,640,360),JourneyText(1,0,0,0,360,640,360),JourneyText(1,0,0,640,360,0,360)})ck(draw(bad,{'A'}).empty()&&!bad.valid(),"invalid/minimized drawable paints nothing");
 ck(draw(small,{'A'},nan,0).empty()&&draw(small,{'A'},0,nan).empty(),"nonfinite placement rejected");ck(draw(small,{'A'},20,20,{0,0,-1,18}).empty(),"negative clip paints nothing");ck(draw(small,{' '}).empty(),"space remains blank");
 std::cout<<"TEXT170_CPU_CASES_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<'\n';return 0;
 }catch(const std::exception&e){std::cerr<<"TEXT170_CPU_FAIL "<<e.what()<<'\n';return 1;}}
