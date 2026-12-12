#pragma once
#include "unicode_name_data.hpp"
#include <algorithm>
#include <iterator>
#include <string>
#include <vector>
#include <stdexcept>
namespace vy::habitat167 {
inline constexpr int OPEN=3;
inline std::vector<uint32_t> decode(const std::string&s){
 if(s.size()>256)throw std::runtime_error("Name input exceeds256bytes");std::vector<uint32_t> out;
 for(size_t i=0;i<s.size();){uint8_t b=s[i];if(b<128){out.push_back(b);++i;continue;}int n=b>=0xc2&&b<=0xdf?2:b>=0xe0&&b<=0xef?3:b>=0xf0&&b<=0xf4?4:0;uint32_t c=n?b&((1u<<(7-n))-1):0;if(!n||i+size_t(n)>s.size())throw std::runtime_error("Invalid UTF8 name");for(int k=1;k<n;++k){uint8_t a=s[i+k];if((a&0xc0)!=0x80)throw std::runtime_error("Invalid UTF8 continuation");c=(c<<6)|(a&63);}if(c<(n==2?0x80u:n==3?0x800u:0x10000u)||c>0x10ffff||(c>=0xd800&&c<=0xdfff))throw std::runtime_error("Invalid UTF8 scalar");out.push_back(c);i+=n;}return out;
}
inline std::string encode(uint32_t c){std::string s;if(c<128)s+=char(c);else if(c<0x800){s+=char(0xc0|(c>>6));s+=char(0x80|(c&63));}else if(c<0x10000){s+=char(0xe0|(c>>12));s+=char(0x80|((c>>6)&63));s+=char(0x80|(c&63));}else{s+=char(0xf0|(c>>18));s+=char(0x80|((c>>12)&63));s+=char(0x80|((c>>6)&63));s+=char(0x80|(c&63));}return s;}
template<class T,size_t N>inline const T*lookup(const T(&table)[N],uint32_t cp){auto p=std::lower_bound(std::begin(table),std::end(table),cp,[](const T&a,uint32_t v){return a.cp<v;});return p!=std::end(table)&&p->cp==cp?p:nullptr;}
inline uint32_t ccc(uint32_t cp){auto p=lookup(unicode::ccc,cp);return p?p->value:0;}
inline void decompose(uint32_t cp,std::vector<uint32_t>&out){
 if(cp>=0xac00&&cp<0xd7a4){auto n=cp-0xac00;out.push_back(0x1100+n/588);out.push_back(0x1161+(n%588)/28);if(n%28)out.push_back(0x11a7+n%28);return;}
 if(auto p=lookup(unicode::decomposition,cp)){for(uint32_t i=0;i<p->size;++i)decompose(unicode::values[p->offset+i],out);}else out.push_back(cp);
}
inline uint32_t compose(uint32_t a,uint32_t b){
 if(a>=0x1100&&a<0x1113&&b>=0x1161&&b<0x1176)return 0xac00+(a-0x1100)*588+(b-0x1161)*28;
 if(a>=0xac00&&a<0xd7a4&&(a-0xac00)%28==0&&b>0x11a7&&b<0x11c3)return a+b-0x11a7;
 uint64_t key=(uint64_t(a)<<21)|b;auto p=std::lower_bound(std::begin(unicode::composition),std::end(unicode::composition),key,[](auto&a,uint64_t k){return a.key<k;});return p!=std::end(unicode::composition)&&p->key==key?p->cp:0;
}
inline std::string normalize(const std::string&input){
 auto a=decode(input);std::vector<uint32_t>d;for(auto cp:a)decompose(cp,d);
 for(size_t i=1;i<d.size();++i){auto cl=ccc(d[i]);if(!cl)continue;size_t j=i;while(j&&ccc(d[j-1])>cl){std::swap(d[j-1],d[j]);--j;}}
 std::vector<uint32_t> n;size_t starter=0;uint32_t last=0;
 for(auto cp:d){auto cl=ccc(cp);auto combined=n.empty()?0:compose(n[starter],cp);if(combined&&(last<cl||last==0))n[starter]=combined;else{if(!cl)starter=n.size();n.push_back(cp);last=cl;}}
 std::vector<uint32_t> filtered;auto allow=[&](uint32_t cp){if((cp>='A'&&cp<='Z')||(cp>='0'&&cp<='9')||cp==' '||cp=='.'||cp=='-'||cp==0xc1||cp==0xc9||cp==0xcd||cp==0xd3||cp==0xda||cp==0xdc||cp==0xd1)filtered.push_back(cp);};
 for(auto cp:n){if(auto p=lookup(unicode::upper,cp)){for(uint32_t i=0;i<p->size;++i)allow(unicode::values[p->offset+i]);}else allow(cp);}
 // Reference order: filter, trim, collapse ASCII spaces, THEN slice18.
 while(!filtered.empty()&&filtered.back()==' ')filtered.pop_back();std::vector<uint32_t> out;for(auto cp:filtered){if(cp==' '&&(out.empty()||out.back()==' '))continue;out.push_back(cp);}if(out.size()>18)out.resize(18);std::string s;for(auto cp:out)s+=encode(cp);return s;
}
inline bool canonical(const std::string&s){return !s.empty()&&s.size()<=36&&(normalize(s)==s||(s.back()==' '&&decode(s).size()==18&&normalize(s+"A")==s));}
inline std::string erased(const std::string&s){auto a=decode(s);if(!a.empty())a.pop_back();std::string out;for(auto cp:a)out+=encode(cp);return out;}
inline const std::vector<std::string>&alphabet(){static const auto a=[](){std::vector<std::string> out;for(auto cp:decode("ABCDEFGHIJKLMNÑOPQRSTUVWXYZ0123456789-.ÁÉÍÓÚÜ"))out.push_back(encode(cp));return out;}();return a;}
}
