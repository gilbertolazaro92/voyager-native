#!/usr/bin/env python3
"""Real i686 SDL/X mouse capture/release, pack/cargo drags and separate-process save continuity."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/pack-pointer-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),SDL_AUDIODRIVER='dummy',MESA_GL_VERSION_OVERRIDE='1.4')
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;popup=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.12)
def geometry():return {k:int(v) for k,v in (s.split('=') for s in xdo('getwindowgeometry','--shell',wid).splitlines()) if k in ['X','Y','WIDTH','HEIGHT']}
def mouse(x,y):
 g=geometry();scale=min(g['WIDTH']//480,g['HEIGHT']//270);ox=(g['WIDTH']-480*scale)//2;oy=(g['HEIGHT']-270*scale)//2
 xdo('mousemove','--window',wid,ox+x*scale,oy+y*scale);time.sleep(.12)
def click(x,y):mouse(x,y);xdo('click','1');time.sleep(.16)
def down(x,y):mouse(x,y);xdo('mousedown','1');time.sleep(.15)
def up(x,y):mouse(x,y);xdo('mouseup','1');time.sleep(.15)
def drag(x,y,a,b):down(x,y);up(a,b)
def state():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'))
 def bank(tag,n):
  i=lines.index(tag);return [tuple(map(int,l.split())) for l in lines[i+1:i+n+1]]
 return bank('PACK5 16',16),bank('CARGO6 32',32)
def totals(s):return [sum(n for bank in s for id,n,f in bank if id==i) for i in range(18)]
def save(opened=True):
 if opened:press('i')
 press('Escape','F5');s=state();assert totals(s)==initial_totals,(s,initial_totals);press('Escape','i');return s
# Initial selected fixture state is read, never assumed from unrelated legacy fixtures.
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.3);press('F9','Escape','i')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'POINTER_BITS=32' in out and 'GL_ERRORS=0' in out,out;logs.append(out);p=None
try:
 subprocess.check_call([str(R/'bin/pack-pointer-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,stdout=subprocess.DEVNULL)
 initial=state();initial_totals=totals(initial);boot()
 # Half split to a real empty slot. Screenshot before release also captures ghost and intact origin.
 press('h');down(55,80);mouse(88,113);g=geometry();ImageGrab.grab().crop((g['X'],g['Y'],g['X']+g['WIDTH'],g['Y']+g['HEIGHT'])).save(R/'qa/native-pack-drag-live-036.png');xdo('mouseup','1');time.sleep(.15)
 expected=[list(initial[0]),list(initial[1])];id,n,f=expected[0][0];qty=(n+1)//2;expected[0][0]=(id,n-qty,f);expected[0][5]=(id,qty,f);assert save()==tuple(expected)
 # Release outside the actual SDL window: captured up cancels, nothing dropped to world.
 down(55,80);g=geometry();xdo('mousemove',max(0,g['X']-8),g['Y']+180);time.sleep(.2);xdo('mouseup','1');time.sleep(.2);assert save()==tuple(expected)
 # Return drag to source, then abort a pending gesture by changing quantity with keyboard.
 down(55,80);mouse(70,80);up(55,80);assert save()==tuple(expected)
 down(55,80);mouse(88,80);press('h');up(88,80);assert save()==tuple(expected)
 # Unlike-material whole stack exchange retains original fav per stack.
 press('1');drag(88,113,88,80);expected[0][5],expected[0][1]=expected[0][1],expected[0][5];assert save()==tuple(expected)
 # Manual transfer remains explicit: select unmarked stone and use To hold, not a cross-bank drop.
 click(88,113);click(200,169);moved=expected[0][5];expected[0][5]=(-1,0,0);empty=next(i for i,q in enumerate(expected[1]) if q[0]<0);expected[1][empty]=moved;assert save()==tuple(expected)
 # Cargo page1 uses global indices16..31, not EVA or page0 slots.
 press('Tab','Next','h');drag(55,80,88,80);id,n,f=expected[1][16];qty=(n+1)//2;expected[1][16]=(id,n-qty,f);expected[1][17]=(id,qty,f);assert save()==tuple(expected)
 press('Tab','Next');down(55,80);mouse(88,80);press('Prior');up(88,80);assert save()==tuple(expected)
 # Focus loss during a drag closes the pack and releases capture; a later up cannot commit.
 down(55,80);mouse(88,80);popup=subprocess.Popen(['xmessage','-name','pack-pointer-focus-fixture','focus test'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL);other=xdo('search','--sync','--name','pack-pointer-focus-fixture').splitlines()[0];xdo('windowfocus','--sync',other);time.sleep(.2);xdo('mouseup','1');xdo('windowfocus','--sync',wid);popup.terminate();popup.wait();popup=None;time.sleep(.2);assert save(False)==tuple(expected)
 press('i');close();boot();assert save()==tuple(expected);press('i');close()
 (R/'qa/pack-pointer-interactive36.log').write_text('\n'.join(logs)+'\nPASS i686 SDL mouse capture/outside-release/ghost/split/swap/favorites/cargo32/page-cancel/focus/explicit-send/separate-process save15. GL0.\n')
 print('PASS actual SDL i686 pack pointer: capture/outside-release/ghost/split/swap/favorites/cargo32/page/focus/send/restart GL0.')
finally:
 if popup is not None and popup.poll() is None:popup.terminate();popup.wait()
 if p is not None and p.poll() is None:p.kill();p.wait()
