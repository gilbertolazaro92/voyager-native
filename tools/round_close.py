#!/usr/bin/env python3
"""Cierre proporcional, aditivo y local. Sólo stdlib + git; sin shell, red o limpieza."""
import argparse
import datetime as dt
import fnmatch
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import zipfile

LEVELS = ('enfocada', 'completa', 'hito')
GROUPS = ('enfocadas', 'normal', 'i686', 'sanitizadores', 'sdl_gl', 'humo')
SHARED = ('src/strata*', 'src/main.cpp', 'src/visual_renderer.hpp',
          'src/state.hpp', 'src/*save*', 'src/*archive*', 'src/*repository*',
          'src/*econom*', 'src/*session*', 'src/journey.hpp',
          'src/surface_flight_owner.hpp', 'src/title_game.hpp')
SKIP = {'.git', '.cache', '__pycache__', 'node_modules'}


class Refuse(RuntimeError):
    pass


def require(ok, message):
    if not ok:
        raise Refuse(message)


def digest(p, algorithm='sha256'):
    h = hashlib.new(algorithm)
    with p.open('rb') as f:
        for block in iter(lambda: f.read(1024 * 1024), b''):
            h.update(block)
    return h.hexdigest()


def fresh(p, text):
    """Exclusive create, never truncate/replace even on a repeated invocation."""
    p.parent.mkdir(parents=True, exist_ok=True)
    with p.open('x', encoding='utf-8') as f:
        f.write(text)


def local(root, name):
    p = Path(name)
    require(not p.is_absolute() and p.parts and '..' not in p.parts,
            'Ruta relativa inválida: ' + name)
    q = root
    for part in p.parts:
        q = q / part
        require(not q.is_symlink(), 'No seguir enlaces: ' + str(q))
    require(q.resolve().is_relative_to(root), 'Fuera del proyecto: ' + name)
    return q


def inventory(root):
    out = {}
    for base, dirs, files in os.walk(root, followlinks=False):
        dirs[:] = sorted(d for d in dirs if d not in SKIP)
        for n in [*dirs, *files]:
            p = Path(base) / n
            require(not p.is_symlink(), 'Enlace no admitido en snapshot: ' + str(p))
        for n in sorted(files):
            p = Path(base) / n
            out[p.relative_to(root).as_posix()] = digest(p)
    return out


def git(root, *args, check=True):
    # Identity is local to this command: no global/local config file rewriting.
    env = os.environ.copy()
    for k in list(env):
        if k.startswith('GIT_'):
            del env[k]
    cmd = ['git', '-c', 'core.hooksPath=/dev/null', '-c', 'commit.gpgSign=false',
           '-c', 'tag.gpgSign=false', '-c', 'user.name=Voyager round closer',
           '-c', 'user.email=round-closer@localhost', *args]
    p = subprocess.run(cmd, cwd=root, env=env, text=True, capture_output=True)
    if check:
        require(p.returncode == 0, 'git falló: ' + ' '.join(args[:2]) + '\n' + p.stderr)
    return p


def managed(name):
    p = Path(name)
    if any(part in SKIP for part in p.parts):
        return False
    root_doc = len(p.parts) == 1 and (name in ('Makefile', 'CMakeLists.txt', '.clang-format', 'LICENSE')
                or (not name.startswith('.') and p.suffix in ('.md', '.json', '.sh', '.txt', '.toml', '.yml', '.yaml')))
    return (root_doc or p.parts[0] in ('src', 'assets', 'tests', 'tools', 'rounds', 'cierres')
            or (p.parts[0] == 'reference' and len(p.parts) == 2))


def protected(root, plan):
    for name, expected in plan.get('protect_files', {}).items():
        p = Path(name) if Path(name).is_absolute() else local(root, name)
        require(p.is_file() and digest(p) == expected, 'Protegido distinto/ausente: ' + name)
    for name in plan.get('protect_manifests', []):
        manifest = json.loads(local(root, name).read_text())
        require(isinstance(manifest, dict), 'Manifiesto protegido no es mapa')
        for n, h in manifest.items():
            p = Path(n) if Path(n).is_absolute() else local(root, n)
            require(p.is_file() and digest(p) == h, 'Protegido distinto/ausente: ' + n)


