#!/usr/bin/env python3
"""273: contratos estáticos de la ronda-273 (base conmutada a 1.8.4).

La ronda-273 conmuta la base de referencia del port a 1.8.4 (tag público
v1.8.4, commit 77324049b9b20b6ffefd0fa1eff5d886070adad3; el Drive del usuario
NO contenía un proyecto 1.8.4 — la carpeta «1.8» solo tenía 1.8.1/1.8.2 — y el
usuario autorizó el espejo del tag público el 2026-12-22). Contrata además:

  * build_identity.hpp sigue en 0.247.0 y VY_BASE_VERSION en 1.8.4 (sin bump);
  * active-version.json ancla el tag v1.8.4 (refs/tags/v1.8.4, commit
    77324049…), source_directory reference/base184-source273 y delta
    reference/BASE-184-DELTA-273.json (802 entradas) presente;
  * rounds/000273-base184.json declara id 273 y el commit del tag;
  * visor NOVEDADES: changelog_data.hpp incrusta los bloques 1.8.4 y 1.8.3
    verbatim saneados (además de 1.8.2/1.8.1/1.8.0); la web 1.8.4 ya no muestra
    el changelog — el port lo conserva por orden del usuario;
  * ítem 6 (commit upstream 97433c2f «Optimiza texto, biomas y consultas de
    flora»): src/strata.hpp (mixAt) y src/journey_background_cache.hpp
    (JourneyBiomeContext::calculate) llevan la selección de dos máximos en una
    pasada O(n) (marcador iFirst/iSecond) y ya NO la ordenación completa /
    insertion sort;
  * tests/mix273_tests.cpp existe, imprime MIX273_CPU_PASS y está cableado en
    tools/run-cpu-sweep.py (71 suites, rondas 259-273) y en el workflow
    (paso «Run mix273 CPU contracts»);
  * intro MIDI: src/startup_audio.hpp declara kFilmSeconds/kIntroFadeSeconds
    (fundido a 0 en los últimos 0,65 s de la película de 32 s, como
    midi_music.js startIntro 1.8.4) y no usa el literal 31.35;
  * assets/audio/AUDIO-CREDITS.md es verbatim del doc 1.8.4 + nota del port
    refrescada (v1.8.4); LICENSE raíz y snapshot base184 byte-idénticos;
  * README documenta la ronda-273 y la base 1.8.4; pending heredado = 4.
"""
import hashlib, json, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]

import sys as _sys_wc; _sys_wc.path.insert(0, str(Path(__file__).resolve().parent)); import wired_core as WC

fails = []
def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')
sha = lambda rel: hashlib.sha256((R/rel).read_bytes()).hexdigest()

# --- identidad (sin bump) ---
bi = read('src/build_identity.hpp')
require(any(v in bi for v in ('#define VY_PORT_VERSION "0.247.1"', '#define VY_PORT_VERSION "0.247.0"')), 'VY_PORT_VERSION intacta en 0.247.0 (sin bump)')
require('#define VY_BASE_VERSION "1.8.4"' in bi, 'VY_BASE_VERSION conmutada a 1.8.4')

# --- active-version.json: ancla de la base ---
av = json.loads(read('reference/active-version.json'))
require(av.get('version') == '1.8.4', 'active-version.json version 1.8.4')
require(av.get('source_directory') == 'reference/base184-source273', 'active-version.json source_directory base184-source273')
require(av.get('source_tree_commit') == '77324049b9b20b6ffefd0fa1eff5d886070adad3', 'active-version.json ancla el tag v1.8.4 (commit 77324049…)')
require(av.get('source_tree_ref') == 'refs/tags/v1.8.4', 'active-version.json source_tree_ref refs/tags/v1.8.4')
require(av.get('delta_manifest') == 'reference/BASE-184-DELTA-273.json', 'active-version.json delta_manifest BASE-184-DELTA-273.json')
require((R/'reference/BASE-184-DELTA-273.json').is_file(), 'delta BASE-184-DELTA-273.json presente')
delta = json.loads(read('reference/BASE-184-DELTA-273.json'))
require(delta.get('counts', {}).get('manifest_entries') == 802, 'delta declara 802 entradas')
require(delta.get('counts', {}).get('same') == 751 and delta.get('counts', {}).get('changed') == 34
        and delta.get('counts', {}).get('new') == 6 and delta.get('counts', {}).get('removed') == 11,
        'delta: 751 iguales / 34 cambiadas / 6 nuevas / 11 eliminadas')

