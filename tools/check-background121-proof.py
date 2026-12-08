#!/usr/bin/env python3
"""Exact pre121 native-command extraction proof. Not an original-game differential oracle."""
from pathlib import Path
import hashlib,json
R=Path(__file__).resolve().parents[1]
old=(R/'qa/before121/src/visual_renderer.hpp').read_text();a=old.index('  void sky(Painter &ink,');b=old.index('\n  void family(',a);block=old[a:b]
legacy=(R/'tests/background121_legacy.hpp').read_text();assert block in legacy
shared=(R/'src/native_background.hpp').read_text();expected=block.replace('  int currentStars = 50;\n','')
sigs=[('void sky(Painter &ink, double cameraY, BiomeMix m, Daylight day)','template<class Sink> inline void sky(int vw,int vh,const atmosphere::Field&atmosphere,int currentStars,Sink sink,double cameraY,BiomeMix m,Daylight day)'),('void sun(Painter &ink, double cameraX, BiomeMix m, double hour, const Quality &q)','template<class Sink> inline void sun(int vw,int vh,Sink sink,double cameraX,BiomeMix m,double hour,const Quality&q)'),('void clouds(Painter &ink, double cameraX, double time, BiomeMix m, const Quality &q)','template<class Sink> inline void clouds(int vw,const atmosphere::Field&atmosphere,Sink sink,double cameraX,double time,BiomeMix m,const Quality&q)')]
for source,target in sigs:expected=expected.replace(source,target).replace(target+' {',target+' {\n    Adapter<Sink> ink{sink};')
assert expected in shared
travel=(R/'tests/local120_sdl_tests.cpp').read_text();body=travel[travel.index('int main(int argc,char**argv)'):].replace('int main(int argc,char**argv)','static int regression120(int argc,char**argv)',1)
assert body in (R/'tests/background121_travel.hpp').read_text()
before=(R/'qa/before121/src/strata.hpp').read_text();now=(R/'src/strata.hpp').read_text();assert now==before.replace('World *p = nullptr;','const World *p = nullptr; //121 read-only geometry, including the shared presentation consumers.')
base=json.loads((R/'qa/baseline121.json').read_text());sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
for n in ['src/journey.hpp','src/journey_archive.hpp','src/return_flight.hpp','src/surface_flight_owner.hpp','src/journey_scene.hpp','src/journey_controller.hpp','src/landscape.hpp','src/atmosphere.hpp','src/quality.hpp','src/surface_state.hpp','src/ground_surface_view.hpp']:
 assert sha(R/n)==base[n],n
out={'status':'PASS','native_methods':'sky/sun/clouds exact bodies; only signatures and RGB-alpha adapter introduced','strata':'only World* to const World*, no algorithm or layout modification','model_archive_generation':'listed mechanical/persistence/landscape/atmosphere owners unchanged','legacy_cases':900,'original_full_scene_parity':False,'historical_atmosphere_generation_corpus':'NOT_RUN absent at baseline; not regenerated','old_native_renderer_sha256':sha(R/'qa/before121/src/visual_renderer.hpp'),'shared_commands_sha256':sha(R/'src/native_background.hpp')}
(R/'qa/background121-proof.json').write_text(json.dumps(out,indent=2)+'\n');print('BACKGROUND121_EXACT_NATIVE_EXTRACTION_PROOF_PASS')
