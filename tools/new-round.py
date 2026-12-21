#!/usr/bin/env python3
"""new-round — generador del ESQUELETO de una ronda (P1, spec §7.3).

Prepara, SIN inventar ni tocar nada con valor real:
  * rounds/000<id>-<slug>.json — manifiesto-esqueleto con TODOS los campos de
    evidencia marcados «PENDIENTE_EVIDENCIA» (call-sites, resultados, números);
  * tools/check-ci<id>.py — SÓLO con --checker, y SOLO porque la ronda lo necesita:
    esqueleto que FALLA ADREDE hasta que cada sección pendiente se rellene con
    datos verificados (nunca verde en vacío ni tautologías);
  * texto listo para pegar en README («entrada documental») — NO se edita README.

El generador NO inventa evidencia, call-sites, IDs conectados, resultados de
pruebas, exclusiones ni conclusiones: esos campos salen PENDIENTES y el proceso
de la ronda los completa con datos verificados. Tampoco hace commit/push, ni
cablea el checker en check-all/el workflow, ni edita documentación.

Uso:
  python3 tools/new-round.py --self-test
  python3 tools/new-round.py <id> --title "…" --slug kebab-slug [--checker] [--dry-run]
      [--force] [--allow-dirty] [--allow-not-arena] [--allow-gap] [--root DIR]
"""
import argparse, json, os, re, subprocess, sys, tempfile
from pathlib import Path

PENDING = 'PENDIENTE_EVIDENCIA'
R = Path(__file__).resolve().parents[1]
VALID_SLUG = re.compile(r'^[a-z0-9]+(-[a-z0-9]+)*$')

def fail(msg):
    print('FALLO:', msg)
    sys.exit(1)

def git(root, *args):
    return subprocess.run(['git', *args], cwd=root, capture_output=True, text=True)

def read_identity(root):
    f = root / 'src' / 'build_identity.hpp'
    data = f.read_text(encoding='utf-8', errors='ignore')
    port = re.search(r'VY_PORT_VERSION\s+"([^"]+)"', data)
    base = re.search(r'VY_BASE_VERSION\s+"([^"]+)"', data)
    if not port or not base:
        fail('src/build_identity.hpp no declara VY_PORT_VERSION/VY_BASE_VERSION')
    return port.group(1), base.group(1)

def max_round_id(root):
    d = root / 'rounds'
    ids = []
    for p in d.glob('[0-9][0-9][0-9][0-9][0-9][0-9]-*.json'):
        try:
            ids.append(int(p.name[:6]))
        except ValueError:
            pass
    return max(ids) if ids else 0

def check_gates(root, rid, args):
    problems = []
    gs = git(root, 'status', '--porcelain')
    if gs.returncode == 0 and gs.stdout.strip():
        problems.append('árbol sucio (usa --allow-dirty si de verdad procede)')
    branch = git(root, 'rev-parse', '--abbrev-ref', 'HEAD').stdout.strip()
    if not branch.startswith('arena/') and branch != 'main':
        problems.append(f'rama inesperada «{branch}» (usa --allow-not-arena si procede)')
    mx = max_round_id(root)
    if rid <= mx:
        problems.append(f'el id {rid} ya existe (máximo en rounds/: {mx})')
    if rid > mx + 1 and not args.allow_gap:
        problems.append(f'hueco de rondas: {mx} → {rid} (usa --allow-gap si procede)')
    return problems

