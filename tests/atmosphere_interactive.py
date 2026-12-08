#!/usr/bin/env python3
"""18 night/quality/zoom frames: current GL1.4 output vs native0.12 baseline.
The separate C++ oracle checks 1.6.7 methods; these PNGs check integration stability.
Use --record-baseline PATH only with the archived0.12 binary, never the current build.
"""
from pathlib import Path
import sys,os,subprocess,shutil,json
from PIL import Image,ImageChops
R=Path(__file__).resolve().parents[1];Q=R/'qa/atmosphere-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
record=len(sys.argv)==3 and sys.argv[1]=='--record-baseline';exe=Path(sys.argv[2]).resolve() if record else R/'bin/voyager-native-i686'
D=R/'reference/atmosphere-generation/native-0.12-night';D.mkdir(exist_ok=True)
if record:assert 'Voyager native 0.12 prototype' in subprocess.check_output([str(exe),'--help'],text=True),'Baseline recording requires the archived0.12 binary'
env=dict(os.environ,SDL_AUDIODRIVER='dummy',MESA_GL_VERSION_OVERRIDE='1.4',XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'));rows=[]
for quality in range(1,7):
 for zoom in [75,100,180]:
  tag=f'q{quality}-z{zoom}';bmp=Q/f'{tag}.bmp';target=D/f'{tag}.png'
  out=subprocess.check_output([str(exe),'--game','--night','--freeze','--environment-only','--frames','1','--assets',str(R/'assets'),'--quality',str(quality),'--zoom',str(zoom),'--focus-x','8','--capture',str(bmp)],cwd=R,env=env,text=True,stderr=subprocess.STDOUT,timeout=30)
  assert 'POINTER_BITS=32' in out and 'GL_ERRORS=0' in out,out
  if not record:assert 'ATMOSPHERE_GENERATED_NATIVE=1' in out and 'ATMOSPHERE_EXPORTED_DATA=0' in out,out
  im=Image.open(bmp).convert('RGB')
  if record:im.save(target)
  else:
   diff=ImageChops.difference(im,Image.open(target).convert('RGB'));assert diff.getbbox() is None,tag
  rows.append({'quality':quality,'zoom':zoom,'native_0_12_identical':not record})
  if not record and quality==6 and zoom==100:im.save(R/'qa/native-atmosphere-017-night.png')
if record:
 (D/'PROVENANCE.txt').write_text('Recorded by tests/atmosphere_interactive.py from archived native0.12 i686 binary, fixed seed12345/night/frozen/seam view. Not images from original JavaScript. 1.6.7 equivalence is checked separately by original-method command/data oracle.\n')
 print('Recorded 18 native0.12 integration baselines (not original JS screenshots).')
else:
 (R/'qa/atmosphere-interactive.json').write_text(json.dumps(rows,indent=2)+'\n');print('PASS 18 night SDL i686/GL1.4 frames exactly equal native0.12: all six presets, zoom75/100/180, seam; generated clouds/stars, no exported position tables.')
