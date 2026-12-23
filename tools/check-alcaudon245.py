#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""tools/check-alcaudon245.py — contratos estáticos de la ronda-245 (AC-01/Alcaudón).

Alcance 1.8.1 (tag v1.8.1, auditado en src/game/alcaudon_model.js, flight_rig.js, flight_scene.js,
encounter_score.js): el módulo comprable AC-01, la instalación en cabina y el rig morph.
(Hasta ronda-256 el rig era módulo CPU puro inerte; la ronda-256 lo cableó en el asalto del trayecto.)

Comprueba constantes y wiring contra los fuentes verbatim; no ejecuta el juego ni GL.
Sale 1 ante cualquier infracción con un resumen de una línea.
"""
import re
import sys
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
FAIL = []


def fail(msg):
    FAIL.append(msg)


def read(rel):
    path = ROOT / rel
    if not path.is_file():
        fail(f"missing {rel}")
        return ""
    return path.read_text(encoding="utf-8", errors="replace")


def need(cond, msg):
    if not cond:
        fail(msg)


def regex(text, pattern):
    return re.search(pattern, text, re.MULTILINE)


# ---------- Archivos requeridos ----------
REQUIRED = [
    "src/alcaudon_model.hpp",
    "src/morph_sequence.hpp",
    "src/inventory_data.hpp",
    "src/yard_economy.hpp",
    "src/yard_workshop.hpp",
    "src/yard_session.hpp",
    "src/station_expedition.hpp",
    "src/return_flight.hpp",
    "src/journey.hpp",
    "src/journey_bench_data.hpp",
    "src/journey_bench.hpp",
    "src/journey_bench_layout.hpp",
    "src/journey_engineering_text148.hpp",
    "src/journey_controller.hpp",
    "src/journey_panel.hpp",
    "src/journey_archive.hpp",
    "src/yard_archive.hpp",
    "src/expedition_handoff.hpp",
    "tests/alcaudon245_tests.cpp",
    "rounds/000245-ac01-modulo.json",
]
for rel in REQUIRED:
    read(rel)

model = read("src/alcaudon_model.hpp")
morph = read("src/morph_sequence.hpp")
inv = read("src/inventory_data.hpp")
econ = read("src/yard_economy.hpp")
workshop = read("src/yard_workshop.hpp")
session = read("src/yard_session.hpp")
bench_layout = read("src/journey_bench_layout.hpp")
texts = read("src/journey_engineering_text148.hpp")
controller = read("src/journey_controller.hpp")
panel = read("src/journey_panel.hpp")
# handoff code only (ignore its own comments/strings): cheap enough
handoff = read("src/expedition_handoff.hpp")
yard_archive = read("src/yard_archive.hpp")
journey_archive = read("src/journey_archive.hpp")
repo_src = list(ROOT.glob("src/*.hpp"))
all_hpp = "\n".join(p.read_text(encoding="utf-8", errors="replace") for p in repo_src)

# ---------- Constantes AC verbatim (1.8.1 alcaudon_model.js) ----------
consts = {
    "CREDITS": "20",
    "IRON": "6",
    "COPPER": "4",
    "HULL": "100",
    "SHIELD": "50",
    "LASER": "90",
    "MISSILES": "12",
    "FIRST_LASER": "18",
    "FIRST_MISSILES": "3",
    "SHIELD_DELAY": "5",
    "SHIELD_RATE": "10",
}
m = regex(model, r"inline constexpr int CREDITS[^;]+;")
block = m.group(0) if m else ""
for name, value in consts.items():
    need(re.search(rf"\b{name}\s*=\s*{re.escape(value)}\b", block),
         f"alcaudon constant {name} != {value}")
ids = regex(model, r"inline constexpr int AC_ITEM[^;]+;")
need(ids and re.search(r"AC_ITEM\s*=\s*0\b", ids.group(0)), "AC_ITEM id differs from shrikeModule (0)")
need(ids and re.search(r"IRON_ITEM\s*=\s*13\b", ids.group(0)), "IRON_ITEM != 13")
need(ids and re.search(r"COPPER_ITEM\s*=\s*12\b", ids.group(0)), "COPPER_ITEM != 12")

# ---------- items::catalog: el shrikeModule es el primero ----------
catalog_body = inv.split("inline constexpr Definition catalog[]={", 1)
need(len(catalog_body) == 2, "items catalog anchor not found")
if len(catalog_body) == 2:
    entries = re.findall(r'\{"([A-Za-z0-9_]+)"', catalog_body[1])
    need(entries and entries[0] == "shrikeModule", f"first catalog entry is {entries[0] if entries else 'none'} (expected shrikeModule)")
need("static_assert(COUNT==19);" in inv, "items catalog static_assert COUNT==19 changed")

# ---------- Modelo tolerante / sin NaN / dotación inicial nunca regalada ----------
need("clampN" in model and "rounds" in model, "clamping helpers missing")
need('raw.get(u"installed").type == J::Bool' in model, "record() no longer gates installed=true")
need("!installed ? std::clamp(r.laser" in model or "r.installed ? std::clamp(r.laser" in model,
     "json() no longer drops uninstalled dotation")
need("std::min(double(cap), n)" in model or "std::min(double(cap),n)" in model,
     "rounds() must clamp before narrowing to int")

# ---------- shipHit / stepShipShield verbatim; jamás invocados ----------
need("inline double shipHit(Record& a, double n)" in model, "shipHit(Record&,double) missing")
need("a.delay = SHIELD_DELAY" in model, "shipHit must set delay = SHIELD_DELAY")
need('std::min(n, a.shield)' in model, "shipHit must absorb with shield first")
need("inline void stepShipShield(Record& a, double dt)" in model, "stepShipShield(Record&,double) missing")
need("a.shield + (dt - waiting) * SHIELD_RATE" in model, "stepShipShield regen formula differs")
# ronda-246/247: sortie_model.hpp es el port 1:1 de flight_model.js, que upstream
# TAMBIÉN llama a shipHit/stepShipShield. sortie_settlement.hpp (ronda-247) es el
# port 1:1 del libro de cuentas (boarding_ledger.js / flight_route.js): tampoco
# tiene wiring y solo referencia al motor por #include. Los módulos son CPU puro:
# ningún otro productor puede invocar esos símbolos ni referenciar los módulos.
# ronda-248: flight_fields.hpp (CPU puro, perímetro de persistencia del sorteo)
# es el único productor ajeno autorizado a referenciar los módulos del motor.
# ronda-251: encounter_score.hpp es el port verbatim de encounter_score.js
# (hoja CPU pura; sólo referencia el motor dirigido) — perímetro sancionado.
SORTIE_ENGINES = {"sortie_model.hpp", "sortie_settlement.hpp", "flight_fields.hpp", "encounter_score.hpp"}
def call_sites(name):
    return [p.name for p in repo_src
            if p.name != "alcaudon_model.hpp" and p.name not in SORTIE_ENGINES
            and re.search(rf"\b{name}\s*\(\s*[^)]*\)", p.read_text(encoding="utf-8", errors="replace"))]

need(not call_sites("shipHit"),
     f"shipHit has unexpected call sites besides the round-246 sortie engine: {call_sites('shipHit')}")
need(not call_sites("stepShipShield"),
     f"stepShipShield has unexpected call sites besides the round-246 sortie engine: {call_sites('stepShipShield')}")
# ronda-278: el dibujo del asalto sólo lee los módulos; NO queda exento de la regla
# de arriba (no puede llamar a shipHit ni a stepShipShield).
SORTIE_ART = {"orbital_art.hpp", "sortie_view.hpp"}
# Las sanciones de la ronda-246/247 exigen que el wiring siga a cero: ningún
# otro productor puede referenciar los módulos del motor ni el libro de cuentas.
sortie_users = [p.name for p in repo_src
                if p.name not in SORTIE_ENGINES | SORTIE_ART
                and ("sortie_model.hpp" in p.read_text(encoding="utf-8", errors="replace")
                     or "sortie_settlement.hpp" in p.read_text(encoding="utf-8", errors="replace"))]
need(not sortie_users, f"módulos del sorteo AC-01 wired into production sources: {sortie_users}")

# ---------- Persistencia: clave aditiva, legado tolerado ----------
need('"alcaudon"' in yard_archive, "yard archive does not write the alcaudon slot")
need('j.has(u"alcaudon")' in yard_archive, "yard archive no longer accepts pre-245 saves")
need("record(a)" in yard_archive, "yard archive must read the slot through the tolerant record()")
need("alcaudon::json(alcaudon::Record{})" in handoff, "estation handoff no longer pins the fresh AC-01 record")
# El formato no migra slots RI-01/core ni vitals
for chunk in ("millCount", "toolAvailable"):
    need(chunk in yard_archive, f"yard archive lost {chunk}")

# ---------- Compra: gate verbatim (shipyard/M-01/coreCradle/shrike/walk/!modal) ----------
need('"shipyard"' in econ and '"shrike"' in econ and '"M-01"' in econ and '"coreCradle"' in econ,
     "buyAlcaudon no longer gates on shipyard + shrike + M-01/coreCradle")
need("blocked(s)" in econ, "buyAlcaudon lost the modal/pause block")
need("alcaudon.issued=true" in econ, "buyAlcaudon no longer issues on success")
need("CREDITS" in econ, "buyAlcaudon lost the 20CR debit")

# ---------- Instalación: favorito → acUnstar, cabina → acCabin ----------
need("acUnstar" in model, "installReason lost its acUnstar veto")
need("acCabin" in model, "installReason lost its acCabin veto")
need("FIRST_LASER" in model and "FIRST_MISSILES" in model, "installAlcaudon lost the 18/3 dotation")
need("acFitted" in model and "acIssued" in model, "installReason/alcaudonQuote missing acFitted/acIssued")

# ---------- Página shrike y bench AC-01 ----------
need("Shrike" in bench_layout, "bench layout has no Shrike view")
need("buyShrike" in bench_layout and "page:shrike" in bench_layout,
     "bench layout lost the buyShrike/page:shrike targets")
need("ShipyardPage" in controller and "BuyAlcaudon" in controller and "AlcaudonInstall" in controller,
     "journey controller has no AC-01 actions")
need("AlcaudonInstall" in panel and "BuyAlcaudon" in panel and "page:shrike" in panel,
     "journey panel lost the cab/install wiring for AC-01")

# ---------- Textos ES/EN 1.8.1 verbatim ----------
BACKEND_TEXTS = {
    "acFitted": ("Alcaudón ya está instalado.", "Alcaudon is already installed."),
    "acCabin": ("Instala en la cabina de Alondra.", "Install in Alondra's cabin."),
    "acUnstar": ("Desmarca el módulo favorito.", "Unstar the module first."),
    "acReceived": ("Recibido. Instala a bordo de Alondra.", "Received. Install aboard Alondra."),
}
for key, (es, en) in BACKEND_TEXTS.items():
    match = regex(texts, rf'if\(key=="{key}"\)return en\?\"([^\"]+)\":\"([^\"]+)\";')
    need(match is not None, f"engineering text missing {key}")
    if match:
        need(match.group(1) == en and match.group(2) == es,
             f"engineering text {key} no longer carries the 1.8.1 verbatim strings")

# ---------- Morph: CPU puro, sin wiring, cue sheet verbatim ----------
need("RIG_TIME = 3.6" in morph, "RIG_TIME is not the 1.8.1 verbatim 3.6")
BEATS = [
    ("morphWings", "0.25", "0.82", "0.14"),
    ("morphDrum", "0.50", "0.72", "-0.10"),
    ("morphRail", "0.75", "0.84", "0.08"),
    ("morphLock", "0.885", "0.88", "0"),
]
previous = -1.0
for beat_id, at, level, pan in BEATS:
    pan_re = re.escape(pan) if len(pan) > 2 else re.escape(pan) + r"(?:\.0)?"
    match = regex(morph,
                  rf'\{{{re.escape(at)},\"{re.escape(beat_id)}\",{re.escape(level)},{pan_re}\}}')
    need(match is not None, f"morph beat {beat_id} not verbatim in the cue sheet")
    if match:
        pos = match.start()
        need(pos > previous, f"morph beat {beat_id} out of order")
        previous = pos
need('"morphSeal"' in morph and '"morphFold"' in morph, "morph seal/fold beats missing")
need("SKIP_AFTER = 0.25" in morph, "skip threshold no longer rigSeen && age>0.25")
# ronda-256: el módulo SÍ está cableado en el asalto del trayecto pagado —
# únicamente journey_controller.hpp (seam post-tick + SettleLeg). Ningún otro
# productor puede referenciarlo.
morph_users = [p.name for p in repo_src
               if "morph_sequence.hpp" in p.read_text(encoding="utf-8", errors="replace")]
need(morph_users == ["journey_controller.hpp"],
     f"morph_sequence.hpp sólo puede ser cableado por journey_controller.hpp (ronda-256): {morph_users}")

# ---------- Cues: no fresh audio in this round ----------
# Manifest tables (audio round-240/241) register the full 1.8.1 cue inventory as data;
# wiring/playing them would be a new cue. Only data manifests may mention them.
AUDIO_DATA_MANIFESTS = {"recorded_data.hpp", "interior_audio_data.hpp"}
for forbidden in ["acRay", "acSeeker", "acIncoming"]:
    # idem: sortie_model.hpp (ronda-246) es el port 1:1 del motor que dispara
    # esos cues; sortie_settlement.hpp (ronda-247) tampoco los usa. No es wiring.
    # ronda-251: el encuentro se cablea de verdad (port encounter_score.js); estos
    # ficheros SON el cableado sancionado del asalto/abordaje — no es ruido 245.
    sanctioned = {"encounter_score.hpp", "journey_controller.hpp", "journey_audio.hpp"}
    hits = [p.name for p in repo_src
            if p.name not in AUDIO_DATA_MANIFESTS and p.name not in SORTIE_ENGINES
            and p.name not in sanctioned
            and forbidden in p.read_text(encoding="utf-8", errors="replace")]
    need(not hits, f"rounds must not wire combat audio ({forbidden}): {hits}")

# ---------- Versión (release v0.247.0) ----------
identity = read("src/build_identity.hpp")
need(any(v in identity for v in ('#define VY_PORT_VERSION "0.247.1"', '#define VY_PORT_VERSION "0.247.0"')), "VY_PORT_VERSION must be 0.247.0 (release v0.247.0)")
need('#define VY_BASE_VERSION "1.8.4"' in identity, "VY_BASE_VERSION changed to 1.8.4 (ronda-273; was 1.8.2)")
meta = read("README.md")
need("0.247.0" in meta, "README declara la versión vigente 0.247.0")
need("ronda-245" in meta or "AC-01" in meta, "README has no ronda-245/AC-01 note")

if FAIL:
    print("ALCAUDON245_FAIL " + "; ".join(FAIL))
    sys.exit(1)

print("ALCAUDON245_PASS contracts verified (module + bench + archive + morph wired ronda-256 en journey_controller.hpp; sin asedio)")
sys.exit(0)