def manifest_skeleton(rid, title, slug, branch, port, base, checker_rel):
    checker_line = checker_rel or 'NINGUNO — la ronda declara explícitamente que no necesita checker propio (justificar en este manifiesto por qué)'
    return {
        'id': rid,
        'round': f'ronda-{rid}',
        'title': title,
        'date': __import__('datetime').datetime.now(__import__('datetime').timezone.utc).strftime('%Y-%m-%d'),
        'branch': branch,
        'order': f'{PENDING}: orden/motivo de la ronda (quién la pidió y por qué; contexto). SIN inventar.',
        'scope': [f'{PENDING}: límites acordados con el usuario (incluye exclusiones expresas, p. ej. asedio/fortaleza/F0)'],
        'changed': [f'{PENDING}: ficheros tocados con una línea cada uno y por qué (git diff --stat). Nada fuera de esto.'],
        'not_tested': [f'{PENDING}: qué NO se verificó y por qué queda así (p. ej. SDL/GL sólo vía CI)'],
        'risks': [f'{PENDING}: riesgos residuales reales observados (no hipotéticos)'],
        'tests': [f'{PENDING}: comandos ejecutados + salida literal resumida. NUNCA inventar PASS; si no se ejecutó, se dice «no ejecutado».'],
        'checker': checker_line,
        'pending_heredados': [f'{PENDING}: contar chartStamp/drillTick/hazardBurn/mineOre con WC.pending_inherited() (debe seguir en 4 salvo orden expresa)'],
        'identidad': {'vy_port_version': port, 'vy_base_version': base},
        'results': {f'{PENDING}': 'rellenar con el resultado REAL de la ronda (check-all --static, batería completa, CI observado); si falta algo, dejar PENDIENTE_EVIDENCIA'},
        'next': [f'{PENDING}: siguiente paso decidido o pendiente de decisión del usuario'],
        'changes': f'{PENDING}: qué queda fuera y qué NO autoriza esta ronda (bump/tag/release/merge sólo con orden expresa)',
    }

def checker_skeleton(rid, slug):
    return f'''#!/usr/bin/env python3
"""{rid}: contratos estáticos de la ronda-{rid} ({slug}).

ESQUELETO generado por tools/new-round.py. FALLA ADREDE hasta que cada
sección «{PENDING}» se sustituya por una comprobación con evidencia real de
esta ronda (ficheros leídos, salidas verificadas). Un checker vacío o verde
por vacío es una ronda mentida: no lo cablees en tools/check-all.py ni en
.github/workflows/sdl-tests.yml hasta que TODOS los checks pasen con evidencia.
"""
import sys
from pathlib import Path

R = Path(__file__).resolve().parents[1]
fails = []
def require(cond, msg):
    if cond:
        print('ok:', msg)
    else:
        print('FALLO:', msg); fails.append(msg)

# --- Comprobaciones honestas siempre válidas (se quedan cuando la ronda las complete) ---
bi = (R / 'src' / 'build_identity.hpp').read_text(encoding='utf-8', errors='ignore')
require('VY_PORT_VERSION' in bi and 'VY_BASE_VERSION' in bi, 'identidad declarada en build_identity.hpp')

# --- {PENDING}: secciones que la ronda DEBE completar ---
require(False, '{PENDING}: 1) afirmación principal de la ronda con el dato verificado que la sostiene')
require(False, '{PENDING}: 2) cobertura/cableado decidido por la ronda (si aplica)')
require(False, '{PENDING}: 3) ausencia de asedio/fortaleza/F0/oleadas en los artefactos tocados (pt. orden vigente)')
pending = None
try:
    import wired_core as WC
    pending = len(WC.pending_inherited())
except Exception:
    pass
require(pending == 4, f'el pending heredado sigue en 4 (tiene {{pending}}) — PENDIENTE leer tools/wired-cues.json')
if fails:
    print('CI{rid}_STATIC_FAIL ' + str(len(fails)))
    sys.exit(1)
print('CI{rid}_STATIC_PASS — sustituye los checks PENDIENTE_EVIDENCIA por evidencia real antes de cablear')
sys.exit(0)
'''

def _gate_allowed(problem, args):
    if 'árbol sucio' in problem:
        return args.allow_dirty
    if 'rama inesperada' in problem:
        return args.allow_not_arena
    if 'hueco de rondas' in problem:
        return args.allow_gap
    return False  # el id ya usado jamás es una excepción

