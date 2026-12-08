#!/usr/bin/env python3
"""Real SDL/i686 weather cycle, paused forecast, original load reset and sealed cabin badge."""
import os,pathlib,subprocess,time,shutil,re
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/weather-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy');slot=Q/'data/voyager-native-dev-0.20/slot1.vyn';slot.parent.mkdir(parents=True);p=None;logs=[]
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=10).strip()
def press(*keys):
 for k in keys:xdo('key',k);time.sleep(.12)
def boot(load=False):
 global p,wid
 p=subprocess.Popen([str(R/'bin/voyager-native-i686'),'--game','--start-paused'],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.25)
 if load:press('F9')
def close():
 global p
 press('ctrl+q');out=p.communicate(timeout=15)[0];assert p.returncode==0 and 'GL_ERRORS=0' in out and 'POINTER_BITS=32' in out,out;logs.append(out);p=None
 line=next(l for l in out.splitlines() if l.startswith('WEATHER_FINAL '));return dict(v.split('=') for v in line.split()[1:])
try:
 boot();press('Escape');time.sleep(26.8);press('Escape','F5');assert slot.read_text().startswith('VOYAGER-NATIVE-PROTOTYPE 24\n');snapshot=slot.read_bytes();time.sleep(.5);press('F5')
 # Metadata timestamps and thumbnails may change, inventory/terrain/ecology do not.
 def stock(raw):return raw.decode().split('META2 ')[0]
 assert stock(snapshot)==stock(slot.read_bytes())
 final=close();assert final['active']=='1' and float(final['intensity'])>.05 and float(final['t'])<4 and final['pool']=='160' and final['exposure']=='exposed',final
 boot(True);time.sleep(.4);final=close();assert final['active']=='0' and final['intensity']=='0' and final['t']=='0',final
 subprocess.check_call([str(R/'bin/ship-surface-tests-i686'),'--fixture',str(slot),'surface'],cwd=R)
 boot(True);press('Escape','c');time.sleep(5.2);press('Escape','F5');phase=next(l.split()[1] for l in slot.read_text().splitlines() if l.startswith('ACCESS8 '));assert phase=='ready',phase
 final=close();assert final['exposure']=='sealed',final
 (R/'qa/weather-interactive30.log').write_text('\n'.join(logs)+'\nPASS actual i686 SDL initial calm25s -> weather event; paused terrain/inventory/ecology unchanged; process load resets climate like original; C access ready sealed exposure; pool160 GL0.\n')
 print('PASS real SDL i686 weather: calm25s -> active event, pause, load resets original weather, seated sealed badge, fixed160 pool GL_ERRORS=0.')
finally:
 if p is not None and p.poll() is None:p.kill();p.wait()
