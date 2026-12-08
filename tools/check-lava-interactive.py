#!/usr/bin/env python3
"""Actual i686 SDL; saved natural lava, pause, contact continuation, fatal recovery, dry restart."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/lava-interactive42';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True)
env=dict(os.environ,XDG_DATA_HOME=str(Q/'data'),XDG_CONFIG_HOME=str(Q/'config'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');p=None;logs=[]
subprocess.run(['xvfb-run','-a',str(R/'bin/lava-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,check=True,stdout=subprocess.DEVNULL)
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
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 23',' 24'));i=next(i for i,l in enumerate(lines) if l.startswith('LAVA20 '));j=next(i for i,l in enumerate(lines) if l.startswith('HEAT20 '));r=next(l for l in lines if l.startswith('RETURN19 ')).split();v=next(l for l in lines if l.startswith('VITAL19 ')).split();p=lines.index('PACK5 16');c=lines.index('CARGO6 32')
 return dict(lava=lines[i:j],mass=int(lines[i].split()[6]),hot=int(lines[j].split()[1]),phase=int(r[5]),hp=float(v[2]),grace=float(v[3]),bag=lines[p+1:p+17],cargo=lines[c+1:c+33])
try:
 boot();key('F5');a=state();assert a['hp']==100 and a['mass']>0;time.sleep(.4);key('F5');b=state();assert a==b;key('Escape');time.sleep(.7);key('Escape','F5');burn=state();assert burn['hp']<99 and burn['hot']==1 and burn['mass']==a['mass'];close()
 boot();key('F5');assert state()['hp']==burn['hp'];key('Escape');time.sleep(.5);key('Escape','F5');assert state()['hp']<burn['hp'] and state()['mass']==a['mass'];close()
 slot.write_bytes(pathlib.Path(str(slot)+'.lost').read_bytes());boot();key('F5');lost=state();assert lost['phase']==1 and lost['hp']==0;key('Escape');time.sleep(2.7);key('Escape','F5');returned=state();assert returned['phase']==0 and returned['hp']==100 and returned['hot']==0 and returned['mass']==a['mass'] and returned['cargo']==a['cargo'];close()
 slot.write_bytes(pathlib.Path(str(slot)+'.empty').read_bytes());boot();key('Escape');time.sleep(.4);key('Escape','F5');assert state()['mass']==0 and state()['hp']==100;close()
 (R/'qa/lava-interactive42.log').write_text('\n'.join(logs)+'\nLAVA_INTERACTIVE42_PASS actual i686 SDL natural lava/pause/contact/restart/fatal return/explicit empty GL0\n');print('LAVA_INTERACTIVE42_PASS actual i686 SDL natural lava/pause/contact/restart/fatal return/explicit empty GL0')
finally:
 if p is not None and p.poll() is None:p.kill()