def render_plan(rid, title, slug, root, checker):
    port, base = read_identity(root)
    branch = git(root, 'rev-parse', '--abbrev-ref', 'HEAD').stdout.strip() or 'HEAD'
    manifest = manifest_skeleton(rid, title, slug, branch, port, base,
                                 f'tools/check-ci{rid}.py' if checker else None)
    mpath = root / 'rounds' / f'{rid:06d}-{slug}.json'
    cpath = root / 'tools' / f'check-ci{rid}.py'
    checker_str = f'tools/check-ci{rid}.py (esqueleto: FALLA ADREDE hasta completarlo)' if checker else 'NINGUNO (justificar en el manifiesto)'
    readme_hint = f'''Entrada documental sugerida (pegar y EDITAR a mano — README es de edición humana):

  - **ronda-{rid} ({slug}): {title}**. Manifiesto: rounds/{rid:06d}-{slug}.json
    Checker: {checker_str}. Completar tras verificar la evidencia; NO publicar PASS no observado.

Historial condensado sugerido:
  - **{rid}** — **ronda-{rid} · {title}**. Evidencia PENDIENTE_EVIDENCIA hasta ejecutarla.
'''
    return manifest, mpath, cpath, readme_hint

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('id', nargs='?', help='identificador numérico de la ronda (entero positivo, > máximo en rounds/)')
    ap.add_argument('--title', help='título exacto de la ronda (se copia VERBATIM al manifiesto)')
    ap.add_argument('--slug', help='slug kebab-case para el nombre del manifiesto')
    ap.add_argument('--checker', action='store_true', help='además, esqueleto de tools/check-ci<id>.py (falla adrede hasta rellenarlo)')
    ap.add_argument('--dry-run', action='store_true', help='imprime todo, no escribe NADA')
    ap.add_argument('--force', action='store_true', help='EXCEPCIÓN EXPLÍCITA: sobrescribe ficheros de destino existentes')
    ap.add_argument('--allow-dirty', action='store_true', help='EXCEPCIÓN EXPLÍCITA: permite árbol sucio')
    ap.add_argument('--allow-not-arena', action='store_true', help='EXCEPCIÓN EXPLÍCITA: permite rama no arena/* ni main')
    ap.add_argument('--allow-gap', action='store_true', help='EXCEPCIÓN EXPLÍCITA: permite saltar números de ronda')
    ap.add_argument('--root', metavar='DIR', help='raíz del árbol (por defecto, este repositorio)')
    ap.add_argument('--self-test', action='store_true', help='autocomprobación en un árbol temporal (no toca el repo)')
    args = ap.parse_args()

    if args.self_test:
        return self_test()
    if not args.id or not args.title or not args.slug:
        ap.error('id, --title y --slug son obligatorios (o usa --self-test)')
    try:
        rid = int(args.id)
    except ValueError:
        fail(f'id «{args.id}» no es un entero')
    if rid <= 0:
        fail('id debe ser positivo')
    if not VALID_SLUG.match(args.slug):
        fail(f'slug «{args.slug}» inválido (usa kebab-case minúscula: letras, dígitos y guiones)')

    root = Path(args.root).resolve() if args.root else R
    if not root.exists():
        fail(f'raíz inexistente: {root}')

    if args.dry_run:
        problems = check_gates(root, rid, args)
        manifest, mpath, cpath, hint = render_plan(rid, args.title, args.slug, root, args.checker)
        for p in problems:
            print(f'AVISO (dry-run): {p}')
        print('=== rounds/%s (dry-run, no se escribe) ===' % mpath.name)
        print(json.dumps(manifest, ensure_ascii=False, indent=2))
        if args.checker:
            print('=== tools/check-ci%d.py (dry-run, no se escribe) ===' % rid)
            print(checker_skeleton(rid, args.slug))
        print(hint)
        print('dry-run OK — nada escrito')
        return 0

    problems = check_gates(root, rid, args)
    bad = [q for q in problems if not _gate_allowed(q, args)]
    if bad:
        for q in bad:
            print('FALLO:', q)
        sys.exit(1)

    manifest, mpath, cpath, hint = render_plan(rid, args.title, args.slug, root, args.checker)
    for target in ([mpath] + ([cpath] if args.checker else [])):
        if target.exists() and not args.force:
            fail(f'{target} ya existe (usa --force si de verdad debe sobrescribirse)')
        target.parent.mkdir(parents=True, exist_ok=True)
    mpath.write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(f'escrito {mpath.relative_to(root)} — completar CADA «{PENDING}» con evidencia real')
    if args.checker:
        cpath.write_text(checker_skeleton(rid, args.slug), encoding='utf-8')
        os.chmod(cpath, 0o755)
        print(f'escrito {cpath.relative_to(root)} — FALLA ADREDE hasta completar los checks pendientes')
        print('NO lo cablees en check-all/workflow hasta que TODOS pasen con evidencia')
    print(hint)
    print('Recuerda: ningún README se edita desde aquí (edición humana); commit/push/PR los haces tú tras verificar.')
    return 0

