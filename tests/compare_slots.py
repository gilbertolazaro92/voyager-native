#!/usr/bin/env python3
"""Original slots_ui empty manual picker, isolated native i686 rendering."""
from pathlib import Path
import os,subprocess,json,shutil
from PIL import Image,ImageChops
R=Path(__file__).resolve().parents[1];Q=R/'qa';D=Q/'slots-compare';shutil.rmtree(D,ignore_errors=True)
env=dict(os.environ,SDL_AUDIODRIVER='dummy',MESA_GL_VERSION_OVERRIDE='1.4',XDG_CONFIG_HOME=str(D/'config'),XDG_DATA_HOME=str(D/'data'))
rows=[]
for variant,page in [('save','save-slots'),('imported','save-imported')]:
 for lang in ['es','en']:
  p=Q/f'native-slots-{variant}-empty-{lang}.bmp'
  out=subprocess.check_output([str(R/'bin/voyager-native-i686'),'--start-page',page,'--language',lang,'--freeze','--frames','1','--capture',str(p)],cwd=R,env=env,stderr=subprocess.STDOUT,text=True)
  assert 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out
  a=Image.open(p).convert('RGB').resize((480,270),Image.Resampling.NEAREST);a.save(p.with_suffix('.png'))
  b=Image.open(Q/f'original-slots-{variant}-empty-{lang}.png').convert('RGB');d=ImageChops.difference(a,b);d.save(Q/f'difference-slots-{variant}-{lang}.png');h=d.histogram();mae=sum((i%256)*n for i,n in enumerate(h))/(480*270*3);raw=d.tobytes();over=sum(max(raw[i:i+3])>8 for i in range(0,len(raw),3))
  row=dict(bank=variant,language=lang,mean_absolute_channel_difference=mae,pixels_over_8=over,percent_over_8=100*over/(480*270));print(row);rows.append(row)
  assert mae<.4 and over/(480*270)<.01,row
(Q/'slots-comparison.json').write_text(json.dumps(rows,indent=2)+'\n')
print('PASS local/imported empty save pickers ES/EN against original slots_ui within declared rasterization bound; not full save UI equivalence.')
