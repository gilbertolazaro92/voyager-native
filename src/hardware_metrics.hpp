#pragma once
#include <algorithm>
#include <locale>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace vy::hardware {
//108 Fixed storage: no growing sample list, no file/GL calls in a frame.
// Percentiles are HISTOGRAM UPPER BOUNDS, never claimed exact samples.
struct Distribution {
 std::array<uint64_t,129> buckets{};
 uint64_t count=0;double sum=0,maximum=0;
 static double upper(size_t i){return .125*std::pow(1.125,double(i));} // milliseconds
 void add(double seconds){
  if(!std::isfinite(seconds)||seconds<0||seconds>86400||count==std::numeric_limits<uint64_t>::max())throw std::runtime_error("Invalid hardware timing sample");
  double ms=seconds*1000;size_t i=0;double edge=.125;while(i<128&&ms>edge){edge*=1.125;++i;}
  ++buckets[i];++count;sum+=ms;maximum=std::max(maximum,ms);
 }
 double percentile(double p)const{
  if(!count)return 0;
  uint64_t rank=uint64_t(std::ceil(double(count)*p)),seen=0;
  for(size_t i=0;i<buckets.size();++i){seen+=buckets[i];if(seen>=rank)return i==128?std::numeric_limits<double>::infinity():upper(i);}
  return 0;
 }
 std::string json()const{
  std::ostringstream o;o.imbue(std::locale::classic());o<<std::setprecision(12);
  o<<"{\"samples\":"<<count<<",\"mean_ms\":"<<(count?sum/count:0)<<",\"max_ms\":"<<maximum;
  for(auto p:{.50,.95,.99}){o<<",\"p"<<int(p*100)<<"_upper_ms\":";auto n=percentile(p);if(std::isfinite(n))o<<n;else o<<"null";}
  o<<",\"overflow_samples\":"<<buckets.back()<<"}";return o.str();
 }
};
inline std::string quote(const std::string&s){
 std::string o="\"";const char*hex="0123456789abcdef";
 for(unsigned char c:s){if(c=='\"'||c=='\\'){o+='\\';o+=char(c);}else if(c<32||c>=127){o+="\\u00";o+=hex[c>>4];o+=hex[c&15];}else o+=char(c);}return o+'\"';
}
inline double duration(const std::string&s){
 // A bounded explicit wall-clock probe. Reject stoi/stod trailing garbage,
 // signs, locale separators and non-finite values BEFORE opening SDL/files.
 if(s.empty()||s.size()>8)throw std::runtime_error("Probe seconds must be 0.1..120");
 bool dot=false;for(char c:s){if(c=='.'&&!dot){dot=true;continue;}if(c<'0'||c>'9')throw std::runtime_error("Invalid probe seconds");}
 std::istringstream in(s);in.imbue(std::locale::classic());double n=0;in>>n;if(!in||in.peek()!=EOF||!std::isfinite(n)||n<.1||n>120)throw std::runtime_error("Probe seconds must be 0.1..120");return n;
}
struct Metrics {
 Distribution frame,update,draw,swap;
 uint64_t totalFrames=0;double warmup=1,wall=0,measuredSeconds=0;
 void sample(double start,double end,double updateSeconds,double drawSeconds,double swapSeconds){
  for(double v:{start,end,updateSeconds,drawSeconds,swapSeconds})if(!std::isfinite(v)||v<0||v>86400)throw std::runtime_error("Invalid hardware frame");
  if(end<start||start<wall||updateSeconds+drawSeconds+swapSeconds>end-start+.001)throw std::runtime_error("Unordered hardware frame");
  ++totalFrames;wall=end;
  if(start<warmup)return;
  frame.add(end-start);update.add(updateSeconds);draw.add(drawSeconds);swap.add(swapSeconds);measuredSeconds+=end-start;
 }
 std::string json(bool deterministic)const{
  std::ostringstream o;o.imbue(std::locale::classic());o<<std::setprecision(12);
  o<<"{\"total_frames\":"<<totalFrames<<",\"wall_seconds\":"<<wall<<",\"warmup_seconds\":"<<warmup
   <<",\"measured_seconds\":"<<measuredSeconds<<",\"measured_fps\":";
  if(deterministic||measuredSeconds==0)o<<"null";else o<<frame.count/measuredSeconds;
  o<<",\"frame_interval\":"<<frame.json()<<",\"update_cpu\":"<<update.json()<<",\"draw_cpu_submission\":"<<draw.json()<<",\"swap_wait\":"<<swap.json()<<"}";return o.str();
 }
};
} // namespace vy::hardware