def self_test():
    import datetime
    with tempfile.TemporaryDirectory(prefix='new-round-selftest-') as td:
        root = Path(td)
        (root / 'src').mkdir()
        (root / 'rounds').mkdir()
        (root / 'tools').mkdir()
        (root / 'src' / 'build_identity.hpp').write_text(
            'VY_PORT_VERSION "0.0.0-test"\nVY_BASE_VERSION "1.8.2-test"\n', encoding='utf-8')
        (root / 'rounds' / '000268-ejemplo.json').write_text('{"id": 268}', encoding='utf-8')
        git(root, 'init', '-b', 'arena/selftest')
        git(root, 'config', 'user.email', 'selftest@localhost')
        git(root, 'config', 'user.name', 'selftest')
        git(root, 'add', '-A')
        git(root, 'commit', '-m', 'seed')
        ok = 0
        total = 11  # nº de require_self() de esta autocomprobación
        # 1) generación con --checker
        rc = main_ok(['--root', str(root), '269', '--title', 'Prueba', '--slug', 'prueba-slg', '--checker'])
        require_self(rc == 0, 'generación con --checker exit 0'); ok += 1
        git(root, 'add', '-A')
        git(root, 'commit', '-m', 'scaffold 269')  # árbol limpio para las pruebas siguientes
        mpath = root / 'rounds' / '000269-prueba-slg.json'
        require_self(mpath.exists(), 'manifiesto-esqueleto creado'); ok += 1
        m = json.loads(mpath.read_text())
        require_self(m['id'] == 269 and m['round'] == 'ronda-269', 'manifiesto autocoherente (id/round)'); ok += 1
        blob = json.dumps(m, ensure_ascii=False)
        require_self(PENDING in blob, 'manifiesto marca campos PENDIENTE_EVIDENCIA'); ok += 1
        require_self(not re.search(r'"results": \{[^}]*(PASS|4123|1040)', blob), 'manifiesto NO inventa resultados'); ok += 1
        cpath = root / 'tools' / 'check-ci269.py'
        require_self(cpath.exists(), 'checker-esqueleto creado'); ok += 1
        proc = subprocess.run([sys.executable, str(cpath)], cwd=root, capture_output=True, text=True)
        require_self(proc.returncode == 1 and 'CI269_STATIC_FAIL' in proc.stdout,
                     'checker-esqueleto FALLA ADREDE con exit 1 (nunca verde vacío)'); ok += 1
        # 2) rechazo de sobrescritura sin --force
        rc = main_ok(['--root', str(root), '269', '--title', 'Prueba', '--slug', 'prueba-slg'])
        require_self(rc != 0, 'rechazo de sobrescritura sin --force'); ok += 1
        # 3) rechazo de id ya usado
        rc = main_ok(['--root', str(root), '268', '--title', 'Prueba', '--slug', 'prueba-slg', '--force'])
        require_self(rc != 0, 'rechazo de id ya usado en rounds/'); ok += 1
        # 4) hueco de ids exige --allow-gap
        rc = main_ok(['--root', str(root), '400', '--title', 'Prueba', '--slug', 'prueba-slg'])
        require_self(rc != 0, 'rechazo de hueco de ids sin --allow-gap'); ok += 1
        # 5) dry-run no escribe
        before = set(p.name for p in root.rglob('*'))
        rc = main_ok(['--root', str(root), '270', '--title', 'Prueba', '--slug', 'prueba-slg', '--dry-run'])
        after = set(p.name for p in root.rglob('*'))
        require_self(rc == 0 and before == after, 'dry-run no escribe nada'); ok += 1
        print(f'NEW-ROUND self-test: {ok}/{total} comprobaciones OK')
        if ok != total:
            print('NEW-ROUND_SELFTEST_FAIL')
            return 1
        print('NEW-ROUND_SELFTEST_PASS')
        return 0

def main_ok(argv):
    try:
        old = sys.argv
        sys.argv = ['new-round.py'] + argv
        return main()
    except SystemExit as e:
        return int(e.code or 0)
    finally:
        sys.argv = old

def require_self(cond, msg):
    print(('ok: ' if cond else 'FALLO: ') + msg)
    if not cond:
        raise SystemExit(1)

if __name__ == '__main__':
    sys.exit(main())
