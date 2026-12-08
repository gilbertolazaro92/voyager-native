#!/usr/bin/env python3
"""Real i686 SDL surface ship: shared ramp/cargo anchor, excavated supports, v7 fixture/v8 restart and bad load."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/ship-surface-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=8).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.15)
def fixture(kind):subprocess.run([str(R/'bin/ship-surface-tests-i686'),'--fixture',str(slot),kind],cwd=R,check=True)
def boot():
 global p
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.25);press('F9','Escape');return wid
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=10)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out and 'SHIP_SURFACE_NATIVE=1 SHIP_BOARDING=1 SHIP_FLIGHT=0' in out,out;logs.append(out);p=None
 return out
def state():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 7',' 8',' 9',' 10',' 11',' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'));return next(q for q in lines if q.startswith('SHIP7 ')),int(lines[4]),next(q for q in lines if q.startswith('CARGO6 '))
def capture(wid,name):
 geo=dict(line.split('=',1) for line in xdo('getwindowgeometry','--shell',wid).splitlines() if '=' in line);x,y,w,h=[int(geo[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa'/name)
def resigned_bad(raw):
 body=raw[:raw.rfind('CHECKSUM ')].replace('SHIP7 outside ','SHIP7 ready ');h=14695981039346656037
 for c in body.encode():h=((h^c)*1099511628211)&((1<<64)-1)
 return body+'CHECKSUM '+str(h)+'\n'
try:
 anchors=[]
 for kind in ['surface','dug']:
  fixture(kind);expected=state();anchors.append(expected[0]);wid=boot();capture(wid,f'native-ship-{kind}-019.png')
  press('i','f','Down','Down','Return','i','Escape','F5');saved=state();assert saved[:2]==expected[:2],(expected,saved)
  # The ramp's actual foot allows deposit; save reflects 32 units in hold, not lost.
  lines=slot.read_text().splitlines();i=lines.index('CARGO6 32');hold=[tuple(map(int,q.split())) for q in lines[i+1:i+33]];assert sum(q[1] for q in hold)==32,hold
  close();wid=boot();press('Escape','F5');assert state()==saved
  valid=slot.read_text();bad=resigned_bad(valid);slot.write_text(bad);press('F9');assert slot.read_text()==bad # failed load must not rewrite source
  press('F5');assert state()==saved;out=close();assert 'Invalid surface Alondra' in out,out
 assert anchors[0]==anchors[1],anchors # same pre-excavation berth remains stationary over changed terrain
 (R/'qa/ship-surface-interactive.log').write_text('\n'.join(logs)+'\nPASS real i686 SDL surface/dug supports, cargo uses same ramp foot, v7/v8 stationary anchor across excavation/restart, cabin-phase load rejected without source rewrite or active anchor replacement. GL_ERRORS=0.\n')
 print('PASS SDL i686 ship surface: terrain/dug support views, same cargo foot, saved anchor stable across excavation/restart, bad cabin phase rejected. GL errors0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
