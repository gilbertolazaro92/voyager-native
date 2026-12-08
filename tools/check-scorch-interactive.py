#!/usr/bin/env python3
"""Actual i686 SDL: hot/cooling plate state pause/save/load/restart, no residual damage."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/scorch-interactive43';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True)
env=dict(os.environ,XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None;logs=[]
subprocess.run(['xvfb-run','-a',str(R/'bin/scorch-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,check=True,stdout=subprocess.DEVNULL)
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
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'));marks=tuple(map(float,next(l for l in lines if l.startswith('SCORCH21 ')).split()[1:]));assert len(marks)==14;v=next(l for l in lines if l.startswith('VITAL19 ')).split();lava=next(l for l in lines if l.startswith('LAVA20 ')).split();return dict(marks=marks,hp=float(v[2]),mass=int(lava[6]))
try:
 boot();key('F5');hot=state();assert max(hot['marks'])>0 and hot['hp']<99;time.sleep(.4);key('F5');assert state()==hot;close()
 boot();key('F5');assert state()==hot;key('Escape');time.sleep(.3);key('Escape','F5');assert max(state()['marks'])>0 and state()['hp']<hot['hp'] and state()['mass']==hot['mass'];close()
 slot.write_bytes(pathlib.Path(str(slot)+'.cooling').read_bytes());boot();key('F5');cool=state();assert 0<max(cool['marks'])<2.4;key('Escape');time.sleep(.3);key('Escape','F5');mid=state();assert 0<max(mid['marks'])<max(cool['marks']) and mid['hp']==cool['hp'] and mid['mass']==cool['mass'];close()
 boot();key('F5');assert state()==mid;key('Escape');time.sleep(2.7);key('Escape','F5');assert max(state()['marks'])==0 and state()['hp']==mid['hp'];close()
 (R/'qa/scorch-interactive43.log').write_text('\n'.join(logs)+'\nSCORCH_INTERACTIVE43_PASS actual i686 SDL plate memory/pause/save/restart/cooling/no residual damage GL0\n');print('SCORCH_INTERACTIVE43_PASS actual i686 SDL plate memory/pause/save/restart/cooling/no residual damage GL0')
finally:
 if p is not None and p.poll() is None:p.kill()
