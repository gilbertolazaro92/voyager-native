#!/usr/bin/env python3
"""Settings capture smoke and native zoom regression; NOT original DOM/CSS equivalence."""
from pathlib import Path
import os,subprocess,json,shutil
from PIL import Image,ImageChops
R=Path(__file__).resolve().parents[1];Q=R/'qa';D=Q/'settings-visual';shutil.rmtree(D,ignore_errors=True)
env=dict(os.environ,SDL_AUDIODRIVER='dummy',MESA_GL_VERSION_OVERRIDE='1.4',XDG_CONFIG_HOME=str(D/'config'),XDG_DATA_HOME=str(D/'data'))
results=[]
def capture(tag,args):
 p=Q/(tag+'.bmp');out=subprocess.check_output([str(R/'bin/voyager-native-i686'),*args,'--freeze','--frames','1','--capture',str(p)],cwd=R,env=env,text=True,stderr=subprocess.STDOUT)
 assert 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out
 a=Image.open(p).convert('RGB').resize((480,270),Image.Resampling.NEAREST);a.save(p.with_suffix('.png'));return a
for lang in ['es','en']:
 for page in ['home','audio','graphics']:
  a=capture('native-settings-'+page+'-'+lang,['--start-page','title','--language',lang,'--settings-page',page]);assert len(a.getcolors(480*270))>8
  results.append(dict(screen=page,language=lang,native_capture=True,original_css_comparison=False))
images={z:capture('native-zoom-'+str(z),['--game','--zoom',str(z)]) for z in [75,100,137,180]}
for z,a in images.items():
 # HUD panels intentionally have alpha: their dark background changes slightly
 # with the world. Compare opaque text/bars, not that translucent background.
 for rect in [(0,0,480,27),(0,239,480,270)]:
  foreground=lambda image: tuple((i,p) for i,p in enumerate(image.crop(rect).getdata()) if max(p)>100)
  assert foreground(a)==foreground(images[100]),'Zoom changed HUD foreground geometry'
 if z!=100:
  d=ImageChops.difference(a.crop((0,27,480,239)),images[100].crop((0,27,480,239)));pixels=sum(any(v) for v in d.getdata());assert pixels>5000,(z,pixels)
  results.append(dict(zoom=z,changed_world_pixels=pixels,hud_foreground_geometry_unchanged=True))
# Force a biome-boundary blend at the largest logical viewport (640x360),
# including the wrapped horizontal planet seam. No oversized texture upload.
for x in [0,1860,4095]:capture('native-zoom75-boundary-'+str(x),['--game','--zoom','75','--quality','6','--environment-only','--focus-x',str(x)])
(Q/'settings-visual.json').write_text(json.dumps(results,indent=2)+'\n')
print('PASS six native ES/EN settings captures and zoom 75/100/137/180: fixed HUD, changed world, GL1.4 boundary/seam rendering. No DOM/CSS visual-equivalence claim.')
