#!/usr/bin/env python3
"""Actual i686 SDL keyboard swim, pause, save/load and process restart. Isolated QA slot."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/water-interactive39';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True)
env=dict(os.environ,XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None;logs=[]
subprocess.run(['xvfb-run','-a',str(R/'bin/water-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,check=True,stdout=subprocess.DEVNULL)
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
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'));water=next(i for i,v in enumerate(lines) if v.startswith('WATER17 '));swim=next(i for i,v in enumerate(lines) if v.startswith('SWIM17 '));return dict(y=float(lines[2].split()[1]),fuel=float(lines[2].split()[2]),motion=next(v for v in lines if v.startswith('EVA4 ')),water=lines[water:swim],swim=lines[swim])
try:
 boot();key('F5');before=state();key('Escape');xdo('keydown','w');time.sleep(.7);xdo('keyup','w');key('Escape','F5');after=state();assert after['y']<before['y']-2 and after['fuel']==before['fuel'],(before,after);assert after['water']==before['water'];assert after['swim']!='SWIM17 0 0 0'
 frozen=slot.read_bytes();key('F5');assert state()==after;close();boot();key('F5');restored=state();assert restored==after,(restored,after);close()
 (R/'qa/water-interactive39.log').write_text('\n'.join(logs)+'\nPASS actual i686 SDL keyboard W swims without jet fuel; pause freezes volume+swim; exact process restart.\n')
 print('WATER_INTERACTIVE39_PASS actual i686 SDL keyboard nado/pausa/guardado/reinicio GL0')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
