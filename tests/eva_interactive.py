#!/usr/bin/env python3
"""Real SDL/i686: jet/pose/velocity state saved and restored while paused, including restart."""
import os,pathlib,subprocess,time,shutil,json
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/eva-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None;logs=[];slot=Q/'data/voyager-native-dev-0.20/slot1.vyn'
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=8).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.15)
def boot(*args):
 global p
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game',*args],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.25)
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=10)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out and 'EVA_PROCEDURAL_NATIVE=1 EVA_ATLAS_POSES=0' in out,out;logs.append(out);p=None
try:
 boot();xdo('keydown','w');time.sleep(.65);press('Escape');xdo('keyup','w');press('F5');saved=slot.read_text().splitlines();motion=next(s for s in saved if s.startswith('EVA4 '));values=motion.split();assert saved[0].endswith((' 7',' 8',' 9',' 10',' 11',' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24')) and abs(float(values[2]))>1 and float(values[5])>0 and float(values[8])>0,motion
 assert 0<float(saved[2].split()[2])<100
 press('Escape');time.sleep(.5);press('Escape','F9','F5');restored=slot.read_text().splitlines();assert next(s for s in restored if s.startswith('EVA4 '))==motion and restored[2]==saved[2]
 close();boot('--start-paused');press('F9','F5');restored=slot.read_text().splitlines();assert next(s for s in restored if s.startswith('EVA4 '))==motion and restored[2]==saved[2];close()
 (R/'qa/eva-interactive.log').write_text('\n'.join(logs)+'\nPASS jet flight save/load, velocity/fuel/animation/latch/ground exact at paused restore and process restart; real SDLi686.\n')
 print('PASS real SDL i686 EVA procedural runtime, jet flight and exact paused v8/EVA4 kinematic restoration across process restart. GL errors0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
