#!/usr/bin/env python3
"""108 actual ELF32 smoke/report QA. Uses isolated profiles; no build or downloads.
Run only after qa/build108-i686/stage contains the explicitly built new App.
"""
from pathlib import Path
import json,hashlib,os,subprocess,time,shutil,sys
from PIL import Image
R=Path(__file__).resolve().parents[1];Q=R/'qa/build108-i686';S=Q/'stage';B=S/'bin/voyager-native-i686';D=Q/'demo';O=Q/'smoke';O.mkdir(exist_ok=True)
assert not(O/'results.json').exists(),'Already run; inspect receipt before repeating'
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
for n,h in json.loads((Q/'build-inputs.json').read_text()).items():assert sha(R/n)==sha(S/n)==h,n
assert B.read_bytes()[:5]==b'\x7fELF\x01'
E=os.environ.copy();E.update(SDL_VIDEODRIVER='x11',SDL_AUDIODRIVER='dummy',LIBGL_ALWAYS_SOFTWARE='1',MESA_GL_VERSION_OVERRIDE='1.4',MESA_SHADER_CACHE_DISABLE='true');records=[]
def run(name,args,graphical=True,report=True,negative=False,mode=None):
 profile=O/('profile-'+name);profile.mkdir();(profile/'runtime').mkdir(mode=0o700)
 env=E.copy();env.update(HOME=str(profile/'home'),XDG_DATA_HOME=str(profile/'data'),XDG_CONFIG_HOME=str(profile/'config'),XDG_CACHE_HOME=str(profile/'cache'),XDG_RUNTIME_DIR=str(profile/'runtime'))
 path=O/(name+'.json');cmd=[str(B),*map(str,args)]
 if report:cmd+=['--hardware-report',str(path)]
 if graphical:cmd=['xvfb-run','-a','-s','-screen 0 1280x1024x24 -noreset',*cmd]
 t=time.monotonic();p=subprocess.run(cmd,cwd=R,env=env,capture_output=True,text=True,timeout=180);(O/(name+'.log')).write_text(p.stdout);(O/(name+'-stderr.log')).write_text(p.stderr)
 records.append(dict(name=name,command=cmd,returncode=p.returncode,seconds=round(time.monotonic()-t,3),expected_negative=negative));(O/'progress.json').write_text(json.dumps(records,indent=2)+'\n')
 if negative:assert p.returncode!=0 and not path.exists(),(name,p.stdout,p.stderr);return
 assert p.returncode==0 and not p.stderr,(name,p.stdout[-2000:],p.stderr[-4000:])
 if report:
  v=json.loads(path.read_text());assert v['port_version']=='0.108.0'and v['guide_version']=='1.6.14'and v['pointer_bits']==32 and v['gl']['errors_observed']==0 and v['gl']['max_texture_size']>=1024
  assert not any(k in path.read_text() for k in [str(profile),str(R)]),'No private paths in JSON'
  assert v['timings']['total_frames']>0
  if mode:assert v['mode']==mode
  if v['mode']=='deterministic_frame_budget':assert v['timings']['measured_fps']is None
  if '--probe-seconds'in cmd:assert v['timings']['wall_seconds']>=float(cmd[cmd.index('--probe-seconds')+1])
 for f in profile.rglob('*'):
  assert not f.name.endswith(('.vyn','.native')),('No Native autosave in diagnostic runs',f)
 shot=O/(name+'.bmp')
 if shot.exists():Image.open(shot).save(shot.with_suffix('.png'));shot.unlink()
 print('HARDWARE108_BINARY_CASE_PASS',name,flush=True)
