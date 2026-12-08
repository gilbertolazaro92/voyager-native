#!/usr/bin/env python3
"""Real SDL i686 tool key path, pause/load/reset and mining persistence, no migration promise."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/drill-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None;logs=[];slot=Q/'data/voyager-native-dev-0.20/slot1.vyn'
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=8).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.15)
def boot(*args):
 global p
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game',*args],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3)
 return wid
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=10)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out and 'DRILL_TILE_NATIVE=1 TOOL_PROCEDURAL_NATIVE=1 INVENTORY_STACKS_NATIVE=1 PACK_UI_PARTIAL=1' in out,out;logs.append(out);p=None
def state():
 lines=slot.read_text().splitlines();n=int(lines[4]);return lines[3],lines[4:5+n]
try:
 wid=boot();xdo('keydown','a');time.sleep(.12);xdo('keyup','a');xdo('keydown','e');time.sleep(.35)
 # Real active tool scene, not an invented render.
 geo=dict(line.split('=',1) for line in xdo('getwindowgeometry','--shell',wid).splitlines() if '=' in line)
 x,y,w,h=[int(geo[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-drill-017.png')
 time.sleep(.85);xdo('keyup','e');press('Escape','F5');initial=state();assert int(initial[1][0])>=1,initial
 # Pausing must never mine in the background, even with the action key held.
 xdo('keydown','e');time.sleep(.7);press('F5');assert state()==initial;xdo('keyup','e')
 press('Escape');time.sleep(.2);xdo('keydown','e');time.sleep(.65);xdo('keyup','e');press('Escape','F9','F5');assert state()==initial
 close();boot('--start-paused');press('F9','F5');assert state()==initial;close()
 (R/'qa/drill-interactive.log').write_text('\n'.join(logs)+'\nPASS E mining, paused no-mine, load cancels run and process restart preserves terrain and five provisional counters.\n')
 print('PASS real SDL i686 drill: E mining, active capture, paused no-mine, F9 and restart terrain/counter restoration; GL errors0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
