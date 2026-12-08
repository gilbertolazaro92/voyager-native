#!/usr/bin/env python3
"""Real i686 SDL process, keyboard/mouse, thermal lock, pause, release fences, restart."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/combat-interactive44';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True)
env=dict(os.environ,XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None;logs=[];wid=None
subprocess.run(['xvfb-run','-a',str(R/'bin/combat-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,check=True,stdout=subprocess.DEVNULL)
fixture=slot.read_bytes()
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
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'));c=next(l for l in lines if l.startswith('COMBAT22 ')).split();probe=next(l for l in lines if l.startswith('PROBE22 '));return dict(mode=int(c[2]),heat=float(c[3]),lock=float(c[4]),delay=float(c[5]),shield=float(c[6]),shDelay=float(c[7]),probe=probe)
try:
 boot();key('F5');before=state();assert before['mode']==1 and before['heat']==2.5 and before['shield']==72;time.sleep(.4);key('F5');assert state()==before;key('v','F5');assert state()==before;close()
 boot();key('F5');assert state()==before
 # Aim away from probe, so firing cannot alter its saved hull; shots still collide with real terrain.
 xdo('mousemove','--window',wid,900,90);key('Escape');time.sleep(.2);xdo('keydown','x');time.sleep(1.7);key('Escape');xdo('keyup','x');key('F5');locked=state();assert locked['mode']==1 and locked['heat']==8 and locked['lock']>0,locked
 time.sleep(.4);key('F5');assert state()==locked;close()
 boot();key('F5');assert state()==locked
 # Held fire across modal must not restart firing after the lock expires.
 xdo('keydown','x');key('Escape');time.sleep(2.8);key('Escape');key('F5');after=state();assert after['heat']==0 and after['lock']==0,after;xdo('keyup','x')
 # Mouse mode button is consumed by UI, never a shot; V also switches it back.
 key('Escape');time.sleep(.1);xdo('mousemove','--window',wid,50,170);xdo('click',1);time.sleep(.15);key('Escape','F5');assert state()['mode']==0
 key('Escape');time.sleep(.1);key('v');time.sleep(.1);key('Escape','F5');assert state()['mode']==1;close()
 (R/'qa/combat-interactive44.log').write_text('\n'.join(logs)+'\nCOMBAT_INTERACTIVE44_PASS real i686 SDL keyboard/mouse thermal8/lock/pause/release-fence/3processes/no mining GL0\n');print('COMBAT_INTERACTIVE44_PASS real i686 SDL keyboard/mouse thermal8/lock/pause/release-fence/3processes/no mining GL0')
finally:
 if p is not None and p.poll() is None:p.kill()
