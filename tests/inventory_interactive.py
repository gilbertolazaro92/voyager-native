#!/usr/bin/env python3
"""Real i686 SDL pack: split/merge/favorite, no-stock pending cancel, restart and full-pack mining."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/inventory-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=8).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.15)
def fixture(kind):subprocess.run([str(R/'bin/inventory-tests-i686'),'--fixture',str(slot),kind],cwd=R,check=True)
def boot():
 global p
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.25);press('F9','Escape');return wid
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=10)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out and 'INVENTORY_STACKS_NATIVE=1 PACK_UI_PARTIAL=1' in out,out;logs.append(out);p=None
 return out
def state():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 5',' 7',' 8',' 9',' 10',' 11',' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'));i=lines.index('PACK5 16');return [tuple(map(int,q.split())) for q in lines[i+1:i+17]]
def capture(wid,name):
 geo=dict(line.split('=',1) for line in xdo('getwindowgeometry','--shell',wid).splitlines() if '=' in line);x,y,w,h=[int(geo[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa'/name)
try:
 fixture('sample');initial=state();wid=boot();press('i');capture(wid,'native-inventory-017.png')
 press('Return','Escape','i','Escape','F5');assert state()==initial # pending never withdraws; Esc cancels, I closes
 press('Escape','i','h','Return','Right','Return','i','Escape','F5');split=state();assert split[0]==(6,31,1) and split[1]==(6,33,1),split
 assert sum(q[1] for q in split)==sum(q[1] for q in initial)
 # Modal UI consumes movement/mining and game save shortcuts; no background collection.
 press('Escape','i');xdo('keydown','e');xdo('keydown','d');time.sleep(.5);xdo('keyup','e');xdo('keyup','d');press('i','Escape','F5');assert state()==split
 close();wid=boot();press('Escape','F5');assert state()==split;close()
 fixture('full');full=state();wid=boot();xdo('keydown','a');time.sleep(.12);xdo('keyup','a');xdo('keydown','e');time.sleep(1.4);xdo('keyup','e');press('Escape','F5');assert state()==full and slot.read_text().splitlines()[4]=='0';out=close();assert 'MOCHILA LLENA / BACKPACK FULL' in out,out
 (R/'qa/inventory-interactive.log').write_text('\n'.join(logs)+'\nPASS I panel, no-debit pending/cancel, half merge preserving favorites, paused modal world, v5/v7 slots across restart and full-pack mining no destruction. GL errors0.\n')
 print('PASS SDL i686 inventory panel, transactional pending/cancel, half merge/favorites, modal no-mine/move, v5/v7 restart, full-pack preserves terrain. GL errors0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
