#pragma once
#include "actor_feedback.hpp"
#include "core.hpp"
#include "presentation_timing.hpp"
#include "edition.hpp"
#include "build_identity.hpp"
#include "habitat_record.hpp"
#include "beacon_record.hpp"
#include "field_notes.hpp"
#include "selene_record.hpp"
#include "grotto_record.hpp"
#include "habitat_visit.hpp"
#include "habitat_locker.hpp"
#include "habitat_name.hpp"
#include "cultivation.hpp"
#include "ecology.hpp"
#include "field_book.hpp"
#include "inventory.hpp"
#include "lava.hpp"
#include "planet_identity.hpp"
#include "catalog_origin.hpp"
#include "iolite_surface.hpp"
#include "vesperite.hpp"
#include "vestige_surface.hpp"
#include "vestige_rooms.hpp"
#include "meadow_surface.hpp"
#include "probe_surface.hpp"
#include "prairie_state.hpp"
#include "recovery.hpp"
#include "sail_state.hpp"
#include "scorch.hpp"
#include "combat.hpp"
#include "ship_access_state.hpp"
#include "thermoxite.hpp"
#include "water.hpp"
#include <array>
#include <cerrno>
#include <cstdlib>
#include <fcntl.h>
#include <filesystem>
#include <iomanip>
#include <optional>
#include <sstream>
#include <unistd.h>
namespace vy {
inline std::filesystem::path userDir(bool config) {
  const char *x = std::getenv(config ? "XDG_CONFIG_HOME" : "XDG_DATA_HOME");
  std::filesystem::path root;
  if (x && *x)
    root = x;
  else {
    const char *h = std::getenv("HOME");
    if (!h || !*h)
      throw std::runtime_error("HOME/XDG not configured");
    root = std::filesystem::path(h) / (config ? ".config" : ".local/share");
  }
  root /= config ? "voyager-native-prototype" : "voyager-native-dev-0.20";
  std::filesystem::create_directories(root);
  return root;
}
inline constexpr const char *mixKeys[] = {"master", "wind",  "weather", "ship", "jet",
                                          "life",   "field", "ui",      "music"};
inline constexpr std::array<int, 9> mixDefaults{{100, 25, 100, 100, 100, 100, 100, 100, 100}};
inline int percent(double v, int fallback = 100) {
  return std::isfinite(v) ? int(std::floor(clamp(v, 0., 100.) + .5)) : fallback;
}
// Internal raster sizes; never SDL window sizes. Logical UI remains 16:9.
// Stable on-disk IDs: 0..3 -> minimum; retired4 -> 800; 5/6 -> 800/960.
struct InternalResolution {
  int w, h;
};
inline constexpr std::array<InternalResolution, 3> internalResolutions{
    {{480, 272}, {800, 450}, {960, 540}}};
// Do not serialize vector positions: removing a choice must not renumber old IDs.
inline constexpr std::array<int,3> internalResolutionIds{{3,5,6}};
inline int resolutionDiskId(int index){return internalResolutionIds[clamp(index,0,int(internalResolutionIds.size())-1)];}
inline int resolutionFromDiskId(int id){return id<=3?0:id<=5?1:2;}
inline constexpr int defaultResolution = 0;
struct Config {
  uint32_t seed = 12345;
  std::string planetType = "normal";
  int planetExtra=0;
  bool catalogStart=false;
  bool catalogIolite=false;
  bool catalogWatch=false;
  bool catalogProbe=false;
  std::string catalogBody; // Empty: recommended start/native25. Explicit natural id: native26.
  int quality = 1, fps = 30, zoom = 100, resolution = defaultResolution;
  std::array<int, 9> levels = mixDefaults;
};
inline Config loadConfig(const std::filesystem::path &path) {
  Config c;
  std::ifstream in(path);
  std::string line;
  while (std::getline(in, line)) {
    std::istringstream row(line);
    std::string key;
    double v;
    if (!(row >> key))
      continue;
    if(key=="catalogProbe"){int mode;std::string tail;if((row>>mode)&&!(row>>tail)&&(mode==0||mode==1))c.catalogProbe=mode;continue;}
    if(key=="catalogWatch"){int mode;std::string tail;if((row>>mode)&&!(row>>tail)&&(mode==0||mode==1))c.catalogWatch=mode;continue;}
    if(key=="catalogIolite"){int mode;std::string tail;if((row>>mode)&&!(row>>tail)&&(mode==0||mode==1))c.catalogIolite=mode;continue;}
    if(key=="catalogBody"){
      std::string body,tail;if((row>>body)&&!(row>>tail)&&body.size()<=8)c.catalogBody=body=="-"?"":body;continue;
    }
    if(key=="catalogStart"){
      int mode;std::string tail;if((row>>mode)&&!(row>>tail)&&(mode==0||mode==1))c.catalogStart=mode;continue;
    }
    if(key=="planetExtra"){
      int extra;std::string tail;
      if((row>>extra)&&!(row>>tail)&&(extra==0||extra==96||extra==192||extra==320))c.planetExtra=extra;
      continue;
    }
    if (key == "planetType") {
      std::string text, extra;
      if ((row >> text) && !(row >> extra) && validPlanetType(text))
        c.planetType = text;
      continue;
    }
    if (key == "planetSeed") {
      std::string text;
      uint32_t value;
      if (row >> text && parseSeed(text, value))
        c.seed = value;
      continue;
    }
    if (!(row >> v) || !std::isfinite(v))
      continue;
    if (key == "quality")
      c.quality = int(clamp(v, 0., 5.));
    else if (key == "fps")
      c.fps = v == 0 || v == 45 || v == 60 ? int(v) : 30;
    else if (key == "internalResolution") {
      if (v == std::floor(v) && v >= 0 && v <= 6)
        c.resolution = resolutionFromDiskId(int(v));
    } else if (key == "zoom")
      c.zoom = int(std::floor(clamp(v, 75., 180.) + .5));
    else
      for (size_t i = 0; i < c.levels.size(); i++)
        if (key == mixKeys[i])
          c.levels[i] = percent(v);
  }
  return c;
}
inline Config loadConfig() {
  return loadConfig(userDir(true) / "settings.txt");
}
// Same-directory replacement: a failed write leaves the old save untouched.
inline void atomicWrite(const std::filesystem::path &path, const std::string &text) {
  auto tmp = path;
  tmp += ".tmp." + std::to_string(long(getpid()));
  int fd = ::open(tmp.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
  if (fd < 0)
    throw std::runtime_error("Cannot create " + tmp.string());
  try {
    size_t offset = 0;
    while (offset < text.size()) {
      ssize_t n = ::write(fd, text.data() + offset, text.size() - offset);
      if (n < 0 && errno == EINTR)
        continue;
      if (n <= 0)
        throw std::runtime_error("Cannot write " + tmp.string());
      offset += size_t(n);
    }
    if (::fsync(fd))
      throw std::runtime_error("Cannot sync " + tmp.string());
    int result = ::close(fd);
    fd = -1;
    if (result)
      throw std::runtime_error("Cannot close " + tmp.string());
    std::filesystem::rename(tmp, path);
    int dir = ::open(path.parent_path().c_str(), O_RDONLY | O_DIRECTORY);
    if (dir >= 0) {
      (void)::fsync(dir);
      ::close(dir);
    }
  } catch (...) {
    if (fd >= 0)
      ::close(fd);
    std::error_code ec;
    std::filesystem::remove(tmp, ec);
    throw;
  }
}
inline void saveConfig(const Config &c, const std::filesystem::path &path) {
  std::ostringstream out;
  out << "quality " << c.quality << "\nfps " << c.fps << "\nzoom " << c.zoom << '\n';
  out << "internalResolution " << resolutionDiskId(c.resolution)
      << '\n';
  if (!validPlanetType(c.planetType))
    throw std::runtime_error("Invalid planet recipe");
  out << "planetType " << c.planetType << '\n';
  if(c.planetExtra!=0&&c.planetExtra!=96&&c.planetExtra!=192&&c.planetExtra!=320)throw std::runtime_error("Invalid test horizon");
  out << "planetExtra " << c.planetExtra << '\n';
  if(c.catalogStart)catalog::selectedOrigin(c.seed,c.catalogBody);
  if(c.catalogBody.size()>8||c.catalogBody.find_first_of(" \t\r\n")!=std::string::npos)throw std::runtime_error("Invalid catalogue body preference");
  out << "catalogProbe " << int(c.catalogProbe) << '\n';
  out << "catalogWatch " << int(c.catalogWatch) << '\n';
  out << "catalogIolite " << int(c.catalogIolite) << '\n';
  out << "catalogStart " << int(c.catalogStart) << '\n';
  out << "catalogBody " << (c.catalogBody.empty()?"-":c.catalogBody) << '\n';
  out << "planetSeed " << c.seed << '\n';
  for (size_t i = 0; i < c.levels.size(); i++)
    out << mixKeys[i] << ' ' << c.levels[i] << '\n';
  atomicWrite(path, out.str());
}
inline void saveConfig(const Config &c) {
  saveConfig(c, userDir(true) / "settings.txt");
}
// Native formats 1-18. v18 lake frost and fall origin; v17 finite warm water and swim continuation;
// legacy stays dry. v16 additional heat overlay, legacy absence preserved. v15 field book; no
// retroactive unread seeding. v14 physical velaria continuation. v13 primary terrestrial fauna
// continuation. v12 natural relief stamp. v11 finite boot marks. v8 access; v9 generated flora; v10
// planted trees with exact growth time.
struct SaveMeta {
  std::optional<vy::grotto::Record> grotto; // v43 gruta ledger (1.8.1 visit blob); wrapper only.
  std::optional<selene201::Record> selene;
  std::optional<notes200::Record> fieldNotes;
  std::optional<beacon198::Record> beacon;
  std::optional<std::string> habitatName; //167 per-world, not player/region identity.
  std::optional<Inventory> habitatLocker; //166 environmental stock, not portable Session storage.
  std::optional<habitat165::Visit> habitatVisit;
  std::optional<habitat164::Record> habitat; //164 environmental, never portable stock.
  std::optional<int64_t> credits; //160 portable initial account / zero in inert histories.
  std::optional<rooms::Record> rooms;
  std::optional<ruins::Record> ruins; // Native31 explicit exterior presence, including empty.
  PlanetIdentity identity;
  std::optional<vesper::Record> geodes; // Complete Native30, absence in1–29 preserved.
  std::optional<probes::Record> probes; // Native29 explicit probe placement and sleep policy.
  std::optional<meadow::Record> meadow; // native28 watch presence or confirmed absence.
  std::optional<io::Record> iolite; // native27 only, never seeded during a historical load.
  std::optional<catalog::Origin> origin; // v25 recommended or v26 selected body; absent in local games.
  std::optional<Inventory> inventory, cargoHold;
  std::optional<double> surfaceShipX;
  std::optional<ship::AccessState> access;
  std::optional<ecology::State> flora;
  std::optional<cultivation::Garden> garden;
  std::optional<feedback::Record> trail;
  std::optional<bool>
      relief; // v12: immutable natural-map edition1 allowed; false preserves historical absence.
  std::optional<prairie::Life> prairie; // Missing in1-12: preserve absence.
  std::optional<sail::Flock> sails;     // Absent in1-13: no retroactive birds.
  std::optional<std::pair<recovery::State, recovery::Vital>> returns;
  std::optional<combat::Field> combat;
  std::optional<scorch::Marks> scorch; // v21 visual memory; no damage state.
  std::optional<water::Flow> lava;
  bool inLava = false;              // v20; absent means no retroactive hot volume.
  std::optional<water::Flow> water; // v17; missing legacy is dry, never reseeded.
  std::optional<heat::Record> heat; // v16 overlay; missing in1-15 is never seeded.
  std::optional<book::Record> book; // v15; earlier native records seed current stocks as read.
  int64_t timestamp = 0;
  int64_t saveOrder = 0; // 1.8.2 · sólo desempata escrituras en el mismo milisegundo; no sustituye al reloj
  std::optional<std::string> bornEdition; // 1.8.2 · createdWith: sello de la edición con la que nació la partida; se conserva entre reescrituras
  std::optional<std::string> writerEdition; // 1.8.2 · version: sello de la edición que escribió la partida
  double clock = 0, played = 0, cameraX = 0, cameraY = 0;
  std::vector<uint8_t> thumb; // 53 x 30 RGB; no external sidecar or executable data
};
struct SaveRecord {
  int version = 1, cols = 0, rows = 0;
  int grottoLayout = 0; //43 wraps native3..42, never another43.
  int seleneLayout = 0; //42 wraps31..41, never another42.
  int notesLayout = 0; //41 wraps exactly31..40, never another41.
  int beaconLayout = 0; //39 wraps complete31..38 once.
  int habitatNameLayout = 0; //38 wraps only35/36/37.
  int habitatLockerLayout = 0; //37 inner exactly35 or36.
  bool habitatVisitLayout = false; //36 requires exactly35 inside, never recursive36.
  int habitatLayout = 0; //35 only: outer layout25..34; nativeLayout still belongs exclusively to34.
  int nativeLayout = 0; //34 only: literal inner Native25..33, never a nested wrapper.
  uint32_t seed = 0;
  double x = 0, y = 0, fuel = 0;
  int items[5] = {};
  std::vector<size_t> broken;
  SaveMeta meta;
  Player motion;
};
inline uint64_t saveChecksum(const std::string &s) {
  uint64_t h = 14695981039346656037ull;
  for (unsigned char c : s) {
    h ^= c;
    h *= 1099511628211ull;
  }
  return h;
}
inline void validateHabitatName(const SaveMeta&m){if(m.habitatName&&(!m.habitat||m.habitat->t!=1||!habitat167::canonical(*m.habitatName)))throw std::runtime_error("Invalid per-world N01 name");}
inline void validateHabitatLocker(const SaveMeta&m){
 if(!m.habitatLocker)return;habitat166::validate(*m.habitatLocker);
 if(!m.habitat||m.habitat->t!=1)throw std::runtime_error("Locker without completed N01");
}
inline void validateHabitatVisit(const SaveMeta&m){
 if(!m.habitatVisit)return;habitat165::validate(*m.habitatVisit);
 if(!m.habitat||m.habitat->t!=1||!m.access||!m.access->access.free()||!m.returns||!m.returns->first.enabled||m.returns->first.phase||!m.returns->second.enabled||m.returns->second.health<=0||(m.rooms&&m.rooms->inside))throw std::runtime_error("Habitat visit has no free completed owner");
}
inline void validateBeacon(const SaveMeta&m,const std::vector<size_t>&broken={}){
 if(!m.beacon)return;if(!m.origin||!m.ruins)throw std::runtime_error("B03 missing full origin/exteriors");auto base=regenerate(m.identity);beacon198::validate(*m.beacon,base,*m.origin,*m.ruins);
 if(m.habitat&&beacon::beaconReserve(base.world,m.beacon->site,m.habitat->x,68))throw std::runtime_error("N01 overlaps B03 reserve");
 for(auto k:broken)if(k>=base.world.tiles.size()||beacon198::foot(base.world,&*m.beacon,int(k%base.world.cols),int(k/base.world.cols),base.world.surface))throw std::runtime_error("B03 protected support excavated");
}
inline void validateNotes(const SaveMeta&m){if(!m.fieldNotes)return;if(!m.origin||!m.ruins)throw std::runtime_error("Field notes need origin and exteriors");auto base=regenerate(m.identity);notes200::validate(*m.fieldNotes,base.world,*m.origin,*m.ruins,m.beacon);}
inline void validateSelene(const SaveMeta&m){if(!m.selene)return;if(!m.origin||!m.ruins||!m.geodes||!m.iolite||!m.heat)throw std::runtime_error("Selene needs complete origin/geology");auto base=regenerate(m.identity);selene201::validate(*m.selene,base,*m.origin);if(m.habitat&&selene201::reserve(base.world,*m.selene,m.habitat->x,73))throw std::runtime_error("N01 overlaps Selene reserve");}
inline void validateGrotto(const SaveMeta&m){if(!m.grotto)return;auto base=regenerate(m.identity);grotto201::validate(*m.grotto,base);}
inline SaveRecord parsePrototype(const std::string &raw, const std::optional<vy::grotto::Record> *rim = nullptr) {
  if (raw.size() > 4 * 1024 * 1024)
    throw std::runtime_error("Save too large");
  if(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 43\n",0)==0){
    auto end=raw.find("\nNATIVE_BYTES ");if(end==std::string::npos)throw std::runtime_error("Missing grotto payload");auto line=raw.find('\n',end+1);if(line==std::string::npos)throw std::runtime_error("Missing grotto bytes");std::string tag;size_t bytes;uint64_t checksum;std::istringstream h(raw.substr(end+1,line-end-1));
    if(!(h>>tag>>bytes>>checksum)||tag!="NATIVE_BYTES"||!bytes||bytes!=raw.size()-line-1)throw std::runtime_error("Invalid grotto size");h>>std::ws;if(!h.eof())throw std::runtime_error("Trailing grotto header");auto inner=raw.substr(line+1);std::istringstream ih(inner);int version=0;ih>>tag>>version;
    if(!ih||tag!="VOYAGER-NATIVE-PROTOTYPE"||version<3||version>42||saveChecksum(raw.substr(0,end)+"\n"+inner)!=checksum)throw std::runtime_error("Invalid grotto inner/checksum");std::istringstream ext(raw.substr(28,end-28));std::optional<vy::grotto::Record> grotto=grotto201::read(ext);ext>>std::ws;if(!ext.eof())throw std::runtime_error("Trailing grotto fields");auto r=parsePrototype(inner,&grotto);r.meta.grotto=std::move(grotto);validateGrotto(r.meta);r.grottoLayout=r.version;r.version=43;return r;
  }
  if(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 42\n",0)==0){
    auto end=raw.find("\nNATIVE_BYTES ");if(end==std::string::npos)throw std::runtime_error("Missing Selene payload");auto line=raw.find('\n',end+1);if(line==std::string::npos)throw std::runtime_error("Missing Selene bytes");std::string tag;size_t bytes;uint64_t checksum;std::istringstream h(raw.substr(end+1,line-end-1));
    if(!(h>>tag>>bytes>>checksum)||tag!="NATIVE_BYTES"||!bytes||bytes!=raw.size()-line-1)throw std::runtime_error("Invalid Selene size");h>>std::ws;if(!h.eof())throw std::runtime_error("Trailing Selene header");auto inner=raw.substr(line+1);std::istringstream ih(inner);int version=0;ih>>tag>>version;
    if(!ih||tag!="VOYAGER-NATIVE-PROTOTYPE"||version<31||version>41||saveChecksum(raw.substr(0,end)+"\n"+inner)!=checksum)throw std::runtime_error("Invalid Selene inner/checksum");auto r=parsePrototype(inner,rim);std::istringstream ext(raw.substr(28,end-28));r.meta.selene=selene201::read(ext,r.meta.identity.options.seed);ext>>std::ws;if(!ext.eof())throw std::runtime_error("Trailing Selene fields");validateSelene(r.meta);r.seleneLayout=r.version;r.version=42;return r;
  }
  if(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 41\n",0)==0){
    auto end=raw.find("\nNATIVE_BYTES ");if(end==std::string::npos)throw std::runtime_error("Missing field notes payload");auto line=raw.find('\n',end+1);if(line==std::string::npos)throw std::runtime_error("Missing field notes bytes");std::string tag;size_t bytes;uint64_t checksum;std::istringstream h(raw.substr(end+1,line-end-1));
    if(!(h>>tag>>bytes>>checksum)||tag!="NATIVE_BYTES"||!bytes||bytes!=raw.size()-line-1)throw std::runtime_error("Invalid field notes size");h>>std::ws;if(!h.eof())throw std::runtime_error("Trailing field notes header");auto inner=raw.substr(line+1);std::istringstream ih(inner);int version=0;ih>>tag>>version;
    if(!ih||tag!="VOYAGER-NATIVE-PROTOTYPE"||version<31||version>40||saveChecksum(raw.substr(0,end)+"\n"+inner)!=checksum)throw std::runtime_error("Invalid field notes inner/checksum");auto r=parsePrototype(inner,rim);std::istringstream ext(raw.substr(28,end-28));r.meta.fieldNotes=notes200::read(ext);ext>>std::ws;if(!ext.eof())throw std::runtime_error("Trailing field notes rows");validateNotes(r.meta);r.notesLayout=r.version;r.version=41;return r;
  }
  if(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 39\n",0)==0||raw.rfind("VOYAGER-NATIVE-PROTOTYPE 40\n",0)==0){
    bool signals=raw.rfind("VOYAGER-NATIVE-PROTOTYPE 40\n",0)==0;
    auto end=raw.find("\nNATIVE_BYTES ");if(end==std::string::npos)throw std::runtime_error("Missing B03 payload");auto line=raw.find('\n',end+1);if(line==std::string::npos)throw std::runtime_error("Missing B03 bytes");std::string tag;size_t bytes;uint64_t checksum;std::istringstream h(raw.substr(end+1,line-end-1));
    if(!(h>>tag>>bytes>>checksum)||tag!="NATIVE_BYTES"||!bytes||bytes!=raw.size()-line-1)throw std::runtime_error("Invalid B03 size");h>>std::ws;if(!h.eof())throw std::runtime_error("Trailing B03 header");auto inner=raw.substr(line+1);std::istringstream ih(inner);int version=0;ih>>tag>>version;
    if(!ih||tag!="VOYAGER-NATIVE-PROTOTYPE"||version<31||version>38||saveChecksum(raw.substr(0,end)+"\n"+inner)!=checksum)throw std::runtime_error("Invalid B03 inner/checksum");auto r=parsePrototype(inner,rim);std::istringstream ext(raw.substr(28,end-28));auto rec=beacon198::read(ext,r.cols,r.rows,signals);ext>>std::ws;if(!ext.eof())throw std::runtime_error("Trailing B03 fields");
    if(!r.meta.origin||!r.meta.ruins)throw std::runtime_error("B03 missing origin");rec.site=beacon198::canonical(rec,regenerate(r.meta.identity),*r.meta.origin,*r.meta.ruins);r.meta.beacon=std::move(rec);validateBeacon(r.meta,r.broken);r.beaconLayout=r.version;r.version=signals?40:39;return r;
  }
  if(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 38\n",0)==0){
    auto end=raw.find("\nNATIVE_BYTES ");if(end==std::string::npos)throw std::runtime_error("Missing name payload");std::istringstream ext(raw.substr(28,end-28));std::string tag,name;int rev;
    if(!(ext>>tag>>rev>>std::quoted(name))||tag!="HABNAME38"||rev!=1||!habitat167::canonical(name))throw std::runtime_error("Invalid name row");ext>>std::ws;if(!ext.eof())throw std::runtime_error("Trailing name fields");
    auto line=raw.find('\n',end+1);if(line==std::string::npos)throw std::runtime_error("Missing name bytes");std::istringstream head(raw.substr(end+1,line-end-1));size_t bytes;uint64_t checksum;
    if(!(head>>tag>>bytes>>checksum)||tag!="NATIVE_BYTES"||!bytes||bytes!=raw.size()-line-1)throw std::runtime_error("Invalid name size");head>>std::ws;if(!head.eof())throw std::runtime_error("Trailing name header");auto inner=raw.substr(line+1);
    if((inner.rfind("VOYAGER-NATIVE-PROTOTYPE 35\n",0)!=0&&inner.rfind("VOYAGER-NATIVE-PROTOTYPE 36\n",0)!=0&&inner.rfind("VOYAGER-NATIVE-PROTOTYPE 37\n",0)!=0)||saveChecksum(raw.substr(0,end)+"\n"+inner)!=checksum)throw std::runtime_error("Invalid name inner/checksum");auto r=parsePrototype(inner,rim);r.meta.habitatName=std::move(name);validateHabitatName(r.meta);r.habitatNameLayout=r.version;r.version=38;return r;
  }
  if(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 37\n",0)==0){
    auto end=raw.find("\nNATIVE_BYTES ");if(end==std::string::npos)throw std::runtime_error("Missing locker payload");
    std::istringstream ext(raw.substr(28,end-28));std::string tag;int rev;Inventory locker(8);
    if(!(ext>>tag>>rev)||tag!="HABLOCKER37"||rev!=1)throw std::runtime_error("Invalid locker header");
    for(auto&a:locker.slots){int favorite;if(!(ext>>a.id>>a.n>>favorite)||(favorite!=0&&favorite!=1))throw std::runtime_error("Invalid locker row");a.favorite=bool(favorite);}
    habitat166::validate(locker);ext>>std::ws;if(!ext.eof())throw std::runtime_error("Trailing locker fields");
    auto line=raw.find('\n',end+1);if(line==std::string::npos)throw std::runtime_error("Missing locker bytes");std::istringstream head(raw.substr(end+1,line-end-1));size_t bytes;uint64_t checksum;
    if(!(head>>tag>>bytes>>checksum)||tag!="NATIVE_BYTES"||!bytes||bytes!=raw.size()-line-1)throw std::runtime_error("Invalid locker size");head>>std::ws;if(!head.eof())throw std::runtime_error("Trailing locker header");
    auto inner=raw.substr(line+1);if((inner.rfind("VOYAGER-NATIVE-PROTOTYPE 35\n",0)!=0&&inner.rfind("VOYAGER-NATIVE-PROTOTYPE 36\n",0)!=0)||saveChecksum(raw.substr(0,end)+"\n"+inner)!=checksum)throw std::runtime_error("Invalid locker inner/checksum");
    auto r=parsePrototype(inner,rim);r.meta.habitatLocker=std::move(locker);validateHabitatLocker(r.meta);r.habitatLockerLayout=r.version;r.version=37;return r;
  }
  if(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 36\n",0)==0){
    auto end=raw.find("\nNATIVE_BYTES ");if(end==std::string::npos)throw std::runtime_error("Missing habitat visit payload");
    std::istringstream ext(raw.substr(28,end-28));std::string tag;int rev,room;habitat165::Visit a;
    if(!(ext>>tag>>rev>>room>>a.x>>a.direction)||tag!="HABVISIT36"||rev!=1||(room!=0&&room!=1))throw std::runtime_error("Invalid habitat visit header");a.bunk=room;a.flash=.2;habitat165::validate(a);ext>>std::ws;if(!ext.eof())throw std::runtime_error("Trailing habitat visit fields");
    auto line=raw.find('\n',end+1);if(line==std::string::npos)throw std::runtime_error("Missing habitat visit bytes");std::istringstream head(raw.substr(end+1,line-end-1));size_t bytes;uint64_t checksum;
    if(!(head>>tag>>bytes>>checksum)||tag!="NATIVE_BYTES"||!bytes||bytes!=raw.size()-line-1)throw std::runtime_error("Invalid habitat visit payload size");head>>std::ws;if(!head.eof())throw std::runtime_error("Trailing habitat visit header");
    auto inner=raw.substr(line+1);if(inner.rfind("VOYAGER-NATIVE-PROTOTYPE 35\n",0)!=0||saveChecksum(raw.substr(0,end)+"\n"+inner)!=checksum)throw std::runtime_error("Invalid habitat visit inner/checksum");
    auto r=parsePrototype(inner,rim);r.meta.habitatVisit=a;validateHabitatVisit(r.meta);r.habitatVisitLayout=true;r.version=36;return r;
  }
  if(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 35\n",0)==0){
    auto end=raw.find("\nNATIVE_BYTES ");if(end==std::string::npos)throw std::runtime_error("Missing habitat payload");
    std::istringstream ext(raw.substr(28,end-28));std::string tag;int rev;uint64_t seed;habitat164::Record h;
    if(!(ext>>tag>>rev>>seed>>h.body>>h.x>>h.y>>h.feet[0]>>h.feet[1]>>h.feet[2]>>h.feet[3]>>h.door>>h.t)||tag!="HABITAT35"||rev!=1||seed>UINT32_MAX||h.body.size()>8)throw std::runtime_error("Invalid habitat header");h.seed=uint32_t(seed);ext>>std::ws;if(!ext.eof())throw std::runtime_error("Trailing habitat fields");
    auto line=raw.find('\n',end+1);if(line==std::string::npos)throw std::runtime_error("Missing habitat bytes");std::istringstream head(raw.substr(end+1,line-end-1));size_t bytes;uint64_t checksum;
    if(!(head>>tag>>bytes>>checksum)||tag!="NATIVE_BYTES"||!bytes||bytes!=raw.size()-line-1)throw std::runtime_error("Invalid habitat payload size");head>>std::ws;if(!head.eof())throw std::runtime_error("Trailing habitat payload header");
    auto inner=raw.substr(line+1);std::istringstream layoutHead(inner);int layout;if(!(layoutHead>>tag>>layout)||tag!="VOYAGER-NATIVE-PROTOTYPE"||layout<25||layout>34)throw std::runtime_error("Invalid habitat inner layout");
    if(saveChecksum(raw.substr(0,end)+"\n"+inner)!=checksum)throw std::runtime_error("Habitat checksum mismatch");
    auto r=parsePrototype(inner,rim);habitat164::validate(h,r.meta.origin,r.cols*TILE,r.rows*TILE);r.habitatLayout=r.version;r.version=35;r.meta.habitat=std::move(h);return r;
  }
  if(raw.rfind("VOYAGER-NATIVE-PROTOTYPE 34\n",0)==0){
    auto end=raw.find("\nNATIVE_BYTES ");if(end==std::string::npos)throw std::runtime_error("Missing portable payload");
    std::istringstream extension(raw.substr(std::string("VOYAGER-NATIVE-PROTOTYPE 34\n").size(),end-std::string("VOYAGER-NATIVE-PROTOTYPE 34\n").size()));std::string tag;int rev;int64_t credits;int n;
    if(!(extension>>tag>>rev>>credits>>n)||tag!="PORTABLE34"||rev!=1||credits<0||credits>rooms::CREDIT_LIMIT||n< -1||n>4096)throw std::runtime_error("Invalid portable header");
    std::optional<std::vector<std::array<int,2>>> cash;
    if(n>=0){cash.emplace();for(int k=0;k<n;++k){std::array<int,2>a;if(!(extension>>a[0]>>a[1])||a[0]<0||a[0]>3||a[1]<0||a[1]>3)throw std::runtime_error("Invalid L07 cash row");cash->push_back(a);}}
    extension>>std::ws;if(!extension.eof())throw std::runtime_error("Trailing portable fields");
    auto line=raw.find('\n',end+1);if(line==std::string::npos)throw std::runtime_error("Missing portable bytes");std::istringstream header(raw.substr(end+1,line-end-1));size_t bytes;uint64_t checksum;
    if(!(header>>tag>>bytes>>checksum)||tag!="NATIVE_BYTES"||bytes!=raw.size()-line-1||!bytes)throw std::runtime_error("Invalid portable payload size");header>>std::ws;if(!header.eof())throw std::runtime_error("Trailing payload header");
    auto inner=raw.substr(line+1);std::istringstream head(inner);int layout;if(!(head>>tag>>layout)||tag!="VOYAGER-NATIVE-PROTOTYPE"||layout<25||layout>33)throw std::runtime_error("Invalid nested Native layout");
    // Cover ALL outer fields as well as the inner ledger; CRC is not authenticity.
    if(saveChecksum(raw.substr(0,end)+"\n"+inner)!=checksum)throw std::runtime_error("Portable checksum mismatch");
    auto r=parsePrototype(inner,rim);r.nativeLayout=r.version;r.version=34;r.meta.credits=credits;
    if(cash){if(!r.meta.rooms)throw std::runtime_error("L07 without rooms");r.meta.rooms->cash=std::move(cash);}
    rooms::validateCash(r.meta.credits,r.meta.rooms?&*r.meta.rooms:nullptr,r.meta.ruins?&*r.meta.ruins:nullptr,r.meta.origin?std::optional<uint32_t>{catalog::originBody(*r.meta.origin).seed}:std::nullopt);return r;
  }
  std::istringstream in(raw);
  SaveRecord r;
  std::string tag, seedText;
  if (!(in >> tag >> r.version) || tag != "VOYAGER-NATIVE-PROTOTYPE" ||
      (r.version != 1 && r.version != 2 && r.version != 3 && r.version != 4 && r.version != 5 &&
       r.version != 6 && r.version != 7 && r.version != 8 && r.version != 9 && r.version != 10 &&
       r.version != 11 && r.version != 12 && r.version != 13 && r.version != 14 &&
       r.version != 15 && r.version != 16 && r.version != 17 && r.version != 18 &&
       r.version != 19 && r.version != 20 && r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
      !(in >> seedText >> r.cols >> r.rows) || !parseSeed(seedText, r.seed) || r.cols < 16 ||
      r.rows < 16 || r.cols > 4096 || r.rows > 4096 || int64_t(r.cols) * r.rows > 1000000 ||
      !(in >> r.x >> r.y >> r.fuel) || !std::isfinite(r.x) || !std::isfinite(r.y) ||
      !std::isfinite(r.fuel) || r.x < 0 || r.x >= r.cols * 16. || r.y < 0 || r.y > r.rows * 16. ||
      r.fuel < 0 || r.fuel > 100)
    throw std::runtime_error("Invalid native save header");
  for (auto &v : r.items)
    if (!(in >> v) || v < 0 || v > 1000000)
      throw std::runtime_error("Invalid inventory");
  size_t count;
  if (!(in >> count) || count > size_t(r.cols) * r.rows)
    throw std::runtime_error("Invalid edits");
  std::vector<bool> seen(size_t(r.cols) * r.rows);
  for (size_t i = 0; i < count; i++) {
    size_t n;
    if (!(in >> n) || n >= seen.size() || seen[n])
      throw std::runtime_error("Invalid or duplicate edit");
    seen[n] = true;
    r.broken.push_back(n);
  }
  if (r.version >= 3) {
    auto &id = r.meta.identity;
    auto &o = id.options;
    o.seed = r.seed;
    o.width = r.cols;
    if (!(in >> tag >> id.revision >> o.baseWidth >> o.air >> o.ground >> o.type >> id.terrain) ||
        tag != "PLANET3" || o.air + int64_t(o.ground) != r.rows)
      throw std::runtime_error("Invalid planet identity");
    validateIdentity(id);
  }
  if (r.version >= 4) {
    auto &p = r.motion;
    int latch, ground;
    if (!(in >> tag >> p.vx >> p.vy >> p.facing >> p.phase >> p.t >> p.prep >> p.buffer >>
          p.power >> p.walk >> p.air >> p.fly >> p.crouch >> p.land >> p.impact >> latch >>
          ground) ||
        tag != "EVA4" || (ground != 0 && ground != 1) || (latch != 0 && latch != 1) ||
        (p.facing != -1 && p.facing != 1))
      throw std::runtime_error("Invalid EVA kinematics");
    for (double v : {p.vx, p.vy, p.phase, p.t, p.prep, p.buffer, p.power, p.walk, p.air, p.fly,
                     p.crouch, p.land, p.impact})
      if (!std::isfinite(v))
        throw std::runtime_error("Non-finite EVA kinematics");
    if (std::abs(p.vx) > 1000 || std::abs(p.vy) > 1000 || p.phase < 0 || p.phase > 1e12 ||
        p.t < 0 || p.t > 1e12 || p.prep < 0 || p.prep > .166 || p.buffer < 0 || p.buffer > .18 ||
        p.land < 0 || p.land > .25)
      throw std::runtime_error("EVA kinematics out of range");
    for (double v : {p.power, p.walk, p.air, p.fly, p.crouch, p.impact})
      if (v < 0 || v > 1)
        throw std::runtime_error("Invalid EVA blend");
    p.jetLatch = latch;
    p.onGround = ground;
  }
  if (r.version >= 5) {
    int size;
    if (!(in >> tag >> size) || tag != "PACK5" || size != 16)
      throw std::runtime_error("Invalid backpack size");
    Inventory bag;
    for (auto &slot : bag.slots) {
      int fav;
      if (!(in >> slot.id >> slot.n >> fav) || (fav != 0 && fav != 1))
        throw std::runtime_error("Invalid backpack slot");
      slot.favorite = fav;
    }
    if (!bag.valid())
      throw std::runtime_error("Invalid backpack stack");
    for (int i = 0; i < 5; ++i)
      if (bag.count(bagItemIds[i]) != r.items[i])
        throw std::runtime_error("Backpack projection mismatch");
    r.meta.inventory = std::move(bag);
  }
  if (r.version >= 6) {
    int size;
    if (!(in >> tag >> size) || tag != "CARGO6" || size != 32)
      throw std::runtime_error("Invalid cargo size");
    Inventory hold(32);
    for (auto &slot : hold.slots) {
      int fav;
      if (!(in >> slot.id >> slot.n >> fav) || (fav != 0 && fav != 1))
        throw std::runtime_error("Invalid cargo slot");
      slot.favorite = fav;
    }
    if (!hold.valid())
      throw std::runtime_error("Invalid cargo stack");
    r.meta.cargoHold = std::move(hold);
  }
  if (r.version >= 7) {
    std::string phase;
    double x;
    if (!(in >> tag >> phase >> x) || tag != "SHIP7" || phase != "outside" || !std::isfinite(x) ||
        x < 0 || x >= r.cols * TILE)
      throw std::runtime_error("Invalid surface Alondra");
    r.meta.surfaceShipX = x;
  }
  if (r.version >= 8) {
    ship::AccessState v;
    auto &s = v.access;
    int moored;
    if (!(in >> tag >> s.phase >> s.x >> s.y >> s.clock >> s.elapsed >> s.fuel >> s.ramp >>
          s.hatch >> s.pilot >> s.stuck >> s.lastDelta >> moored) ||
        tag != "ACCESS8" || moored != 0 || !(in >> tag >> v.evaScale >> v.fallStartY) ||
        tag != "PASSENGER8")
      throw std::runtime_error("Invalid native ground access");
    ship::validateAccessState(v, r.cols * TILE, r.rows * TILE, *r.meta.surfaceShipX);
    r.meta.access = v;
  }
  if (r.version >= 9) {
    ecology::State f;
    std::string random;
    if (!(in >> tag >> random >> f.trees >> f.plants) || tag != "FLORA9" ||
        !parseSeed(random, f.random) || f.trees > 1000000 || f.plants > 1000000)
      throw std::runtime_error("Invalid native flora header");
    auto cuts = [&](const char *expected, size_t total, auto &out) {
      size_t n;
      if (!(in >> tag >> n) || tag != expected || n > total)
        throw std::runtime_error("Invalid native flora cuts");
      for (size_t i = 0; i < n; ++i) {
        size_t index;
        if (!(in >> index))
          throw std::runtime_error("Missing native flora index");
        out.push_back(index);
      }
    };
    cuts("TREECUT9", f.trees, f.cutTrees);
    cuts("PLANTCUT9", f.plants, f.cutPlants);
    ecology::validate(f);
    r.meta.flora = std::move(f);
  }
  if (r.version >= 10) {
    cultivation::Garden g;
    size_t n;
    if (!(in >> tag >> n) || tag != "PLANTED10" || n > size_t(r.cols))
      throw std::runtime_error("Invalid planted tree count");
    for (size_t i = 0; i < n; ++i) {
      cultivation::Planted t;
      if (!(in >> t.column >> t.kind >> t.phase >> t.time))
        throw std::runtime_error("Missing planted tree record");
      g.push_back(t);
    }
    cultivation::validate(g, r.cols);
    r.meta.garden = std::move(g);
  }
  if (r.version >= 11) {
    size_t n;
    if (!(in >> tag >> n) || tag != "BOOTS11" || n > 160)
      throw std::runtime_error("Invalid boot trail count");
    feedback::Record rows;
    for (size_t i = 0; i < n; ++i) {
      feedback::Row row;
      for (auto &v : row)
        if (!(in >> v))
          throw std::runtime_error("Missing boot mark");
      rows.push_back(row);
    }
    feedback::validate(rows, r.cols, r.rows);
    r.meta.trail = std::move(rows);
  }
  if (r.version >= 12) {
    int edition, cols, rows;
    uint64_t seed;
    if (!(in >> tag >> edition >> seed >> cols >> rows) || tag != "RELIEF12" ||
        (edition != 0 && edition != 1) ||
        (edition == 1 && (seed != r.seed || cols != r.cols || rows != r.rows)) ||
        (edition == 0 && (seed != 0 || cols != 0 || rows != 0)))
      throw std::runtime_error("Invalid natural relief stamp");
    r.meta.relief = edition == 1;
  }
  if (r.version >= 13)
    r.meta.prairie = prairie::read(in, regenerate(r.meta.identity));
  if(r.meta.prairie && r.meta.prairie->pocketTx && r.version<24)
    throw std::runtime_error("Pocket continuation needs native24");
  if (r.version >= 14) {
    auto base = regenerate(r.meta.identity);
    r.meta.sails = sail::read(in, base, *r.meta.prairie, base.trees.size() + r.meta.garden->size());
  }
  if (r.version >= 15)
    r.meta.book = book::read(in);
  if (r.version >= 16) {
    r.meta.heat = heat::read(in);
    heat::validate(*r.meta.heat, regenerate(r.meta.identity), *r.meta.surfaceShipX);
  }
  if(r.version>=27)r.meta.iolite=io::read(in,regenerate(r.meta.identity).world);
  int ecologyLayout=r.version;
  if(r.version>=30)r.meta.geodes=vesper::read(in,regenerate(r.meta.identity).world,ecologyLayout);
  if(r.version>=31)r.meta.ruins=ruins::read(in,regenerate(r.meta.identity).world);
  if(r.version>=32){r.meta.rooms=rooms::read(in,*r.meta.ruins);if(r.version==33)rooms::readBoxes(in,*r.meta.rooms,*r.meta.ruins);}
  if (r.version >= 17) {
    auto base = regenerate(r.meta.identity);
    auto candidate = base.world;
    heat::install(candidate, *r.meta.heat);
    if(r.meta.iolite)io::install(candidate,*r.meta.iolite);
    if(r.meta.geodes)vesper::install(candidate,*r.meta.geodes);
    if(r.meta.ruins)ruins::install(candidate,*r.meta.ruins);
    if(r.meta.selene)selene201::install(candidate,*r.meta.selene);
    {const std::optional<vy::grotto::Record>*useR=(r.meta.grotto?&r.meta.grotto:rim);if(useR&&*useR&&(*useR)->lips.size()&&(*useR)->lips[0].built&&!vy::grotto::installRim(candidate,**useR))throw std::runtime_error("Grotto rim mismatch before water read");}
    for (auto k : r.broken) {
      if (!candidate.tiles[k] || candidate.tiles[k] == 9)
        throw std::runtime_error("Invalid water terrain edit");
      candidate.tiles[k] = 0;
    }
    r.meta.water = water::read(in, candidate);
    int carry, guard;
    if (!(in >> tag >> r.motion.stroke >> carry >> guard) || tag != "SWIM17" ||
        !std::isfinite(r.motion.stroke) || r.motion.stroke < 0 ||
        r.motion.stroke > 6.283185307179586 || carry < 0 || carry > 1 || guard < 0 || guard > 1)
      throw std::runtime_error("Invalid swim state");
    r.motion.swimCarry = carry;
    r.motion.swimGuard = guard;
    if (r.version >= 18) {
      water::readFrost(in, *r.meta.water, candidate, base);
      int has;
      double apex;
      if (!(in >> tag >> has >> apex) || tag != "APEX18" || has < 0 || has > 1 ||
          !std::isfinite(apex) || std::abs(apex) > 1e9 || (!has && apex != 0))
        throw std::runtime_error("Invalid ice fall origin");
      if (has)
        r.motion.iceApex = apex;
    }
  }
  if (r.version >= 19)
    r.meta.returns = recovery::read(in, regenerate(r.meta.identity).world);
  if (r.version >= 20) {
    auto p = regenerate(r.meta.identity).world;
    heat::install(p, *r.meta.heat);
    if(r.meta.iolite)io::install(p,*r.meta.iolite);
    if(r.meta.geodes)vesper::install(p,*r.meta.geodes);
    if(r.meta.ruins)ruins::install(p,*r.meta.ruins);
    for (auto k : r.broken)
      p.tiles[k] = 0;
    r.meta.lava = water::read(in, p, true);
    water::validateLiquids(p, *r.meta.water, *r.meta.lava);
    int contact;
    if (!(in >> tag >> contact) || tag != "HEAT20" || contact < 0 || contact > 1)
      throw std::runtime_error("Invalid thermal contact");
    r.meta.inLava = contact;
    if ((r.meta.lava->enabled && !r.meta.returns->first.enabled) ||
        (contact && (r.meta.lava->cells.empty() || r.meta.access->access.aboard())))
      throw std::runtime_error("Lava without recovery or contact volume");
  }
  if (r.version >= 21) {
    r.meta.scorch = scorch::read(in);
    if (r.meta.access->access.aboard() && r.meta.scorch->any())
      throw std::runtime_error("Scorch cannot persist aboard");
  }
  if(r.version>=22)r.meta.combat=combat::read(in,regenerate(r.meta.identity).world,r.meta.returns->first.enabled);
  if(r.version>=23)combat::readPatrol(in,*r.meta.combat,regenerate(r.meta.identity).world,r.meta.returns->first.enabled,r.version>=26?40:8);
  if(r.version>=25)r.meta.origin=catalog::readOrigin(in,r.meta.identity,r.version>=27?26:r.version);
  if(r.version>=27){if(!r.meta.origin||!r.meta.heat||!r.meta.surfaceShipX)throw std::runtime_error("Missing native27 geology owner");io::validate(*r.meta.iolite,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat);}
  if(ecologyLayout==28){r.meta.meadow=meadow::read(in);meadow::validate(*r.meta.meadow,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat,*r.meta.iolite);
    if(!r.meta.combat||!r.meta.combat->patrolEnabled)throw std::runtime_error("Meadow requires enabled patrol continuation");
    meadow::checkRoster(r.meta.combat->robots,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.meadow);
    if(!r.meta.prairie)throw std::runtime_error("Missing meadow habitat");
    meadow::checkHabitat(*r.meta.prairie,regenerate(r.meta.identity),*r.meta.surfaceShipX,*r.meta.meadow);}
  if(ecologyLayout==29){
    r.meta.probes=probes::read(in);probes::validate(*r.meta.probes,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat,*r.meta.iolite);
    if(!r.meta.combat)throw std::runtime_error("Probe field missing");
    if(r.meta.combat->post&&r.meta.probes->site)r.meta.combat->post->sleeping=r.meta.probes->site->sleeping;
    probes::checkField(*r.meta.probes,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.combat);r.meta.combat->validate(regenerate(r.meta.identity).world,r.meta.returns->first.enabled,40);
  }
  if(r.meta.rooms){if((r.version!=32&&r.version!=33)||!r.meta.ruins||!r.meta.returns)throw std::runtime_error("Rooms need native32 owner");rooms::validate(*r.meta.rooms,*r.meta.ruins,&r.meta.returns->first,r.meta.origin?std::optional<uint32_t>{catalog::originBody(*r.meta.origin).seed}:std::nullopt);if(bool(r.meta.rooms->boxes)!=(r.version==33))throw std::runtime_error("Chest version mismatch");}
  if(r.meta.geodes)vesper::validate(*r.meta.geodes,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat,*r.meta.iolite);
  if(r.meta.ruins)ruins::validate(*r.meta.ruins,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat,*r.meta.iolite,*r.meta.geodes);
  if(r.meta.ruins){auto ground=regenerate(r.meta.identity).world;heat::install(ground,*r.meta.heat);io::install(ground,*r.meta.iolite);vesper::install(ground,*r.meta.geodes);ruins::install(ground,*r.meta.ruins);
    for(auto k:r.broken)if(ruins::fixed(ground,*r.meta.ruins,int(k%r.cols),int(k/r.cols)))throw std::runtime_error("Saved excavation breaks exterior foundation");}

  if (r.version >= 2) {
    auto &m = r.meta;
    std::string hex;
    int tw, th;
    if (!(in >> tag) || tag != "META2" ||
        !(in >> m.timestamp >> m.clock >> m.played >> m.cameraX >> m.cameraY) || m.timestamp < 1 ||
        m.timestamp > 9000000000000000ll || !std::isfinite(m.clock) || m.clock < 0 ||
        m.clock > 1e12 || !std::isfinite(m.played) || m.played < 0 || m.played > 1e12 ||
        !std::isfinite(m.cameraX) || !std::isfinite(m.cameraY) || std::abs(m.cameraX) > 1e9 ||
        std::abs(m.cameraY) > 1e9)
      throw std::runtime_error("Invalid save metadata");
    if (!(in >> tag))
      throw std::runtime_error("Missing thumbnail");
    if (tag == "ORDER2") {
      if (!(in >> m.saveOrder))
        throw std::runtime_error("Invalid save order");
      if (m.saveOrder < 0 || m.saveOrder > 9007199254740991ll)
        m.saveOrder = 0; // 1.8.2: un orden torcido nunca invalida la partida
      if (!(in >> tag))
        throw std::runtime_error("Missing thumbnail");
    }
    while (tag == "BASE" || tag == "CREATED") { // 1.8.2: sellos de edición (ronda-262)
      std::string edition;
      if (!(in >> edition))
        throw std::runtime_error("Missing edition value");
      if (!editionKey(edition))
        throw std::runtime_error("Invalid edition tag");
      if (tag == "CREATED")
        m.bornEdition = edition;
      else
        m.writerEdition = edition;
      if (!(in >> tag))
        throw std::runtime_error("Missing thumbnail");
    }
    if (tag != "THUMB" || !(in >> tw >> th >> hex) ||
        !((tw == 53 && th == 30 && hex.size() == 53 * 30 * 6) ||
          (tw == 0 && th == 0 && hex == "-")))
      throw std::runtime_error("Invalid thumbnail");
    if (tw) {
      auto nibble = [](char c) -> int {
        if (c >= '0' && c <= '9')
          return c - '0';
        if (c >= 'a' && c <= 'f')
          return c - 'a' + 10;
        throw std::runtime_error("Invalid thumbnail hex");
      };
      m.thumb.reserve(53 * 30 * 3);
      for (size_t i = 0; i < hex.size(); i += 2) {
        int hi = nibble(hex[i]), lo = nibble(hex[i + 1]);
        m.thumb.push_back(uint8_t(hi * 16 + lo));
      }
    }
    uint64_t checksum;
    if (!(in >> tag >> checksum) || tag != "CHECKSUM")
      throw std::runtime_error("Missing checksum");
    auto at = raw.rfind("\nCHECKSUM ");
    if (at == std::string::npos || saveChecksum(raw.substr(0, at + 1)) != checksum)
      throw std::runtime_error("Save checksum mismatch");
  }
  // 1.8.2 saveAge (save_file.js): bornIn = createdWith ?? version; writer = version.
  // Un sello futuro o inválido NUNCA invalida el sobre de bytes, pero la partida
  // no es seleccionable ni cargable desde esta edición (paridad con el JS: la
  // web rechaza leerla). Registros sin sellos (anteriores a la ronda-262)
  // quedan como 'old': la ausencia no es un dato corrupto ni un futuro.
  {
    EditionAge a = saveAge(r.meta.bornEdition, r.meta.writerEdition, vy::build::base);
    if (a == EditionAge::Future)
      throw std::runtime_error("future edition");
    if (a == EditionAge::Invalid)
      throw std::runtime_error("invalid edition");
  }
  if (in >> tag)
    throw std::runtime_error("Trailing save data");
  return r;
}
inline SaveRecord readPrototype(const std::filesystem::path &path) {
  std::error_code ec;
  auto size = std::filesystem::file_size(path, ec);
  if (ec || size > 4 * 1024 * 1024)
    throw std::runtime_error("Save missing or too large");
  std::ifstream file(path, std::ios::binary);
  if (!file)
    throw std::runtime_error("Cannot read save");
  std::string raw((std::istreambuf_iterator<char>(file)), {});
  return parsePrototype(raw);
}
inline std::string serializePrototype(const World &w, const Player &p, const int *bag,
                                      const SaveMeta *metadata = nullptr,
                                      const std::optional<vy::grotto::Record> *rim = nullptr) {
  if(metadata&&metadata->grotto){
    validateGrotto(*metadata);auto old=*metadata;old.grotto.reset();auto inner=serializePrototype(w,p,bag,&old,&metadata->grotto);auto base=parsePrototype(inner,&metadata->grotto);if(base.version<3||base.version>42)throw std::runtime_error("Grotto needs native3..42");std::ostringstream head;head<<std::setprecision(17)<<"VOYAGER-NATIVE-PROTOTYPE 43\n";grotto201::write(head,*metadata->grotto,w.seed);auto prefix=head.str();auto out=prefix+"NATIVE_BYTES "+std::to_string(inner.size())+" "+std::to_string(saveChecksum(prefix+inner))+"\n"+inner;if(out.size()>4*1024*1024)throw std::runtime_error("Grotto size limit");return out;
  }
  //277 El labio de gruta (v43) edita el terreno base: TODAS las envolturas interiores lo
  // reciben, igual que parsePrototype. Sin esto, un mundo con labio construido y ademas
  // baliza/notas/Selene/habitat/creditos no se podia generar ni guardar.
  if(metadata&&metadata->selene){
    validateSelene(*metadata);auto old=*metadata;old.selene.reset();auto natural=regenerate(metadata->identity);auto under=natural.world;heat::install(under,*metadata->heat);io::install(under,*metadata->iolite);vesper::install(under,*metadata->geodes);ruins::install(under,*metadata->ruins);const auto&q=*metadata->selene;auto index=size_t(q.ty)*w.cols+q.tx;
    if(!under.tiles.at(index)||under.tiles.at(index)==9||(w.tiles.at(index)!=0&&w.tiles.at(index)!=13))throw std::runtime_error("Invalid Selene vein backing");auto normalized=w;if(normalized.tiles.at(index))normalized.tiles[index]=under.tiles.at(index); // Only an intact forced cell: never refill a mined cell.
    auto inner=serializePrototype(normalized,p,bag,&old,rim);auto base=parsePrototype(inner,rim);if(base.version<31||base.version>41)throw std::runtime_error("Selene needs complete31..41");std::ostringstream head;head<<std::setprecision(17)<<"VOYAGER-NATIVE-PROTOTYPE 42\n";selene201::write(head,q,w.seed);auto prefix=head.str();auto out=prefix+"NATIVE_BYTES "+std::to_string(inner.size())+" "+std::to_string(saveChecksum(prefix+inner))+"\n"+inner;if(out.size()>4*1024*1024)throw std::runtime_error("Selene size limit");return out;
  }
  if(metadata&&metadata->fieldNotes){
    validateNotes(*metadata);auto old=*metadata;old.fieldNotes.reset();auto inner=serializePrototype(w,p,bag,&old,rim);auto base=parsePrototype(inner,rim);if(base.version<31||base.version>40)throw std::runtime_error("Field notes require complete31..40");std::ostringstream head;head<<"VOYAGER-NATIVE-PROTOTYPE 41\n";notes200::write(head,*metadata->fieldNotes);auto prefix=head.str();auto out=prefix+"NATIVE_BYTES "+std::to_string(inner.size())+" "+std::to_string(saveChecksum(prefix+inner))+"\n"+inner;if(out.size()>4*1024*1024)throw std::runtime_error("Field notes size limit");return out;
  }
  if(metadata&&metadata->beacon){
    validateBeacon(*metadata);auto old=*metadata;old.beacon.reset();auto inner=serializePrototype(w,p,bag,&old,rim);auto base=parsePrototype(inner,rim);if(base.version<31||base.version>38)throw std::runtime_error("B03 requires complete31..38");validateBeacon(*metadata,base.broken);std::ostringstream head;head<<std::setprecision(17)<<"VOYAGER-NATIVE-PROTOTYPE "<<(metadata->beacon->signals?40:39)<<"\n";beacon198::write(head,*metadata->beacon,w.cols,w.rows);auto prefix=head.str();auto out=prefix+"NATIVE_BYTES "+std::to_string(inner.size())+" "+std::to_string(saveChecksum(prefix+inner))+"\n"+inner;if(out.size()>4*1024*1024)throw std::runtime_error("B03 size limit");return out;
  }
  if(metadata&&metadata->habitatName){
    validateHabitatName(*metadata);auto old=*metadata;old.habitatName.reset();auto inner=serializePrototype(w,p,bag,&old,rim);int v=parsePrototype(inner,rim).version;if(v<35||v>37)throw std::runtime_error("Name requires Native35/36/37");std::ostringstream head;head<<"VOYAGER-NATIVE-PROTOTYPE 38\nHABNAME38 1 "<<std::quoted(*metadata->habitatName)<<'\n';auto prefix=head.str();auto out=prefix+"NATIVE_BYTES "+std::to_string(inner.size())+" "+std::to_string(saveChecksum(prefix+inner))+"\n"+inner;if(out.size()>4*1024*1024)throw std::runtime_error("Name size limit");return out;
  }
  if(metadata&&metadata->habitatLocker){
    validateHabitatLocker(*metadata);auto old=*metadata;old.habitatLocker.reset();auto inner=serializePrototype(w,p,bag,&old,rim);int v=parsePrototype(inner,rim).version;if(v!=35&&v!=36)throw std::runtime_error("Locker requires Native35/36");
    std::ostringstream head;head<<"VOYAGER-NATIVE-PROTOTYPE 37\nHABLOCKER37 1\n";for(const auto&a:metadata->habitatLocker->slots)head<<a.id<<' '<<a.n<<' '<<int(a.favorite)<<'\n';auto prefix=head.str();auto out=prefix+"NATIVE_BYTES "+std::to_string(inner.size())+" "+std::to_string(saveChecksum(prefix+inner))+"\n"+inner;if(out.size()>4*1024*1024)throw std::runtime_error("Locker size limit");return out;
  }
  if(metadata&&metadata->habitatVisit){
    validateHabitatVisit(*metadata);auto old=*metadata;old.habitatVisit.reset();auto inner=serializePrototype(w,p,bag,&old,rim);if(parsePrototype(inner,rim).version!=35)throw std::runtime_error("Habitat visit requires Native35");const auto&a=*metadata->habitatVisit;
    std::ostringstream head;head<<std::setprecision(17)<<"VOYAGER-NATIVE-PROTOTYPE 36\nHABVISIT36 1 "<<int(a.bunk)<<' '<<a.x<<' '<<a.direction<<'\n';auto prefix=head.str();auto out=prefix+"NATIVE_BYTES "+std::to_string(inner.size())+" "+std::to_string(saveChecksum(prefix+inner))+"\n"+inner;if(out.size()>4*1024*1024)throw std::runtime_error("Habitat visit size limit");return out;
  }
  if(metadata&&metadata->habitat){
    const auto&h=*metadata->habitat;habitat164::validate(h,metadata->origin,w.width(),w.height());auto old=*metadata;old.habitat.reset();auto inner=serializePrototype(w,p,bag,&old,rim);auto base=parsePrototype(inner,rim);if(base.version<25||base.version>34)throw std::runtime_error("Habitat requires complete catalogue Native");
    std::ostringstream head;head<<std::setprecision(17)<<"VOYAGER-NATIVE-PROTOTYPE 35\nHABITAT35 1 "<<h.seed<<' '<<h.body<<' '<<h.x<<' '<<h.y;for(auto f:h.feet)head<<' '<<f;head<<' '<<h.door<<' '<<h.t<<'\n';auto prefix=head.str();auto result=prefix+"NATIVE_BYTES "+std::to_string(inner.size())+" "+std::to_string(saveChecksum(prefix+inner))+"\n"+inner;if(result.size()>4*1024*1024)throw std::runtime_error("Habitat Native size limit");return result;
  }
  if(metadata&&metadata->credits){
    const auto&m=*metadata;rooms::validateCash(m.credits,m.rooms?&*m.rooms:nullptr,m.ruins?&*m.ruins:nullptr,m.origin?std::optional<uint32_t>{catalog::originBody(*m.origin).seed}:std::nullopt);
    auto old=m;old.credits.reset();if(old.rooms)old.rooms->cash.reset();auto inner=serializePrototype(w,p,bag,&old,rim);auto base=parsePrototype(inner,rim);if(base.version<25||base.version>33)throw std::runtime_error("Portable credits need complete catalogue owner");
    std::ostringstream head;head<<"VOYAGER-NATIVE-PROTOTYPE 34\nPORTABLE34 1 "<<*m.credits<<' '<<(m.rooms&&m.rooms->cash?int(m.rooms->cash->size()):-1)<<'\n';
    if(m.rooms&&m.rooms->cash)for(auto&a:*m.rooms->cash)head<<a[0]<<' '<<a[1]<<'\n';auto prefix=head.str();auto result=prefix+"NATIVE_BYTES "+std::to_string(inner.size())+" "+std::to_string(saveChecksum(prefix+inner))+"\n"+inner;if(result.size()>4*1024*1024)throw std::runtime_error("Portable Native size limit");return result;
  }
  if(metadata&&metadata->rooms&&metadata->rooms->cash)throw std::runtime_error("Cash requires portable account");
  std::ostringstream out;
  out << std::setprecision(17) << "VOYAGER-NATIVE-PROTOTYPE "
      << (metadata
              ? metadata->identity.revision
                    ? metadata->inventory
                          ? metadata->cargoHold
                                ? metadata->surfaceShipX
                                      ? metadata->access
                                            ? metadata->flora
                                                  ? metadata->garden
                                                        ? metadata->trail
                                                              ? metadata->relief
                                                                    ? (metadata->prairie
                                                                           ? (metadata->sails
                                                                                  ? (metadata->book
                                                                                         ? (metadata->heat
                                                                                                ? (metadata->water
                                                                                                       ? (metadata->returns
                                                                                                              ? (metadata->lava
                                                                                                                     ? (metadata->scorch
                                                                                                                            ? (metadata->combat ? (metadata->origin ? (metadata->origin->recipe==2?(metadata->iolite?(metadata->geodes?(metadata->ruins?(metadata->rooms?(metadata->rooms->boxes?33:32):31):30):metadata->probes?29:metadata->meadow?28:27):26):25) : 24) : 21)
                                                                                                                            : 20)
                                                                                                                     : 19)
                                                                                                              : 18)
                                                                                                       : 16)
                                                                                                : 15)
                                                                                         : 14)
                                                                                  : 13)
                                                                           : 12)
                                                                    : 11
                                                              : 10
                                                        : 9
                                                  : 8
                                            : 7
                                      : 6
                                : 5
                          : 4
                    : 2
              : 1)
      << '\n'
      << w.seed << ' ' << w.cols << ' ' << w.rows << '\n'
      << p.x << ' ' << p.y << ' ' << p.fuel << '\n';
  for (int i = 0; i < 5; i++)
    out << bag[i] << ' ';
  out << '\n';
  World expected = w;
  expected.tiles = w.original;
  if (metadata && metadata->heat) {
    if (!metadata->book || !metadata->surfaceShipX)
      throw std::runtime_error("Heat needs v16 continuation");
    heat::validate(*metadata->heat, regenerate(metadata->identity), *metadata->surfaceShipX);
    heat::install(expected, *metadata->heat);
  }
  if(metadata&&metadata->iolite){
    if(!metadata->origin||!metadata->heat||!metadata->surfaceShipX||!metadata->combat)throw std::runtime_error("Iolite requires full owned native27 state");
    io::validate(*metadata->iolite,regenerate(metadata->identity),*metadata->origin,*metadata->surfaceShipX,*metadata->heat);io::install(expected,*metadata->iolite);
  }
  if(metadata&&metadata->geodes){
    const auto&m=*metadata;if(!m.iolite||!m.origin||!m.heat||!m.surfaceShipX||!m.combat)throw std::runtime_error("Geodes require full native30 owner");
    vesper::validate(*m.geodes,regenerate(m.identity),*m.origin,*m.surfaceShipX,*m.heat,*m.iolite);vesper::install(expected,*m.geodes);
  }
  if(metadata&&metadata->rooms){if(!metadata->ruins||!metadata->returns)throw std::runtime_error("Rooms require exterior/recovery");rooms::validate(*metadata->rooms,*metadata->ruins,&metadata->returns->first,metadata->origin?std::optional<uint32_t>{catalog::originBody(*metadata->origin).seed}:std::nullopt);}
  if(metadata&&metadata->ruins){
    const auto&m=*metadata;if(!m.geodes||!m.iolite||!m.origin||!m.heat||!m.surfaceShipX||!m.combat)throw std::runtime_error("Exteriors require complete native31 owner");
    ruins::validate(*m.ruins,regenerate(m.identity),*m.origin,*m.surfaceShipX,*m.heat,*m.iolite,*m.geodes);ruins::install(expected,*m.ruins);
    for(const auto&q:m.ruins->sites)for(auto p:q.cut)if(w.at(p[0],p[1]))throw std::runtime_error("Exterior cut was refilled");
  }
  {const std::optional<vy::grotto::Record>*use=(metadata&&metadata->grotto)?&metadata->grotto:rim;if(use&&*use&&(*use)->lips.size()&&(*use)->lips[0].built){if(!vy::grotto::installRim(expected,**use))throw std::runtime_error("Grotto rim mismatch with native base");}}
  if(metadata&&metadata->meadow){
    const auto&m=*metadata;if(!m.iolite||!m.origin||!m.heat||!m.surfaceShipX||!m.combat)throw std::runtime_error("Meadow needs complete native28 owner");
    meadow::validate(*m.meadow,regenerate(m.identity),*m.origin,*m.surfaceShipX,*m.heat,*m.iolite);
    if(!m.combat->patrolEnabled)throw std::runtime_error("Meadow needs enabled patrols");
    meadow::checkRoster(m.combat->robots,regenerate(m.identity),*m.origin,*m.surfaceShipX,*m.meadow);
    if(!m.prairie)throw std::runtime_error("Missing meadow habitat");
    meadow::checkHabitat(*m.prairie,regenerate(m.identity),*m.surfaceShipX,*m.meadow);
  }
  if(metadata&&metadata->probes){
    const auto&m=*metadata;if(m.meadow||!m.iolite||!m.origin||!m.heat||!m.surfaceShipX||!m.combat)throw std::runtime_error("Probe mode requires full native29 owner");
    probes::validate(*m.probes,regenerate(m.identity),*m.origin,*m.surfaceShipX,*m.heat,*m.iolite);probes::checkField(*m.probes,regenerate(m.identity),*m.origin,*m.surfaceShipX,*m.combat);
  }else if(metadata&&metadata->combat&&metadata->combat->post&&metadata->combat->post->sleeping)throw std::runtime_error("Sleeping probe needs native29");
  std::vector<size_t> broken;
  for (size_t i = 0; i < w.tiles.size(); i++)
    if (w.tiles[i] != expected.tiles[i]) {
      if (w.tiles[i] != 0 || expected.tiles[i] == 0 || expected.tiles[i] == 9)
        throw std::runtime_error("Unsupported terrain mutation");
      broken.push_back(i);
    }
  out << broken.size() << '\n';
  for (auto n : broken)
    out << n << '\n';
  if (metadata) {
    const auto &m = *metadata;
    if (m.identity.revision) {
      const auto &id = m.identity;
      validateIdentity(id);
      const auto &o = id.options;
      auto generated = regenerate(id);
      if (m.flora)
        ecology::validate(*m.flora, generated);
      if (w.seed != o.seed || w.cols != o.width || w.rows != o.air + o.ground ||
          w.original != generated.world.original)
        throw std::runtime_error("Save identity does not match active world");
      out << "PLANET3 " << id.revision << ' ' << o.baseWidth << ' ' << o.air << ' ' << o.ground
          << ' ' << o.type << ' ' << id.terrain << '\n';
      out << "EVA4 " << p.vx << ' ' << p.vy << ' ' << p.facing << ' ' << p.phase << ' ' << p.t
          << ' ' << p.prep << ' ' << p.buffer << ' ' << p.power << ' ' << p.walk << ' ' << p.air
          << ' ' << p.fly << ' ' << p.crouch << ' ' << p.land << ' ' << p.impact << ' '
          << int(p.jetLatch) << ' ' << int(p.onGround) << '\n';
    }
    if (m.inventory) {
      if (!m.identity.revision || m.inventory->slots.size() != 16 || !m.inventory->valid())
        throw std::runtime_error("Invalid native backpack");
      out << "PACK5 16\n";
      for (auto &slot : m.inventory->slots)
        out << slot.id << ' ' << slot.n << ' ' << int(slot.favorite) << '\n';
    }
    if (m.cargoHold) {
      if (!m.inventory || !m.identity.revision || m.cargoHold->slots.size() != 32 ||
          !m.cargoHold->valid())
        throw std::runtime_error("Invalid native cargo");
      out << "CARGO6 32\n";
      for (auto &slot : m.cargoHold->slots)
        out << slot.id << ' ' << slot.n << ' ' << int(slot.favorite) << '\n';
    }
    if (m.surfaceShipX) {
      double x = *m.surfaceShipX;
      if (!m.identity.revision || !m.inventory || !m.cargoHold || !std::isfinite(x) || x < 0 ||
          x >= w.width())
        throw std::runtime_error("Invalid surface Alondra");
      out << "SHIP7 outside " << x << '\n';
    }
    if (m.access) {
      if (!m.surfaceShipX || !m.identity.revision || !m.inventory || !m.cargoHold)
        throw std::runtime_error("Ground access requires native surface metadata");
      ship::validateAccessPlacement(*m.access, w, p, *m.surfaceShipX);
      const auto &s = m.access->access;
      out << "ACCESS8 " << s.phase << ' ' << s.x << ' ' << s.y << ' ' << s.clock << ' ' << s.elapsed
          << ' ' << s.fuel << ' ' << s.ramp << ' ' << s.hatch << ' ' << s.pilot << ' ' << s.stuck
          << ' ' << s.lastDelta << ' ' << int(s.mooredWreck) << '\n';
      out << "PASSENGER8 " << m.access->evaScale << ' ' << m.access->fallStartY << '\n';
    }
    if (m.flora) {
      if (!m.access)
        throw std::runtime_error("Native flora requires v9 continuation metadata");
      const auto &f = *m.flora;
      out << "FLORA9 " << f.random << ' ' << f.trees << ' ' << f.plants << '\n';
      out << "TREECUT9 " << f.cutTrees.size();
      for (auto i : f.cutTrees)
        out << ' ' << i;
      out << "\nPLANTCUT9 " << f.cutPlants.size();
      for (auto i : f.cutPlants)
        out << ' ' << i;
      out << '\n';
    }
    if (m.garden) {
      if (!m.flora)
        throw std::runtime_error("Garden requires v10 flora metadata");
      auto base = regenerate(m.identity);
      cultivation::validate(*m.garden, w, base, *m.flora);
      out << "PLANTED10 " << m.garden->size() << '\n';
      for (const auto &t : *m.garden)
        out << t.column << ' ' << t.kind << ' ' << t.phase << ' ' << t.time << '\n';
    }
    if (m.trail) {
      if (!m.garden)
        throw std::runtime_error("Boot trail needs v11 continuation metadata");
      feedback::validate(*m.trail, w.cols, w.rows);
      out << "BOOTS11 " << m.trail->size() << '\n';
      for (const auto &row : *m.trail) {
        for (int v : row)
          out << v << ' ';
        out << '\n';
      }
    }
    if (m.relief) {
      if (!m.trail)
        throw std::runtime_error("Relief requires v12 boot continuation");
      out << "RELIEF12 " << (*m.relief ? 1 : 0) << ' ' << (*m.relief ? w.seed : 0) << ' '
          << (*m.relief ? w.cols : 0) << ' ' << (*m.relief ? w.rows : 0) << '\n';
    }
    if (m.prairie) {
      if (!m.relief)
        throw std::runtime_error("Prairie needs v13 relief continuation");
      if(m.prairie->pocketTx && !m.combat)throw std::runtime_error("Compact life requires full native24 continuation");
      prairie::write(out, *m.prairie);
    }
    if (m.sails) {
      if (!m.prairie)
        throw std::runtime_error("Velaria needs v14 prairie continuation");
      sail::write(out, *m.sails);
    }
    if (m.book) {
      if (!m.sails)
        throw std::runtime_error("Field book needs v15 continuation");
      book::write(out, *m.book);
    }
    if (m.heat)
      heat::write(out, *m.heat);
    if(m.iolite)io::write(out,*m.iolite);
    if(m.geodes)vesper::write(out,*m.geodes,m.probes?29:m.meadow?28:27);
    if(m.ruins)ruins::write(out,*m.ruins);
    if(m.rooms)rooms::write(out,*m.rooms);
    if (m.water) {
      if (!m.heat)
        throw std::runtime_error("Water needs v17 continuation");
      m.water->validate(w);
      water::write(out, *m.water);
      out << "SWIM17 " << p.stroke << ' ' << p.swimCarry << ' ' << p.swimGuard << '\n';
      m.water->frost.validate(*m.water, w, regenerate(m.identity));
      if (p.iceApex && (!std::isfinite(*p.iceApex) || std::abs(*p.iceApex) > 1e9))
        throw std::runtime_error("Invalid ice fall origin");
      water::writeFrost(out, *m.water);
      out << "APEX18 " << bool(p.iceApex) << ' ' << p.iceApex.value_or(0) << '\n';
    }
    if (m.water && m.returns) {
      m.returns->first.validate(w.width(), w.height());
      m.returns->second.validate();
      recovery::requirePair(m.returns->first, m.returns->second,
                            m.inventory ? &*m.inventory : nullptr);
      recovery::write(out, m.returns->first, m.returns->second);
    }
    if (m.lava) {
      if (!m.water || !m.returns)
        throw std::runtime_error("Lava needs paired recovery/water continuation");
      water::validateLiquids(w, *m.water, *m.lava);
      if ((m.lava->enabled && !m.returns->first.enabled) ||
          (m.inLava && (m.lava->cells.empty() || (m.access && m.access->access.aboard()))))
        throw std::runtime_error("Lava damage without recovery");
      water::write(out, *m.lava);
      out << "HEAT20 " << m.inLava << '\n';
    }
    if(m.combat && !m.scorch)throw std::runtime_error("Combat needs v22 full state");
    if (m.scorch) {
      if (!m.lava)
        throw std::runtime_error("Scorch needs v21 paired lava state");
      m.scorch->validate();
      if (m.access && m.access->access.aboard() && m.scorch->any())
        throw std::runtime_error("Scorch cannot persist aboard");
      scorch::write(out, *m.scorch);
      if(m.combat){m.combat->validate(w,m.returns && m.returns->first.enabled,m.origin&&m.origin->recipe==2?40:8);combat::write(out,*m.combat);combat::writePatrol(out,*m.combat);}
    }
    if(m.origin){if(!m.combat)throw std::runtime_error("Catalogue origin needs full native25 continuation");catalog::writeOrigin(out,*m.origin,m.identity);}
    if(m.meadow)meadow::write(out,*m.meadow);
    if(m.probes)probes::write(out,*m.probes);
    out << "META2 " << m.timestamp << ' ' << m.clock << ' ' << m.played << ' ' << m.cameraX << ' '
        << m.cameraY << '\n';
    if (m.saveOrder != 0)
      out << "ORDER2 " << m.saveOrder << '\n';
    if (m.bornEdition)
      out << "CREATED " << *m.bornEdition << '\n';
    if (m.writerEdition)
      out << "BASE " << *m.writerEdition << '\n';
    if (m.thumb.empty())
      out << "THUMB 0 0 -\n";
    else {
      if (m.thumb.size() != 53 * 30 * 3)
        throw std::runtime_error("Invalid thumbnail size");
      out << "THUMB 53 30 ";
      constexpr char h[] = "0123456789abcdef";
      for (auto v : m.thumb)
        out << h[v >> 4] << h[v & 15];
      out << '\n';
    }
    auto body = out.str();
    out << "CHECKSUM " << saveChecksum(body) << '\n';
  }
  auto payload = out.str();
  (void)parsePrototype(payload, rim);
  if (!metadata || !metadata->access)
    if (occupied(w, p.x, p.y, p.w, p.h))
      throw std::runtime_error("Cannot save EVA inside terrain");
  return payload;
}
inline void savePrototype(const std::filesystem::path &path, const World &w, const Player &p,
                          const int *bag, const SaveMeta *meta = nullptr) {
  atomicWrite(path, serializePrototype(w, p, bag, meta));
}
inline void applyPrototype(SaveRecord r, World &w, Player &p, int *bag,
                           SaveMeta *metadata = nullptr) {
  if(r.version==43){if(!metadata||!r.meta.grotto||r.grottoLayout<3||r.grottoLayout>42)throw std::runtime_error("Invalid typed grotto owner");validateGrotto(r.meta);r.version=r.grottoLayout;}else if(r.meta.grotto||r.grottoLayout)throw std::runtime_error("Unexpected grotto extension");
  if(r.version==42){if(!metadata||!r.meta.selene||r.seleneLayout<31||r.seleneLayout>41)throw std::runtime_error("Invalid typed Selene owner");validateSelene(r.meta);r.version=r.seleneLayout;}else if(r.meta.selene||r.seleneLayout)throw std::runtime_error("Unexpected Selene extension");
  if(r.version==41){if(!metadata||!r.meta.fieldNotes||r.notesLayout<31||r.notesLayout>40)throw std::runtime_error("Invalid typed field notes owner");validateNotes(r.meta);r.version=r.notesLayout;}else if(r.meta.fieldNotes||r.notesLayout)throw std::runtime_error("Unexpected field notes extension");
  if(r.version==39||r.version==40){if(!metadata||!r.meta.beacon||r.meta.beacon->signals!=(r.version==40)||r.beaconLayout<31||r.beaconLayout>38)throw std::runtime_error("Invalid typed B03 owner");validateBeacon(r.meta,r.broken);r.version=r.beaconLayout;}
  else if(r.meta.beacon||r.beaconLayout)throw std::runtime_error("Unexpected B03 extension");
  rooms::validateCash(r.meta.credits,r.meta.rooms?&*r.meta.rooms:nullptr,r.meta.ruins?&*r.meta.ruins:nullptr,r.meta.origin?std::optional<uint32_t>{catalog::originBody(*r.meta.origin).seed}:std::nullopt);
  if(r.version==38){if(!metadata||!r.meta.habitatName||r.habitatNameLayout<35||r.habitatNameLayout>37)throw std::runtime_error("Invalid typed name owner");validateHabitatName(r.meta);r.version=r.habitatNameLayout;}
  else if(r.meta.habitatName||r.habitatNameLayout)throw std::runtime_error("Unexpected name extension");
  if(r.version==37){if(!metadata||!r.meta.habitatLocker||(r.habitatLockerLayout!=35&&r.habitatLockerLayout!=36))throw std::runtime_error("Invalid typed locker owner");validateHabitatLocker(r.meta);r.version=r.habitatLockerLayout;}
  else if(r.meta.habitatLocker||r.habitatLockerLayout)throw std::runtime_error("Unexpected locker extension");
  if(r.version==36){if(!metadata||!r.habitatVisitLayout||!r.meta.habitatVisit)throw std::runtime_error("Invalid typed habitat visit");validateHabitatVisit(r.meta);r.version=35;}
  else if(r.habitatVisitLayout||r.meta.habitatVisit)throw std::runtime_error("Unexpected habitat visit extension");
  if(r.version==35){if(!metadata||!r.meta.habitat||r.habitatLayout<25||r.habitatLayout>34)throw std::runtime_error("Invalid typed habitat owner");habitat164::validate(*r.meta.habitat,r.meta.origin,r.cols*TILE,r.rows*TILE);r.version=r.habitatLayout;}
  else if(r.meta.habitat||r.habitatLayout)throw std::runtime_error("Unexpected habitat extension");
  if(r.version==34){if(!metadata||!r.meta.credits||r.nativeLayout<25||r.nativeLayout>33)throw std::runtime_error("Invalid typed portable owner");r.version=r.nativeLayout;}
  else if(r.meta.credits||r.nativeLayout||(r.meta.rooms&&r.meta.rooms->cash))throw std::runtime_error("Unexpected portable extension");
  if(bool(r.meta.rooms)!=(r.version>=32))throw std::runtime_error("Interior version mismatch");
  if(r.meta.rooms){if(!r.meta.ruins||!r.meta.returns)throw std::runtime_error("Missing room dependencies");rooms::validate(*r.meta.rooms,*r.meta.ruins,&r.meta.returns->first,r.meta.origin?std::optional<uint32_t>{catalog::originBody(*r.meta.origin).seed}:std::nullopt);if(bool(r.meta.rooms->boxes)!=(r.version==33))throw std::runtime_error("Chest version mismatch");}
  if(r.version>=31){if(!r.meta.ruins||!r.meta.geodes||!r.meta.origin||!r.meta.iolite||!r.meta.heat||!r.meta.surfaceShipX||!metadata)throw std::runtime_error("Exteriors need aware native31 loader");
    ruins::validate(*r.meta.ruins,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat,*r.meta.iolite,*r.meta.geodes);
    auto ground=regenerate(r.meta.identity).world;heat::install(ground,*r.meta.heat);io::install(ground,*r.meta.iolite);vesper::install(ground,*r.meta.geodes);ruins::install(ground,*r.meta.ruins);
    for(auto k:r.broken)if(ruins::fixed(ground,*r.meta.ruins,int(k%r.cols),int(k/r.cols)))throw std::runtime_error("Typed excavation breaks exterior foundation");
  }else if(r.meta.ruins)throw std::runtime_error("Unexpected exterior policy");
  if(r.meta.origin){
    int expected=r.meta.origin->recipe==2?(r.meta.iolite?(r.meta.geodes?(r.meta.ruins?(r.meta.rooms?(r.meta.rooms->boxes?33:32):31):30):r.meta.probes?29:r.meta.meadow?28:27):26):25;
    if(!metadata||r.version!=expected)throw std::runtime_error("Catalogue origin needs matching aware loader");
    catalog::validateOrigin(*r.meta.origin,r.meta.identity);
  }else if(r.version>=25)throw std::runtime_error("Missing catalogue origin");
  if(r.meta.iolite){
    if((r.version!=27&&r.version!=28&&r.version!=29&&r.version!=30&&r.version!=31&&r.version!=32&&r.version!=33)||!metadata||!r.meta.origin||!r.meta.heat||!r.meta.surfaceShipX)throw std::runtime_error("Iolite requires aware native27 owner");
    io::validate(*r.meta.iolite,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat);
  }else if(r.version>=27)throw std::runtime_error("Missing native27 geology");
  if(r.meta.meadow){
    if((r.version!=28&&r.version!=30&&r.version!=31&&r.version!=32&&r.version!=33)||!metadata||!r.meta.iolite||!r.meta.origin||!r.meta.heat||!r.meta.surfaceShipX)throw std::runtime_error("Meadow needs aware native28 loader");
    meadow::validate(*r.meta.meadow,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat,*r.meta.iolite);
    if(!r.meta.combat||!r.meta.combat->patrolEnabled)throw std::runtime_error("Meadow requires enabled patrol continuation");
    meadow::checkRoster(r.meta.combat->robots,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.meadow);
    if(!r.meta.prairie)throw std::runtime_error("Missing meadow habitat");
    meadow::checkHabitat(*r.meta.prairie,regenerate(r.meta.identity),*r.meta.surfaceShipX,*r.meta.meadow);
  }else if(r.version==28)throw std::runtime_error("Missing meadow continuation");
  if(r.meta.probes){
    if((r.version!=29&&r.version!=30&&r.version!=31&&r.version!=32&&r.version!=33)||!metadata||r.meta.meadow||!r.meta.iolite||!r.meta.origin||!r.meta.heat||!r.meta.surfaceShipX||!r.meta.combat)throw std::runtime_error("Probe mode needs aware native29 loader");
    probes::validate(*r.meta.probes,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat,*r.meta.iolite);probes::checkField(*r.meta.probes,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.combat);
  }else if(r.version==29||(r.meta.combat&&r.meta.combat->post&&r.meta.combat->post->sleeping))throw std::runtime_error("Missing native29 probe policy");
  if(r.meta.geodes){if((r.version!=30&&r.version!=31&&r.version!=32&&r.version!=33)||!metadata||!r.meta.iolite||!r.meta.origin||!r.meta.heat||!r.meta.surfaceShipX)throw std::runtime_error("Geodes need complete aware loader");vesper::validate(*r.meta.geodes,regenerate(r.meta.identity),*r.meta.origin,*r.meta.surfaceShipX,*r.meta.heat,*r.meta.iolite);}
  else if(r.version==30)throw std::runtime_error("Missing native30 geodes presence");
  if (r.seed != w.seed || r.cols != w.cols || r.rows != w.rows)
    throw std::runtime_error("Different native world fixture");
  if (r.version >= 3) {
    auto base = regenerate(r.meta.identity);
    if (r.meta.flora) {
      if ((r.version != 9 && r.version != 10 && r.version != 11 && r.version != 12 &&
           r.version != 13 && r.version != 14 && r.version != 15 && r.version != 16 &&
           r.version != 17 && r.version != 18 && r.version != 19 && r.version != 20 &&
           r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
          !metadata)
        throw std::runtime_error("Native flora needs v9-aware loader");
      ecology::validate(*r.meta.flora, base);
    } else if (r.version >= 9)
      throw std::runtime_error("Missing native flora continuation");
    if (w.original != base.world.original)
      throw std::runtime_error("Different procedural planet base");
  }
  World candidate = w;
  candidate.tiles = w.original;
  candidate.iceCaps.clear();
  candidate.iceTracking = false;
  if (r.meta.heat) {
    if ((r.version != 16 && r.version != 17 && r.version != 18 && r.version != 19 &&
         r.version != 20 && r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
        !metadata || !r.meta.book || !r.meta.surfaceShipX)
      throw std::runtime_error("Heat requires v16 loader");
    heat::validate(*r.meta.heat, regenerate(r.meta.identity), *r.meta.surfaceShipX);
    heat::install(candidate, *r.meta.heat);
  } else if (r.version >= 16)
    throw std::runtime_error("Missing heat continuation");
  if(r.meta.iolite)io::install(candidate,*r.meta.iolite);
    if(r.meta.geodes)vesper::install(candidate,*r.meta.geodes);
    if(r.meta.ruins)ruins::install(candidate,*r.meta.ruins);
    if(r.meta.selene)selene201::install(candidate,*r.meta.selene);
    if(r.meta.grotto&&r.meta.grotto->lips.size()&&r.meta.grotto->lips[0].built&&!vy::grotto::installRim(candidate,*r.meta.grotto))throw std::runtime_error("Grotto rim mismatch on load");
  for (auto n : r.broken) {
    if (n >= candidate.tiles.size() || candidate.tiles[n] == 0 || candidate.tiles[n] == 9)
      throw std::runtime_error("Invalid changed tile");
    candidate.tiles[n] = 0;
  }
  for (int i = 0; i < candidate.cols; i++)
    candidate.refresh(i);
  if (r.meta.water) {
    if ((r.version != 17 && r.version != 18 && r.version != 19 && r.version != 20 &&
         r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
        !metadata || !r.meta.heat)
      throw std::runtime_error("Water requires v17 loader");
    r.meta.water->validate(candidate);
    r.meta.water->frost.validate(*r.meta.water, candidate, regenerate(r.meta.identity));
    r.meta.water->frost.sync(*r.meta.water, candidate);
    if (r.motion.iceApex &&
        (!std::isfinite(*r.motion.iceApex) || std::abs(*r.motion.iceApex) > 1e9))
      throw std::runtime_error("Invalid ice fall origin");
    if (!std::isfinite(r.motion.stroke) || r.motion.stroke < 0 ||
        r.motion.stroke > 6.283185307179586)
      throw std::runtime_error("Invalid swim motion");
  } else if (r.version >= 17)
    throw std::runtime_error("Missing water continuation");
  if (r.meta.lava) {
    if ((r.version != 20 && r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) || !metadata || !r.meta.water || !r.meta.returns)
      throw std::runtime_error("Lava needs v20-aware loader");
    water::validateLiquids(candidate, *r.meta.water, *r.meta.lava);
    if ((r.meta.lava->enabled && !r.meta.returns->first.enabled) ||
        (r.meta.inLava && (r.meta.lava->cells.empty() || r.meta.access->access.aboard())))
      throw std::runtime_error("Incoherent thermal continuation");
  } else if (r.version >= 20 || r.meta.inLava)
    throw std::runtime_error("Missing lava continuation");
  if (r.meta.scorch) {
    if ((r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) || !metadata || !r.meta.lava)
      throw std::runtime_error("Scorch needs v21-aware loader");
    r.meta.scorch->validate();
    if (r.meta.access && r.meta.access->access.aboard() && r.meta.scorch->any())
      throw std::runtime_error("Scorch cannot persist aboard");
  } else if (r.version >= 21)
    throw std::runtime_error("Missing scorch memory");
  if(r.meta.combat){if((r.version!=22&&r.version!=23&&r.version!=24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33)||!metadata||!r.meta.returns)throw std::runtime_error("Combat needs aware loader");r.meta.combat->validate(candidate,r.meta.returns->first.enabled,r.version>=26?40:8);}
  else if(r.version>=22)throw std::runtime_error("Missing combat state");
  if (r.meta.garden) {
    if (r.version < 10 || !metadata || !r.meta.flora)
      throw std::runtime_error("Garden needs v10-aware loader");
    auto base = regenerate(r.meta.identity);
    cultivation::validate(*r.meta.garden, candidate, base, *r.meta.flora);
  } else if (r.version >= 10)
    throw std::runtime_error("Missing planted tree continuation");
  if (r.meta.trail) {
    if ((r.version != 11 && r.version != 12 && r.version != 13 && r.version != 14 &&
         r.version != 15 && r.version != 16 && r.version != 17 && r.version != 18 &&
         r.version != 19 && r.version != 20 && r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
        !metadata || !r.meta.garden)
      throw std::runtime_error("Boot trail needs v11-aware loader");
    feedback::validate(*r.meta.trail, candidate.cols, candidate.rows);
  } else if (r.version >= 11)
    throw std::runtime_error("Missing native boot trail");
  if (r.meta.relief && ((r.version != 12 && r.version != 13 && r.version != 14 && r.version != 15 &&
                         r.version != 16 && r.version != 17 && r.version != 18 && r.version != 19 &&
                         r.version != 20 && r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
                        !metadata || !r.meta.trail))
    throw std::runtime_error("Relief requires v12-aware loader");
  if (r.version >= 12 && !r.meta.relief)
    throw std::runtime_error("Missing natural relief continuation");
  if (r.meta.prairie && ((r.version != 13 && r.version != 14 && r.version != 15 &&
                          r.version != 16 && r.version != 17 && r.version != 18 &&
                          r.version != 19 && r.version != 20 && r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
                         !metadata || !r.meta.relief))
    throw std::runtime_error("Prairie requires v13-aware loader");
  if (r.version >= 13 && !r.meta.prairie)
    throw std::runtime_error("Missing prairie continuation");
  if (r.meta.sails && ((r.version != 14 && r.version != 15 && r.version != 16 && r.version != 17 &&
                        r.version != 18 && r.version != 19 && r.version != 20 && r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
                       !metadata || !r.meta.prairie))
    throw std::runtime_error("Velaria requires v14-aware loader");
  if (r.version >= 14 && !r.meta.sails)
    throw std::runtime_error("Missing velaria continuation");
  if (r.meta.book && ((r.version != 15 && r.version != 16 && r.version != 17 && r.version != 18 &&
                       r.version != 19 && r.version != 20 && r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
                      !metadata || !r.meta.sails))
    throw std::runtime_error("Field book needs continuation-aware loader");
  if (r.version >= 15 && !r.meta.book)
    throw std::runtime_error("Missing field book");
  if (r.meta.book)
    book::validate(*r.meta.book);
  if (r.meta.returns) {
    auto &[s, v] = *r.meta.returns;
    s.validate(candidate.width(), candidate.height());
    v.validate();
    recovery::requirePair(s, v, r.meta.inventory ? &*r.meta.inventory : nullptr);
  } else if (r.version >= 19)
    throw std::runtime_error("Missing recovery continuation");
  Player staged = r.version >= 4 ? r.motion : Player{};
  staged.w = p.w;
  staged.h = p.h;
  staged.x = r.x;
  staged.y = r.y;
  staged.fuel = r.fuel;
  if (r.meta.access) {
    if ((r.version != 8 && r.version != 9 && r.version != 10 && r.version != 11 &&
         r.version != 12 && r.version != 13 && r.version != 14 && r.version != 15 &&
         r.version != 16 && r.version != 17 && r.version != 18 && r.version != 19 &&
         r.version != 20 && r.version != 21 && r.version != 22 && r.version != 23 && r.version != 24 && r.version != 25 && r.version != 26 && r.version != 27 && r.version != 28 && r.version != 29 && r.version != 30 && r.version != 31 && r.version != 32 && r.version != 33) ||
        !r.meta.surfaceShipX)
      throw std::runtime_error("Ground access requires v8+ surface anchor");
    ship::validateAccessPlacement(*r.meta.access, candidate, staged, *r.meta.surfaceShipX);
    if (!metadata)
      throw std::runtime_error("Ground access needs a continuation-aware loader");
  } else if (r.version >= 8 || occupied(candidate, r.x, r.y, p.w, p.h))
    throw std::runtime_error("Save places EVA inside terrain or omits continuation");
  // Keep the sampled ground flag rather than resampling geometry when loading.
  // Recomputing it here would change the next grip/jump step versus uninterrupted play.
  // Commit only after the entire record and terrain placement have passed validation.
  w = std::move(candidate);
  double width = p.w, height = p.h;
  p = r.version >= 4 ? r.motion : Player{};
  p.w = width;
  p.h = height;
  p.x = r.x;
  p.y = r.y;
  p.fuel = r.fuel;
  p.onGround = r.version >= 4 ? r.motion.onGround : occupied(w, p.x, p.y + .02, p.w, p.h);
  std::copy(r.items, r.items + 5, bag);
  if (metadata)
    *metadata = std::move(r.meta);
}
inline generation::Planet planetForRecord(const SaveRecord &r) {
  if (r.version >= 3){
    auto p=regenerate(r.meta.identity);
    if(r.meta.origin){catalog::validateOrigin(*r.meta.origin,r.meta.identity);p.name=catalog::originBody(*r.meta.origin).name;}
    return p;
  }
  // Existing legacy reader retained as-is for the fixed fixture; no general migration layer.
  if (r.seed != 12345 || r.cols != 256 || r.rows != 234)
    throw std::runtime_error("Legacy world unsupported; start a new game");
  generation::Planet p;
  generation::verifyInitialWorld(p.world);
  return p;
}
inline void validatePlayable(const SaveRecord &r) {
  auto planet = planetForRecord(r);
  Player p;
  p.spawn(planet.world);
  int bag[5]{};
  SaveMeta meta;
  applyPrototype(r, planet.world, p, bag, &meta);
}
inline void loadPrototype(const std::filesystem::path &path, World &w, Player &p, int *bag,
                          SaveMeta *meta = nullptr) {
  applyPrototype(readPrototype(path), w, p, bag, meta);
}
} // namespace vy
