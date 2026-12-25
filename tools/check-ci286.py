#!/usr/bin/env python3
"""Ronda-286: contratos estáticos del encadenado de asaltos (oleadas).

Verifica la cadena completa del "continueSiege" de flight_route.js en el
port: settleLeg con flag + nextSiegeKey + rearmado del ticket dentro del
checkpoint + rollback, settleLegInto, intenciones wonContinue/wonWithdraw
del controlador, teclas 3/4 de la escena (3 = Siguiente, 4 = Retirarse) y
el SDL_SCANCODE_4 del host. Convivencias: sweep 80 suites y workflow,
manifests 238–286, check-all 48, informe Fortalezas 92 %, README 286 y
active-version sin diferidos de fortaleza.
"""
import json
import os
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")


def need(cond, msg):
    if not cond:
        raise AssertionError(msg)


def read(*parts):
    with open(os.path.join(ROOT, *parts), encoding="utf-8") as fh:
        return fh.read()


def test_journey_settle_chain():
    s = read("src", "journey.hpp")
    need("vy::ledger::LedgerVerdict settleLeg(const std::string&outcome,bool reduceMotion,const std::function<bool()>&checkpoint,bool continueSiege=false)" in s,
         "journey: settleLeg con flag continueSiege")
    need("std::optional<std::string> nextSiegeKey()const" in s,
         "journey: nextSiegeKey() decl")
    need("std::optional<std::string> nextSiegeKey()const{" in s,
         "journey: nextSiegeKey() def inline en la clase")
    need("bool airPhaseWon()const{" in s,
         "journey: airPhaseWon() def (predicado neutro para la escena)")
    need("bool airNextPhase()const{return nextSiegeKey().has_value();}" in s,
         "journey: airNextPhase() def (predicado neutro para la escena)")
    need('const std::optional<std::string> chainNext=(continueSiege&&outcome=="won"&&!siegeKey.empty())?nextSiegeKey():std::nullopt;' in s,
         "journey: chainNext calculado (won + clave) antes de mutar")
    need('bodyLeg_->ticket->settled="";bodyLeg_->ticket->siegeKey=*chainNext' in s,
         "journey: ticket rearmado (settled vacío, siegeKey siguiente)")
    need('if(chainNext)makeContact();' in s,
         "journey: el aire se repuebla con makeContact en la misma liquidación")
    need("siegeProgress_=progressBefore;bodyLeg_->ticket->landFortress=landBefore;bodyLeg_->ticket->siegeKey=ticketKeyBefore;bodyLeg_->ticket->settled=ticketSettledBefore" in s,
         "journey: rollback restaura progreso + landFortress/siegeKey/settled")
    need("if(chainNext){bodyLeg_->ticket->settled=" in s,
         "journey: rearmado post-pago dentro de la liquidacion")
    print("  journey settle chain ok")


def test_repository_flag():
    s = read("src", "journey_repository.hpp")
    need("settleLegInto(std::unique_ptr<Journey>&live,JourneyRepository&r,const std::string&token,const std::string&outcome,bool reduceMotion,Fault f=Fault::None,bool continueSiege=false)" in s,
         "repo: settleLegInto con flag")
    need("candidate->settleLeg(outcome,reduceMotion,checkpoint,continueSiege)" in s,
         "repo: propaga continueSiege a Journey::settleLeg")
    print("  repo flag ok")


def test_controller_intents():
    s = read("src", "journey_controller.hpp")
    need('c.id!="wonContinue"&&c.id!="wonWithdraw"' in s,
         "controller: intenciones wonContinue/wonWithdraw admitidas (guardia de ids)")
    need('const bool continueSiege=c.action==Action::SettleLeg&&c.id=="wonContinue";' in s,
         "controller: continueSiege derivado de wonContinue")
    need('const std::string settleOutcome=(c.id=="wonContinue"||c.id=="wonWithdraw")?"won":c.id;' in s,
         "controller: outcome efectivo won")
    print("  controller intents ok")


