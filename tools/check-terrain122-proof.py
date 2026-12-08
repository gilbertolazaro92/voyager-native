#!/usr/bin/env python3
"""122 Exact native assembly reuse, original114 provenance and historical preservation."""
from pathlib import Path
import hashlib,json
R=Path(__file__).resolve().parents[1];sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest();base=json.loads((R/'qa/baseline122.json').read_text())
s=(R/'src/strata.hpp').read_text();assert sha(R/'src/strata.hpp')==base['src/strata.hpp']
part=s[s.index('    p = &world;',s.index('  void generate(')):s.index('\n  void load(',s.index('  void generate('))];part=part[:part.rindex('\n  }')]
part=part.replace('    p = &world;','    Strata out;auto&p=out.p;auto&top=out.top;auto&bound=out.bound;auto&biomes=out.biomes;auto&fields=out.fields;auto&folio=out.folio;auto&wallPalettes=out.wallPalettes;\n    p = &world;').replace('top.assign(planet.heights.begin(), planet.heights.end());','top.assign(crust.begin(), crust.end());\n    for(auto&v:top)v/=16;').replace('planet.biomes[x]','nativeBiomes[x]').replace('auto m = mixAt(x, 5);','auto m = out.mixAt(x, 5);').replace('    reset();','    out.reset();out.p=nullptr;return out;')
assert part in (R/'src/journey_terrain.hpp').read_text()
old=(R/'tests/background121_sdl_tests.cpp').read_text();renamed=old.replace('int main(int argc,char**argv)','static int backgroundRegression122(int argc,char**argv)',1);assert renamed in (R/'tests/terrain122_sdl_tests.cpp').read_text()
manifest=json.loads((R/'reference/terrain122/manifest.json').read_text());assert manifest['version']=='1.6.14'and manifest['pages']==168
for n,h in manifest['sources'].items():assert sha(R/n)==h
for case in manifest['cases']:assert sha(R/'reference/terrain122'/case['file'])==case['sha256']
for n in ['src/main.cpp','src/visual_renderer.hpp','src/native_background.hpp','src/journey_background.hpp','src/journey.hpp','src/journey_archive.hpp','src/surface_flight_owner.hpp','src/return_flight.hpp','src/ground_surface_view.hpp','src/surface_state.hpp','src/world_generation.hpp','src/strata_fields.hpp','src/surface_restore.hpp']:
 assert sha(R/n)==base[n],n
out={'status':'PASS','native_strata':'Entire Strata including raster/bake/patch/palette unchanged by SHA baseline; Journey assembler copied same field preparation with retained crust/biomes instead of fresh Planet; nulls temporary World pointer.','assembly':'literal transformation verified','SDL121':'exact entire previous harness, only main renamed; no assertion relaxed','oracle':'NEW independent original1.6.14 fixture7types168pages/source and fixtureSHA pinned; not regeneration of absent historical terrain-generation corpus','model_archive_gameplay_App':'listed baseline files exact','strata_sha256':sha(R/'src/strata.hpp'),'terrain_header_sha256':sha(R/'src/journey_terrain.hpp'),'oracle_manifest_sha256':sha(R/'reference/terrain122/manifest.json')}
(R/'qa/terrain122-proof.json').write_text(json.dumps(out,indent=2)+'\n');print('TERRAIN122_NATIVE_ASSEMBLY_ORIGINAL114_PROVENANCE_PASS')
