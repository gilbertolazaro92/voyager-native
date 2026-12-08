#!/usr/bin/env python3
"""Actual i686 SDL planting, growing, seed accounting and process continuation."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/cultivation-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.12)
def read():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 10',' 11',' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'))
 i=lines.index('PACK5 16');bag=[tuple(map(int,l.split())) for l in lines[i+1:i+17]]
 i=next(i for i,l in enumerate(lines) if l.startswith('PLANTED10 '));n=int(lines[i].split()[1]);trees=[l.split() for l in lines[i+1:i+n+1]]
 return bag,trees

def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.25);press('F9')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None

def capture():
 d=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(d[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-cultivation-030.png')
try:
 subprocess.check_call([str(R/'bin/cultivation-tests-i686'),'--fixture',str(slot)],cwd=R,stdout=subprocess.DEVNULL)
 boot();press('Escape','i','Right','Right','Right','f','Right','Return');capture()
 # Close inventory and immediately pause; save shows exactly one favored seed used.
 press('i','Escape','F5');bag,trees=read();assert bag[3]==(11,2,1) and len(trees)==1 and int(trees[0][2])==0,(bag,trees)
 snap=read();time.sleep(.5);press('F5');assert read()==snap,'paused growth advanced'
 close();boot();press('F5');assert read()==snap,'process restart changed exact growth/seed state'
 # Live growth uses game time only, no wall clock catch-up on restart.
 press('Escape');time.sleep(14.6);press('Escape','F5');young=read();assert len(young[1])==1 and int(young[1][0][2])==1,young
 close();boot();press('F5');assert read()==young,'young continuation changed at restart'
 press('Escape');time.sleep(34.6);press('Escape','F5');adult=read();assert int(adult[1][0][2])==2 and float(adult[1][0][3])==0 and adult[0]==bag,adult
 close();boot();press('F5');assert read()==adult,'adult continuation changed at restart'
 # Same-column planting is denied, from both keyboard and enabled pointer button.
 press('Escape','i','Right','Right','Right','f','Right','Return');xdo('mousemove','--window',wid,746,258);xdo('click','1');time.sleep(.2);press('i','Escape','F5');assert read()==adult,'occupied column consumed another seed'
 close()
 (R/'qa/cultivation-interactive27.log').write_text('\n'.join(logs)+'\nPASS actual i686 SDL selected-slot favorite planting; inventory/pause freeze; sprout14s/young34s/adult; exact stage timers and seed counts through three process restarts; occupied site no seed loss. GL0.\n')
 print('PASS real SDL i686 cultivation: keyboard/pointer seed action, three stages in live game time, pause, exact process continuation, no duplicate planting GL_ERRORS=0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