def test_scene_keys():
    s = read("src", "journey_scene.hpp")
    need("bool one=false,two=false,three=false,four=false," in s,
         "scene: Keys.four declarado")
    need("withdrawKeyEdge=(k.four&&!previous_.four)" in s,
         "scene: flanco de subida de la tecla 4")
    need('if(outcome=="won"&&controller_->journey().airNextPhase())outcome="wonContinue";' in s,
         "scene: tecla 3 encadena con wonContinue si hay siguiente pendiente (sin vocabulario de asedio)")
    need('if(controller_->journey().airPhaseWon()){' in s,
         "scene: tecla 4 retira sólo con la fase ganada (airPhaseWon)")
    need('settle.id="wonWithdraw"' in s,
         "scene: id wonWithdraw emitido")
    print("  scene keys ok")


def test_host_scancode4():
    s = read("src", "journey_host.hpp")
    need("k.four=keys_[SDL_SCANCODE_4]" in s,
         "host: SCANCODE_4 alimenta Keys.four")
    need("k.four=keys_[SDL_SCANCODE_4];k.book=keys_[SDL_SCANCODE_K]" in s,
         "host: ningún comentario se pega a mitad de línea (k.book/k.save vivos; lección suit125/F5)")
    need("k.save=keys_[SDL_SCANCODE_F5];" in s,
         "host: k.save (F5) sigue asignado tras SCANCODE_4")
    need('if(scene_->controller().journey().modal()=="name"){' in s,
         "host: modal de nombre presente")
    need("k.context=k.primary=k.tool=k.toggle=k.book=k.pack=k.actions=k.one=k.two=k.three=k.four=false" in s,
         "host: limpieza de la tecla 4 en el modal de nombre")
    need("k.erase||k.one||k.two||k.three||k.four||" in s,
         "host: neutral() contempla la tecla 4")
    print("  host scancode4 ok")


def test_suite_and_sweep():
    need(os.path.exists(os.path.join(ROOT, "tests", "fort286_tests.cpp")),
         "existe tests/fort286_tests.cpp")
    sw = read("tools", "run-cpu-sweep.py")
    need("80 suites CPU" in sw, "sweep: 80 suites")
    need("'fort286_tests'," in sw, "sweep: fort286_tests en la lista")
    need("SUITE_TIMEOUTS = {'fort280_tests': 1200, 'fort285_tests': 1200, 'fort286_tests': 1200}" in sw,
         "sweep: timeout 1200 del fort286")
    wf = read(".github", "workflows", "sdl-tests.yml")
    need("Run legacy CPU sweep (80 suites, rondas 259-286)" in wf, "workflow: paso renombrado")
    need("tools/check-ci286.py" in wf, "workflow: paso ci286 presente")
    print("  suite/sweep ok")


def test_entry_and_docs():
    ca = read("tools", "check-all.py")
    need('"id": "ci286"' in ca, "check-all: entrada ci286")
    cm = read("tools", "check-manifests.py")
    need("'238–286'" in cm, "manifests: admite 238–286")
    need(os.path.exists(os.path.join(ROOT, "rounds", "000286-oleadas-encadenadas.json")),
         "rounds: manifiesto 286 presente")
    av = json.loads(read("reference", "active-version.json"))
    need(av.get("current_priority", "").startswith(("Ronda-286", "Ronda-287")), "active-version: prioridad 286/287")
    need(av.get("deferred") == [], "active-version: sin diferidos (paquete fortaleza cerrado)")
    report = read("INFORME-PARIDAD-1.8.4-2026-12-23.md")
    need("## 2 bis. Estado por partes (foto resumida para el usuario, tras la ronda-286)" in report,
         "informe: §2 bis tras la 286")
    need("92 % escrito" in report, "informe: Fortalezas 92 %")
    readme = read("README.md")
    need("## Estado actual (ronda-286)" in readme, "README: sección ronda-286")
    print("  entry/docs ok")


def main():
    test_journey_settle_chain()
    test_repository_flag()
    test_controller_intents()
    test_scene_keys()
    test_host_scancode4()
    test_suite_and_sweep()
    test_entry_and_docs()
    print("CI286_STATIC_PASS")


if __name__ == "__main__":
    try:
        main()
    except AssertionError as exc:
        print(f"CI286_STATIC_FAIL: {exc}", file=sys.stderr)
        sys.exit(1)
