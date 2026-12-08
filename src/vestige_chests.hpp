#pragma once
#include "vestige_sites.hpp"
#include "watch_state.hpp"
#include <locale>
#include <sstream>
// Local ruins/locker subset of vestige_chest.js. No orbital wreck/fortress adapter or App IO.
namespace vy::chests {
using catalog::J;
inline constexpr int LOCKER_SIZE=8,PERSONAL_X=186;
inline int itemId(const std::string &s){for(size_t i=0;i<std::size(items::catalog);++i)if(s==items::catalog[i].id)return int(i);
 return -1;}
inline bool white(char16_t c){return (c>=9&&c<=13)||c==32||c==160||c==0x1680||(c>=0x2000&&c<=0x200a)||c==0x2028||c==0x2029||c==0x202f||c==0x205f||c==0x3000||c==0xfeff;}
inline std::u16string trim(std::u16string s){size_t lo=0,hi=s.size();while(lo<hi&&white(s[lo]))++lo;while(hi>lo&&white(s[hi-1]))--hi;
 return s.substr(lo,hi-lo);}
// Legacy Inventory.load uses Number(JSON property) and parseInt(slot suffix,10), not JSON.parse.
inline double numberString(const std::u16string &text){
 auto s=trim(text);
 if(s.empty())return 0;
 std::string b;
 for(char16_t c:s){if(c>127)return NAN;b+=char(c);}
 if(b=="Infinity"||b=="+Infinity")return INFINITY;
 if(b=="-Infinity")return -INFINITY;
 if(b.size()>2&&b[0]=='0'&&(b[1]=='x'||b[1]=='X'||b[1]=='b'||b[1]=='B'||b[1]=='o'||b[1]=='O')){
  int base=b[1]=='x'||b[1]=='X'?16:b[1]=='b'||b[1]=='B'?2:8;double n=0;
  for(size_t i=2;i<b.size();++i){char c=b[i];int d=c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:c>='A'&&c<='F'?c-'A'+10:99;
 if(d>=base)return NAN;
 n=n*base+d;}return n;
 }
 size_t i=0;
 if(b[i]=='+'||b[i]=='-')++i;
 size_t count=0;while(i<b.size()&&b[i]>='0'&&b[i]<='9'){++i;++count;}
 if(i<b.size()&&b[i]=='.'){++i;while(i<b.size()&&b[i]>='0'&&b[i]<='9'){++i;++count;}}
 if(!count)return NAN;
 if(i<b.size()&&(b[i]=='e'||b[i]=='E')){++i;
 if(i<b.size()&&(b[i]=='+'||b[i]=='-'))++i;
 size_t start=i;while(i<b.size()&&b[i]>='0'&&b[i]<='9')++i;
 if(i==start)return NAN;}
 if(i!=b.size())return NAN;
 std::istringstream in(b);in.imbue(std::locale::classic());double n=0;in>>n;
 // Overflow values are non-finite/rejected by callers; underflow to zero is harmless here.
 if(in.fail()&&n!=0)return b[0]=='-'?-INFINITY:INFINITY;
 return n;
}
inline double numberValue(const J &v){if(v.type==J::Number)return v.number;
 if(v.type==J::Bool)return v.boolean?1:0;
 if(v.type==J::Null)return 0;
 if(v.type==J::String)return numberString(v.string);
 if(v.type==J::Array)return numberString(web::u16(vestiges::stringValue(v)));
 return NAN;}
inline double parseInt10(const std::u16string &s){
 size_t i=0;while(i<s.size()&&white(s[i]))++i;bool neg=false;
 if(i<s.size()&&(s[i]=='-'||s[i]=='+'))neg=s[i++]=='-';
 size_t start=i;std::string digits;
 while(i<s.size()&&s[i]>='0'&&s[i]<='9')digits+=char(s[i++]);
 if(i==start)return NAN;
 // Integer decimal prefixes: use a locale-independent conversion with binary64 rounding.
 return (neg?-1.:1.)*numberString(web::u16(digits));
}
inline const J &at(const J &j,size_t i){if(j.type==J::Array){static const J empty;
 return i<j.values.size()?j.values[i]:empty;}return j.get(web::u16(std::to_string(i)));}
inline Inventory loadBag(const J &data,int size=LOCKER_SIZE){
 Inventory bag(size);
 if(!data.truth())return bag;
 const auto &slots=data.get(u"slots");
 if(slots.type==J::Array){
  for(size_t i=0;i<bag.slots.size()&&i<slots.values.size();++i){const auto &txt=slots.values[i];
 if(txt.type!=J::String)continue;
 auto sep=txt.string.rfind(u':');auto id=txt.string.substr(0,sep==std::u16string::npos?txt.string.size()?txt.string.size()-1:0:sep);auto suffix=txt.string.substr(sep==std::u16string::npos?0:sep+1);int k=itemId(web::narrow(id));double n=parseInt10(suffix);
 if(k>=0&&std::isfinite(n)&&n>0)bag.slots[i]={k,int(std::min(64.,n)),false};}
  const auto &f=data.get(u"favorites");
 if(f.type==J::Array)for(const auto &v:f.values)if(v.type==J::Number&&bag.index(v.number)&&bag.slots[size_t(v.number)])bag.slots[size_t(v.number)].favorite=true;
 }else for(size_t i=0;i<std::size(items::catalog);++i){const auto &v=data.get(web::u16(items::catalog[i].id));double n=numberValue(v);
 if(std::isfinite(n)&&n>0)bag.add(int(i),std::floor(n));}
 return bag;
}
inline J bagJson(const Inventory &bag){auto j=catalog::object(),f=catalog::array(),s=catalog::array();
 for(size_t i=0;i<bag.slots.size();++i){const auto &v=bag.slots[i];
 if(v&&v.n>0){s.values.push_back(catalog::json(std::string(items::catalog[v.id].id)+":"+std::to_string(v.n)));
 if(v.favorite)f.values.push_back(catalog::json(int(i)));}else s.values.emplace_back();}catalog::put(j,"v",catalog::json(3));catalog::put(j,"favorites",f);catalog::put(j,"slots",s);
 return j;}
struct Chest {std::string key;int cr=0;Inventory bag{LOCKER_SIZE};};
struct Resident {vestiges::Site site;watchroom::Guard guard;std::vector<Chest> chests;};
inline std::vector<Resident> fillVestiges(std::vector<vestiges::Site> list,uint32_t seed){
 std::vector<Resident> out;
 for(auto &q:list){const auto &v=vestiges::kindOf(q.kind);auto saved=q.stored;Resident live;live.guard=watchroom::newWatch(q.kind,saved.get(u"guardHP"),saved.get(u"guardDrop"),saved.get(u"guardPose"),saved.get(u"answer"));q.stored={};live.site=std::move(q);
  for(uint32_t ix=0;ix<2;++ix){Chest b;b.key="box"+std::to_string(ix);Rng r(seed^v.salt^((uint32_t(live.site.tx)+1)*0x9e3779b1u)^((ix+1)*0x45d9f3bu));
   if(v.lab)b.cr=1+int(std::floor(r.next()*3));else{b.bag.add(itemId("scrap"),1+std::floor(r.next()*4));std::vector<const char*>table=ix==0?std::vector<const char*>{"iron","copper"}:std::vector<const char*>{"copper","iron","crystal"};int id=itemId(table[size_t(std::floor(r.next()*table.size()))]);b.bag.add(id,1+std::floor(r.next()*3));}
   if(saved.truth()){const auto &rec=at(saved.get(u"boxes"),ix);
 if(v.lab){const auto &cr=rec.get(u"cr");b.cr=cr.type==J::Number&&std::isfinite(cr.number)&&std::floor(cr.number)==cr.number?int(std::min(double(b.cr),std::max(0.,cr.number))):0;}else{auto remain=loadBag(rec.get(u"bag"));
 for(auto &a:b.bag.slots)if(a){int n=std::min(a.n,remain.count(a.id));
 if(n)a.n=n;else a={};}}}
   live.chests.push_back(std::move(b));
  }out.push_back(std::move(live));
 }return out;
}
inline J saveVestiges(uint32_t systemSeed,const std::string &body,const std::vector<Resident> &ruins){
 auto j=catalog::object(),sites=catalog::array();catalog::put(j,"v",catalog::json(1));catalog::put(j,"seed",catalog::json(systemSeed));catalog::put(j,"body",catalog::json(body));
 for(const auto &r:ruins){auto s=catalog::object(),boxes=catalog::array();catalog::put(s,"kind",catalog::json(r.site.kind));catalog::put(s,"tx",catalog::json(r.site.tx));catalog::put(s,"ty",catalog::json(r.site.ty));catalog::put(s,"guardHP",catalog::json(r.guard.hp));
 if(!r.guard.answer.empty())catalog::put(s,"answer",catalog::json(r.guard.answer));
 if(r.guard.pose)catalog::put(s,"guardPose",watchroom::poseJson(*r.guard.pose));
 if(r.guard.drop)catalog::put(s,"guardDrop",watchroom::dropJson(*r.guard.drop));
 for(const auto &b:r.chests){auto box=catalog::object();catalog::put(box,vestiges::kindOf(r.site.kind).lab?"cr":"bag",vestiges::kindOf(r.site.kind).lab?catalog::json(b.cr):bagJson(b.bag));boxes.values.push_back(box);}catalog::put(s,"boxes",boxes);sites.values.push_back(s);}catalog::put(j,"sites",sites);
 return j;
}
struct Inside {std::string site,room;double x=0;bool orbital=false;};
struct Modal {bool chest=false;std::string key,side="box";double index=0;bool enemy=false,external=false,presentation=false;};
// References are borrowed only for the call. No view or box pointer may survive owner mutation.
struct Context {std::vector<Resident> &ruins;Inventory &inventory,&locker;double &credits;std::optional<Inside> &inside;Modal &modal;bool paused=false,invOpen=false,yard=false,shipFree=true,hab=false,ownerAccess=true;};
struct Box {Inventory *bag=nullptr;int *cr=nullptr;bool personal=false;};
inline Resident *currentRuin(const Context &s){if(!s.inside||s.inside->site.empty())return nullptr;
 for(auto &q:s.ruins)if(q.site.id==s.inside->site&&q.site.kind==s.inside->room)return &q;
 return nullptr;}
inline std::optional<Box> localBoxAt(const Context &s,const std::string &key){
 if(!s.inside||s.paused||s.invOpen||s.yard||s.inside->orbital||!s.shipFree||s.modal.external)return {};
 const auto &a=*s.inside;
 // The original enemy&&!site branch cannot resolve currentRuin; do not invent a fallback.
 if(s.modal.enemy&&a.site.empty())return {};
 if(key=="locker")return a.site.empty()&&a.room=="bunk"&&s.hab&&s.ownerAccess&&std::abs(a.x-PERSONAL_X)<=25?std::optional<Box>{Box{&s.locker,nullptr,true}}:std::nullopt;
 auto q=currentRuin(s);
 if(!q)return {};
 double x=key=="box0"?(q->site.kind=="lab"?145:137):key=="box1"?(q->site.kind=="lab"?280:258):INFINITY;
 if(std::abs(x-a.x)>25)return {};
 for(auto &b:q->chests)if(b.key==key)return Box{&b.bag,&b.cr,false};
 return {};
}
inline bool openBox(Context &s,const std::string &key){auto b=localBoxAt(s,key);
 if(!b)return false;
 Modal d;d.chest=true;d.presentation=true;d.key=key;
 for(size_t i=0;i<b->bag->slots.size();++i)if(b->bag->slots[i]){d.index=double(i);break;}
 s.modal=std::move(d);
 return true;}
struct View {std::vector<ItemStack> slots;bool cash=false,put=false,personal=false;Inventory *inventory=nullptr,*other=nullptr;int *credits=nullptr;};
inline std::optional<View> chestView(const Context &s){
 if(!s.modal.chest)return {};
 auto b=localBoxAt(s,s.modal.key);
 if(!b)return {};
 bool put=s.modal.side=="bag";
 if(put&&!b->personal)return {};
 bool cash=!b->personal&&s.inside&&s.inside->room=="lab";Inventory *inv=put?&s.inventory:b->bag;View v;v.cash=cash;v.put=put;v.personal=b->personal;v.inventory=inv;v.other=put?b->bag:&s.inventory;v.credits=b->cr;
 if(cash)v.slots={b->cr&&*b->cr?ItemStack{-2,*b->cr,false}:ItemStack{}};else v.slots=inv->slots;
 return v;
}
inline int moveBox(Context &s,double qty){
 auto v=chestView(s);
 if(!v||!safeInteger(s.modal.index)||!safeInteger(qty)||qty<1||s.modal.index<0||s.modal.index>=double(v->slots.size()))return 0;
 const auto &q=v->slots[size_t(s.modal.index)];
 if(q.id==-1||q.favorite)return 0;
 if(v->cash){int n=int(std::min(double(q.n),qty));
 if(!safeInteger(s.credits+n))return 0;
 s.credits+=n;*v->credits-=n;
 return n;}
 return v->inventory->transferAt(s.modal.index,*v->other,std::min(qty,double(Inventory::STACK)));
}
}
