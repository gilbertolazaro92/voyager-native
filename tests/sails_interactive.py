#!/usr/bin/env python3
"""Actual SDL i686: two physical birds, moving flight, pause, v14 process restart and zoom."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/sails-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.13)
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3);press('F9')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 return dict(v.split('=') for v in next(l for l in out.splitlines() if l.startswith('SAILS_FINAL ')).split()[1:])
def birds():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'));start=next(i for i,l in enumerate(lines) if l.startswith('SAILS14 '));end=next(i for i,l in enumerate(lines) if l.startswith('META2 '));block=lines[start:end];assert block[0]=='SAILS14 1 1';return block
try:
 subprocess.check_call(['xvfb-run','-a',str(R/'bin/sails-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,stdout=subprocess.DEVNULL)
 initial=birds();boot();press('Escape');time.sleep(.7)
 geo=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(geo[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-sails-interactive-032.png')
 press('Escape','F5');saved=birds();assert saved!=initial,'physical bird route did not advance'
 time.sleep(.4);press('F5');assert birds()==saved,'paused bird state drifted'
 final=close();assert final['enabled']=='1' and final['birds']=='2' and int(final['draws'])>0,final
 boot();press('F5');assert birds()==saved,'v14 bird continuation changed between separate processes';close()
 boot();press('Escape');xdo('keydown','d');time.sleep(.9);xdo('keyup','d');time.sleep(.2);press('Escape','F5');moved=birds();assert moved!=saved and float(moved[2].split()[6])>float(saved[2].split()[6]),'route clock/position did not continue after reload'
 final=close();assert final['birds']=='2',final
 (R/'qa/sails-interactive32.log').write_text('\n'.join(logs)+'\nPASS actual SDL i686 physical birds draw/motion, pause stable, v14 separate-process exact continuation, movement resumes without population duplication GL0.\n')
 print('PASS actual SDL i686 sails: physical draw/flight, pause, v14 process restart and continuous clocks GL0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
