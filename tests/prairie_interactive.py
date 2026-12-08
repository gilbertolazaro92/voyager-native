#!/usr/bin/env python3
"""Actual SDL i686 recipe UI, active garden family, pause/save/process restart and jet/mining."""
import os,pathlib,subprocess,time,shutil
from PIL import ImageGrab
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/prairie-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
pref=Q/'config/voyager-native-prototype/opening.txt';pref.parent.mkdir(parents=True);pref.write_text('mark done\nlanguage en\nmuted 1\n');cfg=pref.with_name('settings.txt')
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.13)
def boot(*args):
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),*args],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3)
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 return dict(v.split('=') for v in next(l for l in out.splitlines() if l.startswith('PRAIRIE_FINAL ')).split()[1:])
def fauna():
 lines=slot.read_text().splitlines();assert lines[0].endswith((' 13',' 14',' 15',' 16',' 17',' 18',' 19',' 20',' 21',' 22',' 23',' 24'));start=next(i for i,l in enumerate(lines) if l.startswith('PRAIRIE13 '));end=next(i for i,l in enumerate(lines) if l.startswith('META2 '));return lines[start:end]
try:
 # Normal frontend keyboard recipe controls, including typed uint32 and persistence.
 boot('--freeze');press('Down','Return','2','7');press('Up','Up','Up','Right','Tab','Tab','Tab','Return')
 # Typing focuses Apply(index1); three Up selects type(index4), arrows edit; three Tab returns Apply.
 settings=dict(l.split() for l in cfg.read_text().splitlines());assert settings['planetSeed']=='27' and settings['planetType']=='garden',settings
 close()
 subprocess.check_call(['xvfb-run','-a',str(R/'bin/prairie-game-tests-i686'),'--fixture',str(slot)],cwd=R,env=env,stdout=subprocess.DEVNULL)
 boot('--game','--start-paused');press('F9','Escape');time.sleep(.5);press('Escape','F5');saved=fauna();assert saved[0]=='PRAIRIE13 1 1'
 time.sleep(.4);press('F5');assert fauna()==saved,'pause changed fauna state or random stream'
 geo=dict(l.split('=',1) for l in xdo('getwindowgeometry','--shell',wid).splitlines());x,y,w,h=[int(geo[k]) for k in ['X','Y','WIDTH','HEIGHT']];ImageGrab.grab().crop((x,y,x+w,y+h)).save(R/'qa/native-prairie-interactive-031.png')
 final=close();assert final['groups']=='1' and final['active']=='1' and int(final['draws'])>0,final
 boot('--game','--start-paused');press('F9','F5');assert fauna()==saved,'fauna did not survive separate process load';close()
 boot('--game','--start-paused');press('F9','Escape');xdo('keydown','a');time.sleep(.8);xdo('keyup','a');xdo('keydown','w');time.sleep(.55);xdo('keyup','w');time.sleep(.15);press('Escape','F5');assert fauna()!=saved,'EVA/jet did not advance active herd';close()
 (R/'qa/prairie-interactive31.log').write_text('\n'.join(logs)+'\nPASS actual SDL i686 typed27/garden selector persistence, active family, pause stability, v13 separate process restart, EVA/jet. GL0.\n')
 print('PASS actual SDL i686 prairie: recipe keyboard/config, group draw, pause/v13 restart/EVA/jet GL0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
