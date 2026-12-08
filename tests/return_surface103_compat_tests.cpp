#define main return96_current103
#include "return96_tests.cpp"
#undef main
static std::string envelope103(const char*header,const catalog::J&j){auto b=web::stringify(j);return std::string(header)+"\n"+std::to_string(b.size())+"\n"+std::to_string(::crc32(0,reinterpret_cast<const Bytef*>(b.data()),uInt(b.size())))+"\n"+b;}
static catalog::J unseal103(const std::string&s){size_t p=0;for(int n=0;n<3;++n){p=s.find('\n',p);if(p==std::string::npos)throw std::runtime_error("fixture envelope");++p;}return web::Parser{s.substr(p)}.parse();}
int main(){try{
 char name[]="current103",small[]="--small";char*args[]={name,small};ck(return96_current103(2,args)==0,"103 final current-owner immediate096 regression");
 // Codec compatibility fixtures, deliberately not claims of chronological play.
 // Older Session1 accepts delay0..99 and any bounded heat0..cap while locked.
 auto base=purchase89();Adapter88 a{*base};release(a);ck(base->acceptDeparture(),"103 compatibility uses actual held station identity");auto original=Ar88::payload(*base);
 for(int variant=0;variant<4;++variant){auto j=original;auto station=unseal103(web::narrow(j.get(u"state").string));auto session=unseal103(web::narrow(station.get(u"session").string));double delay=variant&1?99.:4.25;double heat=variant&2?7.5:0.;
  for(auto key:{"live","origin"}){auto f=session.get(web::u16(key)),state=f.get(u"state"),v=state.get(u"vitals"),tool=f.get(u"tool");catalog::put(v,"shieldRechargeDelay",catalog::json(delay));catalog::put(state,"vitals",v);catalog::put(tool,"heat",catalog::json(heat));catalog::put(tool,"lock",catalog::json(1.25));catalog::put(f,"state",state);catalog::put(f,"tool",tool);catalog::put(session,key,f);}
  auto yardRaw=envelope103("VY-YARD-SESSION-1",session);ck(bool(yard::SessionArchive::decode(yardRaw)),"103 earlier Session bounds explicitly accepted, not a malformed archive");catalog::put(station,"session",catalog::json(yardRaw));auto sr=envelope103("VY-STATION-EXPEDITION-1",station);ck(bool(expedition::StationArchive::decode(sr)),"103 earlier Station record valid");catalog::put(j,"state",catalog::json(sr));auto owner=Ar88::decode(envelope103("VY-JOURNEY-1",j));ck(owner->beginReturn(),"103 do not tighten valid historical Session bounds during return adoption");
  ck(owner->returning().resources().state().shieldRechargeDelay==delay&&owner->returning().resources().tool()->heat()==heat,"103 complete original resource values preserved");
#ifdef VY103_CURRENT_VIEW
  auto view=owner->returning().surface();ck(view.shield().delay==delay&&view.tool().heat==heat&&view.tool().lock==1.25,"103 State projection copies broader Session bounds exactly, never normalizes or truncates");
#endif
  land93(*owner);ck(owner->cargoChange(Op88::FavoriteEva,coreSlot89(*owner)).changed,"103 joint publication remains available with codec-compatible values");auto bytes=Ar88::encode(*owner);auto re=Ar88::decode(bytes);ck(Ar88::encode(*re)==bytes,"103 broader bounds roundtrip with no schema change");
#ifdef VY103_CURRENT_VIEW
  ck(re->returning().surface().shield().delay==delay&&re->returning().surface().tool().heat==heat,"103 reloaded State retains exact codec resource values");
#endif
 }
 static_assert(std::is_nothrow_move_assignable_v<ship::Access> && std::is_nothrow_copy_assignable_v<ship::Passenger>,"Physical State publication must not allocate");
 std::cout<<"RETURN_SURFACE103_COMPAT_PASS checks="<<checks<<" pointerBits="<<sizeof(void*)*8<<" SESSION_BOUNDS_UNCHANGED=1\n";return 0;
}catch(const std::exception&e){std::cerr<<"RETURN_SURFACE103_COMPAT_FAIL "<<e.what()<<'\n';return 1;}}
