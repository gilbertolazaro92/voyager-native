#!/usr/bin/env python3
"""Actual i686 SDL ice support/impact, paused save and process restart. QA slots only."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/frost-interactive40';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True)
env=dict(os.environ,XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None;logs=[]
subprocess.run(['xvfb-run','-a',str(R/'bin/frost-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,check=True,stdout=subprocess.DEVNULL)
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=15).strip()
def key(*ks):
 for k in ks:xdo('key',k);time.sleep(.15)
def boot():
 global p
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.3);key('F9')
def close():
 global p
 key('ctrl+q');out=p.communicate(timeout=20)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None

def state():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'));start=next(i for i,v in enumerate(lines) if v.startswith('FROST18 '));end=next(i for i,v in enumerate(lines) if v.startswith('META2 '));water=next(v for v in lines if v.startswith('WATER17 ')).split();return dict(y=float(lines[2].split()[1]),fuel=float(lines[2].split()[2]),ice=lines[start:end],lids=int(lines[start].split()[2]),mass=int(water[6]))
try:
 boot();key('F5');before=state();key('Escape');time.sleep(.65);key('Escape','F5');after=state();assert abs(after['y']-before['y'])<.021 and after['lids']==before['lids'] and after['mass']==before['mass'],(before,after)
 key('F5');assert state()==after;close();boot();key('F5');assert state()==after;close()
 slot.write_bytes(pathlib.Path(str(slot)+'.fall').read_bytes());boot();key('F5');before=state();key('Escape');time.sleep(1.55);key('Escape','F5');after=state();assert after['y']>before['y']+80 and after['lids']<before['lids'] and after['mass']==before['mass'],(before,after);assert after['fuel']==before['fuel']
 close();boot();key('F5');assert state()==after;close()
 (R/'qa/frost-interactive40.log').write_text('\n'.join(logs)+'\nFROST_INTERACTIVE40_PASS real i686 SDL support/impact/fracture/mass/pause/save/restart GL0\n')
 print('FROST_INTERACTIVE40_PASS real i686 SDL support/impact/fracture/mass/pause/save/restart GL0')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
