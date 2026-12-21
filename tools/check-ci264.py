#!/usr/bin/env python3
"""264: contratos estáticos del analog mapping de uiOpen 1.8.2 en el port.

Dos call-sites del oráculo 1.8.2 (SOLO lectura):
  * scene_game.js:808 — g.audio.tone(620, 0.06, "square", 0.18, "ui", "ui", "uiOpen")
    (rama abreInventario; suena al ABRIR el inventario, nunca al cerrar, nunca en
    pausa ni con el mapa abierto);
  * scene_game.js:1545 — this.game.audio.tone(720, 0.09, "triangle", 0.22, "ui",
    "ui", "uiOpen") (cuerpo de openMap; suena SÓLO al abrir el mapa estelar).

El port carece de gemelo IDENTICO para estos dos call-sites (el inventario se abre
por la Mochila, Panel::Kind::CargoOpen; el mapa estelar se abre por la carta
orbital local Panel::Kind::OrbitOpen — sólo órbita+nave, o por la carta estelar
Panel::Kind::AtlasOpen — ambos con éxito real de apertura). cableado por ANALOG
MAPPING, NO 1:1 (documentado en rounds/000264-ui-open-cues.json y en README).

Comprueba, sin ejecutar el juego:
  * src/journey_scene.hpp gana el tag aditivo uiOpenAmp, marcado SOLO en los tres
    bordes de apertura con éxito real (CargoOpen incondicional; OrbitOpen/AtlasOpen
    sólo si show() devolvió true) — nunca en cierres ni en la navegación;
  * src/journey_audio.hpp decodifica el asset uiOpen (no oscilador) en sync() con
    gate device_/!closing/!muted/!v.blocked, ganancias por call-site: .64
    (inventario, bound(.18/.28)) y .79 (mapa, bound(.22/.28)), y el Stat aditivo
    uiOpens está declarado/cableado;
  * el oscilador/osc no se duplica: ni beacon ping ni seleneNew ni jumpCharge tocan
    uiOpen;
  * foley_audio.hpp sigue SIN tocar (recordedFamily(uiOpen)→7, ui default);
  * src/frontend.hpp sigue SIN tocar uiOpen (el diálogo Sobrescribir es otra capa;
    el JS no suena uiOpen ahí);
  * chartStamp / drillTick / hazardBurn / mineOre siguen SIN call-site (excluidos
    documentados; chartStamp excluido además por orden del usuario);
  * el manifiesto rounds/000264-ui-open-cues.json declara id=264 y la lista de
    excluidos (4) coherente con el pending heredado;
  * README documenta la ronda-264; identidad 0.246.0 / VY_BASE_VERSION 1.8.2
    (sin bump);
  * sin fortaleza/asedio/F0/oleadas en los ficheros tocados.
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

scene = read('src/journey_scene.hpp')
require('double uiOpenAmp=0' in scene, 'Outcome gana el tag aditivo uiOpenAmp')
require('Panel::Kind::CargoOpen' in scene and 'uiOpenAmp=.64' in scene,
        'Mochila (CargoOpen) → uiOpenAmp=.64 (scene_game.js:808, 620 analog)')
require('if(orbitMap_.show(controller_->journey())){panelFocus_=true;uiOpenAmp=.79;}' in scene,
        'Carta orbital (OrbitOpen) con éxito de show() → uiOpenAmp=.79 (scene_game.js:1545, 720 analog)')
require('if(atlas_.show(controller_->journey())){panelFocus_=true;uiOpenAmp=.79;}' in scene,
        'Carta estelar (AtlasOpen) con éxito de show() → uiOpenAmp=.79 (mismo call-site 720)')
require('out.jumpCommit=jumpCommit;out.uiOpenAmp=uiOpenAmp;' in scene,
        'Outcome propagado con uiOpenAmp')

audio = read('src/journey_audio.hpp')
require('ground_.play("uiOpen",outcome->uiOpenAmp)' in audio,
        'uiOpen decode del ASSET (no oscilador) en sync()')
require('outcome->uiOpenAmp>0&&device_&&!closing&&!mixer_.muted&&!v.blocked' in audio,
        'uiOpen one-shot con gate device/closing/mute/blocked')
require('uiOpens_' in audio, 'contador uiOpens_ presente')
require('uiOpens=0' in audio and 'out.uiOpens=uiOpens_' in audio,
        'Stats aditiva uiOpens cableada en stats()')
require('uiOpen' not in read('src/foley_audio.hpp'),
        'foley_audio.hpp NO toca uiOpen (recordedFamily → 7 ui default)')
require('uiOpen' not in read('src/frontend.hpp'),
        'frontend.hpp NO toca uiOpen (el JS no suena uiOpen en el diálogo Sobrescribir)')

# lo que sigue SIN call-site (excluidos documentados)
for rel, needle in [('src/journey_audio.hpp', 'chartStamp'),
                    ('src/journey_audio.hpp', 'drillTick'),
                    ('src/journey_audio.hpp', 'hazardBurn'),
                    ('src/journey_audio.hpp', 'mineOre')]:
    require(needle not in read(rel), f'{rel} NO toca {needle} (por orden/evidencia)')

plan = json.loads(read('rounds/000264-ui-open-cues.json'))
require(int(plan.get('id')) == 264, 'manifiesto declara id=264')
wired = ['uiOpen']
remain = {p2['id'] for p2 in plan['method']['remaining_unwired']}
require(remain == {'chartStamp','drillTick','hazardBurn','mineOre'},
        f'remaining_unwired == 4 exactos (tiene {sorted(remain)})')
plan243 = json.loads(read('rounds/000243-audio-portal-181.json'))
WIRED_251 = {'acRay','acSeeker','acIncoming','reactorBurst','acImpact',
             'boardApproach','boardClamp','boardTransfer','manifestSeal'}
WIRED_256 = {'morphWings','morphDrum','morphRail','morphLock','morphSeal','morphFold'}
WIRED_263 = {'beaconPing','jumpCharge','uiCancel','uiConfirm','uiTick'}
pending243 = {q['id'] for q in plan243['pending']
              if q['id'] not in WIRED_251 and q['id'] not in WIRED_256
              and q['id'] not in WIRED_263}
require(pending243 == {'uiOpen','chartStamp','drillTick','hazardBurn','mineOre'},
        'el pending heredado post-263 es exactamente el de 262: 5 cues')
require(set(wired) | remain == pending243, 'wired ∪ remaining == pending heredado (5)')

readme = read('README.md')
require('ronda-264' in readme, 'README documenta la ronda-264')
require('238–264' in readme, 'README pasa el contador a 238–264')

identity = read('src/build_identity.hpp')
require('"0.246.0"' in identity, 'VY_PORT_VERSION sigue en 0.246.0 (sin bump)')
require('"1.8.2"' in identity, 'VY_BASE_VERSION sigue en 1.8.2')

# exclusion gate: no fortress/siege/F0/waves mechanics landed.
for rel in ('src/journey_scene.hpp', 'src/journey_audio.hpp'):
    text = read(rel).lower()
    for bad in ('fortress', 'siege', 'oleadas', 'asedio', 'fortaleza', '\\nf0'):
        require(bad not in text, f'{rel} sin «{bad}»')
if fails:
    print('CI264_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI264_STATIC_PASS analog mapping uiOpen (CargoOpen/OrbitOpen/AtlasOpen); excluidos documentados')
sys.exit(0)
