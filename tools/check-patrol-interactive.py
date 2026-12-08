#!/usr/bin/env python3
"""Actual i686 SDL processes: patrol pause/continuation, live warning and keyboard fire."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/patrol-interactive45';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True)
env=dict(os.environ,XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None;logs=[]
subprocess.run(['xvfb-run','-a',str(R/'bin/patrol-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,check=True,stdout=subprocess.DEVNULL)
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=15).strip()
def key(*ks):
 for k in ks:xdo('key',k);time.sleep(.15)
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.3);key('F9')
def close():
 global p
 key('ctrl+q');out=p.communicate(timeout=20)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out and 'MINED=0' in out,out;logs.append(out);p=None

def state():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'));i=next(i for i,l in enumerate(lines)if l.startswith('PATROL23 '));end=next(i for i,l in enumerate(lines)if l.startswith('META2 '));return lines[i:end]
try:
 boot();key('F5');before=state();time.sleep(.35);key('F5');assert before==state(),'pause moved patrol';close()
 boot();key('F5');assert before==state(),'restart lost patrol state';key('Escape');time.sleep(.35);key('Escape','F5');after=state();assert after!=before,'live patrol did not advance';time.sleep(.3);key('F5');assert after==state();close()
 boot();key('F5');assert after==state();xdo('mousemove','--window',wid,900,90);key('Escape');time.sleep(.15);xdo('keydown','x');time.sleep(.6);key('Escape');xdo('keyup','x');key('F5');lines=slot.read_text().splitlines();c=next(l for l in lines if l.startswith('COMBAT22 ')).split();assert int(c[2])==1 and float(c[3])>0;last=state();close()
 boot();key('F5');assert last==state();close()
 (R/'qa/patrol-interactive45.log').write_text('\n'.join(logs)+'\nPATROL_INTERACTIVE45_PASS real SDL i686 4processes pause/live patrol/warning/restart/keyboard fire/no mining GL0\n');print('PATROL_INTERACTIVE45_PASS real SDL i686 4processes pause/live patrol/warning/restart/keyboard fire/no mining GL0')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
