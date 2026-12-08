#!/usr/bin/env python3
"""Real i686 SDL seated cargo: mouse/keyboard, both pages, protected stacks and restart/exit."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/cabin-cargo-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy')
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.1)
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.25);press('F9','Escape')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out and 'CARGO_WITHDRAW_NATIVE=1' in out,out;logs.append(out);p=None
 return out
def state():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 8',' 9',' 10',' 11',' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'))
 def bank(tag,n):
  i=lines.index(tag);return [tuple(map(int,l.split())) for l in lines[i+1:i+n+1]]
 return bank('PACK5 16',16),bank('CARGO6 32',32)
def count(v,id):return sum(s[1] for s in v if s[0]==id)
def totals(s):return [count(s[0],i)+count(s[1],i) for i in range(18)]
def checkpoint():
 press('i','Escape','F5');s=state();assert totals(s)==initial_totals;press('Escape');return s
def hold2slot31():press('i','Tab','Next','Down','Down','Down','Right','Right','Right')
def geometry():return dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines())
def click(x,y):
 d=geometry();w,h=int(d['WIDTH']),int(d['HEIGHT']);scale=min(w//480,h//270);ox=(w-480*scale)//2;oy=(h-270*scale)//2
 xdo('mousemove','--window',wid,ox+x*scale,oy+y*scale);xdo('click','1');time.sleep(.16)
def capture():
 d=geometry();x,y,w,h=[int(d[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-cabin-cargo-030.png')
try:
 subprocess.run([str(R/'bin/pack-cargo-tests-i686'),'--fixture',str(slot)],cwd=R,check=True)
 initial=state();initial_totals=totals(initial);boot()
 # Half withdrawal by a real pointer button; protected EVA slot0 must not absorb it.
 press('i','Tab','h');click(372,129);a,b=checkpoint()
 assert count(a,7)==66 and b[0]==(7,5,0) and a[0]==initial[0][0],(a,b)
 # Carry a half-stack placement across the page boundary, then commit to an empty slot.
 press('i','Tab','Return','h','Next','Right');capture();press('Return');a,b=checkpoint()
 assert b[0]==(7,2,0) and b[17]==(7,3,0),(a,b)
 # Favorite withdrawal is rejected through keyboard, not just the disabled mouse button.
 before=(a,b);hold2slot31();press('f','Right','Return');assert checkpoint()==before
 # Explicit unmark, exact one withdrawal, then mark remainder and sort both pages.
 hold2slot31();press('f','Down','Return','Left','3','Return');a,b=checkpoint()
 assert count(a,10)==1 and b[31]==(10,12,0),(a,b)
 hold2slot31();press('f','Down','Return','Right','Return');a,b=checkpoint()
 assert b[31]==(10,12,1) and totals((a,b))==initial_totals
 saved=(a,b);close();boot();press('Escape','F5');assert state()==saved
 assert 'ACCESS8 ready ' in slot.read_text()
 press('Escape','c');time.sleep(3.4);press('Escape','F5');assert state()==saved and 'ACCESS8 outside ' in slot.read_text()
 # On foot the hold becomes read-only again, even via keyboard action shortcuts.
 press('Escape','i','Tab','f','Right','Return');assert checkpoint()==saved
 # Closing with X while holding mine must not leak the pointer/key to the world.
 before_edits=slot.read_text().splitlines()[4]
 press('i');d=geometry();scale=min(int(d['WIDTH'])//480,int(d['HEIGHT'])//270)
 xdo('mousemove','--window',wid,427*scale,36*scale);xdo('mousedown','1');xdo('keydown','e');time.sleep(.25);xdo('mouseup','1');xdo('keyup','e');press('Escape','F5')
 assert slot.read_text().splitlines()[4]==before_edits and state()==saved
 out=close()
 (R/'qa/cabin-cargo-interactive27.log').write_text('\n'.join(logs)+'\nPASS seated mouse half-withdraw, protected destination, cross-page half move, favorite deny/unmark/one/remark/sort, per-material conservation, ready restart, exit and surface withdrawal denial. GL0.\n')
 print('PASS real SDL i686 seated cargo: pointer/keyboard, cross-page placement, favorites, quantities, sort, restart and exit; conservation all18 materials; GL_ERRORS=0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
