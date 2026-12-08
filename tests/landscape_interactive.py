#!/usr/bin/env python3
"""i686 GL1.4: scene generation no longer reads scenery.vyp, world.bin or terrain-fields.bin."""
from pathlib import Path
import os, shutil, subprocess
from PIL import Image, ImageChops
R=Path(__file__).resolve().parents[1];D=R/'qa/landscape-runtime'
shutil.rmtree(D,ignore_errors=True);D.mkdir(parents=True)
for case in ['absent','poisoned']:
 assets=D/case;assets.mkdir()
 for f in (R/'assets').iterdir():
  if f.is_file() and f.name not in ['world.bin','terrain-fields.bin','scenery.vyp']:(assets/f.name).symlink_to(f)
 if case=='poisoned':
  for name in ['world.bin','terrain-fields.bin','scenery.vyp']:(assets/name).write_text('INVALID WHOLE FILE: runtime must never read me')
env=dict(os.environ,XDG_CONFIG_HOME=str(D/'config'),XDG_DATA_HOME=str(D/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');logs=[]
cases=[('start',[],100,2),('edge',['--focus-x','1272'],100,4),('seam',['--focus-x','8'],100,4),('zoom75',['--focus-x','8'],75,4),('zoom180',[],180,4)]
for name,focus,zoom,quality in cases:
 captures=[]
 for variant in ['normal','absent','poisoned']:
  capture=D/f'{name}-{variant}.bmp'
  cmd=[str(R/'bin/voyager-native-i686'),'--game','--freeze','--environment-only','--frames','2','--quality',str(quality),'--zoom',str(zoom),'--capture',str(capture),*focus]
  if variant!='normal':cmd+=['--assets',str(D/variant)]
  out=subprocess.check_output(cmd,cwd=R,env=env,text=True,stderr=subprocess.STDOUT,timeout=25)
  assert all(s in out for s in ['HORIZON_GENERATED_NATIVE=1','LOW_PLANTS_GENERATED_NATIVE=1','TREES_GENERATED_NATIVE=1','SCENERY_PACK_READ=0','POINTER_BITS=32','GL_ERRORS=0']),out
  logs.append(f'{name} assets={variant}\n{out}');captures.append(Image.open(capture).convert('RGB'))
 for im in captures[1:]:assert ImageChops.difference(captures[0],im).getbbox() is None,(name,variant)
 if name=='start':captures[2].save(R/'qa/native-scene-017.png')
msg='PASS: five SDL i686 GL1.4 views identical with normal/absent/invalid whole scenery.vyp, world.bin and terrain-fields.bin; zoom75/180, biome edge and circular seam; native trees/horizon/low plants; no exported scene image fallback.'
(R/'qa/landscape-runtime.log').write_text('\n'.join(logs)+'\n'+msg+'\n');print(msg)