def bootstrap(root, plan, changes):
    require(plan.get('bootstrap_git', False), 'FaltaGit: requiere bootstrap_git explícito en plan')
    require(not (root / '.git').exists(), 'No reemplazar .git existente')
    require(git(root, 'rev-parse', '--show-toplevel', check=False).returncode != 0,
            'No anidar un repositorio dentro de otro')
    # Initial import is intentionally CODE/assets/tests/docs, NOT frozen QA/binaries/corpus.
    # Those remain byte-intact in the workspace and in the already verified source122 backup.
    paths = [n for n in inventory(root) if managed(n) and n not in changes]
    require(paths, 'No hay baselineGit')
    git(root, 'init', '-q', '--initial-branch=main')
    git(root, 'add', '-f', '--', *sorted(paths))
    git(root, 'commit', '-q', '-m', 'Baseline local de código; históricos conservados fuera de Git')


def preflight_git(root, plan, changes):
    if not (root / '.git').exists():
        bootstrap(root, plan, changes)
    require(git(root, 'rev-parse', '--show-toplevel').stdout.strip() == str(root),
            'El repositorio debe tener esta raíz exacta')
    require(git(root, 'symbolic-ref', '-q', 'HEAD', check=False).returncode == 0,
            'HEAD separado: no cambiar ramas automáticamente')
    require(not git(root, 'diff', '--cached', '--name-only').stdout.strip(),
            'ÍndiceGit ocupado: no incluir cambios preparados ajenos')
    require(git(root, 'show-ref', '--verify', '--quiet', 'refs/tags/' + plan['tag'],
                check=False).returncode == 1, 'Etiqueta ya existe o no consultable')
    git(root, 'check-ref-format', 'refs/tags/' + plan['tag'])
    diff = git(root, 'diff', '--name-only', '-z', 'HEAD').stdout.split('\0')
    untracked = git(root, 'ls-files', '--others', '--exclude-standard', '-z').stdout.split('\0')
    # Explicit new reference subsets/corpora are legitimate plan entries too.
    # Keep ignoring unrelated historical untracked data; tracked no-op entries
    # still fail equality below, and all planned paths were validated first.
    actual = {n for n in diff if n} | {n for n in untracked if n and (managed(n) or n in changes)}
    require(actual <= set(changes), 'Cambios fuera del plan: ' + ', '.join(sorted(actual - set(changes))))
    require(set(changes) <= actual, 'El plan incluye archivos sin cambios; no registrar trabajo ficticio')
    return git(root, 'rev-parse', 'HEAD').stdout.strip()


def validate(root, plan, plan_name, requested):
    for k in ('id', 'tag', 'closure', 'changes', 'changed', 'not_tested', 'risks', 'next', 'tests'):
        require(k in plan, 'Falta campo: ' + k)
    require(re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9._-]{0,79}', plan['id']) is not None, 'id inválido')
    for key in ('changed', 'not_tested', 'risks', 'next'):
        require(isinstance(plan[key], str) and 0 < len(plan[key]) <= 480
                and '\n' not in plan[key] and '\r' not in plan[key], 'Texto breve requerido: ' + key)
    closure = local(root, plan['closure'])
    require(not closure.exists(), 'Cierre ya existe: no sobrescribir')
    changes = plan['changes']
    require(isinstance(changes, list) and changes and len(changes) == len(set(changes)), 'changes inválido')
    require(plan_name in changes, 'El plan debe incluirse en changes')
    for n in changes:
        p = local(root, n)
        require(p.is_file(), 'No borrar ni registrar ruta ausente: ' + n)
        require(not n.startswith(('bin/', 'qa/', 'cierres/', 'reference/original-')), 'Histórico/protegido: ' + n)
    shared = plan.get('shared_owners', False) or any(fnmatch.fnmatch(n, g) for n in changes for g in SHARED)
    level = 'completa' if shared and requested == 'enfocada' else requested
    required = ('enfocadas', 'humo') if level == 'enfocada' else GROUPS
    tests = plan['tests']
    require(set(tests) <= set(GROUPS), 'Grupo de pruebas desconocido')
    for group in required:
        require(tests.get(group), 'Falta prueba requerida: ' + group + '; nivel efectivo=' + level)
        for t in tests[group]:
            require(isinstance(t.get('argv'), list) and t['argv'] and all(isinstance(x, str) for x in t['argv']), 'argv inválido')
            require(isinstance(t.get('expect'), str) and t['expect'], 'Cada prueba requiere marcador explícito de éxito')
            require(re.fullmatch(r'[a-zA-Z0-9._-]+', t.get('name', '')) is not None, 'Nombre de prueba inválido')
    return closure, changes, level, required


