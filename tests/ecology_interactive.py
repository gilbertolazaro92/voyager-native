#!/usr/bin/env python3
"""Real i686 SDL vegetation pointer harvest, support mining, cuts/stock restart and full bag."""
import os,pathlib,subprocess,time,shutil,math
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/ecology-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.12)
def state():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 9',' 10',' 11',' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'))
 def bank(tag,n):
  i=lines.index(tag);return [tuple(map(int,q.split())) for q in lines[i+1:i+n+1]]
 return bank('PACK5 16',16),next(q for q in lines if q.startswith('TREECUT9 ')),next(q for q in lines if q.startswith('PLANTCUT9 ')),next(q for q in lines if q.startswith('FLORA9 '))
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.25);press('F9')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 return out
def point(wx,wy):
 lines=slot.read_text().splitlines();meta=next(l for l in lines if l.startswith('META2 ')).split();cx,cy=float(meta[4]),float(meta[5]);width=int(lines[1].split()[1])*16
 sx=(wx-cx)%width;sy=wy-cy
 xdo('mousemove','--window',wid,round(sx*2),round(sy*2))
def capture():
 d=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(d[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-ecology-030.png')
def count(v,id):return sum(s[1] for s in v if s[0]==id)
try:
 for kind in ['tree','plant','support','full']:
  text=subprocess.check_output([str(R/'bin/ecology-tests-i686'),'--fixture',str(slot),kind],cwd=R,text=True);wx,wy,index,tree=map(float,text.split());before=state()
  boot();point(wx,wy);press('Escape');xdo('mousedown','1');time.sleep(.65 if kind=='support' else .5);xdo('mouseup','1');press('Escape','F5');after=state()
  assert (after[1]!=before[1]) if tree else (after[2]!=before[2]),(kind,before,after)
  if kind=='full':assert after[0]==before[0]
  elif kind=='plant':assert count(after[0],9)+count(after[0],10)==1,after
  else:assert count(after[0],8)>0,(kind,after)
  if kind=='tree':capture()
  close();boot();press('F5');assert state()==after,(kind,state(),after);close()
 (R/'qa/ecology-interactive27.log').write_text('\n'.join(logs)+'\nPASS actual i686 SDL tree/plant/support/full-bag pointer harvesting and persisted cut indices, inventory and loot RNG across four process restarts. GL0.\n')
 print('PASS real SDL i686 vegetation: tree/plant/support/full-bag pointer, cuts+stock+RNG process restarts, GL_ERRORS=0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
