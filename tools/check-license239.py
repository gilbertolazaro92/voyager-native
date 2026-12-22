#!/usr/bin/env python3
"""239→240: licencia y atribución del audio 1.8.x en el port.

La ronda-240 (AUDIO 1.8.1) incorpora los assets de audio de la referencia
(146 clips (120 cues + 5 camas +
21 tonos), 13 MIDI y voyager-gm.sf3 (FluidR3 GM MIT, trim)), byte-idénticos entre
v1.8.1 y v1.8.2; la ronda-252 conmuta la base a v1.8.2 (commit
2ddc71929c8f1a81d9c3ec7465a0da4721002e5c) y la ronda-273 conmuta la base a
v1.8.4 (commit 77324049b9b20b6ffefd0fa1eff5d886070adad3; los 146 clips del
banco, las 13 partituras y voyager-gm.sf3 son byte-idénticos entre v1.8.2 y
v1.8.4 — sólo cambian metadatos de empaquetado en music-manifest.json y el
texto de docs/AUDIO-CREDITS.md); este checker verifica los hashes contra el
snapshot base184-source273. Las atribuciones
obligatorias (windPass CC-BY 4.0 / JC Sounds; FluidR3 GM MIT / Frank Wen;
dependencias nativas TinySoundFont MIT, TinyMidiLoader Zlib, stb_vorbis dominio
público, minimp3 MIT) viajan en la distribución.

Contratos comprobados (focused): presencia y hash exacto de LICENSE (raíz y snapshot
base184), verbatim de reference/base184-source273/docs/AUDIO-CREDITS.md, atribución
windPass (CC-BY 4.0, JC Sounds) tanto en el snapshot como en assets/audio/AUDIO-CREDITS.md
(la copia que viaja en el tarball), manifest.json con 146 recursos, y sección
«Licencias» del README afirmando que el audio SÍ está incluido desde la ronda-240.
No ejecuta el juego; el motor se verifica en CI (build SDL/GL) y headless local.

Modos: focused (todos los contratos) y native (alias de focused).
Checker superseded por la ronda-240; el histórico de la ronda-239 se conserva en
rounds/000239-license-attribution.json.
"""
from pathlib import Path
import hashlib,json,subprocess,sys
R=Path(__file__).resolve().parents[1]
# ronda-265: separación (control de ámbito) / (validación técnica) / (control de entrega).
#   --scope   revisión de ámbito: git status vs allowlist de la ronda-240 (review-time, no bloquea CI).
#   default   validación técnica: licencia/atribución/hashes; funciona con árbol modificado.
ARGV=[a for a in sys.argv[1:] if a!='--scope']
SCOPE='--scope' in sys.argv[1:]
MODE=ARGV[0] if ARGV else 'focused'
assert MODE in ('focused','native'),MODE
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000240-audio-181.json').read_text())
allowed=set(plan['changes'])
head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()
# HEAD debe descender de origin/main (la ronda parte del main publicado).
if subprocess.run(['git','merge-base','--is-ancestor','origin/main','HEAD'],cwd=R).returncode!=0:
    assert False,f'HEAD {head} no desciende de origin/main'
if not SCOPE:
    print('nota: control de ámbito omitido (use --scope); validación técnica sobre árbol actual')
dirty=set()
# git status porcelain with -uall lists whole untracked directories (e.g. assets/audio/);
# expand them to file leaves so every untracked asset is matched against the allowlist.
def expand_untracked(name):
 p=R/name
 if p.is_dir():
  return [str(x.relative_to(R)) for x in p.rglob('*') if x.is_file()]
 return [name]
for ln in subprocess.check_output(['git','status','--porcelain','-uall'],cwd=R,text=True).splitlines():
 if not ln: continue
 name=ln[3:]
 if ' -> ' in name: name=name.split(' -> ',1)[1]
 if name: dirty.update(expand_untracked(name))
if SCOPE:
 for name in dirty:
  assert name in allowed,f'cambio local no previsto: {name}'
 print('ok: control de ámbito (allowlist ronda-240) conforme:',sorted(dirty))
LICENSE_SHA='72d0a85480443253624d1e4a9a8028f182c7ddafea907568a7d11a32516b1e65'
CREDITS_SHA='e90d8d6338737987de7ade399e585a6d636e123e60dc2c30b93c409cd975f3dd'
def require(cond,msg):
 assert cond,msg
 print('ok:',msg)
lic=R/'LICENSE'
lic_snap=R/'reference/base184-source273/LICENSE'
credits=R/'reference/base184-source273/docs/AUDIO-CREDITS.md'
readme=(R/'README.md').read_text()
require(lic.is_file(),'LICENSE presente en la raíz')
require(sha(lic)==LICENSE_SHA,'LICENSE byte-idéntica al tag v1.8.4 (72d0a854…; idéntica a v1.8.2)')
require(lic_snap.is_file() and sha(lic_snap)==LICENSE_SHA,'snapshot base184-source273/LICENSE byte-idéntica')
require('MIT License' in lic.read_text() and 'Third-party assets' in lic.read_text(),
        'LICENSE es la MIT del tag (con nota de assets de terceros)')
require(credits.is_file() and sha(credits)==CREDITS_SHA,'docs/AUDIO-CREDITS.md verbatim del tag (e90d8d63…)')
text=credits.read_text()
require('windPass' in text and 'CC BY 4.0' in text and 'JC Sounds' in text,
        'AUDIO-CREDITS.md conserva la atribución obligatoria windPass (CC-BY 4.0, JC Sounds)')
require('146' in text and '13' in text,'AUDIO-CREDITS.md describe los 146 recursos y 13 MIDI del upstream')
require('## Licencias' in readme,'README tiene la sección «Licencias»')
require('CC-BY 4.0' in readme and 'windPass' in readme,'README remite a la atribución windPass')
assets_credits=R/'assets/audio/AUDIO-CREDITS.md'
require(assets_credits.is_file(),'assets/audio/AUDIO-CREDITS.md presente en la distribución')
_text=assets_credits.read_text()
require('windPass' in _text and 'CC BY 4.0' in _text and 'JC Sounds' in _text,
        'assets/audio/AUDIO-CREDITS.md conserva la atribución obligatoria windPass (CC-BY 4.0)')
manifest=json.loads((R/'assets/audio/manifest.json').read_text())
total=sum(len(manifest[k]) for k in ('effects','beds','tones'))
require(total==146,f'assets/audio/manifest.json lista 146 recursos (tiene {total})')
readme=(R/'README.md').read_text()
require('SÍ incluye desde la ronda-240' in readme,'README afirma que el port SÍ incluye el audio de 1.8.x (ronda-240)')
require(plan['id']=='240','rounds/000240 declara id=240')
print('LICENSE240_'+MODE.upper()+'_PASS audio=ronda-240')
