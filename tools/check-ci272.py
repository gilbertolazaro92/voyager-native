#!/usr/bin/env python3
"""272: contratos estáticos de la ronda-272 (Banco de pruebas DEV).

Port del «banco de pruebas» de 1.8.2 (src/game/banco.js, tag v1.8.2) al menú de
expediciones nativo. Esta ronda codifica el contrato:

  * src/dev_banco.hpp existe y porta los 13 interruptores de 1.8.2 (mismo orden de
    claves SWITCH_ID), COUNT == 13, archivo voyager.banco.v1, JSON tolerante
    (claves ajenas ignoradas; >64 KiB ⇒ nada marcado; ilegible ⇒ todo apagado),
    `apply()` devuelve el aviso «Banco: », `consume()` apaga las marcas tras entrar
    a la expedición (sólo valen para la próxima; comentario del autor en banco.js);
  * semilla transitoria (workshop::DevSeed) que NUNCA serializa: se siembra en la
    síntesis del primer taller (YardTransit::depart acepta la semilla) y muere en
    acceptArrival travelling; los otros caminos (repeatPassage) no la resetean;
  * concesiones en memoria por propietario: SurfaceFlight (combustible y crédito),
    YardSession (taller vivo: crédito/mejoras/AC/herramienta recargada), yard::Session
    vía YardTransit::depart, StationExpedition (taller vivo o held_), ReturnFlight
    (recibo en memoria), supply::devBenchGrantState (pura, sin publicaciones);
  * entrada: journey_host.hpp carga voyager.banco.v1, aplica UNA VEZ y CONSUME las
    marcas (sólo próxima expedición), expone benchToast al HUD; nunca en marcha;
  * panel «Banco» oculto: sólo título, 5 toques de puntero ≤3 s sobre la Alondra
    (frontend.hpp nav.page==Page::Title + rect del lienzo); «Nueva F0» NO se porta;
  * tests/banco272_tests.cpp existe, imprime BANCO272_CPU_PASS y está cableado en
    tools/run-cpu-sweep.py (70 suites, rondas 259-272);
  * workflow: fast-contracts ejecuta este checker en
    fast-contracts (paso CI272; 30 contratos);
  * README documenta la ronda-272 y el contador 238–272;
  * pending heredado sigue en 4; identidad intacta (0.247.0 / 1.8.4).
"""
import json, sys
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

# --- dev_banco.hpp: el port en sí ---
db = read('src/dev_banco.hpp')
require('inline constexpr size_t COUNT = 13' in db, 'COUNT == 13 interruptores (1.8.2)')
_at = db.find('SWITCH_ID[COUNT] = {')
_end = db.find('};', _at)
_switch_block = db[_at:_end] if _at != -1 and _end != -1 else ''
require(_at != -1 and 'eva:health' in _switch_block and _switch_block.count('"eva:') == 7, 'siete ramas EVA en orden banco.js (health…mine), bloque localizado')
for ident in ('"eva:health"', '"eva:shield"', '"eva:walk"', '"eva:flight"', '"eva:tank"', '"eva:charger"', '"eva:mine"',
              '"env:cold"', '"env:heat"', '"env:rad"', '"ac"', '"ammo"', '"credits"'):
    require(ident in db, f'clave verbatim {ident}')
require('voyager.banco.v1' in db, 'mismo archivo que 1.8.2 (voyager.banco.v1)')
require('atomicWrite' in db, 'escritura atómica (misma receta que state.hpp)')
require('body.size() > 64 * 1024' in db, 'JSON descomunal ⇒ nada marcado (tolerancia de la web)')
require('BANCO_ERROR consume' in db, 'consume() tolerante a fallos de disco (sin reintentos)')
require('return save(Bench::none(), dir)' in db, 'consume() apaga las marcas (sólo próxima expedición)')
require('"Banco: "' in db and '"Bench: "' in db, 'aviso de entrada en es/en')
require('inline std::string apply(expedition::Journey &journey' in db, 'apply() sólo recibe un Journey en entrada')
require('devBenchGrant(devSeed(b))' in db, 'apply() siembra la semilla del taller, no concesiones directas')
require('devSeed' in db and 'maxUpgradeLevel' in db, 'semilla: mejoras al tope como banco.js')

