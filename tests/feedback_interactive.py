#!/usr/bin/env python3
"""Actual i686 SDL: footsteps create supported marks; pause, v11 process roundtrip and finite jet audio."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/feedback-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.12)
def boot():
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.25);press('F9')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 line=next(l for l in out.splitlines() if l.startswith('FEEDBACK_FINAL '));return dict(v.split('=') for v in line.split()[1:])
def marks():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 12',' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'));i=next(i for i,l in enumerate(lines) if l.startswith('BOOTS11 '));n=int(lines[i].split()[1]);return lines[i:i+n+1]
try:
 subprocess.check_call([str(R/'bin/ship-surface-tests-i686'),'--fixture',str(slot),'surface'],cwd=R)
 boot();press('Escape');xdo('keydown','d');time.sleep(1.1);xdo('keyup','d');xdo('keydown','a');time.sleep(1.1);xdo('keyup','a');press('Escape','F5');before=marks();assert int(before[0].split()[1])>0,before
 time.sleep(.45);press('F5');assert marks()==before,'pause aged boot marks'
 d=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(d[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-feedback-030.png')
 # Thrust must generate both bounded visual gas and finite audio grains; pausing cuts its bus.
 press('Escape');xdo('keydown','w');time.sleep(.65);press('Escape');xdo('keyup','w');press('F5');saved=marks();final=close();assert int(final['sound_starts'])>0 and int(final['jet_grains'])>0 and final['world_open']=='0',final
 boot();press('F5');assert marks()==saved,'v11 restart changed remaining tenths or support';final=close();assert final['fx']=='0' and final['sound_starts']=='0' and final['jet_grains']=='0',final
 (R/'qa/feedback-interactive30.log').write_text('\n'.join(logs)+'\nPASS actual SDL i686 step marks, frozen pause, v11 restart stable, transient FX reset, original one-shots and finite jet grains, GL0.\n')
 print('PASS actual SDL i686: supported step marks, pause, v11 process restart, transient FX reset, finite jet grains/audio GL0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
