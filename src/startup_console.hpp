#pragma once
#include "slots_ui.hpp"
#include "journey_ink.hpp"
#include <sstream>
namespace vy::startup {
// 1.7.50 consoleLayout and actionKey. Native actions retain their existing order.
// No world, save repository, input or preference ownership in this compositor.
struct StartupConsole {
 using Ink=expedition::JourneyInk;
 int m=0,foot=0,head=0,left=0;Box cab{};std::vector<Box>rows;
 static StartupConsole fit(int w,int h,int n){
  StartupConsole f;if(n<1||n>16||w<320||h<170)return f;
  f.m=h<196?4:std::min(16,std::max(7,jr(w*.023)));f.foot=h<196?12:16;f.head=h<196?13:20;
  int maxWidth=std::min(274,int(std::floor(w*.54))+21),cw=std::min(maxWidth,std::max(192,jr(w*.445))),x=w-f.m-cw;
  int stride=std::min(26,int(std::floor(double(h-f.foot-2*f.m-f.head-5)/n))),height=f.head+n*stride+4,top=f.m+int(std::floor(double(h-f.foot-2*f.m-height)/2));
  f.left=x-2*f.m;f.cab={x,top,cw,height};for(int i=0;i<n;++i)f.rows.push_back({x+5,top+f.head+i*stride,cw-10,stride-1});return f;
 }
 static std::string encode(const std::vector<uint32_t>&v){std::string s;for(auto c:v){if(c<128)s+=char(c);else if(c<2048){s+=char(192|(c>>6));s+=char(128|(c&63));}else if(c<65536){s+=char(224|(c>>12));s+=char(128|((c>>6)&63));s+=char(128|(c&63));}else{s+=char(240|(c>>18));s+=char(128|((c>>12)&63));s+=char(128|((c>>6)&63));s+=char(128|(c&63));}}return s;}
 static int width(const std::string&s){auto n=unicode(s).size();return n?int(n)*6-1:0;}
 static std::string shorten(const std::string&s,int w){if(width(s)<=w)return s;auto v=unicode(s);size_t n=size_t(std::max(0,(w+1)/6));if(n<3)return encode({v.begin(),v.begin()+std::min(n,v.size())});n=std::min(n-2,v.size());return encode({v.begin(),v.begin()+n})+"..";}
 static std::vector<std::string>words(const std::string&s,int w,size_t limit=100){
  std::vector<std::string>lines;std::istringstream in(s);std::string word,row;size_t n=size_t(std::max(1,(w+1)/6));
  while(in>>word){if(!row.empty()&&width(row+" "+word)>w){lines.push_back(row);row.clear();}auto v=unicode(word);if(width(word)>w){size_t at=0;while(v.size()-at>n){lines.push_back(encode({v.begin()+at,v.begin()+at+n}));at+=n;}row=encode({v.begin()+at,v.end()});}else row+=(row.empty()?"":" ")+word;}
  if(!row.empty())lines.push_back(row);if(lines.size()>limit){lines.resize(limit);if(limit)lines.back()=shorten(lines.back()+" ..",w);}return lines;
 }
 template<class Rect>static void block(Rect rect,int x,int y,int w,int h,uint32_t c){if(w>0&&h>0)rect(x,y,w,h,c);}
 template<class Rect>static void sign(Rect rect,const std::string&id,int x,int y,uint32_t c){
  const char*bits=nullptr;
  if(id=="resume")bits="1100000111100011111101111111111111011110001100000";
  if(id=="contact")bits="1111111110001110101011001001100000110000011111111";
  if(id=="play")bits="1100000111100011111101111111111111011110001100000";
  if(id=="new")bits="0001000000100000010001111111000100000010000001000";
  if(id=="continue")bits="1100000111100011111101111111111111011110001100000";
  if(id=="load")bits="1110000111111110000011011111110000111000111111110";
  if(id=="seed")bits="0111110110001110100011001001100010111000110111110";
  if(id=="lang")bits="0111110100100110010011111111100100110010010111110";
  if(id=="settings")bits="0100000111111101000000000100111111100001000000000";
  if(id=="controls")bits="0111110110001110100011111011101010111000111000001";
  if(id=="credits")bits="0011100011011001101100011100011111011000111000001";
  if(id=="back")bits="0001000001100001100001111111011000000110000001000";
  if(id=="save")bits="1111110110011111001111111111100000110111011111111";
  if(id=="check")bits="0000000000000100000111000110110110001110000010000";
  if(bits)for(int j=0;j<7;++j)for(int i=0;i<7;++i)if(bits[j*7+i]=='1')rect(x+i,y+j,1,1,c);
 }
 template<class Rect,class Text>static void action(Rect rect,Text text,Box r,const std::string&id,const std::string&label,bool focus){
  auto B=[&](double x,double y,double w,double h,uint32_t c){block(rect,jr(x),jr(y),jr(w),jr(h),c);};
  int x=r.x,y=r.y,w=r.w,h=r.h,mid=y+h/2;Ink::action(B,x,y,w,h,focus);
  bool iconRoom=width(label)+32<=w;int left=x+(focus?8:7);
  if(iconRoom){Ink::cut(B,x+6,mid-6,13,12,focus?0x374957ff:Ink::well,1);sign(B,id,x+9,mid-4,focus?Ink::sun:Ink::dim);left=x+24;}
  int edge=x+w-8;bool mark=focus&&width(label)<=edge-left-8;
  text(shorten(label,edge-left-(mark?8:0)),left,mid-4,focus?Ink::black:Ink::type);
  if(mark){B(x+w-11,mid-3,1,5,0x925540ff);B(x+w-10,mid-2,1,3,0x925540ff);B(x+w-9,mid-1,1,1,0x925540ff);}
 }
 static auto rects(Canvas&c){return [&c](double x,double y,double w,double h,uint32_t color){c.rect(x,y,w,h,{uint8_t(color>>24),uint8_t(color>>16),uint8_t(color>>8)});};}
 static auto texts(Canvas&c){return [&c](const std::string&s,int x,int y,uint32_t color){char col[8];std::snprintf(col,sizeof(col),"#%06x",unsigned(color>>8));uiText(c,s,x,y,col);};}
 static void button(Canvas&c,Box b,const std::string&id,const std::string&label,bool focus){action(rects(c),texts(c),b,id,label,focus);}
 static void plate(Canvas&c,Box b){Ink::plate(rects(c),b.x,b.y,b.w,b.h);}
 static void paragraph(Canvas&c,const std::string&s,int x,int y,int w,size_t limit,const char*color="#bfd0c4",int stride=10){auto lines=words(s,w,limit);for(size_t i=0;i<lines.size();++i)uiText(c,lines[i],x,y+int(i)*stride,color);}
 static std::string slotTitle(const std::string&s,bool es){if(es)return s;if(s=="VACIA")return "EMPTY";if(s=="OCUPADA / NO ABRIR")return "OCCUPIED / DO NOT OPEN";if(s=="ERROR DE LECTURA")return "READ ERROR";return s;}
 static const char*label(bool play,int index,bool es){
  static const char*rootEs[]={"JUGAR","SEMILLA / ORIGEN","IDIOMA: ESPANOL","AJUSTES","CONTROLES","CREDITOS","EXPEDICIONES / EXP."};
  static const char*rootEn[]={"PLAY","SEED / ORIGIN","LANGUAGE: ENGLISH","SETTINGS","CONTROLS","CREDITS","EXPEDITIONS / EXP."};
  static const char*playEs[]={"NUEVA PARTIDA / ALONDRA","CONTINUAR / ULTIMA GUARDADA","CARGAR PARTIDA","EXPORTAR SUPERFICIES ANTIGUAS","IMPORTAR SUPERFICIES ANTIGUAS","VOLVER"};
  static const char*playEn[]={"NEW GAME / ALONDRA","CONTINUE / LAST SAVE","LOAD GAME","EXPORT LEGACY SURFACES","IMPORT LEGACY SURFACES","BACK"};
  return play?(es?playEs[index]:playEn[index]):(es?rootEs[index]:rootEn[index]);
 }
 static std::string menuHint(bool es,bool pad){return std::string(pad?(es?"CRUCETA / A":"D-PAD / A"):(es?"FLECHAS / ENTER":"ARROWS / ENTER"))+(pad?" / B":" / ESC");}
 static const char*id(bool play,int index){static const char*a[]={"play","seed","lang","settings","controls","credits","controls"};static const char*b[]={"new","continue","load","save","load","back"};return play?b[index]:a[index];}
 static void menu(Canvas&c,bool play,int selected,bool es){
  auto f=fit(480,270,play?6:7);auto r=rects(c);Ink::plate(r,f.cab.x,f.cab.y,f.cab.w,f.cab.h,Ink::caseInk,0xa7b2aaff);
  auto b=f.cab;r(b.x+2,b.y+3,2,f.head-5,0x925540ff);r(b.x+6,b.y+6,2,5,Ink::orange);
  uiText(c,play?(es?"JUGAR":"PLAY"):(es?"CONSOLA DE VUELO":"FLIGHT CONSOLE"),b.x+12,b.y+6,"#f8eac4");
  uiText(c,"0"+std::to_string(selected+1)+(play?"/06":"/07"),b.x+b.w-12,b.y+6,"#bfd0c4",2);
  r(b.x+b.w-7,b.y+6,3,3,0x374957ff);r(b.x+b.w-7,b.y+6,2,1,Ink::rim);r(b.x+b.w-6,b.y+7,2,1,Ink::night);r(b.x+5,b.y+f.head-3,b.w-10,1,Ink::well);
  for(size_t i=0;i<f.rows.size();++i)button(c,f.rows[i],id(play,int(i)),label(play,int(i),es),selected==int(i));
 }
};
}
