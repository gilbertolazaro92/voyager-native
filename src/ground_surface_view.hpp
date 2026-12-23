#pragma once
#include "surface_state.hpp"
namespace vy::expedition {
class GroundSurfaceView {
  friend class ReturnFlight;
  friend class SurfaceFlight;
  const surface::State&s_;suit::Capabilities caps_;
  GroundSurfaceView(const surface::State&s,suit::Capabilities c):s_(s),caps_(c){}
 public:
  const std::optional<selene201::Record>&selene()const{return s_.selene;}
  const std::optional<grotto::Record>&grotto()const{return s_.grotto;}
  const std::optional<notes200::Record>&fieldNotes()const{return s_.fieldNotes;}
  bool beaconLogOpen()const{return s_.beaconLogOpen;}
  const std::optional<beacon198::Record>&beacon()const{return s_.beacon;}
  const std::optional<std::string>&habitatName()const{return s_.habitatName;}
  const std::optional<Inventory>&habitatLocker()const{return s_.habitatLocker;}
  const std::optional<habitat165::Visit>&habitatVisit()const{return s_.habitatVisit;}
  bool interior()const{return bool(s_.habitatVisit)||(s_.rooms&&s_.rooms->inside);}
  const std::optional<habitat164::Record>&habitat()const{return s_.habitat;}
  const World&world()const{return s_.world;}
  const ship::Passenger&passenger()const{return s_.player;}
  const ship::Access&access()const{return s_.access;}
  std::optional<int64_t>credits()const{return s_.credits;}
  const Inventory&evaStock()const{return s_.inventory;}
  const Inventory&holdStock()const{return s_.cargoHold;}
  const recovery::Vital&vital()const{return s_.vital;}
  const combat::Shield&shield()const{return s_.encounter.shield;}
  const combat::Unit&tool()const{return s_.encounter.unit;}
  const book::Field&book()const{return s_.fieldBook;}
  const surface::Vegetation&vegetation()const{return *s_.vegetation;}
  const water::Flow&water()const{return s_.surfaceWater;}
  const water::Flow&lava()const{return s_.surfaceLava;}
  const std::vector<float>&crust()const{return s_.crust;}
  double swing()const{return s_.drillRun.swing;}
  const drill::Run&drill()const{return s_.drillRun;}
  const ecology::Tool&flora()const{return s_.floraTool;}
  bool reliefEnabled()const{return s_.reliefEnabled;} //276 relieve de cueva en expedición
  double clock()const{return s_.clock;}
  double played()const{return s_.played;}
  const recovery::State&recovery()const{return s_.rescue;}
  const combat::Field&encounter()const{return s_.encounter;}
  const feedback::Trail&trail()const{return s_.trail;}
  const prairie::Life&prairie()const{return s_.prairieLife;}
  const sail::Flock&sails()const{return s_.sailLife;}
  const heat::Record&heat()const{return s_.heatVeins;}
  const std::optional<gate::Modal>&roomGate()const{return s_.roomGate.modal;}
  int roomChest()const{return s_.roomChest;}
  const std::optional<rooms::Record>&rooms()const{return s_.rooms;}
  const std::optional<watchroom::Runtime>&roomRuntime()const{return s_.roomRuntime;}
  const std::optional<ruins::Record>&ruins()const{return s_.ruins;}
  const std::optional<vesper::Record>&geodes()const{return s_.geodes;}
  const std::optional<io::Record>&iolite()const{return s_.ioliteVeins;}
  const std::optional<meadow::Record>&meadow()const{return s_.meadowWatch;}
  const std::optional<probes::Record>&probes()const{return s_.probeField;}
  const lava::Contact&contact()const{return s_.thermalContact;}
  const scorch::Marks&marks()const{return s_.thermalMarks;}
  const weather::Field&weather()const{return s_.weather;}
  double anchor()const{return s_.surfaceShipX;}
  suit::Capabilities capabilities()const{return caps_;}
 };
} // namespace vy::expedition
