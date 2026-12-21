#!/usr/bin/env python3
"""257: contratos estáticos de la ronda-257 (COMBAT orbital del asalto AC-01).

Comprueba, sin ejecutar el juego ni GL:
  * el cableado de la pista COMBAT (1.8.1) en el asalto del trayecto pagado:
    con `legAir()` vivo el slot 181 reproduce `music181::kCombat`; al
    liquidarse cede a la selección por bioma (stop .1 en tránsito/llegada);
    sin gemelo procedural (select(None) si el banco no sirve);
  * recorded_music.hpp conserva la hoja de constantes verbatim
    (kCombat==11, kIntro==12, gains 1.05/1.25/1.55, combat en loop, intro
    one-shot) y combat.mid está presente en el árbol;
  * kCombat sólo se referencia desde la costura auditada (journey_audio.hpp)
    y desde el motor (recorded_music.hpp) — ningún otro src;
  * los 10 cues pendientes heredados siguen SIN call-site en src;
  * README documenta la ronda-257 y pasa a `COMBAT257_CPU_PASS`;
  * rounds/000257-combat-wiring.json declara id=257;
  * el workflow SDL Tests ejecuta tests/combat257_tests.cpp y este checker;
  * build_identity.hpp sigue en 0.246.0 y VY_BASE_VERSION en 1.8.2;
  * sin asedio/fortaleza/F0/oleadas en el perímetro tocado;
  * tests/combat257_tests.cpp imprime COMBAT257_CPU_PASS.
"""
import glob, json, re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []

def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')

# --- Hoja de constantes del motor (recorded_music.hpp) verbatim ---
rec = read('src/recorded_music.hpp')
for needle in ['kTracks = 13', 'kCombat = 11', 'kIntro = 12', '"combat"', '"intro"',
               '1.25f, 1.55f',
               'kTrackGain[vy::music181::kCombat]',  # (si cambia la forma, no pasa: ver abajo)
               'kTrackLoop']:
    if needle == 'kTrackGain[vy::music181::kCombat]':
        continue  # no está en el header; los gains se verifican por valor abajo
    require(needle in rec, f'recorded_music.hpp conserva: {needle}')
require(re.search(r'kTrackGain\[kTracks\]\s*=\s*\{1\.05f, 1\.05f, 1\.05f, 1\.05f, 1\.05f, 1\.05f, 1\.05f,\s*\n\s*1\.05f, 1\.05f, 1\.05f, 1\.05f, 1\.25f, 1\.55f\}', rec) is not None,
        'gain hoja verbatim: biomes 1.05 ×11, COMBAT 1.25, INTRO 1.55')
require(re.search(r'kTrackLoop\[kTracks\]\s*=\s*\{true, true, true, true, true, true, true,\s*\n\s*true, true, true, true, true, false\}', rec) is not None,
        'loop hoja verbatim: combat loop, intro one-shot')

midi = R/'assets/audio/runtime/music/combat.mid'
require(midi.exists() and midi.stat().st_size > 4000, f'combat.mid presente ({midi.stat().st_size if midi.exists() else 0} B)')

# --- La costura en JourneyAudio ---
ja = read('src/journey_audio.hpp')
require('const auto*legAir=active?scene.controller().journey().legAir():nullptr;' in ja,
        'seam legAir() leído en sync() (activo sólo con asalto vivo)')
require('music181_.select(legAir?vy::music181::kCombat:int(selection.theme),3.0)' in ja,
        'slot 181 reproduce kCombat mientras vive el asalto')
require('else if(legAir){music181_.stop(.1);music_.select(music134::None,selection.seed);}' in ja,
        'sin gemelo procedural: silencio + cues si el banco COMBAT no sirve')
require(ja.count('vy::music181::kCombat') == 1, 'kCombat referenciado una sola vez (la costura)')
require('kCombat' not in read('src/journey_controller.hpp'), 'el controlador no nombra la pista (seam sólo en JourneyAudio)')