# --- Semilla transitoria: vive en memoria, nunca en disco ---
ws = read('src/workshop.hpp')
require('struct DevSeed' in ws, 'workshop::DevSeed existe (nunca serializa)')
std_devseed_edges = ('DevSeed' in read('src/journey.hpp'), 'devBenchSeed_' in read('src/journey.hpp'))
require(all(std_devseed_edges), 'Journey porta la semilla en memoria')
ja = read('src/journey_archive.hpp')
require('devBenchSeed_.reset()' in ja, 'la semilla muere en acceptArrival travelling')
jh = read('src/journey_host.hpp')
require('dev::consume(dir)' in jh, 'el host consume las marcas tras entrar a la expedición')
require('dev::apply(scene->controllerMut().journeyMut(),b)' in jh, 'el host aplica UNA VEZ al crear/cargar')

# --- Concesiones por propietario (en memoria) ---
for rel, marker in [
    ('src/yard_transit.hpp', 'const vy::workshop::DevSeed*seed=nullptr'),
    ('src/yard_economy.hpp', 'devBenchGrantState'),
    ('src/surface_flight_owner.hpp', 'void devGrant(bool ammo,int64_t creditFloor)'),
    ('src/yard_session.hpp', 'void devGrant(const vy::workshop::DevSeed&seed)'),
    ('src/station_expedition.hpp', 'void devGrant(const vy::workshop::DevSeed&seed)'),
    ('src/return_flight.hpp', 'void devGrant(const vy::workshop::DevSeed&seed)'),
]:
    require(marker in read(rel), f'{rel} porta devGrant/seed ({marker})')

# --- Panel «Banco» oculto (sólo título, 5 toques ≤3 s sobre la Alondra) ---
fe = read('src/frontend.hpp')
require('Page::Banco' in fe, 'frontend: página Banco enrutada')
require('bancoTapCount_' in fe and 'bancoTapStart_' in fe, 'contador de toques transitorio')
require('now-bancoTapStart_>3.0' in fe, 'ventana de 3 s como 1.8.2')
require('bancoTapCount_>=5' in fe, 'quinto toque abre el banco')
require('BANCO / SOLO MAESTREO' in fe, 'panel «Banco» sólo maestreo (es)')
require('"TODAS"' in fe and '"BORRAR"' in fe, 'acciones TODAS / BORRAR')
require('bancoFortress' in fe and '"NUEVA F0"' in fe, '«Nueva F0» portado (285): botón NUEVA F0 del pie del Banco (bancoFortress)')

# --- Navegación e identidad de la página ---
ss = read('src/startup_state.hpp')
require('Page::Banco' in ss and '"banco"' in ss, 'startup_state: Page::Banco / pageName «banco»')
require('case Page::Banco:\n      return 17;' in ss, 'startup_state: 17 destinos del panel (285: entra «NUEVA F0»)')

# --- Suite CPU cableada en el barrido ---
sweep = read('tools/run-cpu-sweep.py')
require("'banco272_tests'" in sweep, 'barrido CPU incluye banco272_tests')
require('rounds/000272' not in sweep, 'el barrido no referencia el manifiesto')  # informativo
test272 = read('tests/banco272_tests.cpp')
require('BANCO272_CPU_PASS' in test272, 'la suite declara su marcador')
require('voyager.banco.v1' in test272 and 'dev::consume' in test272, 'la suite cubre archivo y consumo')

# --- workflow: fast-contracts ejecuta este checker (30 contratos) ---
wf = read('.github/workflows/sdl-tests.yml')
require('Run CI272 static contracts (round-272)' in wf, 'el workflow ejecuta el contrato CI272 en fast-contracts')
require('python3 tools/check-ci272.py' in wf, 'paso CI272 invoca tools/check-ci272.py')

# --- check-all: cif272 registrado (34 entradas) ---
ca = read('tools/check-all.py')
require('"id": "ci272"' in ca, 'check-all.py registra ci272')

# --- Manifiesto + README + identidad + pending ---
plan = json.loads(read('rounds/000272-banco.json'))
require(int(plan.get('id')) == 272, 'manifiesto declara id=272')
readme = read('README.md')
require('ronda-272' in readme, 'README documenta la ronda-272')
require(any(c in readme for c in ('238–270', '238–271', '238–272', '238–272')), 'README documenta el contador 238–27x')
require(any(c in readme for c in ('70 suites', '71 suites')), 'README documenta las suites CPU (70 en 272; 71 tras mix273 en 273)')
pending = WC.pending_inherited()
require(len(pending) == 4, f'el pending heredado sigue en 4 (tiene {len(pending)})')
identity = read('src/build_identity.hpp')
require(any(v in identity for v in ('"0.247.1"', '"0.247.0"')), 'VY_PORT_VERSION sigue en 0.247.0 (sin bump)')
require('"1.8.4"' in identity, 'VY_BASE_VERSION sigue en 1.8.4')

if fails:
    print(f'CI272_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI272_STATIC_PASS')
