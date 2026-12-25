#!/usr/bin/env python3
"""check-all.py — orquestador único de verificaciones de Voyager Native (ronda-265).

Ejecuta el REGISTRO EXPLÍCITO (versionado, auditable; nunca glob) de verificaciones:
  * orden determinista (el del registro),
  * stdout/stderr/exit-code/duración capturados por verificación (logs en --log-dir o tempdir),
  * estados distintos: PASS / FAIL / SKIP / BLOCKED (y ADVISORY para ámbito, solo con --scope),
  * continúa con verificaciones independientes tras un fallo; las DEPENDIENTES de una
    verificación fallida quedan BLOCKED (nunca se ejecutan ni se leen como PASADAS),
  * exit code global != 0 si falla cualquier verificación OBLIGATORIA (o queda BLOCKED),
  * SKIP (p.ej. verificaciones CI-only en local) nunca cuenta como PASADA ni falla;
  * las verificaciones de ámbito (--scope) son consultivas: reportan, no alteran el exit code,
  * funciona con el árbol modificado (no toca git salvo lectura de HEAD); no commitea ni pushea,
  * no relaja ni filtra errores (prohibido `|| true` o equivalentes en este archivo).

Selectores:
  --static    solo categorías estático+integridad (p.ej. contratos previos a commit)
  --cpu       solo CPU/compilación (p.ej. suites nativas)
  --compile   solo compilación
  --full      todas (defecto)
  --fast      alias de --static (batería previa; objetivo < 2 min sin travel238)
  --scope     además ejecuta las revisiones de ámbito (allowlist por ronda), consultivas
  --list      lista el registro y sale
  --self-test ejecuta los auto-tests del orquestador (fixtures sintéticos en tempdir)

Variables de entorno respetadas: TRAVEL238_ZLIB_INCLUDE / TRAVEL238_ZLIB_LIB / TRAVEL238_SCRATCH.
Si .local/zlib existe (creado por tools/setup-local-env.sh), se usa automáticamente para travel238.
"""
import argparse, json, os, subprocess, sys, tempfile, time
from pathlib import Path

R = Path(__file__).resolve().parents[1]
REGISTRY_VERSION = "1"

