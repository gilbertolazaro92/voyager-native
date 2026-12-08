#!/usr/bin/env python3
"""Modal native settings: real SDL i686 mouse/keyboard, persistence, no save side effects."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/settings-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy')
pref=Q/'config/voyager-native-prototype/opening.txt';pref.parent.mkdir(parents=True);pref.write_text('mark done\nlanguage en\nmuted 0\n')
cfg=pref.with_name('settings.txt');cfg.write_text('quality 2\nfps 60\n');data=Q/'data/voyager-native-dev-0.20';outputs=[];p=None;popup=None;wid=None

def xdo(*args):return subprocess.check_output(['xdotool',*map(str,args)],text=True,timeout=8).strip()
def press(*keys):
 for key in keys:xdo('key',key);time.sleep(.13)
def click(x,y):xdo('mousemove','--window',wid,int(x*2),int(y*2));xdo('click','1');time.sleep(.13)
def config():return dict(line.split() for line in cfg.read_text().splitlines())
def boot(audio='dummy'):
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686')],cwd=R,env=dict(env,SDL_AUDIODRIVER=audio),stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);xdo('mousemove','--window',wid,950,530);time.sleep(.3)
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=8)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;outputs.append(out);p=None;return out
try:
 boot();press('Down','Down','Down','Return','Return') # title settings -> home -> audio
 press('Return','Down','Return');assert 'muted 1' in pref.read_text() # mute then rejected preview
 press('Down','Home','Down','Home','Down','Left');c=config();assert c['master']=='0' and c['wind']=='0' and c['weather']=='99',c
 click(120,236);c=config();assert c['wind']=='25' and c['weather']=='100' and 'muted 1' in pref.read_text(),c # reset never unmutes
 click(100,58);click(300,58) # unmute and preview
 popup=subprocess.Popen(['xmessage','-name','settings-focus-fixture','focus test'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 other=xdo('search','--sync','--name','settings-focus-fixture').splitlines()[0];xdo('windowfocus','--sync',other);time.sleep(.15);xdo('windowfocus','--sync',wid);popup.terminate();popup.wait();popup=None
 press('Escape');click(330,130);press('6');click(100,167);press('Home','End');assert config()['zoom']=='180' and config()['quality']=='5'
 press('Left','Left','Left');assert config()['zoom']=='177'
 press('Tab','Tab','Return');assert config()['fps']=='30' # slider -> resolution -> FPS toggle
 press('Escape','Escape');assert not list(data.glob('*.vyn'))
 out=close();assert 'GAME_INITIALIZED' not in out and 'WIND_PREVIEW=0' in out and 'WIND_PREVIEW=1' in out and 'WIND_PREVIEW_STOPPED=1' in out,out
 old=cfg.read_bytes();boot();press('F2','Return');assert config()['zoom']=='177' and config()['quality']=='5' and cfg.read_bytes()==old
 press('F2');press('Return','Return');time.sleep(.2) # new game
 press('F5','Return');slot=data/'slot1.vyn';before=slot.read_bytes();m1=float(before.decode().split('META2 ')[1].split()[1])
 press('F2');press('F5','F9','F10','space','Down','Return');time.sleep(2.5);assert slot.read_bytes()==before and not (data/'autosave.vyn').exists() # modal keys never reach game
 press('F2','F5','Return','Right','Return');after=slot.read_bytes();m2=float(after.decode().split('META2 ')[1].split()[1]);assert m2-m1<1.8,(m1,m2)
 out=close();assert 'AUTOSAVE_NATIVE=1' in out
 boot('unavailable-test-driver');press('F2','Return','Down','Return');out=close();assert 'AUDIO unavailable:' in out and 'WIND_PREVIEW=0' in out,out
 (R/'qa/settings-interactive.log').write_text('\n'.join(outputs)+'\nPASS settings title and gameplay modal isolation, mouse and keyboard sliders, reset without unmute, preview focus cancellation, live quality/zoom/FPS, migration/reopen, paused simulation and audio-unavailable fallback.\n')
 print('PASS SDL i686 settings: modal input, mouse/keyboard, persistence/migration, reset+mute, preview/focus, quality/zoom/FPS, paused clock and audio fallback.')
finally:
 if popup is not None:popup.terminate();popup.wait()
 if p is not None and p.poll() is None:p.kill();p.wait()
