#pragma once
#include "state.hpp"
#include "render_quality.hpp"
namespace vy::expedition {
//210 Preferences/derived profile ONLY. Not part of a Native/Journey record.
class JourneyGraphics {
 public:
 static constexpr size_t COUNT=9;
 struct Profile {Quality quality{};bool canopyWind=true,lavaGlow=true,horizonBlend=true;};
 private:
 std::array<int,COUNT>values_{{-1,-1,-1,-1,-1,-1,-1,-1,-1}};
 mutable std::array<int,COUNT>last_{};mutable int preset_=-1;mutable Profile cached_{};mutable uint64_t builds_=0;
 static int high(size_t i){constexpr int limits[]={3,3,150,220,3,1,1,1,1};return limits[i];}
 static int low(size_t i){return i==4?1:0;}
 static bool valid(size_t i,int n){return i<COUNT&&(n==-1||(n>=low(i)&&n<=high(i)));}
 public:
 static const char*key(size_t i){constexpr const char*keys[]={"clouds","ridges","stars","weatherParticles","variants","sunHalo","wind","lavaGlow","horizonBlend"};if(i>=COUNT)throw std::runtime_error("Invalid effect option");return keys[i];}
 static const char*label(size_t i){constexpr const char*names[]={"Nubes","Horizonte","Estrellas","Particulas meteo","Variantes terreno","Halo solar","Viento visual","Resplandor lava","Mezcla horizonte"};if(i>=COUNT)throw std::runtime_error("Invalid effect label");return names[i];}
 bool custom()const{return std::any_of(values_.begin(),values_.end(),[](int n){return n>=0;});}
 int value(size_t i)const{return values_.at(i);}
 uint64_t builds()const{return builds_;}
 const Profile&get(int preset)const{
  renderQuality(preset);if(preset_==preset&&last_==values_)return cached_;
  Profile next;next.quality=qualities[preset];auto&q=next.quality;
  if(values_[0]>=0)q.clouds=values_[0];if(values_[1]>=0)q.ridges=values_[1];if(values_[2]>=0)q.stars=values_[2];if(values_[3]>=0)q.maxParticles=values_[3];if(values_[4]>=0)q.variants=values_[4];if(values_[5]>=0)q.sunHalo=values_[5];if(values_[6]>=0){q.wind=values_[6];next.canopyWind=values_[6];}
  // Native209 canopy wind, lava glow and horizon blending were always enabled,
  // independently of those preset fields. Inherit MUST preserve that image.
  if(values_[7]>=0)next.lavaGlow=values_[7];if(values_[8]>=0)next.horizonBlend=values_[8];
  renderQuality(preset,&q);cached_=next;last_=values_;preset_=preset;++builds_;return cached_;
 }
 void set(size_t i,int value){if(!valid(i,value))throw std::runtime_error("Invalid graphics effect value");values_[i]=value;}
 void reset(){values_.fill(-1);}
 void adjust(size_t i,int direction,int preset){
  if(i>=COUNT||(direction!=-1&&direction!=1))throw std::runtime_error("Invalid graphics adjustment");
  const auto&p=get(preset);const auto&q=p.quality;int numbers[]={q.clouds,q.ridges,q.stars,q.maxParticles,q.variants,int(q.sunHalo),int(p.canopyWind),int(p.lavaGlow),int(p.horizonBlend)};
  if(i>=5)set(i,!numbers[i]);else{int step=i==2?10:i==3?20:1;set(i,std::clamp(numbers[i]+direction*step,low(i),high(i)));}
 }
 std::string text(size_t i,int preset)const{
  const auto&p=get(preset);const auto&q=p.quality;int numbers[]={q.clouds,q.ridges,q.stars,q.maxParticles,q.variants,int(q.sunHalo),int(p.canopyWind),int(p.lavaGlow),int(p.horizonBlend)};
  return std::string(label(i))+": "+(values_.at(i)<0?"PRESET":i>=5?(numbers[i]?"SI":"NO"):std::to_string(numbers[i]));
 }
 static JourneyGraphics load(const std::filesystem::path&path){
  JourneyGraphics out;std::ifstream in(path,std::ios::binary|std::ios::ate);if(!in)return out;
  if(in.tellg()<0||in.tellg()>8192)return out;in.seekg(0);std::string line;
  if(!std::getline(in,line)||line!="VOYAGER_GRAPHICS_EFFECTS 1")return out;
  while(std::getline(in,line)){std::istringstream row(line);std::string name,tail;double n;if(!(row>>name>>n)||!std::isfinite(n)||n!=std::floor(n)||n< -1||n>220||(row>>tail))continue;
   for(size_t i=0;i<COUNT;++i)if(name==key(i)&&valid(i,int(n)))out.values_[i]=int(n);
  }return out;
 }
 void save(const std::filesystem::path&path)const{
  std::ostringstream out;out<<"VOYAGER_GRAPHICS_EFFECTS 1\n";
  for(size_t i=0;i<COUNT;++i){if(!valid(i,values_[i]))throw std::runtime_error("Invalid graphics preferences");out<<key(i)<<' '<<values_[i]<<'\n';}
  atomicWrite(path,out.str());
 }
};
}
