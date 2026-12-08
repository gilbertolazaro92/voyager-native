#!/usr/bin/env python3
"""Real SDL/i686: seed preference, new planet, cross-planet restore and failed load isolation."""
import os,pathlib,subprocess,time,shutil,json
from PIL import Image
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/planet-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy')
pref=Q/'config/voyager-native-prototype/opening.txt';pref.parent.mkdir(parents=True);pref.write_text('mark done\nlanguage en\nmuted 1\n');cfg=pref.with_name('settings.txt');data=Q/'data/voyager-native-dev-0.20';p=None

def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=8).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.2)
def slot(i):return data/f'slot{i}.vyn'
def seed(i):return int(slot(i).read_text().splitlines()[1].split()[0])
def config():return dict(line.split() for line in cfg.read_text().splitlines()) if cfg.exists() else {}
try:
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--freeze'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3)
 press('Return','Return','F5','Return');assert seed(1)==12345 and slot(1).read_text().splitlines()[0].endswith((' 7',' 8',' 9',' 10',' 11',' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'));original=slot(1).read_bytes()
 press('F10','Down','Return','Return','Escape');assert config().get('planetSeed','12345')=='12345' # draft cancelled
 press('Return','Return','Down','Return');chosen=int(config()['planetSeed']);assert 0<=chosen<=999999999
 press('Up','Return','Return','F5','Down','Return');assert seed(2)==chosen and slot(1).read_bytes()==original
 press('F9','Return','F5','Down','Down','Return');assert seed(3)==12345 # restore A while planet B was active
 assert slot(3).read_text().split('PLANET3 ')[1].splitlines()[0]==slot(1).read_text().split('PLANET3 ')[1].splitlines()[0]
 # A malformed load must not replace the active world or modify source files.
 slot(2).write_text('VOYAGER-NATIVE-PROTOTYPE 99\n');invalid=slot(2).read_bytes()
 press('F9','Down','Return','Escape','Escape','F5','Down','Down','Return','Right','Return');assert seed(3)==12345 and slot(2).read_bytes()==invalid
 press('F10','Down','Return','Down','Down','Return','Up','Return');assert config()['planetSeed']=='12345' # default + apply
 press('Return'); # show selector for screenshot, no data mutation
 # Capture via xwd-free built-in QA process below after clean exit.
 press('ctrl+q');out=p.communicate(timeout=10)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out
 assert f'WORLD_GENERATED_NATIVE=1 SEED={chosen}' in out and out.count('WORLD_GENERATED_NATIVE=1 SEED=12345')>=2,out
 assert 'LOADED_NATIVE=0' in out and 'PLANET_SEED_SELECTED=12345' in out,out
 (R/'qa/planet-interactive.log').write_text(out+'\nPASS seed draft cancel/apply/default, new planet, manual v7 cross-planet restore and invalid load isolation.\n')
 subprocess.run([str(R/'bin/voyager-native-i686'),'--start-page','seed','--frames','2','--capture',str(Q/'seed.bmp')],cwd=R,env=env,check=True,stdout=subprocess.DEVNULL)
 Image.open(Q/'seed.bmp').save(R/'qa/native-planet-017.png')
 (R/'qa/planet-interactive.json').write_text(json.dumps({'architecture':32,'requested_GL':'1.4','seed_A':12345,'seed_B':chosen,'checks':['draft cancel','apply','default','new game uses preference','cross-planet restore','invalid load preserves active planet and sources'],'physical_Atom_test':False},indent=2)+'\n')
 print('PASS real SDL i686 planet identity, seed selector, cross-planet v7 restore, invalid-load isolation. GL errors 0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
