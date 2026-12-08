#pragma once
#include "catalog_json.hpp"
#include "inventory.hpp"
// Single-player gear_storage.js1.6.11. Read records, never construct a remote planet.
// Deliberately no fleet receipts/refunds: multiplayer is outside the native contract.
namespace vy::parts {
using J=catalog::J;
struct Sources {
 std::string star="G00",body="P0";
 bool habitation=false;
 Inventory locker{8};
 J progress=catalog::object(),distant=catalog::object();
};
inline std::vector<std::pair<std::string,const J*>> entries(const J&v){
 std::vector<std::pair<std::string,const J*>> out;
 if(v.type==J::Array){for(size_t i=0;i<v.values.size();++i)out.emplace_back(std::to_string(i),&v.values[i]);return out;}
 if(v.type!=J::Object)return out;
 // Object.entries sorts canonical uint32 array indices before other insertion-order keys.
 std::vector<std::pair<uint32_t,size_t>> indices;std::vector<size_t> other;
 for(size_t i=0;i<v.keys.size();++i){const auto&k=v.keys[i];uint64_t n=0;bool index=!k.empty()&&(k.size()==1||k[0]!=u'0')&&k.size()<=10;for(auto c:k){if(!index||c<u'0'||c>u'9'){index=false;break;}n=n*10+(c-u'0');if(n>=4294967295ull){index=false;break;}}if(index)indices.emplace_back(uint32_t(n),i);else other.push_back(i);}
 std::sort(indices.begin(),indices.end());for(auto [n,i]:indices){(void)n;out.emplace_back(web::narrow(v.keys[i]),&v.values[i]);}for(auto i:other)out.emplace_back(web::narrow(v.keys[i]),&v.values[i]);return out;
}
inline bool positivePrefix(const std::u16string&s,size_t at){
 auto white=[](char16_t c){return c==9||c==10||c==11||c==12||c==13||c==32||c==160||c==0x1680||(c>=0x2000&&c<=0x200a)||c==0x2028||c==0x2029||c==0x202f||c==0x205f||c==0x3000||c==0xfeff;};
 while(at<s.size()&&white(s[at]))++at;
 bool negative=false;if(at<s.size()&&(s[at]==u'+'||s[at]==u'-')){negative=s[at]==u'-';++at;}
 bool digit=false,positive=false;while(at<s.size()&&s[at]>=u'0'&&s[at]<=u'9'){digit=true;positive=positive||s[at]!=u'0';++at;}
 // Only the >0 predicate is needed: arbitrarily long digits may become +Infinity in JS.
 return digit&&positive&&!negative;
}
inline std::optional<std::string> stored(const Sources&s,int item){
 if(!Inventory::item(item))return {};
 if(s.habitation&&s.locker.has(item))return s.star+" / "+s.body;
 const auto prefix=web::u16(std::string(items::catalog[item].id)+":");
 auto inLog=[&](const std::string&star,const J&log)->std::optional<std::string>{
  for(auto [body,r]:entries(log)){if(star==s.star&&body==s.body)continue;const auto&slots=r->get(u"locker").get(u"slots");if(!r->get(u"hab").truth()||slots.type!=J::Array)continue;for(size_t i=0;i<std::min(size_t(8),slots.values.size());++i){const auto&v=slots.values[i];if(v.type==J::String&&v.string.rfind(prefix,0)==0&&positivePrefix(v.string,prefix.size()))return star+" / "+body;}}
  return {};
 };
 if(auto here=inLog(s.star,s.progress))return here;
 for(auto [star,log]:entries(s.distant))if(auto found=inLog(star,*log))return found;
 return {};
}
} // namespace vy::parts