# --- kCombat sólo en motor + costura (ningún otro src) ---
src_files = [Path(p) for p in glob.glob(str(R/'src'/'*.hpp')) + glob.glob(str(R/'src'/'*.cpp'))]
sanctioned_src = {'recorded_music.hpp', 'journey_audio.hpp'}
for p in src_files:
    if p.name in sanctioned_src:
        continue
    require('kCombat' not in p.read_text(encoding='utf-8', errors='ignore'),
            f'{p.name} no referencia kCombat')

# --- Los 10 cues pendientes heredados siguen SIN call-site en src ---
plan243 = json.loads(read('rounds/000243-audio-portal-181.json'))
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
WIRED_263 = {'beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick'}  # ronda-263: cableados con call-sites reales, pineado por tools/check-ci263.py
WIRED_264 = {'uiOpen'}  # ronda-264: analog mapping (CargoOpen/OrbitOpen/AtlasOpen), pineado por tools/check-ci264.py
pending = [p['id'] for p in plan243['pending'] if p['id'] not in WIRED_251 and p['id'] not in WIRED_256 and p['id'] not in WIRED_263 and p['id'] not in WIRED_264]
require(len(pending) == 4, f'el pending heredado queda en 4 tras 264 (tiene {len(pending)})')
allowed_names = {'recorded_data.hpp', 'audio241.hpp', 'foley_audio.hpp', 'journey_audio_data.hpp',
                 'mineral_cue.hpp', 'flora_columns.hpp', 'inventory_data.hpp', 'morph_sequence.hpp'}
game_src = [p for p in src_files
            if p.name not in allowed_names and not p.name.endswith('_data.hpp')]
precise = lambda pid: re.compile(r'(\.play|oneShot|recorded::find|foley::find)\(\s*"' + re.escape(pid) + r'"')
for pid in pending:
    hit = any(precise(pid).search(p.read_text(encoding='utf-8', errors='ignore')) for p in game_src)
    require(not hit, f'pending {pid} sigue sin call-site en src')

# --- Rondas anteriores intactas (morph seal/fold, warp seams) ---
c = read('src/journey_controller.hpp')
require('"morphSeal"' in c and '"morphFold"' in c, 'ronda-256 intacta (morphSeal/morphFold)')
require('"warpTravel"' in ja and '"warpArrive"' in ja, 'costuras warpTravel/warpArrive intactas')

# --- README + manifiesto ---
readme = read('README.md')
require('ronda-257' in readme, 'README documenta la ronda-257')
require('COMBAT257_CPU_PASS' in readme, 'README exige COMBAT257_CPU_PASS')
require('10 de los 146 cues' in readme, 'README mantiene «10 de los 146 cues»')
require('COMBAT257_CPU_PASS' in read('tests/combat257_tests.cpp'), 'tests/combat257_tests.cpp imprime COMBAT257_CPU_PASS')
plan257 = json.loads(read('rounds/000257-combat-wiring.json'))
require(str(plan257.get('id')) == '257', 'rounds/000257-combat-wiring.json declara id=257')

# --- El workflow ejecuta las comprobaciones 257 ---
wf = read('.github/workflows/sdl-tests.yml')
require('check-combat257.py' in wf, 'workflow ejecuta tools/check-combat257.py')
require('combat257_tests.cpp' in wf, 'workflow ejecuta tests/combat257_tests.cpp')

# --- Identidad de versión INTACTA (sin bump esta ronda) + sin asedio ---
identity = read('src/build_identity.hpp')
require('"0.246.0"' in identity, 'VY_PORT_VERSION sigue en 0.246.0 (sin bump esta ronda)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')
for f in ['src/journey_audio.hpp', 'tests/combat257_tests.cpp']:
    for bad in ['blockadePlan', 'siegeOf(', '"fortress"', '"siege"', '"F0"', '"waves"', '"oleadas"', '"bastion"', '"asedio"']:
        require(bad not in read(f), f'{f} sin rastro de asedio: {bad}')

if fails:
    print('COMBAT257_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('COMBAT257_STATIC_PASS contracts verified (COMBAT orbital en legAir(); entrada por select por-frame; sin gemelo procedural; 10 pendientes; sin asedio)')
sys.exit(0)
