#!/usr/bin/env python3
"""Actual i686 SDL keyboard access diagnostic; sentinel files must stay byte-identical."""
import os,pathlib,subprocess,time,shutil
R=pathlib.Path(__file__).resolve().parents[1];Q=R/'qa/access-interactive';shutil.rmtree(Q,ignore_errors=True);Q.mkdir(parents=True)
for folder in ['config','data']:
 p=Q/folder/'sentinel';p.parent.mkdir(exist_ok=True);p.write_bytes(b'not a save; must remain unchanged\x00\xff')
def snapshot():return {str(p.relative_to(Q)):p.read_bytes() for p in Q.rglob('*') if p.is_file()}
before=snapshot();env=dict(os.environ,XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),MESA_GL_VERSION_OVERRIDE='1.4')
p=subprocess.Popen([str(R/'bin/ship-access-demo-i686')],cwd=R,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
def xdo(*args):return subprocess.check_output(['xdotool',*args],text=True,timeout=10).strip()
try:
 wid=xdo('search','--sync','--name','Voyager - ensayo aislado').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.15)
 # Start then cancel while still approaching. Reset, start, board, open, exit and reset.
 xdo('key','c');time.sleep(.1);xdo('key','c');time.sleep(.15);xdo('key','r');time.sleep(.1);xdo('key','c');time.sleep(4.5);xdo('key','c');time.sleep(3.3);xdo('key','r');time.sleep(.2);xdo('key','Escape')
 out=p.communicate(timeout=10)[0];assert p.returncode==0,out
 for phase in ['approach','boarding','closing','ready','opening','disembark','outside']:assert 'PHASE '+phase+' ' in out,(phase,out)
 assert 'bits=32' in out and 'GL_ERRORS=0' in out,out
 assert snapshot()==before,'diagnostic touched config/data'
 (R/'qa/access-interactive20.log').write_text(out+'\nPASS keyboard start/cancel/reset/board/exit; config and data sentinel trees unchanged.\n')
 print('PASS i686 SDL access keyboard; seven phases, reset/cancel and no config/save writes.')
finally:
 if p.poll() is None:p.kill();p.wait()
