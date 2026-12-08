#!/usr/bin/env python3
"""Actual i686 SDL: mid-loss/mid-sync persistence, full refusal, key panel, pickup/restart. QA slots only."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/recovery-interactive41';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True)
env=dict(os.environ,XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None;logs=[]
subprocess.run(['xvfb-run','-a',str(R/'bin/recovery-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,check=True,stdout=subprocess.DEVNULL)
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=15).strip()
def key(*ks):
 for k in ks:xdo('key',k);time.sleep(.15)
def boot():
 global p
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.3);key('F9')
def click(x,y):
 geometry=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',xdo('getwindowfocus')).splitlines() if '=' in l)
 xdo('mousemove','--window',xdo('getwindowfocus'),int(x*int(geometry['WIDTH'])/480),int(y*int(geometry['HEIGHT'])/270));xdo('click','1');time.sleep(.2)
def close():
 global p
 key('ctrl+q');out=p.communicate(timeout=20)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None

def state():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'));r=next(i for i,l in enumerate(lines) if l.startswith('RETURN19 '));head=lines[r].split();v=lines[r+1].split();pack=lines.index('PACK5 16');cargo=lines.index('CARGO6 32')
 return dict(phase=int(head[5]),timer=float(head[6]),selected=int(head[3]),rows=int(head[4]),health=float(v[2]),grace=float(v[3]),ledger=lines[r:],bag=lines[pack+1:pack+17],hold=lines[cargo+1:cargo+33])
try:
 boot();key('F5');before=state();assert before['phase']==1 and before['health']==0 and before['rows']==1;time.sleep(.5);key('F5');after=state();assert (after['timer'],after['bag'],after['hold'])==(before['timer'],before['bag'],before['hold']);close()
 boot();key('F5');assert state()['phase']==1;key('Escape');time.sleep(2.5);key('Escape','F5');done=state();assert done['phase']==0 and done['health']==100 and done['rows']==1 and done['hold']==before['hold'];close()
 slot.write_bytes(pathlib.Path(str(slot)+'.sync').read_bytes());boot();key('F5');assert state()['phase']==2;key('Escape');time.sleep(1);key('Escape','F5');assert state()['phase']==0;close()
 slot.write_bytes(pathlib.Path(str(slot)+'.full').read_bytes());boot();key('Escape','c','F5');full=state();assert full['rows']==1 and all(l.startswith('17 64 ') for l in full['bag']);key('Return','F5');assert state()['bag']==full['bag'] and state()['rows']==1;close()
 slot.write_bytes(pathlib.Path(str(slot)+'.case').read_bytes());boot();key('Escape','i');click(340,14);key('Down','Return','F5');assert state()['selected']==0 and state()['rows']==1
 key('Up','Return','F5');assert state()['selected']>0;key('Escape','Escape');key('c','Escape','F5');taken=state();assert taken['rows']==0 and taken['selected']==0 and taken['bag'][3]=='7 61 1' and taken['bag'][12]=='6 12 0' and taken['hold']==before['hold'];close()
 boot();key('F5');assert state()['rows']==0 and state()['bag']==taken['bag'];close()
 (R/'qa/recovery-interactive41.log').write_text('\n'.join(logs)+'\nRECOVERY_INTERACTIVE41_PASS actual i686 SDL lost/sync/pause/keys/refusal/whole-pickup/restart GL0\n');print('RECOVERY_INTERACTIVE41_PASS actual i686 SDL lost/sync/pause/keys/refusal/whole-pickup/restart GL0')
finally:
 if p is not None and p.poll() is None:p.kill()
