#!/usr/bin/env python3
"""Real i686 app without world.bin/terrain-fields.bin/scenery.vyp: new terrain, current native save, autosave, native import."""
import os,pathlib,subprocess,time,shutil,hashlib
from PIL import Image,ImageChops
R=pathlib.Path(__file__).resolve().parents[1];D=R/'qa/generation-runtime';shutil.rmtree(D,ignore_errors=True);D.mkdir(parents=True);assets=D/'assets';assets.mkdir()
for f in (R/'assets').iterdir():
 if f.is_file() and f.name not in ['world.bin','terrain-fields.bin','scenery.vyp']:(assets/f.name).symlink_to(f)
env=dict(os.environ,XDG_DATA_HOME=str(D/'data'),XDG_CONFIG_HOME=str(D/'config'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');outputs=[]
def verify(out):assert 'WORLD_GENERATED_NATIVE=1 SEED=12345 COLS=256 ROWS=234' in out and 'TERRAIN_FIELDS_GENERATED_NATIVE=1' in out and 'TREES_GENERATED_NATIVE=1 SCENERY_PACK_READ=0' in out and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out
for case in ['absent','poisoned']:
 if case=='poisoned':
  for name in ['world.bin','terrain-fields.bin','scenery.vyp']:(assets/name).write_text('INVALID WORLD FILE: runtime must never read me')
 file=R/f'qa/native-generated-{case}.bmp';out=subprocess.check_output([str(R/'bin/voyager-native-i686'),'--assets',str(assets),'--game','--freeze','--frames','2','--capture',str(file)],cwd=R,env=env,text=True,stderr=subprocess.STDOUT);verify(out);outputs.append(out);Image.open(file).save(file.with_suffix('.png'))
a=Image.open(R/'qa/native-generated-absent.png').convert('RGB');b=Image.open(R/'qa/native-generated-poisoned.png').convert('RGB');assert ImageChops.difference(a,b).getbbox() is None
pref=D/'config/voyager-native-prototype/opening.txt';pref.parent.mkdir(parents=True,exist_ok=True);pref.write_text('mark done\nlanguage en\nmuted 1\n');data=D/'data/voyager-native-dev-0.20';data.mkdir(parents=True,exist_ok=True)
def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=8).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.15)
def wait_file(path):
 deadline=time.monotonic()+5
 while time.monotonic()<deadline:
  if path.exists():return
  time.sleep(.03)
 raise AssertionError(f'No committed file: {path}')
p=None
try:
 # Create a fresh save using this stage's real executable; no record migration requirement.
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--assets',str(assets),'--game','--freeze'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.2)
 press('F5');wait_file(data/'slot1.vyn');record=(data/'slot1.vyn').read_bytes();assert record.startswith(b'VOYAGER-NATIVE-PROTOTYPE 24\n');source=D/'fresh-native.vyn';source.write_bytes(record)
 press('ctrl+q');out=p.communicate(timeout=8)[0];assert p.returncode==0,out;verify(out);outputs.append(out);p=None
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--assets',str(assets),'--freeze'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3)
 press('Return','Down','Return') # Play -> Continue current native record
 assert (data/'slot1.vyn').read_bytes()==record
 press('F10');wait_file(data/'autosave.vyn');assert (data/'autosave.vyn').exists() and (data/'slot1.vyn').read_bytes()==record
 press('Return',*(['Down']*4),'Return','ctrl+a');xdo('type','--clearmodifiers','--delay','1',source);press('Return','Right','Return');wait_file(data/'imported-bank.vnbank');assert (data/'imported-bank.vnbank').exists()
 assert (data/'slot1.vyn').read_bytes()==record and all((assets/name).read_text().startswith('INVALID WORLD FILE') for name in ['world.bin','terrain-fields.bin','scenery.vyp'])
 press('ctrl+q');out=p.communicate(timeout=8)[0];assert p.returncode==0,out;verify(out);assert 'LOADED_NATIVE=0' in out and 'IMPORTED_NATIVE=1' in out and 'AUTOSAVE_NATIVE=1' in out,out;outputs.append(out)
except Exception:
 if p is not None:
  if p.poll() is None:p.terminate()
  text=p.communicate(timeout=10)[0];(R/'qa/generation-failure15.log').write_text(text);print(text)
 raise
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
(R/'qa/generation-runtime.log').write_text('\n'.join(outputs)+'\nPASS no world.bin/terrain-fields.bin/scenery.vyp read (absent and poison); current v7 load, auto, native import over regenerated terrain; current slot/source preserved.\n')
print('PASS SDL i686 native generation without world.bin/terrain-fields.bin/scenery.vyp (missing/poisoned), identical captures, current v7 load, auto and native import. GL errors 0.')
