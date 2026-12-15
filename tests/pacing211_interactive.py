#!/usr/bin/env python3
"""Real entry loops: cap persistence, App F6/settings, QA probes remain render-only."""
from pathlib import Path
import os,sys,time,json,subprocess,hashlib,shutil,re
B=Path(sys.argv[1]).resolve();Q=Path(sys.argv[2]).resolve();source=Path(sys.argv[3]).resolve();Q.mkdir();E=os.environ.copy();E.update(XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'))
cfg=Q/'config/voyager-native-prototype/settings.txt';cfg.parent.mkdir(parents=True);cfg.write_text('quality 1\nfps 30\nzoom 137\ninternalResolution 3\n')
p=None;logs=[]
def prefs():return dict(l.split()for l in cfg.read_text().splitlines())
def xdo(*a):return subprocess.check_output(['xdotool',*map(str,a)],text=True,timeout=15).strip()
def key(*a):
 for k in a:xdo('key','--clearmodifiers',k);time.sleep(.16)
def boot(game=False):
 global p,wid
 args=[B,'--assets',Path(__file__).resolve().parents[1]/'assets','--freeze','--language','en']+(['--game']if game else ['--start-page','title'])
 p=subprocess.Popen(list(map(str,args)),cwd=B.parent,env=E,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True);wid=xdo('search','--sync','--name','Voyager Native [0-9]').splitlines()[0];xdo('windowfocus','--sync',wid);time.sleep(.4)
def click(x,y):xdo('mousemove','--window',wid,x*2,y*2);xdo('click',1);time.sleep(.18)
def close():
 global p
 key('ctrl+q');out,err=p.communicate(timeout=30);assert p.returncode==0 and not err and 'GL_ERRORS=0'in out,(out,err);assert not re.search(r'\b(?:nan|inf)\b',out,re.I),out;logs.append(out);p=None
try:
 boot();key('F2');click(330,130)
 for target in [60,45,0,30]:key('F6');assert prefs()['fps']==str(target),prefs()
 # Actual settings hitbox and Return, not a test-only configuration setter.
 click(390,233);assert prefs()['fps']=='60';key('Return');assert prefs()['fps']=='45';key('Return');assert prefs()['fps']=='0';assert prefs()['zoom']=='137'and prefs()['internalResolution']=='3';close()
 boot();assert prefs()['fps']=='0';close()
 boot(True)
 for target in [30,60,45,0]:key('F6');assert prefs()['fps']==str(target),prefs()
 close()
 assert not list((Q/'data').rglob('*.vyn'))and not list((Q/'data').rglob('*.vyjourney')),'frozen App wrote a game'
 world=Q/'world';shutil.copytree(source,world)
 sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
 def files(d):return {str(p.relative_to(d)):sha(p)for p in d.rglob('*')if p.is_file()}
 frozen=files(world)
 for cap in [30,45,60,0]:
  cfg.write_text(f'quality 1\nfps {cap}\nzoom 100\ninternalResolution 3\n')
  for probe in [False,True]:
   name=f'host-{cap}-'+('probe'if probe else 'frames');report=Q/(name+'.json');args=[B,'--journey-resume',world,'--journey-no-audio','--hardware-report',report]+(['--probe-seconds','.12']if probe else ['--journey-frames','4'])
   runenv=E.copy();runenv['VOYAGER_DIAGNOSTICS']='1';r=subprocess.run(list(map(str,args)),env=runenv,capture_output=True,text=True,timeout=90);(Q/(name+'.log')).write_text(r.stdout);assert r.returncode==0 and not r.stderr,(name,r.stdout,r.stderr);assert 'timer=host_update_cpu_ms samples=0 total=0'in r.stdout,r.stdout
   j=json.loads(report.read_text());assert j['gl']['errors_observed']==0 and j['timings']['total_frames']>0;assert j['mode']==('render_only_wall_clock_probe'if probe else 'deterministic_frame_budget');assert files(world)==frozen,'render-only entry changed world'
   if not probe:assert j['timings']['total_frames']==4 and j['timings']['measured_fps']is None
 # Manager QA desk path must not activate a loaded game or change the bank.
 bank=Q/'bank';shutil.copytree(world,bank/'slot-01');bankbefore=files(bank)
 for probe in [False,True]:
  name='manager-'+('probe'if probe else 'frames');report=Q/(name+'.json');args=[B,'--journey-menu','--journey-slots',bank,'--journey-browse',Q,'--journey-no-audio','--hardware-report',report]+(['--probe-seconds','.12']if probe else ['--journey-frames','4'])
  r=subprocess.run(list(map(str,args)),env=E,capture_output=True,text=True,timeout=90);(Q/(name+'.log')).write_text(r.stdout);assert r.returncode==0 and not r.stderr,(name,r.stdout,r.stderr);assert files(bank)==bankbefore;assert json.loads(report.read_text())['gl']['errors_observed']==0
 (Q/'interactive-results.json').write_text(json.dumps({'status':'PASS','app_caps':[30,45,60,0],'app_title_settings_and_game_F6':True,'cold_unlimited':True,'host_render_only_checks':8,'manager_render_only_checks':2,'full_record_unchanged':True,'app_logs':logs},indent=2)+'\n')
 print('PACING211_INTERACTIVE_PASS App_F6_settings_restart=1 Host_QA_8_update0=1 Manager_QA_2=1 GL_ERRORS=0')
finally:
 if p is not None and p.poll()is None:p.kill();p.wait()