run('help',['--help'],False,False);assert '0.108.0'in(O/'help.log').read_text()
for name,args in [('title',[]),('settings',['--show-settings']),('help-page',['--show-help'])]:run(name,[*args,'--frames','4','--capture',O/(name+'.bmp')],mode='deterministic_frame_budget')
for kind in ['normal','garden','desert','barren','scorched','frozen','regolith']:
 name='surface-'+kind;run(name,['--game','--demo','--planet-type',kind,'--planet-seed','27','--quality','1','--frames','30','--capture',O/(name+'.bmp')],mode='deterministic_frame_budget')
for q in [2,3,4,5,6]:run('quality-'+str(q),['--game','--planet-type','normal','--planet-seed','27','--quality',str(q),'--frames','3'],mode='deterministic_frame_budget')
run('wall-title',['--start-page','title','--probe-seconds','1.25'],mode='fresh_surface_wall_clock_probe')
run('wall-surface',['--game','--demo','--planet-seed','27','--quality','1','--probe-seconds','1.25'],mode='fresh_surface_wall_clock_probe')
for name,src in [('journey','journey.vyjourney'),('return','regreso.vyjourney'),('station','estacion.vyjourney')]:
 target=O/('demo-'+name);target.mkdir();shutil.copy2(D/src,target/'journey.vyjourney');before=sha(target/'journey.vyjourney');run('journey-'+name,['--journey-resume',target,'--journey-frames','4'],mode='deterministic_frame_budget');run('wall-'+name,['--journey-resume',target,'--probe-seconds','1.25'],mode='render_only_wall_clock_probe');assert sha(target/'journey.vyjourney')==before
run('manager',['--journey-menu','--journey-slots',O/'manager-slots','--journey-browse',D,'--journey-frames','3'],mode='deterministic_frame_budget')
run('wall-manager',['--journey-menu','--journey-slots',O/'wall-manager-slots','--journey-browse',D,'--probe-seconds','1.25'],mode='render_only_wall_clock_probe')
for i,args in enumerate([['--game','--probe-seconds','nan'],['--game','--probe-seconds','0'],['--game','--probe-seconds','121'],['--game','--probe-seconds','2x'],['--game','--probe-seconds','1','--frames','1'],['--probe-seconds','1'],['--start-page','load-slots','--probe-seconds','1'],['--journey-menu','--journey-frames','1','--probe-seconds','1']]):run('reject-'+str(i),args,False,negative=True)
# Pre-existing and dangling-link report targets must be rejected BEFORE SDL.
for name,link in [('existing',False),('link',True)]:
 target=O/(name+'.json');target.symlink_to(O/'missing-target')if link else target.write_text('KEEP')
 p=subprocess.run([str(B),'--game','--frames','1','--hardware-report',str(target)],cwd=R,env=E,capture_output=True,text=True);assert p.returncode!=0
 assert target.is_symlink()if link else target.read_text()=='KEEP'
 (O/(name+'-rejection.log')).write_text(p.stdout+p.stderr)
 if link:target.unlink() # own dangling negative-test link only
for name,cmd in [('elf',['file',B]),('dependencies',['ldd',B]),('abi',['readelf','--version-info',B])]:
 p=subprocess.run(list(map(str,cmd)),capture_output=True,text=True);(O/(name+'.log')).write_text(p.stdout);assert p.returncode==0 and not p.stderr and 'not found'not in p.stdout
for n,h in json.loads((Q/'build-inputs.json').read_text()).items():assert sha(R/n)==sha(S/n)==h,n
info=dict(status='PASS',mode='i686',version='0.108.0',guide='1.6.14',records=records,binary_sha256=sha(B),sources=json.loads((Q/'build-inputs.json').read_text()),limits='ONLYi686compiled. SoftwareMesaGL1.4/Xvfb/dummy audio; not physical Atom/GMA950, FPS claim or complete original campaign. Deterministic --frames reports deliberately have nullFPS; Journey duration probes are render-only and all demo archives remain byte-identical.')
(O/'results.json').write_text(json.dumps(info,indent=2)+'\n');print('HARDWARE108_BINARY_I686_PASS cases='+str(len(records)),flush=True)
