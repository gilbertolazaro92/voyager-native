#pragma once
#include "journey_visual.hpp"
#include <sstream>
#include <cctype>
namespace vy::expedition {
// Original1750 words/notice placement. Logical480x270, no GL, hit targets or model writes.
struct JourneyHUDLayout {
 struct Rect {double x=0,y=0,w=0,h=0;};
 struct Message:Rect {std::vector<std::string>lines;};
 static std::string encode(const std::vector<uint32_t>&v){std::string s;for(auto c:v){if(c<128)s+=char(c);else if(c<2048){s+=char(0xc0|(c>>6));s+=char(0x80|(c&63));}else if(c<65536){s+=char(0xe0|(c>>12));s+=char(0x80|((c>>6)&63));s+=char(0x80|(c&63));}else{s+=char(0xf0|(c>>18));s+=char(0x80|((c>>12)&63));s+=char(0x80|((c>>6)&63));s+=char(0x80|(c&63));}}return s;}
 static double width(const std::string&s){auto n=JourneyVisual::codepoints(s).size();return n?double(n)*6-1:0;}
 static std::vector<std::string>words(const std::string&s,double width){
  std::vector<std::string>out;std::istringstream in(s);std::string word,row;
  while(in>>word){if(!row.empty()&&JourneyHUDLayout::width(row+" "+word)>width){out.push_back(row);row.clear();}auto v=JourneyVisual::codepoints(word);size_t n=size_t(std::max(1.,std::floor((width+1)/6)));
   if(JourneyHUDLayout::width(word)>width){size_t at=0;while(v.size()-at>n){out.push_back(encode({v.begin()+at,v.begin()+at+n}));at+=n;}row=encode({v.begin()+at,v.end()});}else row+=(row.empty()?"":" ")+word;
  }if(!row.empty())out.push_back(row);return out;
 }
 static bool overlaps(Rect a,Rect b){return a.x<b.x+b.w&&b.x<a.x+a.w&&a.y<b.y+b.h&&b.y<a.y+a.h;}
 static Message hint(const std::string&s){
  Message r;if(s.empty())return r;
  if(width(s)<=460)r.lines={s};else{size_t start=0;for(size_t i=0;i<s.size();){if(!std::isspace(static_cast<unsigned char>(s[i]))){++i;continue;}size_t end=i;while(end<s.size()&&std::isspace(static_cast<unsigned char>(s[end])))++end;if(end-i>=2){auto chunk=words(s.substr(start,i-start),460);r.lines.insert(r.lines.end(),chunk.begin(),chunk.end());start=end;}i=end;}auto chunk=words(s.substr(start),460);r.lines.insert(r.lines.end(),chunk.begin(),chunk.end());}if(r.lines.empty())return r;
  // Actual PC guidance is bounded to512bytes, no historical help is truncated.
  for(const auto&line:r.lines)r.w=std::max(r.w,width(line));r.w+=12;r.h=r.lines.size()*9+5;r.x=std::round((480-r.w)/2);r.y=253-r.h;return r;
 }
 static std::optional<Message>notice(const std::string&s,const std::vector<Rect>&occupied,int w=480,int h=270){
  if(s.empty())return {};std::vector<double>ys{4,17,31};for(auto b:occupied)ys.push_back(b.y+b.h+2);std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
  for(auto y:ys)for(int rows=1;rows<=4;++rows){double hh=4+9*rows;if(y+hh>h-13)continue;
   std::vector<std::pair<double,double>>spans,gaps;for(auto b:occupied)if(b.y-1<y+hh&&b.y+b.h+1>y)spans.push_back({b.x-2,b.x+b.w+2});std::sort(spans.begin(),spans.end());double xx=4;
   for(auto [a,b]:spans){if(a>xx)gaps.push_back({xx,a});xx=std::max(xx,b);}if(xx<w-4)gaps.push_back({xx,double(w-4)});
   std::stable_sort(gaps.begin(),gaps.end(),[&](auto p,auto q){return std::abs((p.first+p.second-w)/2)<std::abs((q.first+q.second-w)/2);});
   for(auto [a,b]:gaps){double span=b-a;if(span<43)continue;std::istringstream tokens(s);std::string token;double longest=0;while(tokens>>token)longest=std::max(longest,width(token));if(span-10<longest)continue;
    auto lines=words(s,span-10);if(int(lines.size())!=rows)continue;double ww=0;for(const auto&line:lines)ww=std::max(ww,width(line));ww+=10;Message r;r.x=clamp(std::floor((w-ww)/2+.5),a,b-ww);r.y=y;r.w=ww;r.h=hh;r.lines=std::move(lines);return r;
   }
  }return {};
 }
};
}
