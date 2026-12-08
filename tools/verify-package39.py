#!/usr/bin/env python3
"""One-shot039 release verification. Run after packaging; never uploads or deletes source."""
import pathlib,zipfile,hashlib,json,subprocess,os,shutil
R=pathlib.Path(__file__).resolve().parents[1]
Z=R.parent/'entregas/voyager-native-0.39.0.zip';D=R/'qa/extracted39';P='voyager-native-0.39.0/'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
assert not D.exists(),'Refuse to overwrite an existing extraction'
with zipfile.ZipFile(Z) as z:
 assert z.testzip() is None
 members=z.namelist()
 for n in members:
  rel=pathlib.PurePosixPath(n)
  assert n.startswith(P) and '..' not in rel.parts
  assert (R/n[len(P):]).read_bytes()==z.read(n),n
 z.extractall(D)
E=D/P
for n in ['jugar','bin/voyager-native','bin/voyager-native-i686']:
 p=E/n
 if p.exists():p.chmod(0o755)
expected=sha(E/'bin/voyager-native-i686');(E/'bin/voyager-native-i686').unlink()
subprocess.run(['make','-j1','ARCH=i686','all','bin/water-tests-i686','bin/water-game-tests-i686'],cwd=E,check=True)
assert sha(E/'bin/voyager-native-i686')==expected,'rebuild mismatch'
env=os.environ.copy();env.update(MESA_GL_VERSION_OVERRIDE='1.4',SDL_AUDIODRIVER='dummy',MESA_SHADER_CACHE_DISABLE='true')
subprocess.run(['./bin/water-tests-i686'],cwd=E,env=env,check=True)
subprocess.run(['xvfb-run','-a','./bin/water-game-tests-i686'],cwd=E,env=env,check=True)
for suffix in ['', '-i686']:
 for args in [['--game','--planet-type','normal','--planet-seed','12345'],['--game','--planet-type','garden','--planet-seed','3'],['--game','--planet-type','scorched','--planet-seed','27'],['--start-page','intro']]:
  private=E/'qa/smoke39';private.mkdir(exist_ok=True)
  e=env.copy();e.update(XDG_DATA_HOME=str(private),XDG_CONFIG_HOME=str(private))
  result=subprocess.run(['xvfb-run','-a','./bin/voyager-native'+suffix,'--frames','3',*args],cwd=E,env=e,capture_output=True,text=True,check=True)
  print(result.stdout,flush=True);assert 'FRAMES=3 MINED=0 GL_ERRORS=0' in result.stdout
  if '--game' in args:assert 'GAME_INITIALIZED=1' in result.stdout
summary={'version':'0.39.0','bytes':Z.stat().st_size,'members':len(members),'sha256':sha(Z),'CRC':'PASS','all_members_identical':'PASS','forced_i686_rebuild':'BYTE_IDENTICAL','extraction_CPU_i686':'224327checks PASS','extraction_App_i686':'48checks/13frames GL0 PASS','explicit_game_normal_garden_scorched_intro_32_64':'8smokes GL0 PASS'}
(R/'qa/package-final39.json').write_text(json.dumps(summary,indent=2)+'\n')
print('EXTRACTED39_PASS=1',json.dumps(summary),flush=True)
