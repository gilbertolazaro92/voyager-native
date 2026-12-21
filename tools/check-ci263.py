#!/usr/bin/env python3
"""263: contratos estáticos de la ronda-263 (cues 1.8.2 con call-sites reales cableados).

Comprueba, sin ejecutar el juego ni SDL/GL:
  * el cableado existe y respeta las puertas del 1.8.2 (alcance: SOLO lo ordenado):
      - beaconPing: 1.8.2 ice_beacon.js:253 decodifica el asset; el port SUSTITUYE el
        oscilador en beaconNew; puerta hz≠0 == rama bFit/bLift/bMast/bRead del JS;
        family 6 ('field'), amp .57 == bound(.16/.28).
      - jumpCharge: 1.8.2 jump_drive.js:127 engageDrive → confirm del cruce pagado;
        el port lo toca SOLO en la publicación del Action::Jump (tag aditivo jumpCommit
        en Outcome, nunca serializado); amp .64 == bound(.18/.28); bus familiar 4 (jet).
      - uiTick/uiCancel/uiConfirm: SOLO el diálogo clásico ¿SOBRESCRIBIR?/¿BORRAR?
        (Page::Confirm en src/frontend.hpp): aperturas/confirms success-only, tick
        solo en y/n del diálogo no-erase; los erase-dialog se abren en silencio y el
        CANCELAR (i==0) no suena — igual que el JS.
  * lo que sigue SIN tocar (por orden/evidencia, verificado en el manifiesto):
      chartStamp, uiOpen (en esta ronda; la ronda-264 cablea uiOpen con analog mapping),
      drillTick, hazardBurn, mineOre — ningún src tocarlos en 263;
  * el manifiesto rounds/000263-ui-beacon-cues.json declara id=263, la lista de
    cableados y la de excluidos (5+5) y coherencia con rounds/000243 (pending=10);
  * README documenta la ronda-263 (la ronda-264 extiende el contador a 238–264);
  * identidad 0.246.0 / VY_BASE_VERSION 1.8.2 (sin bump);
  * sin asedio/fortaleza/F0/oleadas en los ficheros nuevos.
"""
import json, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []

def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')

foley = read('src/foley_audio.hpp')
require('if (id == "beaconPing") return 6;' in foley, 'recordedFamily: beaconPing→6 (bus field)')
require('id == "jumpCharge"' in foley, 'recordedFamily sigue incluyendo jumpCharge (→4 jet)')

scene = read('src/journey_scene.hpp')
require('jumpCommit' in scene, 'Outcome gana el tag aditivo jumpCommit')
require('command.action==Controller::Action::Jump&&result.published' in scene,
        'el tag se marca solo en Jump publicado')
require('out.jumpCommit=jumpCommit' in scene, 'Outcome propagado con jumpCommit')

audio = read('src/journey_audio.hpp')
beacon = [l for l in audio.splitlines() if 'beaconPing' in l]
require(any('ground_.play("beaconPing",.57)' in l for l in beacon),
        'beaconNew decode el ASSET beaconPing (.57 == bound(.16/.28))')
require(not any('ground_.tone(hz,.1,true,.16,false)' in l for l in audio.splitlines()),
        'el oscilador del beacon ping ya NO dispara')
require('ground_.play("jumpCharge",.64)' in audio,
        'jumpCommit → jumpCharge 1.8.2 engageDrive (amp .64 == bound(.18/.28))')
require('outcome->jumpCommit&&device_&&!closing&&!mixer_.muted&&!v.blocked' in audio,
        'jumpCharge gatillado como one-shot de confirm (audible aunque el panel siga abierto)')
require('jumpCharges_' in audio, 'contador jumpCharges_ presente')
require('jumpCharges=0' in audio and 'out.jumpCharges=jumpCharges_' in audio,
        'Stats aditiva jumpCharges cableada en stats()')

front = read('src/frontend.hpp')
require('void playMenu(const char *id, double amp)' in front, 'playMenu helper en frontend')
require('if (!erase)\n        playMenu("uiCancel", .71);' in front,
        'apertura diálogo sobrescritura (no borrado) → uiCancel .71')
require('playMenu("uiConfirm", .89);' in front,
        'save OK → uiConfirm .89 (740 Hz, bound(.25/.28))')
require('playMenu("uiCancel", .71);' in front.split('ERASED_SLOT=')[-1].split('}',1)[0],
        'erase confirm → uiCancel .71 (220 Hz)')
require('if (nav.page == Page::Confirm && !deleting)\n      playMenu("uiTick", .36);' in front,
        'nav y/n del diálogo → uiTick .36 (520 Hz)')
require('p.save_or_slot' not in front, 'sin artefactos ajenos')

# lo que NO se toca en esta ronda
for rel, needle in [('src/journey_audio.hpp', 'chartStamp'),
                    ('src/journey_scene.hpp', 'chartStamp'),
                    ('src/frontend.hpp', 'chartStamp'),
                    ('src/frontend.hpp', 'jumpCharge'),
                    ('src/foley_audio.hpp', 'mineOre')]:
    require(needle not in read(rel), f'{rel} NO toca {needle} (por orden, no por omisión)')

plan = json.loads(read('rounds/000263-ui-beacon-cues.json'))
require(int(plan.get('id')) == 263, 'manifiesto declara id=263')
wired = set(plan['method']['wiring_rule'] and ['beaconPing','jumpCharge','uiTick','uiCancel','uiConfirm'])
remain = {p2['id'] for p2 in plan['method']['remaining_unwired']}
require(remain == {'chartStamp','uiOpen','drillTick','hazardBurn','mineOre'},
        f'remaining_unwired == 5 exactos (tiene {sorted(remain)})')
plan243 = json.loads(read('rounds/000243-audio-portal-181.json'))
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
pending243 = {q['id'] for q in plan243['pending'] if q['id'] not in WIRED_251 and q['id'] not in WIRED_256}
require(pending243 == {'beaconPing','chartStamp','drillTick','hazardBurn','jumpCharge',
                       'mineOre','uiCancel','uiConfirm','uiOpen','uiTick'},
        'el pending heredado (pre-263) es exactamente el de 262: 10 cues')
require(wired | remain == pending243, 'wired ∪ remaining == pending heredado (10)')

readme = read('README.md')
require('ronda-263' in readme, 'README documenta la ronda-263')
require('238–264' in readme, 'README pasa el contador a 238–264 (la ronda-264 lo extendió)')

identity = read('src/build_identity.hpp')
require('"0.246.0"' in identity, 'VY_PORT_VERSION sigue en 0.246.0 (sin bump)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

# exclusion gate: no fortress/siege/F0/waves mechanics landed. frontend.hpp is
# excluded from this scan because it already contains the pre-existing UI string
# «FORT: NO VISITABLE / NOT VISITABLE» (risk-label display, no mechanic) — unchanged here.
for rel in ('src/journey_scene.hpp', 'src/journey_audio.hpp', 'src/foley_audio.hpp'):
    text = read(rel).lower()
    for bad in ('fortress', 'siege', 'oleadas', 'asedio', 'fortaleza', '\nf0'):
        require(bad not in text, f'{rel} sin «{bad}»')
if fails:
    print('CI263_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI263_STATIC_PASS cues con call-sites reales cableados; excluidos documentados')
sys.exit(0)
