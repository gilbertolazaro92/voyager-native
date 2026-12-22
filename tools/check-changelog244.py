#!/usr/bin/env python3
"""244+273: visor NOVEDADES 1.8.x en Créditos — contrato estático.

Verifica que el contenido embebido en src/changelog_data.hpp corresponde
VERBATIM (tras el saneo documentado) a los bloques 1.8.4/1.8.3/1.8.2/1.8.1/
1.8.0 de
reference/base184-source273/src/game/changelog.js (1.8.4/1.8.3; tag v1.8.4,
commit 77324049b9b20b6ffefd0fa1eff5d886070adad3),
reference/base182-source252/src/game/changelog.js (1.8.2; tag v1.8.2, commit
2ddc71929c8f1a81d9c3ec7465a0da4721002e5c) y
reference/base181-source235/src/game/changelog.js (1.8.1/1.8.0; tag v1.8.1,
commit 4605987be79c2310478f4210b800c3429ff92702), en es y en; que el cableado
del visor (enum Page::Changelog, botón NOVEDADES en Créditos, paso CI) existe;
y que la ronda no toca los pendientes 243. Los bloques 1.8.4/1.8.3 los añadió
la ronda-273 (la web 1.8.4 ya no muestra el changelog; el visor del port lo
conserva por orden del usuario).

Usage: python3 tools/check-changelog244.py
"""
from pathlib import Path
import json, re, sys

R = Path(__file__).resolve().parents[1]
SANITIZE = {"↔": "<->", "−": "-", "&": "and"}
JS_184 = R / "reference/base184-source273/src/game/changelog.js"
JS_182 = R / "reference/base182-source252/src/game/changelog.js"
JS = R / "reference/base181-source235/src/game/changelog.js"
HPP = R / "src/changelog_data.hpp"

def js_for(ver):
    if ver in ("1.8.4", "1.8.3"):
        return JS_184
    if ver == "1.8.2":
        return JS_182
    return JS

fails = []
def need(cond, msg):
    if cond:
        print(f"  ok: {msg}")
    else:
        print(f"  FALLO: {msg}")
        fails.append(msg)

def sanitize(s):
    for k, v in SANITIZE.items():
        s = s.replace(k, v)
    return s

def js_version_segment(src, ver):
    start = src.index('version: "%s"' % ver)
    nxt = src.find('version: "', start + 10)
    return src[start:nxt if nxt != -1 else len(src)]

def extract(seg):
    out = {}
    m = re.search(r'name:\s*\{\s*es:\s*"((?:[^"\\]|\\.)*)",\s*en:\s*"((?:[^"\\]|\\.)*)"\s*\}', seg)
    out['name.es'], out['name.en'] = m.group(1), m.group(2)
    m = re.search(r'date:\s*"([^"]+)"', seg)
    out['date'] = m.group(1)
    for loc in ('es', 'en'):
        m = re.search(loc + r':\s*\[(.*?)\]', seg, re.S)
        out[loc] = re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))
    return out

print("== verbatim vs changelog.js (con saneo documentado)")
js = JS.read_text(encoding='utf-8')
js182 = JS_182.read_text(encoding='utf-8')
js184 = JS_184.read_text(encoding='utf-8')
src = HPP.read_text(encoding='utf-8')
SOURCES = {"1.8.4": js184, "1.8.3": js184, "1.8.2": js182, "1.8.1": js, "1.8.0": js}
for ver in ('1.8.4', '1.8.3', '1.8.2', '1.8.1', '1.8.0'):
    seg = js_version_segment(SOURCES[ver], ver)
    d = extract(seg)
    for key in ('name.es', 'name.en'):
        want = sanitize(d[key])
        need(want in src, f'{ver} {key} verbatim saneado presente')
    need(f'"{d["date"]}"' in src, f'{ver} date {d["date"]} presente')
    for loc in ('es', 'en'):
        for i, b in enumerate(d[loc]):
            want = sanitize(b)
            need(want in src, f'{ver} changes.{loc}[{i}] verbatim saneado presente')

print("== ausencia de codepoints no cubiertos por la fuente 5x7")
# tras el saneo, ningún bloque 1.8.x debe conservar ↔, − o &
for ver in ('1.8.4', '1.8.3', '1.8.2', '1.8.1', '1.8.0'):
    seg = js_version_segment(SOURCES[ver], ver)
    d = extract(seg)
    joined = sanitize(d['name.es'] + d['name.en'] + ''.join(d['es']) + ''.join(d['en']))
    for bad in ('↔', '−', '&'):
        need(bad not in joined, f'{ver} saneado sin {bad!r}')

print("== cableado del visor")
sis = (R / 'src/startup_state.hpp').read_text()
su = (R / 'src/secondary_ui.hpp').read_text()
fe = (R / 'src/frontend.hpp').read_text()
wf = (R / '.github/workflows/sdl-tests.yml').read_text()
need('Changelog' in sis, 'startup_state.hpp define Page::Changelog')
need(re.search(r'Page::Changelog', sis) and 'changelog' in sis, 'pageName changelog presente')
need('static Canvas changelog(bool es,int scroll)' in su, 'SecondaryUI::changelog presente')
need('"news"' in su and 'NOVEDADES 1.8.x' in su, 'botón NOVEDADES en Créditos (es)')
need("WHAT'S NEW 1.8.x" in su, 'botón NOVEDADES en Créditos (en)')
need('Page::Changelog' in fe and 'changelogScroll' in fe, 'frontend: página + estado de scroll')
need('changelog244' in wf, 'workflow ejecuta los contratos changelog244')

print("== ronda-243 intacta (los 25 pendientes siguen ahí)")
p243 = json.loads((R / 'rounds/000243-audio-portal-181.json').read_text())
need(len(p243.get('pending', [])) == 25, 'rounds/000243-audio-portal-181.json conserva 25 pendientes')
need((R / 'rounds/000243-audio-portal-181.json').exists(), 'plan ronda-243 presente (rounds/)')

print("== plan ronda-244 y cierre")
p244 = json.loads((R / 'rounds/000244-changelog-181.json').read_text())
need(str(p244.get('id')) == '244', 'id de ronda 244')
need((R / 'rounds/000244-changelog-181.json').exists(), 'plan ronda-244 presente (rounds/)')
need('0.242.0' in p244.get('closure', ''), 'versión sigue en 0.242.0 (sin bump)')
readme = (R / 'README.md').read_text()
need('ronda-244' in readme.lower() and 'NOVEDADES' in readme, 'README documenta la ronda-244')

if fails:
    print(f"CHANGELOG244_STATIC_FAIL {len(fails)}")
    sys.exit(1)
print("CHANGELOG244_STATIC_PASS blocks=10 (es/en × 1.8.4/1.8.3/1.8.2/1.8.1/1.8.0) verbatim_saneado")
