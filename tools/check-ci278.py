#!/usr/bin/env python3
"""278: contratos estáticos de la ronda-278 (dibujo del combate espacial de 1.8.4).

  * src/orbital_art.hpp: AC-01, escolta, proyectiles, impactos y reactor; las piezas se
    comparan rectángulo a rectángulo con el original en tests/combat278_art_tests.cpp;
  * src/sortie_view.hpp: escena completa (aviso, despliegue, vuelo, resultado, abordaje),
    sólo lectura del modelo; sustituye al panel miniatura de la ronda-250;
  * INTRO / A del mando ejecutan la orden que ofrece la pantalla;
  * los carteles no prometen lo que el port no hace (volver al origen, remolque);
  * satélites, cañones y estación de fortaleza siguen fuera (orden del usuario).
"""
import json, re, sys
from pathlib import Path
R = Path(__file__).resolve().parents[1]
fails = []
def require(cond, msg):
    print(('ok: ' if cond else 'FALLO: ') + msg)
    if not cond: fails.append(msg)
read = lambda rel: (R/rel).read_text(encoding='utf-8', errors='ignore')
code = lambda s: re.sub(r'//[^\n]*', '', s)

require(json.loads(read('rounds/000278-orbital-combat-art.json')).get('id') == 278, 'manifiesto declara id=278')
art, view = read('src/orbital_art.hpp'), read('src/sortie_view.hpp')
host, scene = read('src/journey_host.hpp'), read('src/journey_scene.hpp')

for name in ('wing', 'beak', 'socket', 'gun', 'rail', 'rocketBody', 'plate', 'iris', 'fragment', 'bolt', 'littleHit', 'reactor'):
    require(re.search(rf'inline void {name}\(Pen &c', art) is not None, f'orbital_art.hpp: pieza {name}()')
for phase in ('alert', 'morph', 'fly', 'hold', 'boarding'):
    require(f'"{phase}"' in view, f'sortie_view.hpp: fase «{phase}»')
require('const Raster &render(const sortie::Sortie &f' in view, 'la escena recibe el combate por referencia constante')
for bad in ('flyTick', 'changePhase', 'settleLeg(', 'beginBoarding(', 'alcaudonMut', 'const_cast', 'rand(', 'glBegin', 'SDL_'):
    require(bad not in code(art) + code(view), f'dibujo sin «{bad}» (ni modelo, ni azar, ni GL)')
for bad in ('satelite', 'canon', 'fortress', 'stationLanding'):
    require(bad not in code(art) + code(view), f'dibujo sin «{bad}» (fuera de alcance)')
for bad in ('olver al origen', 'emolque', 'Retirada a'):
    require(bad not in code(view), f'cartel sin promesa falsa: «{bad}»')

require('sortieView_->render(*sortie,info)' in host and 'sortieSprite_.draw(rect,0,0,2)' in host, 'el viaje pinta la escena a pantalla completa')
require('rect(fx-1,fy-1,3,3,0xff6f6fff)' not in host, 'panel miniatura de cuadraditos retirado')
require('else if(sortieView_){sortieView_.reset()' in host, 'la memoria de la escena se libera al terminar')
require('if(enterNameEdge||controls_.edges[0])if(const auto*air=' in scene and 'vy::sortie::dryFlight(*air)' in scene, 'INTRO / A ejecutan la orden ofrecida')

tests = read('tests/combat278_art_tests.cpp')
require('COMBAT278_ART_PASS' in tests and tests.count('u}') == 52, 'prueba de dibujo con 52 piezas del original')
require('COMBAT278_SCENE_PASS' in read('tests/combat278_scene_tests.cpp'), 'prueba de la escena jugada con sus teclas')
require((R/'tools/orbital-art-golden.mjs').exists(), 'generador de la referencia conservado')
wf = read('.github/workflows/sdl-tests.yml')
for t in ('combat278_art_tests', 'combat278_scene_tests'):
    require(f'tests/{t}.cpp -o /tmp/{t}' in wf, f'workflow ejecuta {t}')
require('ronda-278' in read('README.md'), 'README documenta la ronda-278')

if fails:
    print(f'CI278_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}'); sys.exit(1)
print('CI278_STATIC_PASS dibujo 1.8.4 del combate espacial; escena de sólo lectura; órdenes en pantalla; sin fortaleza')
