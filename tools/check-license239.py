#!/usr/bin/env python3
"""239: licencia y atribución del árbol 1.8.1 en el port.

La revisión del port contra la referencia 1.8.1 muestra que la única pieza
sustancial de 1.8.x fuera del audio y del tooling es la licencia MIT del
proyecto y las condiciones/atribuciones de los assets de terceros (CC0 1.0,
windPass CC-BY 4.0, FluidR3 GM MIT, spessasynth Apache-2.0, FluidR3 fuente
MIT). Esta ronda incorpora:

  LICENSE                                     — MIT, verbatim del tag v1.8.1
                                                (commit 4605987be79c2310478f4210b800c3429ff92702),
                                                SHA-256 72d0a85480443253624d1e4a9a8028f182c7ddafea907568a7d11a32516b1e65
  reference/base181-source235/LICENSE         — misma copia byte-idéntica (snapshot del árbol 1.8.1)
  reference/base181-source235/docs/AUDIO-CREDITS.md
                                              — verbatim del tag, SHA-256 6fc00de2290d0ee60ee089b26685537f1a6d9485bbc36b56a9d6a19e9fb5cade
  README.md                                     — sección «Licencias» (el port NO incluye aún los assets de audio)

Contratos comprobados (focused): presencia y hash exacto de los tres ficheros,
marca MIT y nota de terceros en LICENSE, atribución windPass (CC-BY 4.0, JC
Sounds) en AUDIO-CREDITS.md, sección «Licencias» en README con la afirmación
explícita de que el audio no está incluido, y allowlist git de la ronda
(rounds/000239-license-attribution.json). Sin compilación: no hay código de
juego nuevo ni modificado. No ejecuta el juego; no valida audio (no portado).

Modos: focused (todos los contratos) y native (alias de focused; existe para
mantener la invocación uniforme con otras rondas). Baseline: 0b8c26ae71...
(merge de PR #8 en main; fuentes 0.238.0).
"""
from pathlib import Path
import hashlib,json,subprocess,sys
R=Path(__file__).resolve().parents[1]
MODE=sys.argv[1] if len(sys.argv)>1 else 'focused'
assert MODE in ('focused','native'),MODE
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
plan=json.loads((R/'rounds/000239-license-attribution.json').read_text())
allowed=set(plan['changes'])
head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=R,text=True).strip()
# La ronda parte de main (merge de PR #8, v0.238.0): HEAD debe descender de origin/main.
if subprocess.run(['git','merge-base','--is-ancestor','origin/main','HEAD'],cwd=R).returncode!=0:
    assert False,f'HEAD {head} no desciende de origin/main'
dirty=set()
for ln in subprocess.check_output(['git','status','--porcelain','-uall'],cwd=R,text=True).splitlines():
 name=ln[3:]
 if ' -> ' in name: name=name.split(' -> ',1)[1]
 if name: dirty.add(name)
for name in dirty:
 assert name in allowed,f'cambio local no previsto: {name}'
LICENSE_SHA='72d0a85480443253624d1e4a9a8028f182c7ddafea907568a7d11a32516b1e65'
CREDITS_SHA='6fc00de2290d0ee60ee089b26685537f1a6d9485bbc36b56a9d6a19e9fb5cade'
def require(cond,msg):
 assert cond,msg
 print('ok:',msg)
lic=R/'LICENSE'
lic_snap=R/'reference/base181-source235/LICENSE'
credits=R/'reference/base181-source235/docs/AUDIO-CREDITS.md'
readme=(R/'README.md').read_text()
require(lic.is_file(),'LICENSE presente en la raíz')
require(sha(lic)==LICENSE_SHA,'LICENSE byte-idéntica al tag v1.8.1 (72d0a854…)')
require(lic_snap.is_file() and sha(lic_snap)==LICENSE_SHA,'snapshot base181-source235/LICENSE byte-idéntica')
require('MIT License' in lic.read_text() and 'Third-party assets' in lic.read_text(),
        'LICENSE es la MIT del tag (con nota de assets de terceros)')
require(credits.is_file() and sha(credits)==CREDITS_SHA,'docs/AUDIO-CREDITS.md verbatim del tag (6fc00de2…)')
text=credits.read_text()
require('windPass' in text and 'CC BY 4.0' in text and 'JC Sounds' in text,
        'AUDIO-CREDITS.md conserva la atribución obligatoria windPass (CC-BY 4.0, JC Sounds)')
require('146' in text and '13' in text,'AUDIO-CREDITS.md describe los 146 recursos y 13 MIDI del upstream')
require('## Licencias' in readme,'README tiene la sección «Licencias»')
require('NO incluye los assets de audio' in readme or 'NO incluye aún los assets de audio' in readme,
        'README afirma explícitamente que el port no incluye los assets de audio de 1.8.x')
require('CC-BY 4.0' in readme and 'windPass' in readme,'README remite a la atribución windPass para la futura ronda de audio')
require(plan['id']=='239','rounds/000239 declara id=239')
print('LICENSE239_'+MODE.upper()+'_PASS baseline=merge-pr-8')
