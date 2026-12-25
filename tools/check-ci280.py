#!/usr/bin/env python3
"""280: contratos estáticos de la ronda-280 (sub-bloque 2 del paquete fortaleza:
visitabilidad planetaria + asedio orbital en flujo + «Aterrizar en estación»).

La ronda-280 retira de forma coherente las compuertas que hacían inalcanzables
los planetas fortaleza y cablea el asedio de blockade.js en el flujo de juego:
  * orígenes/destinos naturales fortaleza legales (catalog_origin, journey
    bodyTravelReason, journey_crossing jumpReason, staging de estación);
  * el trayecto pagado a fortaleza emite ticket.siege con la fase pendiente
    (contacto forzado), makeContact arma foe/goal del plan (guns = boss con
    monturas que remontan con la estación) y settleLeg won marca la fase en
    el registro siegeProgress persistido (raíz opcional del sobre, patrón
    flightLog; saves viejos sin la clave siguen cargando);
  * «Aterrizar en estación» (requestFortressLanding: result/won/guns arma
    stationLanding; el siguiente won liquida con la bandera viva) y la guarda
    fortLandDenied en primary() mientras la órbita siga sellada;
  * roster surface danger-0 fortaleza con guarnición y rueda (patrol.js 1.8.4),
    con la divergencia documentada de la rueda danger-2 (base 1 legada por el
    snapshot native29, roster tope 40);
  * la F0 jugable (DeferredDestination de yard) y «Nueva F0» del Banco siguen
    diferidas (sub-bloque siguiente): el rótulo «aplazada» queda solo para F0;
  * suite CPU fort280 cableada en el sweep (78) y en el workflow; tests del
    diferido (126/149/223, local118/120, atlas144/catalog_selection) evolucionados
    con convivencia justificada; identidad 0.247.1 / 1.8.4 intacta (sin bump).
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

# --- identidad (sin bump) ---
bi = read('src/build_identity.hpp')
require(any(v in bi for v in ('#define VY_PORT_VERSION "0.247.1"', '#define VY_PORT_VERSION "0.247.0"')), 'VY_PORT_VERSION vigente (0.247.1; sin bump en la ronda)')
require('#define VY_BASE_VERSION "1.8.4"' in bi, 'VY_BASE_VERSION sigue en 1.8.4')

# --- manifiesto de ronda ---
plan = json.loads(read('rounds/000280-fortaleza-visitabilidad.json'))
require(int(plan.get('id')) == 280, 'manifiesto declara id=280')

# --- compuertas retiradas (visitabilidad planetaria) ---
require('hostile-origin-not-integrated' not in read('src/journey.hpp'),
        'journey.hpp: bodyTravelReason ya no rehúsa destinos hostiles/fortaleza')
require('hostile' not in read('src/journey_crossing.hpp'),
        'journey_crossing.hpp: jumpReason sin filtro de peligro/fortaleza')
require('!body->danger&&!body->fortress' not in read('src/station_archive.hpp'),
        'station_archive.hpp: el staging natural/regional ya no exige cuerpo seguro/no-fortaleza')
scope = read('src/journey_destination_scope.hpp')
require('F0: se aborda tras el asedio orbital' in scope and 'aplazada' not in scope, 'journey_destination_scope.hpp: la F0 se aborda tras el asedio (285; rótulo «aplazada» retirado)')

# --- asedio en flujo (ticket.siege -> makeContact -> settle won) ---
journey = read('src/journey.hpp')
require('requestFortressLanding' in journey, 'journey.hpp: «Aterrizar en estación» (requestFortressLanding)')
require('stationLanding' in journey, 'journey.hpp: fase stationLanding en el recorrido del asalto')
require('siegeProgress_' in journey, 'journey.hpp: registro siegeProgress_ de fases limpias')
require('armSiege' in journey, 'journey.hpp: makeContact arma la fase del ticket (armSiege)')
require('requestFortressLanding' in read('src/journey_controller.hpp'),
        'journey_controller.hpp: el primer won en result/guns arma el descenso (no liquida)')
require('siegeProgress' in read('src/journey_archive.hpp'),
        'journey_archive.hpp: persistencia siegeProgress (raíz opcional, patrón flightLog)')
require('landFortress' in read('src/flight_fields.hpp'),
        'flight_fields.hpp: ticket.landFortress serializado (solo true literal al restaurar)')
require('siege' in read('src/sortie_model.hpp') and 'goalOf' in read('src/sortie_model.hpp'),
        'sortie_model.hpp: frame de asedio y goalOf de fase')

# --- roster danger-0 fortaleza (patrol.js 1.8.4) ---
ef = read('src/expedition_field.hpp')
require('fortQuota' in ef, 'expedition_field.hpp: cuotas por zona (fortGroundLine/fortQuota)')
require('!cave&&fort&&b.danger<2' in ef,
        'expedition_field.hpp: rueda surface base 2 en fortaleza danger<2 (danger2 conserva base 1: divergencia native29 documentada)')

# --- F0 sigue diferida ---
require('bancoFortress' in read('src/frontend.hpp'),
        '«Nueva F0» portado en la 285 (bancoFortress en el pie del Banco; antes: sin portar, ci277)')

# --- suite fort280 cableada ---
sweep = read('tools/run-cpu-sweep.py')
require('fort280_tests' in sweep and '78 suites' in sweep, 'run-cpu-sweep.py: fort280 cableada (78 suites)')
wf = read('.github/workflows/sdl-tests.yml')
require('fort280_tests' in wf, 'workflow: paso CPU fort280')
require(any(c in wf for c in ('Run legacy CPU sweep (78 suites, rondas 259-280)', 'Run legacy CPU sweep (79 suites, rondas 259-285)', 'Run legacy CPU sweep (80 suites, rondas 259-286)')), 'workflow: sweep legacy renombrado a 78/259-280 al nacer; 79/259-285 desde la 285; 80/259-286 desde la 286')
require('Run CI280 static contracts' in wf, 'workflow: paso CI280 en fast-contracts')
require('"ci280"' in read('tools/check-all.py'), 'check-all.py registra ci280')
require("'238–280'" in read('tools/check-manifests.py'), 'check-manifests admite el rango 238–280')

if fails:
    print(f'CI280_STATIC_FAIL n={len(fails)} -> {"; ".join(fails)}')
    sys.exit(1)
print('CI280_STATIC_PASS sub-bloque 2: planetas fortaleza visitables, asedio en flujo con ticket.siege, aterrizaje en estación y persistencia siegeProgress; F0 jugable diferida al sub-bloque siguiente')