# Registro EXPLÍCITO y versionado. Añadir una verificación = entrada aquí (nada se descubre por glob).
# category: estatico | integridad | compilacion | cpu | ambito
# fast:     incluida en --static/--fast (contratos rápidos previos a commit/CI)
# ci_only:  si True, en local se reporta SKIP (nunca PASS); en CI (--ci) se ejecuta.
# deps:     IDs de verificaciones que deben PASAR para que esta se ejecute; si una falla/BLOCKED → BLOCKED.
REGISTRY = [
    {"id": "license239", "path": "tools/check-license239.py", "args": ["focused"], "category": "integridad", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 120, "ci_only": False,
     "desc": "licencia/atribución byte-exacta del audio 1.8.x + manifiesto 146 + README"},
    {"id": "audio240", "path": "tools/check-audio240.py", "args": [], "category": "integridad", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False,
     "desc": "manifest 146 (120/5/21) + gen-recorded-data --check + provenance/créditos"},
    {"id": "audio241", "path": "tools/check-audio241.py", "args": [], "category": "integridad", "fast": True,
     "obligatorio": True, "deps": ["audio240"], "timeout": 300, "ci_only": False,
     "desc": "contratos del wiring audio ronda-241 (herencia del pending 31)"},
    {"id": "audio242", "path": "tools/check-audio242.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": ["audio241"], "timeout": 300, "ci_only": False,
     "desc": "drillBeam/robotBeam plumb (ronda-242)"},
    {"id": "audio243", "path": "tools/check-audio243.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": ["audio242"], "timeout": 300, "ci_only": False,
     "desc": "gruta/portal/reentrada (ronda-243)"},
    {"id": "changelog244", "path": "tools/check-changelog244.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False,
     "desc": "NOVEDADES 1.8.x verbatim vs changelog_data.hpp"},
    {"id": "alcaudon245", "path": "tools/check-alcaudon245.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False,
     "desc": "AC-01/Alcaudón módulo CPU (ronda-245)"},
    {"id": "sortie246", "path": "tools/check-sortie246.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": ["alcaudon245"], "timeout": 300, "ci_only": False, "desc": "motor del sorteo (ronda-246)"},
    {"id": "sortie247", "path": "tools/check-sortie247.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": ["sortie246"], "timeout": 300, "ci_only": False, "desc": "libro de cuentas del sorteo (ronda-247)"},
    {"id": "sortie248", "path": "tools/check-sortie248.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": ["sortie247"], "timeout": 300, "ci_only": False, "desc": "wiring del sorteo (ronda-248)"},
    {"id": "sortie249", "path": "tools/check-sortie249.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": ["sortie248"], "timeout": 300, "ci_only": False, "desc": "recorrido del sorteo por el controlador (ronda-249)"},
    {"id": "sortie250", "path": "tools/check-sortie250.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": ["sortie249"], "timeout": 300, "ci_only": False, "desc": "asaltos en el warp (ronda-250)"},
    {"id": "sortie251", "path": "tools/check-sortie251.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": ["sortie250"], "timeout": 300, "ci_only": False, "desc": "audio del asalto/abordaje (ronda-251)"},
    {"id": "morph256", "path": "tools/check-morph256.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "cableado cues morph (ronda-256)"},
    {"id": "combat257", "path": "tools/check-combat257.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "pista COMBAT en el asalto (ronda-257)"},
    {"id": "ci258", "path": "tools/check-ci258.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "CI ejecuta suites CPU 217–257 (ronda-258)"},
    {"id": "ci259", "path": "tools/check-ci259.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "barrido CPU legado a CI (ronda-259)"},
    {"id": "ci260", "path": "tools/check-ci260.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "censo auditable del corpus CPU (ronda-260)"},
    {"id": "ci261", "path": "tools/check-ci261.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "paridad ORDER2 Continuar (ronda-261)"},
    {"id": "ci262", "path": "tools/check-ci262.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "ediciones en guardados vs oráculo (ronda-262)"},
    {"id": "ci263", "path": "tools/check-ci263.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "cues beacon/jumpCharge/uiCancel/uiConfirm/uiTick (ronda-263)"},
    {"id": "ci264", "path": "tools/check-ci264.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": ["ci263"], "timeout": 300, "ci_only": False, "desc": "analog uiOpen (ronda-264)"},
    {"id": "ci266", "path": "tools/check-ci266.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "inventario vs oráculo 1.8.2 inventory.js (ronda-266)"},
    {"id": "ci267", "path": "tools/check-ci267.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "reparación slice vacuo ci259 (ronda-267)"},
    {"id": "ci268", "path": "tools/check-ci268.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "ecology/flora vs oráculo 1.8.2 (ronda-268)"},
    {"id": "ci269", "path": "tools/check-ci269.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "generador new-round.py P1 (ronda-269)"},
    {"id": "ci270", "path": "tools/check-ci270.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "bump 0.246.0 → 0.247.0 (ronda-270)"},
    {"id": "ci271", "path": "tools/check-ci271.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "auditoría slices vacuos (ronda-271)"},
    {"id": "ci272", "path": "tools/check-ci272.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "banco de pruebas DEV vs banco.js 1.8.2 (ronda-272)"},
    {"id": "ci273", "path": "tools/check-ci273.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "base 1.8.4 + mix273 (ronda-273)"},
    {"id": "ci274", "path": "tools/check-ci274.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "visuales 1-4: drawSpace/haz/quarry/sesión relieve (ronda-274)"},
    {"id": "ci275", "path": "tools/check-ci275.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "UX 5 y 7: borrado/sobreescritura de ranuras + menús (ronda-275)"},
    {"id": "ci276", "path": "tools/check-ci276.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "flora por alcance + haz en expedición + 4 cues (ronda-276)"},
    {"id": "ci277", "path": "tools/check-ci277.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "fortaleza autorizada 2026-12-23 anotada; src/ intacto; alcance pendiente de decisión (ronda-277)"},
    {"id": "ci278", "path": "tools/check-ci278.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "capas puras de fortaleza 1.8.4 1×1 vs oráculo JS (1820 casos); sub-bloque 1 (ronda-278)"},
    {"id": "ci279", "path": "tools/check-ci279.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "informe de paridad 1.8.4 + documentación vigente solo-1.8.4 + regla de cierre documental (ronda-279)"},
    {"id": "ci280", "path": "tools/check-ci280.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "visitabilidad planetaria + asedio orbital en flujo + aterrizaje en estación (sub-bloque 2, ronda-280)"},
    {"id": "ci281", "path": "tools/check-ci281.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "informe por partes del estado del port + merge autorizado (ronda-281)"},
    {"id": "ci282", "path": "tools/check-ci282.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "guarda fortLandDenied acotada a llegadas por tránsito vía flightSurfaceBound_ (ronda-282)"},
    {"id": "ci283", "path": "tools/check-ci283.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "capacidad de catálogo 41 + timeout por suite en el sweep (ronda-283)"},
    {"id": "ci284", "path": "tools/check-ci284.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "allow-list de capacidad {8,40,41} + sonda negativa a 42 (ronda-284)"},
    {"id": "ci285", "path": "tools/check-ci285.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "interior F0 jugable tras stationLanding + «Nueva F0» del Banco; rótulos «aplazada» retirados (ronda-285)"},
    {"id": "ci286", "path": "tools/check-ci286.py", "args": [], "category": "estatico", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False, "desc": "oleadas encadenadas (continueSiege) del asedio orbital: siguiente/retirarse tras ganar la fase (ronda-286)"},
    {"id": "wired", "path": "tools/check-wired.py", "args": [], "category": "integridad", "fast": True,
     "obligatorio": True, "deps": [], "timeout": 300, "ci_only": False,
     "desc": "inventario central de los 146 cues + coherencia manifiestos (ronda-265)"},
    {"id": "manifests", "path": "tools/check-manifests.py", "args": [], "category": "integridad", "fast": True,
     "obligatorio": True, "deps": ["wired"], "timeout": 120, "ci_only": False,
     "desc": "coherencia canónica: identidad↔README↔oráculo↔manifiestos↔inventario (ronda-265)"},
    {"id": "travel238", "path": "tools/check-travel238.py", "args": ["native"], "category": "compilacion", "fast": False,
     "obligatorio": True, "deps": [], "timeout": 2700, "ci_only": False,
     "desc": "contratos 238 + journey80/travel221/223/229/79 (CPU, requiere g++ y zlib); árbol modificado OK"},
    # Revisiones de ÁMBITO (consultivas, sólo con --scope): allowlist por ronda. No alteran el exit code.
    {"id": "travel238-scope", "path": "tools/check-travel238.py", "args": ["focused", "--scope"], "category": "ambito", "fast": False,
     "obligatorio": False, "deps": [], "timeout": 120, "ci_only": False,
     "desc": "revisión de ámbito ronda-238 (allowlist) — consultiva"},
    {"id": "license239-scope", "path": "tools/check-license239.py", "args": ["focused", "--scope"], "category": "ambito", "fast": False,
     "obligatorio": False, "deps": [], "timeout": 120, "ci_only": False,
     "desc": "revisión de ámbito ronda-240 (allowlist) — consultiva"},
]

def repo_env(extra=None):
    env = dict(os.environ)
    local_zlib = R / '.local/zlib'
    if 'TRAVEL238_ZLIB_LIB' not in env and (local_zlib / 'lib/libz.a').is_file():
        env['TRAVEL238_ZLIB_LIB'] = str(local_zlib / 'lib/libz.a')
        if (local_zlib / 'include').is_dir():
            env.setdefault('TRAVEL238_ZLIB_INCLUDE', str(local_zlib / 'include'))
    if extra:
        env.update(extra)
    return env

def selected(reg_entry, args):
    cat = reg_entry['category']
    if args.static or args.fast:
        return bool(reg_entry.get('fast'))
    if args.cpu:
        return cat in ('cpu', 'compilacion')
    if args.compile:
        return cat == 'compilacion'
    return True  # --full

def run_registry(registry, args, log_dir):
    results = []
    status_by_id = {}
    env = repo_env()
    ci = args.ci
    for entry in registry:
        rid = entry['id']
        if not selected(entry, args):
            continue
        if entry['category'] == 'ambito' and not args.scope:
            continue
        # dependencias: si alguna dep no ha PASADO → BLOCKED (no se ejecuta)
        blocked_by = next((d for d in entry['deps'] if status_by_id.get(d) != 'PASS'), None)
        if blocked_by:
            results.append({'id': rid, 'status': 'BLOCKED', 'seconds': 0.0, 'rc': None,
                            'cmd': None, 'log': None, 'cause': f'dependencia {blocked_by} no superada', 'entry': entry})
            status_by_id[rid] = 'BLOCKED'
            print(f'BLOCKED {rid} (causa: {blocked_by})')
            continue
        if entry.get('ci_only') and not ci:
            results.append({'id': rid, 'status': 'SKIP', 'seconds': 0.0, 'rc': None,
                            'cmd': None, 'log': None, 'cause': 'CI-only (local no la ejecuta)', 'entry': entry})
            status_by_id[rid] = 'SKIP'
            print(f'SKIP    {rid} (CI-only)')
            continue
        cmd = [sys.executable, str(R / entry['path']), *entry['args']]
        log = Path(log_dir) / f'{rid}.log'
        t0 = time.monotonic()
        try:
            p = subprocess.run(cmd, cwd=str(R), capture_output=True, text=True,
                               timeout=entry['timeout'], env=env)
            rc, out, err = p.returncode, p.stdout, p.stderr
        except subprocess.TimeoutExpired as e:
            rc, out, err = -1, (e.stdout or ''), f'TIMEOUT tras {entry["timeout"]}s\n'
        secs = time.monotonic() - t0
        log.write_text(f'$ {" ".join(cmd)}\n\n[stdout]\n{out}\n\n[stderr]\n{err}\n')
        ok = (rc == 0)
        entry_status = ('PASS' if ok else 'FAIL')
        if entry['category'] == 'ambito':
            status = 'ADVISORY {' + ('ok' if ok else 'REVISAR') + '}'
            status_by_id[rid] = 'PASS'  # ámbito nunca bloquea; no afecta a dependientes
        else:
            status = entry_status
            status_by_id[rid] = status
        results.append({'id': rid, 'status': status, 'seconds': round(secs, 3), 'rc': rc,
                        'cmd': ' '.join(cmd), 'log': str(log), 'entry': entry,
                        'cause': None if ok else f'exit {rc}; ver {log}'})
        print(f'{status:4} {rid} ({secs:.1f}s){"" if ok else "  rc=" + str(rc)}')
    return results

def summarize(results, args):
    mandatory_fail = [r for r in results if r['entry']['obligatorio'] and r['status'] in ('FAIL', 'BLOCKED')]
    counts = {}
    for r in results:
        counts[r['status']] = counts.get(r['status'], 0) + 1
    print('\n===== resumen =====')
    print(f'registro v{REGISTRY_VERSION} · selector={"static" if (args.static or args.fast) else ("cpu" if args.cpu else ("compile" if args.compile else "full"))} · ci={args.ci} · ámbito={args.scope}')
    for k in sorted(counts):
        print(f'  {k}: {counts[k]}')
    if mandatory_fail:
        print('\nFALLOS OBLIGATORIOS (causas bloqueantes):')
        for r in mandatory_fail:
            print(f'  - {r["id"]}: {r.get("cause") or r["status"]}' + (f' · cmd: {r["cmd"]}' if r['cmd'] else ''))
        return 1
    print('\nsin fallos obligatorios')
    return 0

def self_test():
    """Auto-tests del orquestador con fixtures sintéticos en tempdir (no tocan el repo)."""
    ok = True
    def expect(cond, msg):
        nonlocal ok
        print(('ok: ' if cond else 'FALLO: ') + msg)
        ok = ok and cond
    with tempfile.TemporaryDirectory(prefix='checkall-selftest-') as td:
        td = Path(td)
        (td / 'ok.py').write_text('import sys; print("fixture ok"); sys.exit(0)\n')
        (td / 'bad.py').write_text('import sys; print("fixture out"); sys.stderr.write("boom\\n"); sys.exit(3)\n')
        (td / 'dep.py').write_text('import sys; print("dep ran"); sys.exit(0)\n')
        (td / 'ci.py').write_text('import sys; print("ci ran"); sys.exit(0)\n')
        (td / 'opt.py').write_text('import sys; sys.exit(7)\n')
        dirty = td / 'dirty-marker.txt'
        dirty.write_text('modified worktree marker\n')
        reg = [
            {"id": "ok", "path": str(td / 'ok.py'), "args": [], "category": "estatico", "fast": True,
             "obligatorio": True, "deps": [], "timeout": 60, "ci_only": False, "desc": "pasa"},
            {"id": "bad", "path": str(td / 'bad.py'), "args": [], "category": "estatico", "fast": True,
             "obligatorio": True, "deps": [], "timeout": 60, "ci_only": False, "desc": "falla con exit 3"},
            {"id": "dep", "path": str(td / 'dep.py'), "args": [], "category": "estatico", "fast": True,
             "obligatorio": True, "deps": ["bad"], "timeout": 60, "ci_only": False, "desc": "depende de bad"},
            {"id": "independent", "path": str(td / 'ok.py'), "args": [], "category": "estatico", "fast": True,
             "obligatorio": True, "deps": [], "timeout": 60, "ci_only": False, "desc": "independiente de bad"},
            {"id": "ci-only", "path": str(td / 'ci.py'), "args": [], "category": "estatico", "fast": True,
             "obligatorio": True, "deps": [], "timeout": 60, "ci_only": True, "desc": "CI-only: SKIP en local"},
            {"id": "optional", "path": str(td / 'opt.py'), "args": [], "category": "estatico", "fast": True,
             "obligatorio": False, "deps": [], "timeout": 60, "ci_only": False, "desc": "opcional que falla"},
        ]
        args = argparse.Namespace(static=False, fast=False, cpu=False, compile=False, scope=False, ci=False,
                                  log_dir=str(td), list=False, self_test=True)
        res = run_registry(reg, args, td)
        by = {r['id']: r for r in res}
        expect(by['ok']['status'] == 'PASS', 'verificación OK pasa')
        expect(by['bad']['status'] == 'FAIL' and by['bad']['rc'] == 3, 'fallo: estado FAIL y exit code original preservado (3)')
        expect(by['dep']['status'] == 'BLOCKED', 'dependiente de checker fallido queda BLOCKED y no se ejecuta')
        expect(by['independent']['status'] == 'PASS', 'verificación independiente se ejecuta tras un fallo')
        expect(by['ci-only']['status'] == 'SKIP', 'CI-only reporta SKIP en local (nunca PASS)')
        expect(by['optional']['status'] == 'FAIL', 'opcional fallida se reporta pero no fuerza exit≠0')
        order = [r['id'] for r in res]
        expect(order[:2] == ['ok', 'bad'], 'orden determinista según registro')
        expect(summarize(res, args) == 1, 'exit global ≠ 0 por fallo obligatorio')
        # árbol «modificado» (marker presente) no impide la validación técnica
        res2 = run_registry(reg[:1], args, td)
        expect(res2[0]['status'] == 'PASS', 'unfriendly worktree no bloquea validación técnica')
        expect(summarize(res2, args) == 0, 'sin fallos obligatorios → exit 0')
    # --- fixtures negativos del checker central (equivalencia de detección, ronda-265) ---
    import shutil
    fx = Path(td) / 'fx'
    src = Path(R)
    (fx / 'src').mkdir(parents=True)
    (fx / 'rounds').mkdir()
    (fx / 'tools').mkdir()
    for rel in ['src/recorded_data.hpp', 'src/build_identity.hpp']:
        shutil.copy2(src / rel, fx / rel)
    for rel in ['rounds/000243-audio-portal-181.json', 'rounds/000263-ui-beacon-cues.json', 'rounds/000264-ui-open-cues.json']:
        shutil.copy2(src / rel, fx / rel)
    shutil.copy2(src / 'tools/wired-cues.json', fx / 'tools/wired-cues.json')
    def run_wired():
        p = subprocess.run([sys.executable, str(Path(R) / 'tools/check-wired.py'), '--root', str(fx)],
                           capture_output=True, text=True, timeout=120)
        return p.returncode, p.stdout + p.stderr
    rc, out = run_wired()
    expect(rc == 0, 'fixtures: copia íntegra del inventario verifica PASS')
    # 1) id desconocido en el inventario
    inv = json.loads((fx / 'tools/wired-cues.json').read_text())
    inv['cues'].append({'id': 'cueInventado', 'category': 'effects', 'asset': 'runtime/effects/x.mp3',
                        'state': 'wired', 'round': 264, 'tier': 'tracked',
                        'evidence': {'native': 'x', 'oracle': 'x', 'manifest': 'x'}})
    (fx / 'tools/wired-cues.json').write_text(json.dumps(inv))
    rc, out = run_wired()
    expect(rc != 0 and 'desconocidos' in out, 'fixtures: cue inventado es detectado (FAIL)')
    shutil.copy2(src / 'tools/wired-cues.json', fx / 'tools/wired-cues.json')
    # 2) pendiente marcado como wired sin call-site ni manifiesto
    inv = json.loads((fx / 'tools/wired-cues.json').read_text())
    for e in inv['cues']:
        if e['id'] == 'mineOre':
            e['state'] = 'wired'; e['tier'] = 'tracked'; e['round'] = 264
            e['evidence'] = {'native': 'fx', 'oracle': 'fx', 'manifest': 'fx'}
    (fx / 'tools/wired-cues.json').write_text(json.dumps(inv))
    rc, out = run_wired()
    expect(rc != 0, 'fixtures: pendiente re-etiquetado como wired es detectado (FAIL)')
    shutil.copy2(src / 'tools/wired-cues.json', fx / 'tools/wired-cues.json')
    # 3) call-site preciso añadido a un pendiente (276: el fixture re-etiqueta
    # drillTick como pending para ejercitar la misma detección)
    inv = json.loads((fx / 'tools/wired-cues.json').read_text())
    for e in inv['cues']:
        if e['id'] == 'drillTick':
            e['state'] = 'pending'; e['tier'] = 'pending'; e['round'] = None
    (fx / 'tools/wired-cues.json').write_text(json.dumps(inv))
    (fx / 'src/caller_fx.hpp').write_text('struct T { void f(); };\nvoid T::f(){ mixer.play("drillTick", .5); }\n')
    rc, out = run_wired()
    expect(rc != 0 and 'drillTick' in out, 'fixtures: call-site de cue pendiente es detectado (FAIL)')
    (fx / 'src/caller_fx.hpp').unlink()
    shutil.copy2(src / 'tools/wired-cues.json', fx / 'tools/wired-cues.json')
    # 4) manifiesto 264 reescrito (contradicción inventario↔manifiesto): un
    # remaining_unwired que NO fue cableado tras 264 ya no cuadra (276).
    plan = json.loads((fx / 'rounds/000264-ui-open-cues.json').read_text())
    plan['method']['remaining_unwired'] = [{'id': 'mineStone'}]
    (fx / 'rounds/000264-ui-open-cues.json').write_text(json.dumps(plan))
    rc, out = run_wired()
    expect(rc != 0 and '264' in out, 'fixtures: manifiesto contradicho es detectado (FAIL)')
    shutil.copy2(src / 'rounds/000264-ui-open-cues.json', fx / 'rounds/000264-ui-open-cues.json')
    rc, out = run_wired()
    expect(rc == 0, 'fixtures: restaurar el árbol devuelve PASS')
    print('SELFTEST_PASS' if ok else 'SELFTEST_FAIL')
    return 0 if ok else 1

def main():
    ap = argparse.ArgumentParser(description='Orquestador único de verificaciones (ronda-265).')
    ap.add_argument('--static', action='store_true', help='solo categoría estático/integridad con fast=True')
    ap.add_argument('--fast', action='store_true', help='alias de --static')
    ap.add_argument('--cpu', action='store_true', help='solo CPU/compilación')
    ap.add_argument('--compile', action='store_true', help='solo compilación')
    ap.add_argument('--scope', action='store_true', help='además ejecuta revisiones de ámbito (consultivas)')
    ap.add_argument('--ci', action='store_true', help='modo CI: las verificaciones ci_only se ejecutan (en local se SKIP)')
    ap.add_argument('--list', action='store_true', help='lista el registro y sale')
    ap.add_argument('--self-test', action='store_true', help='ejecuta los auto-tests del orquestador')
    ap.add_argument('--log-dir', default=None, help='directorio para logs (defecto: tempdir)')
    args = ap.parse_args()
    if args.self_test:
        sys.exit(self_test())
    if args.list:
        print(f'registro v{REGISTRY_VERSION} ({len(REGISTRY)} entradas)')
        for e in REGISTRY:
            print(f"  {e['id']:16} {e['category']:12} fast={int(bool(e.get('fast')))} obligatorio={int(bool(e['obligatorio']))} deps={','.join(e['deps']) or '-'} ci_only={int(bool(e.get('ci_only')))} · {e['path']}")
        sys.exit(0)
    log_dir = args.log_dir or tempfile.mkdtemp(prefix='check-all-')
    Path(log_dir).mkdir(parents=True, exist_ok=True)
    print(f'logs: {log_dir}')
    results = run_registry(REGISTRY, args, log_dir)
    sys.exit(summarize(results, args))

if __name__ == '__main__':
    main()
