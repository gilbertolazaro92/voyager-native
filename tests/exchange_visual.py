#!/usr/bin/env python3
"""Native transfer/occupied-bank captures; no web file-dialog equivalence claim."""
from pathlib import Path
import os,subprocess,shutil,json
from PIL import Image
R=Path(__file__).resolve().parents[1];Q=R/'qa';D=Q/'exchange-visual';shutil.rmtree(D,ignore_errors=True);D.mkdir(parents=True)
source=Q/'exchange-interactive/data';assert source.exists(),'Run exchange_interactive.py first'
shutil.copytree(source,D/'data');rows=[]
env=dict(os.environ,SDL_AUDIODRIVER='dummy',MESA_GL_VERSION_OVERRIDE='1.4',XDG_CONFIG_HOME=str(D/'config'),XDG_DATA_HOME=str(D/'data'))
for lang in ['es','en']:
 for page in ['import-file','export-select','load-imported']:
  p=Q/f'native-exchange-{page}-{lang}.bmp';out=subprocess.check_output([str(R/'bin/voyager-native-i686'),'--start-page',page,'--language',lang,'--freeze','--frames','1','--capture',str(p)],cwd=R,env=env,text=True,stderr=subprocess.STDOUT)
  assert 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out
  Image.open(p).save(p.with_suffix('.png'));rows.append(dict(screen=page,language=lang,native_capture=True,original_dialog_equivalence=False))
(Q/'exchange-visual.json').write_text(json.dumps(rows,indent=2)+'\n')
print('PASS six i686 native exchange/occupied-bank captures ES/EN, GL1.4 errors 0. Not OS/web dialog equivalence.')