def execute(root, plan_path, requested, scratch_parent=None):
    root = root.resolve(); plan_path = plan_path.resolve()
    require(plan_path.is_relative_to(root), 'Plan fuera del proyecto')
    plan_name = plan_path.relative_to(root).as_posix()
    plan = json.loads(plan_path.read_text())
    closure, changes, level, required = validate(root, plan, plan_name, requested)
    protected(root, plan)
    # Retained diagnostics live ONLY in a fresh cache run directory, never qa/history.
    parent = Path(scratch_parent or Path.home() / '.cache/voyager-round-close').resolve()
    require(not parent.is_relative_to(root), 'Scratch debe quedar fuera del proyecto')
    parent.mkdir(parents=True, exist_ok=True)
    scratch = Path(tempfile.mkdtemp(prefix=plan['id'] + '-', dir=parent))
    print('Evidencia local:', scratch, flush=True)
    head = preflight_git(root, plan, changes)
    before = inventory(root)
    records = []
    for group in required:
        for i, case in enumerate(plan['tests'][group]):
            cmd = [x.replace('{root}', str(root)).replace('{scratch}', str(scratch)).replace('{python}', sys.executable)
                   for x in case['argv']]
            env = os.environ.copy()
            env.update(PYTHONDONTWRITEBYTECODE='1', ROUND_SCRATCH=str(scratch), ROUND_ROOT=str(root))
            try:
                p = subprocess.run(cmd, cwd=root, env=env, capture_output=True, text=True,
                                   timeout=case.get('timeout', 300))
            except subprocess.TimeoutExpired as e:
                fresh(scratch / (group + '-' + str(i) + '-timeout.log'), str(e))
                raise Refuse('Tiempo agotado: ' + case['name']) from e
            stem = group + '-' + str(i) + '-' + case['name']
            fresh(scratch / (stem + '.log'), p.stdout)
            fresh(scratch / (stem + '-stderr.log'), p.stderr)
            require(p.returncode == 0 and case['expect'] in p.stdout,
                    'Prueba fallida: ' + case['name'] + '; ver ' + str(scratch))
            require(not p.stderr or case.get('allow_stderr', False), 'stderr no previsto: ' + case['name'])
            records.append((group, case['name']))
            print('PASS', group, case['name'], flush=True)
    require(inventory(root) == before, 'Las pruebas modificaron el proyecto; no cerrar ni deshacer cambios')
    protected(root, plan)
    require(git(root, 'rev-parse', 'HEAD').stdout.strip() == head, 'HEAD cambió durante pruebas')
    require(not git(root, 'diff', '--cached', '--name-only').stdout.strip(), 'Índice cambió durante pruebas')
    pairs = [(n, digest(local(root, n))) for n in sorted(changes)]
    summary_hash = hashlib.sha256(''.join(h + '  ' + n + '\n' for n, h in pairs).encode()).hexdigest()
    archive = None
    if level == 'hito' and plan.get('milestone_archive'):
        archive = Path(plan['milestone_archive']).expanduser()
        require(archive.is_absolute() and not archive.is_relative_to(root) and not archive.exists(),
                'ZIP requiere ruta nueva absoluta fuera del proyecto')
        archive.parent.mkdir(parents=True, exist_ok=True)
        with zipfile.ZipFile(archive, 'x', zipfile.ZIP_DEFLATED, compresslevel=6) as z:
            for n in sorted(before):
                if n.startswith('bin/'):
                    continue  # Source-only milestone, never a new playable distribution.
                require(digest(root / n) == before[n], 'Cambio concurrente en ZIP: ' + n)
                z.write(root / n, root.name + '/' + n)
            require(z.testzip() is None, 'CRC del ZIP falló')
        print('ZIP hito', archive, 'bytes=', archive.stat().st_size,
              'SHA256=', digest(archive), 'MD5=', digest(archive, 'md5'), flush=True)
    def names(group):
        return ', '.join(n for g, n in records if g == group) or 'NO EJECUTADO'
    omitted = [g for g in GROUPS if g not in required]
    text = '\n'.join([
        '# Cierre ' + plan['id'],
        'Fecha: ' + dt.datetime.now(dt.timezone.utc).isoformat(timespec='seconds'),
        'Nivel: ' + requested + ' → ' + level + (' (dueño compartido)' if level != requested else ''),
        'Cambió: ' + plan['changed'],
        'Probado enfocado: ' + names('enfocadas') + ' — PASS.',
        'Humo arranque/carga/guardado: ' + names('humo') + ' — PASS (alcance del plan).',
        'Matriz ejecutada: ' + ', '.join(g for g in required if g not in ('enfocadas', 'humo')) + ('.' if len(required) > 2 else 'ninguna.'),
        'No probado: ' + plan['not_tested'] + ('; grupos omitidos: ' + ', '.join(omitted) if omitted else ''),
        'Riesgos: ' + plan['risks'],
        'Siguiente: ' + plan['next'],
        'Hashes: SHA256 agregado rutas+bytes ' + summary_hash + '; individuales en mensajeGit.',
        'Git: este cierre y ' + str(len(changes)) + ' archivos en commit nuevo; etiqueta ' + plan['tag'] + '.',
        'Evidencia: ' + str(scratch) + ' (logs locales, no recibos adicionales).',
        'Respaldo remoto: no solicitado por este script; ' + ('ZIP de hito ' + str(archive) if archive else 'sin ZIP/subida') + '; tras subir, un único GET tamaño/MD5.'
    ]) + '\n'
    require(len(text.splitlines()) <= 15, 'Cierre excede15líneas')
    fresh(closure, text)
    # Stage only explicit plan and NEW closure. No add-all, amend, reset, checkout, clean, forced tag or push.
    git(root, 'add', '-f', '--', *sorted(changes), plan['closure'])
    message = ('Cierre ' + plan['id'] + ' [' + level + ']\n\n' +
               '\n'.join('SHA256 ' + h + '  ' + n for n, h in pairs) +
               '\nSHA256 ' + digest(closure) + '  ' + plan['closure'])
    for n, h in [*pairs, (plan['closure'], digest(closure))]:
        # Hash the exact staged bytes, not merely what is currently on disk.
        staged = subprocess.run(['git', 'show', ':' + n], cwd=root, capture_output=True)
        require(staged.returncode == 0 and hashlib.sha256(staged.stdout).hexdigest() == h,
                'Bytes preparados distintos a los probados: ' + n)
    require(git(root, 'rev-parse', 'HEAD').stdout.strip() == head, 'HEAD cambió antes del commit')
    git(root, 'commit', '-q', '-m', message)
    git(root, 'tag', plan['tag'])
    print('CIERRE_LIGERO_PASS', plan['closure'], 'commit=' + git(root, 'rev-parse', 'HEAD').stdout.strip(),
          'tag=' + plan['tag'], 'líneas=' + str(len(text.splitlines())), flush=True)
    return closure


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('nivel', choices=LEVELS)
    ap.add_argument('--root', type=Path, default=Path(__file__).resolve().parents[1])
    ap.add_argument('--plan', type=Path, help='Por defecto, último rounds/*.json por nombre')
    args = ap.parse_args(); root = args.root.resolve()
    choices = sorted((root / 'rounds').glob('*.json'))
    require(args.plan is not None or choices, 'Falta plan de ronda')
    plan = args.plan if args.plan is not None else choices[-1]
    if not plan.is_absolute():
        plan = root / plan
    execute(root, plan, args.nivel)


if __name__ == '__main__':
    try:
        main()
    except (Refuse, OSError, ValueError) as error:
        print('NO_CERRADO:', error, file=sys.stderr)
        sys.exit(1)
