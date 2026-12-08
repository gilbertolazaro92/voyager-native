#!/usr/bin/env python3
"""Actual32/64 executable query, no DISPLAY/assets/JS; compare original and no filesystem writes."""
from pathlib import Path
import gzip,json,subprocess,os,hashlib,shutil,math
R=Path(__file__).resolve().parents[1];Q=R/'qa/catalog-cli48'
assert not Q.exists(),'Refuse to overwrite an existing query fixture'
(Q/'work').mkdir(parents=True);(Q/'config/voyager-native').mkdir(parents=True);(Q/'data/voyager-native').mkdir(parents=True)
(Q/'config/voyager-native/settings.txt').write_text('personal fixture: do not touch\n')
(Q/'data/voyager-native/personal-save.txt').write_bytes(b'private fixture preserved\x00\xff')
def tree():return {str(p.relative_to(Q)):('DIR' if p.is_dir() else hashlib.sha256(p.read_bytes()).hexdigest())for p in Q.rglob('*')}
before=tree();env=os.environ.copy();env.pop('DISPLAY',None);env.pop('WAYLAND_DISPLAY',None);env.update(XDG_CONFIG_HOME=str(Q/'config'),XDG_DATA_HOME=str(Q/'data'),SDL_VIDEODRIVER='nonexistent')
seeds=[0,1,4,41,4294967295];oracle={}
with gzip.open(R/'reference/catalog-1.6.7/systems.jsonl.gz','rt')as f:
 for line in f:
  row=json.loads(line)
  if row['seed']in seeds:oracle[row['seed'],row['mode']]=row['system']
checks=0;queries=0

def same(a,b):
 global checks
 checks+=1
 assert type(a)==type(b)or isinstance(a,(int,float))and isinstance(b,(int,float)),(a,b)
 if isinstance(b,dict):
  assert a.keys()==b.keys()
  for k in b:same(a[k],b[k])
 elif isinstance(b,list):
  assert len(a)==len(b)
  for x,y in zip(a,b):same(x,y)
 elif isinstance(b,(float,int))and not isinstance(b,bool):assert math.isfinite(a)and abs(a-b)<2e-8,(a,b)
 else:assert a==b,(a,b)
for suffix in ['', '-i686']:
 binary=R/('bin/voyager-native'+suffix)
 def query(args,ok=True):
  global queries
  run=subprocess.run([str(binary),*args],cwd=Q/'work',env=env,capture_output=True,text=True,timeout=10);queries+=1
  assert (run.returncode==0)==ok,(args,run.stdout,run.stderr)
  assert tree()==before,'Query wrote settings/save/assets'
  if ok:
   report=json.loads(run.stdout);assert report['mode']=='catalogue-read-only'and report['localSaveBound']is False
   assert not run.stderr;return report
  assert not run.stdout,'Rejected query must not emit a partial catalogue'
 for seed in seeds:
  for mode,key,port in [(0,'home',False),(1,'K',False),(2,'G',False),(3,'A',False),(4,'K',True),(5,'G',True),(6,'A',True)]:
   args=['--catalog-seed',str(seed),'--catalog-profile',key]+(['--catalog-port']if port else [])
   report=query(args);same(report['system'],oracle[seed,mode]);assert report['selected']==report['system']['inicio'];assert report['visitables']==[b['id']for b in report['system']['bodies']]+(['S0']if report['system']['yard']else [])
 for key in ['P0','P0L0','S0','missing','__proto__','constructor']:
  report=query(['--catalog-body',key,'--catalog-seed','4']);assert report['selected']==(key if key in report['system']['porId']else report['system']['inicio'])
 for args in [['--catalog-seed'],['--catalog-seed','-1'],['--catalog-seed','4294967296'],['--catalog-profile','K'],['--catalog-seed','1','--game'],['--catalog-seed','1','--frames','1'],['--catalog-seed','1','--catalog-seed','2'],['--catalog-seed','1','--catalog-profile','Q'],['--catalog-seed','1','--catalog-port'],['--catalog-unknown']]:query(args,False)
assert tree()==before
(R/'qa/catalog-cli48.json').write_text(json.dumps({'status':'PASS','architectures':[32,64],'actual_processes':queries,'original_field_checks':checks,'no_DISPLAY_assets_JS':'PASS','no_settings_save_or_other_writes':'PASS','rejected_input':'PASS'},indent=2)+'\n')
print('CATALOG_CLI48_PASS',queries,'actual32/64processes',checks,'original field checks; no DISPLAY/assets/settings/save writes')
shutil.rmtree(Q)
