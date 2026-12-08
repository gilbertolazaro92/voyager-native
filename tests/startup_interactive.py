#!/usr/bin/env python3
"""Real SDL i686 startup lifecycle, isolated preferences/saves. Run under Xvfb."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/startup-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy')
outputs=[];p=None
pref=Q/'config/voyager-native-prototype/opening.txt';data=Q/'data/voyager-native-dev-0.20'
def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=8).strip()
def boot():
 global p
 p=subprocess.Popen([str(R/'bin/voyager-native-i686')],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.3);return wid
def close():
 global p
 xdo('key','ctrl+q');out=p.communicate(timeout=8)[0];assert p.returncode==0,out;assert 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out;outputs.append(out);p=None;return out
def press(*keys):xdo('key',*keys);time.sleep(.15)
try:
 boot();press('Right','Return');time.sleep(.2);out=close();assert 'FRONTEND=choose' in out and 'FRONTEND=film' in out and 'GAME_INITIALIZED' not in out,out;assert 'mark pending:en' in pref.read_text();assert not list(data.glob('*.vyn'))
 boot();press('Return');time.sleep(.2);xdo('keydown','Escape');time.sleep(.35);xdo('keyup','Escape');time.sleep(.15);out=close();assert 'FRONTEND=ready' in out and 'FRONTEND=title' not in out;assert 'mark pending:en' in pref.read_text()
 boot();press('Return');xdo('keydown','Escape');time.sleep(1.2);xdo('keyup','Escape');time.sleep(.15);out=close();assert 'FRONTEND=title' in out,out;assert 'mark done' in pref.read_text();assert not list(data.glob('*.vyn'))
 boot();press('Up','Return');press('Down','Return');time.sleep(.2);out=close();assert 'FRONTEND=credits' in out and 'FRONTEND=film' in out and 'GAME_INITIALIZED' not in out,out;assert 'mark done' in pref.read_text();assert not list(data.glob('*.vyn'))
 boot();press('Return','Return');time.sleep(.2);press('F5','Return');assert (data/'slot1.vyn').exists();press('F10');out=close();assert 'FRONTEND=game' in out and 'AUTOSAVE_NATIVE=1' in out and 'FRONTEND=title' in out,out;assert (data/'autosave.vyn').exists()
 boot();press('Return','Down','Return');time.sleep(.2);out=close();assert 'FRONTEND=game' in out and 'AUTOSAVE_NATIVE=1' in out,out
 (R/'qa/startup-interactive.log').write_text('\n'.join(outputs)+'\nPASS first opening, interrupt/resume, cancelled skip, held skip, replay, no intro saves, new game, manual save, menu/exit autosave, continue.\n')
 print('PASS native i686 first opening, pending resume, hold/cancel skip, replay, no intro saves, new game, save/continue/autosave. GL errors 0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
