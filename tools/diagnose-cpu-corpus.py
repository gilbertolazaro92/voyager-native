#!/usr/bin/env python3
"""260: herramienta del censo auditable (re-ejecutable). NO es la puerta:
la puerta sigue siendo tools/run-cpu-sweep.py --ci.
Censo completo del corpus CPU no cableado.
Construye (-O2) y ejecuta TODAS las suites no-SDL que CI aún no ejecuta.
Imprime una línea por suite (PASS/FAIL...) y emite ::error por cada fallo para
que el check-run exponga las anotaciones (los logs no son legibles desde fuera).
El paso de CI corre con continue-on-error: su único fin es producir el censo
completo suite→estado para la ronda-260. NO es la puerta de la ronda: la puerta
es el barrido normal (tools/run-cpu-sweep.py) tras cablear sólo las verdes.
"""
import concurrent.futures, os, re, subprocess, sys
from pathlib import Path

R = Path(__file__).resolve().parents[1]
all_tests = sorted(p.stem for p in (R/'tests').glob('*.cpp'))
wired = set()
wf = (R/'.github/workflows/sdl-tests.yml').read_text()
wired |= set(re.findall(r'tests/([a-z0-9_]+)\.cpp', wf))
sc = (R/'tools/run-cpu-sweep.py').read_text()
wired |= set(re.findall(r"'([a-z0-9_]+)'", re.search(r'SUITES = \[(.*?)\]\n', sc, re.S).group(1)))
candidates = [n for n in all_tests if not n.endswith('_sdl_tests') and n not in wired]
BATCH = int(os.environ.get('DIAG_BATCH', '-1'))
if BATCH >= 0:  # matriz: procesa sólo su rebanada de 10
    B = 10
    candidates = candidates[BATCH*B:(BATCH+1)*B]
ONLY = os.environ.get('DIAG_ONLY')
if ONLY:  # comprobación dirigida: re-reporta estas suites como warnings VISIBLES
    wanted = set(ONLY.split(','))
    candidates = [n for n in all_tests if n in wanted]
print(f'candidatos: {len(candidates)} (lote DIAG_BATCH={BATCH} DIAG_ONLY={ONLY})', flush=True)

def build(n):
    src = R/'tests'/f'{n}.cpp'
    out = f'/tmp/diag-{n}'
    try:
        b = subprocess.run(['g++','-std=c++17','-O1','-ffp-contract=off','-I','src','-I','tests',
                            str(src),'-o',out,'-lz'], cwd=R,
                           capture_output=True, text=True, timeout=300)
    except subprocess.TimeoutExpired:
        return (n, 'BUILD-TIMEOUT', None, 'g++ -O1 >300s')
    if b.returncode != 0:
        err = b.stderr
        m = re.search(r'(error|fatal error|internal compiler)[^\n]{0,200}', err)
        reason = (m.group(0) if m else (err.strip().splitlines() or ['build fallo'])[-1][:200])
        return (n, 'BUILD-FAIL', None, ' '.join(reason.split()))
    return (n, 'BUILD-OK', out, '')

def report(n, stat, tail):
    print(f'{stat} {n} :: {tail}', flush=True)
    if os.environ.get('DIAG_ONLY'):
        print(f'::warning file=tests/{n}.cpp,title=cpu-recheck {n} [{stat}]::{tail[:900]}', flush=True)
    elif stat != 'PASS':
        print(f'::error file=tests/{n}.cpp,title=cpu-corpus {n} [{stat}]::{tail[:900]}', flush=True)

def run(t):
    n, stat, binary, breason = t
    if stat != 'BUILD-OK':
        return (n, stat, breason)  # ya reportado en el bucle post-builds
    try:
        r = subprocess.run([binary], cwd=R, capture_output=True, text=True, timeout=30)
    except subprocess.TimeoutExpired:
        report(n, 'RUN-TIMEOUT', 'timeout 30s'); return (n, 'RUN-TIMEOUT', 'timeout 30s')
    if r.returncode == 0:
        tail = (r.stdout.strip().splitlines() or [''])[-1][:110]
        report(n, 'PASS', tail); return (n, 'PASS', tail)
    tail = ((r.stdout + r.stderr).strip().splitlines() or [''])[-1][:110]
    report(n, f'RUN-{r.returncode}', tail); return (n, f'RUN-{r.returncode}', tail)

with concurrent.futures.ThreadPoolExecutor(max_workers=4) as ex:
    builds = list(ex.map(build, candidates))
for n, stat, _, breason in builds:
    if stat != 'BUILD-OK':
        report(n, stat, breason)
print('builds terminadas', flush=True)
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as ex:
    results = list(ex.map(run, builds))
print('runs terminados', flush=True)
fails = [(n, s) for n, s, _ in results if s != 'PASS']
print(f'DIAG_DONE total={len(results)} pass={len(results)-len(fails)} fail={len(fails)}', flush=True)
sys.exit(0)  # continue-on-error en CI; el censo viaja en las líneas y anotaciones
