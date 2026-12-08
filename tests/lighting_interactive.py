#!/usr/bin/env python3
"""Actual SDL/i686 helmet keyboard/pointer, quiet load, paused controls and no accidental mining."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/lighting-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.12)
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--night','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3);press('F9')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 line=next(l for l in out.splitlines() if l.startswith('LIGHTING_FINAL '));return dict(v.split('=') for v in line.split()[1:])
try:
 subprocess.check_call([str(R/'bin/ship-surface-tests-i686'),'--fixture',str(slot),'surface'],cwd=R)
 boot();press('t');press('Escape','t');time.sleep(.5);press('Escape','t','F5');assert slot.read_text().startswith('VOYAGER-NATIVE-PROTOTYPE 24\n');saved=slot.read_text();assert saved.splitlines()[4]=='0'
 final=close();assert final['lamp']=='1' and final['rig']=='1' and final['uploads']=='3',final
 boot();press('Escape');xdo('mousemove','--window',wid,310,126);xdo('click','1');time.sleep(.4);press('Escape','F5');assert slot.read_text().splitlines()[4]=='0','lamp pointer click mined terrain';final=close();assert final['lamp']=='1',final
 boot();press('Escape');time.sleep(.3)
 d=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(d[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-lighting-off-030.png')
 press('t');time.sleep(.2);ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-lighting-030.png')
 press('n','t');time.sleep(.5); # Daylight must not toggle retained switch.
 final=close();assert final['lamp']=='1' and final['rig']=='0',final
 (R/'qa/lighting-interactive30.log').write_text('\n'.join(logs)+'\nPASS real SDL i686: night helmet T/pointer; controls block in help/pause/daylight; no pointer mining; night load rig deployed and helmet resets off; small3textures GL0.\n')
 print('PASS actual SDL i686 lighting: T/pointer, modal/daylight guards, no pointer mining, quiet load/reset, fixed3 textures GL0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