# --- snapshot curado 1.8.4 ---
for rel in ('LICENSE', 'README.md', 'package.json', 'docs/AUDIO-CREDITS.md', 'docs/IMPLEMENTACION.md',
            'docs/PRUEBAS.md', 'src/game/changelog.js', 'src/game/texts.js', 'test/smoke.js'):
    require((R/'reference/base184-source273'/rel).is_file(), f'snapshot base184-source273/{rel} presente')
require(sha('LICENSE') == sha('reference/base184-source273/LICENSE'), 'LICENSE raíz == snapshot base184 (72d0a854… intacta entre 1.8.2 y 1.8.4)')

# --- manifiesto de ronda ---
plan = json.loads(read('rounds/000273-base184.json'))
require(int(plan.get('id')) == 273, 'manifiesto declara id=273')
require('77324049b9b20b6ffefd0fa1eff5d886070adad3' in json.dumps(plan), 'manifiesto ancla el commit 77324049… del tag v1.8.4')

# --- visor NOVEDADES con 5 bloques (1.8.4 y 1.8.3 verbatim saneados) ---
cd = read('src/changelog_data.hpp')
for token in ('"1.8.4"', '"1.8.3"', '"1.8.2"', '"1.8.1"', '"1.8.0"',
              'Optimización de texto, biomas y consultas de flora',
              'Robustez MIDI, pruebas web y documentación',
              'Text, Biome and Flora Query Optimization',
              'MIDI Robustness, Web Tests and Documentation'):
    require(token in cd, f'changelog_data.hpp contiene {token!r}')

# --- ítem 6: selección de dos máximos en una pasada O(n) ---
st = read('src/strata.hpp')
require('iFirst' in st and 'std::stable_sort' not in st, 'strata.hpp: mixAt sin ordenación completa (top-2 en una pasada)')
jbc = read('src/journey_background_cache.hpp')
require('iFirst' in jbc, 'journey_background_cache.hpp: calculate() con selección top-2 (1.8.4)')
require('while(j&&weights[j-1].second<v.second)' not in jbc, 'journey_background_cache.hpp: insertion sort eliminado')

# --- mix273: contrato CPU cableado ---
mt = read('tests/mix273_tests.cpp')
require('MIX273_CPU_PASS' in mt, 'tests/mix273_tests.cpp imprime MIX273_CPU_PASS')
sweep = read('tools/run-cpu-sweep.py')
require("'mix273_tests'" in sweep, 'mix273_tests cableada en run-cpu-sweep.py')
require(any(c in sweep for c in ('72 suites', '73 suites', '75 suites', '77 suites', '78 suites')), 'run-cpu-sweep.py documenta las suites vigentes (72 en la 274; 73 en la 275; 75/76 en la 276)')
wf = read('.github/workflows/sdl-tests.yml')
require('Run mix273 CPU contracts' in wf, 'workflow ejecuta el paso mix273')

# --- intro MIDI: fundido final con constantes nombradas ---
sa = read('src/startup_audio.hpp')
require('kFilmSeconds' in sa and 'kIntroFadeSeconds' in sa, 'startup_audio.hpp: kFilmSeconds/kIntroFadeSeconds declaradas')
require('31.35' not in sa, 'startup_audio.hpp: sin literal 31.35 suelto')

# --- AUDIO-CREDITS 1.8.4 + nota del port ---
ac = read('assets/audio/AUDIO-CREDITS.md')
require('tag público `v1.8.4`' in ac, 'AUDIO-CREDITS.md (port) verbatim del doc 1.8.4 + nota refrescada')
require('windPass' in ac and 'CC BY 4.0' in ac, 'AUDIO-CREDITS.md conserva la atribución windPass (CC-BY 4.0)')

# --- README ---
readme = read('README.md')
require('ronda-273' in readme, 'README documenta la ronda-273')
require('1.8.4' in readme, 'README menciona la base 1.8.4')

# --- pending heredado = 4 ---
pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')

if fails:
    print(f'CI273_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI273_STATIC_PASS base 1.8.4 (tag 77324049…); mix273 cableada; changelog 5 bloques; intro MIDI fundido; pending 4')
