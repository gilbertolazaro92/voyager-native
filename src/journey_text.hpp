#pragma once
#include "startup_data.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
namespace vy::expedition {
// Presentation only. The5x7 reference font is retained at native size or larger.
// Below one physical pixel per source cell, use a hand-authored3x5 PC font:
// shrinking individual1-row GL quads otherwise deletes strokes at640px.
struct JourneyText {
 struct Clip { double x,y,w,h; };
 double sx=0,sy=0,ox=0,oy=0;
 JourneyText(double scale,double x,double y,int ww,int wh,int dw,int dh){
  if(!std::isfinite(scale)||!std::isfinite(x)||!std::isfinite(y)||scale<=0||ww<=0||wh<=0||dw<=0||dh<=0)return;
  sx=scale*dw/ww;sy=scale*dh/wh;ox=x*dw/ww;oy=y*dh/wh;
 }
 bool valid()const{return std::isfinite(sx)&&std::isfinite(sy)&&std::isfinite(ox)&&std::isfinite(oy)&&sx>0&&sy>0;}
 bool compact()const{return valid()&&std::min(sx,sy)<1.-1e-9;}
 double pixelAdvance()const{return std::max(4.,std::ceil(6*sx-1e-9));}
 double advance()const{return compact()?pixelAdvance()/sx:6.;}
 size_t columns(double width)const{
  if(!valid()||!std::isfinite(width)||width<=0)return 0;
  return size_t(std::min(16384.,std::floor(width/advance()+1e-9)));
 }
 static uint32_t upper(uint32_t c){
  if(c>='a'&&c<='z')return c-32;
  switch(c){case 0xe1:return 0xc1;case 0xe9:return 0xc9;case 0xed:return 0xcd;case 0xf3:return 0xd3;case 0xfa:return 0xda;case 0xfc:return 0xdc;case 0xf1:return 0xd1;default:return c;}
 }
 static uint32_t base(uint32_t c){
  switch(upper(c)){case 0xc1:return 'A';case 0xc9:return 'E';case 0xcd:return 'I';case 0xd3:return 'O';case 0xda:case 0xdc:return 'U';case 0xd1:return 'N';default:return upper(c);}
 }
 static bool accented(uint32_t c){return upper(c)!=base(c);}
 static const startup::Glyph*original(uint32_t c){for(const auto&g:startup::uiGlyphs)if(g.ch==base(c))return &g;for(const auto&g:startup::uiGlyphs)if(g.ch=='?')return &g;return nullptr;}
 static const char*bitmap(uint32_t c){
  switch(base(c)){
   case ' ':return "000000000000000";
   case 'A':return "010101111101101";case 'B':return "110101110101110";
   case 'C':return "011100100100011";case 'D':return "110101101101110";
   case 'E':return "111100110100111";case 'F':return "111100110100100";
   case 'G':return "011100101101011";case 'H':return "101101111101101";
   case 'I':return "111010010010111";case 'J':return "001001001101010";
   case 'K':return "101101110101101";case 'L':return "100100100100111";
   case 'M':return "101111111101101";case 'N':return "101111111111101";
   case 'O':return "010101101101010";case 'P':return "110101110100100";
   case 'Q':return "010101101111011";case 'R':return "110101110101101";
   case 'S':return "011100010001110";case 'T':return "111010010010010";
   case 'U':return "101101101101111";case 'V':return "101101101101010";
   case 'W':return "101101111111101";case 'X':return "101101010101101";
   case 'Y':return "101101010010010";case 'Z':return "111001010100111";
   case '0':return "111101101101111";case '1':return "010110010010111";
   case '2':return "110001010100111";case '3':return "110001010001110";
   case '4':return "101101111001001";case '5':return "111100110001110";
   case '6':return "011100111101111";case '7':return "111001010010010";
   case '8':return "111101111101111";case '9':return "111101111001110";
   case '.':return "000000000000010";case ',':return "000000000010100";
   case ':':return "000010000010000";case ';':return "000010000010100";
   case '-':return "000000111000000";case '_':return "000000000000111";
   case '/':return "001001010100100";case '\\':return "100100010001001";
   case '+':return "000010111010000";case '=':return "000111000111000";
   case '!':return "010010010000010";case '?':return "110001010000010";
   case '(':return "001010010010001";case ')':return "100010010010100";
   case '[':return "011010010010011";case ']':return "110010010010110";
   case '<':return "001010100010001";case '>':return "100010001010100";
   case '\'':return "010010000000000";case '"':return "101101000000000";
   case '%':return "101001010100101";case '#':return "101111101111101";
   case '~':return "000010101000000";case 0xb0:return "010101010000000";
   case 0xb7:return "000000010000000";case 0xd7:return "000101010101000";
   case 0x394:return "010101101101111";
   default:return "110001010000010";
  }
 }
 template<class Emit>void draw(const std::vector<uint32_t>&chars,double x,double y,Clip clip,Emit emit)const{
  if(!valid()||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(clip.x)||!std::isfinite(clip.y)||!std::isfinite(clip.w)||!std::isfinite(clip.h)||clip.w<=0||clip.h<=0)return;
  size_t capacity=columns(clip.x+clip.w-x),count=std::min(chars.size(),capacity);if(!count)return;
  bool accents=std::any_of(chars.begin(),chars.begin()+count,[](uint32_t c){return accented(c);});
  const bool small=compact();double cursor=small?std::max(std::round(ox+x*sx),std::ceil(ox+clip.x*sx)):x;
  double top=small?std::max(std::round(oy+y*sy),std::ceil(oy+clip.y*sy)):y;
  if(accents)top+=small?2:3;
  auto span=[&](double xx,double yy,double w,double h){
   // Compact pixels are clipped INWARD to whole physical pixels. Never emit a
   // subpixel row or cross into an adjacent clickable row/panel.
   double l,t,r,b;
   if(small){l=std::max(xx,std::ceil(ox+clip.x*sx));t=std::max(yy,std::ceil(oy+clip.y*sy));r=std::min(xx+w,std::floor(ox+(clip.x+clip.w)*sx));b=std::min(yy+h,std::floor(oy+(clip.y+clip.h)*sy));if(l<r&&t<b)emit((l-ox)/sx,(t-oy)/sy,(r-l)/sx,(b-t)/sy);}
   else{l=std::max(xx,clip.x);t=std::max(yy,clip.y);r=std::min(xx+w,clip.x+clip.w);b=std::min(yy+h,clip.y+clip.h);if(l<r&&t<b)emit(l,t,r-l,b-t);}
  };
  for(size_t at=0;at<count;++at){
   uint32_t c=upper(chars[at]);if(chars.size()>capacity&&count>=3&&at>=count-3)c='.';
   if(c!=' '){
    if(small){const char*bits=bitmap(c);for(int row=0;row<5;++row)for(int col=0;col<3;){if(bits[row*3+col]!='1'){++col;continue;}int start=col++;while(col<3&&bits[row*3+col]=='1')++col;span(cursor+start,top+row,col-start,1);}
     if(accented(c)){if(c==0xdc){span(cursor,top-2,1,1);span(cursor+2,top-2,1,1);}else if(c==0xd1){span(cursor,top-2,1,1);span(cursor+1,top-1,1,1);span(cursor+2,top-2,1,1);}else{span(cursor+1,top-1,1,1);span(cursor+2,top-2,1,1);}}
    }else{
     if(accented(c)){if(c==0xdc){span(cursor+1,top-2,1,1);span(cursor+3,top-2,1,1);}else if(c==0xd1){span(cursor+1,top-2,1,1);span(cursor+2,top-3,2,1);span(cursor+4,top-2,1,1);}else{span(cursor+2,top-2,1,1);span(cursor+3,top-3,1,1);}}
     if(auto*g=original(c))for(int i=0;i<g->count;++i){auto s=startup::uiSpans[g->offset+i];span(cursor+s.x,top+s.y,s.w,1);}
    }
   }
   cursor+=small?pixelAdvance():6.;
  }
 }
};
} // namespace vy::expedition
