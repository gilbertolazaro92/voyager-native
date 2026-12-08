#!/usr/bin/env python3
"""Actual i686 SDL: nearby cargo deposit/matches, read-only pages, restart, far/full revalidation."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/cargo-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=8).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.15)
def fixture(kind):subprocess.run([str(R/'bin/cargo-tests-i686'),'--fixture',str(slot),kind],cwd=R,check=True)
def boot():
 global p
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.25);press('F9','Escape');return wid
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=10)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 return out
def state():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 7',' 8',' 9',' 10',' 11',' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'))
 def bank(tag,n):
  i=lines.index(tag);return [tuple(map(int,q.split())) for q in lines[i+1:i+n+1]]
 return bank('PACK5 16',16),bank('CARGO6 32',32)
def capture(wid,name):
 geo=dict(line.split('=',1) for line in xdo('getwindowgeometry','--shell',wid).splitlines() if '=' in line);x,y,w,h=[int(geo[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa'/name)
def save():press('i','Escape','F5')
def count(v,id):return sum(q[1] for q in v if q[0]==id)
try:
 fixture('near');initial=state();wid=boot();press('i');capture(wid,'native-cargo-deposit-018.png');press('h','f','Down','Down','Return');save();a,b=state()
 assert a[0]==(6,31,0) and a[1]==(7,50,1) and a[2]==(6,20,0) and count(b,6)==95,(a,b)
 assert b[16]==initial[1][16] and b[31]==initial[1][31]
 press('Escape','i','f','Down','Down','Right','Return');save();a,b=state()
 assert a[0]==(-1,0,0) and a[2]==(-1,0,0) and a[1]==(7,50,1) and a[3]==(2,10,0) and count(b,6)==146,(a,b)
 saved=(a,b);press('Escape','i','Tab','Next');capture(wid,'native-cargo-page2-018.png')
 # Read-only page2: pick/move, withdraw, sort and favorites all denied even via keyboard.
 press('Return','f','Return','Right','Return','Down','Return','Left','Return');save();assert state()==saved
 close();wid=boot();press('Escape','F5');assert state()==saved;close()
 for kind in ['far','full']:
  fixture(kind);original=state();wid=boot();press('i','f','Down','Down','Return','Right','Return','Tab','Return');save();assert state()==original,(kind,state(),original);close()
 (R/'qa/cargo-interactive.log').write_text('\n'.join(logs)+'\nPASS real i686 SDL half deposit, matches, protected favorites, both cargo pages (slot31), blocked withdrawal/rearrange, v7 restart, far/full no loss. GL_ERRORS=0.\n')
 print('PASS SDL i686 cargo: half deposit, snapshot matches, read-only pages, blocked cabin actions, restart, far/full conserve stock. GL errors0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
