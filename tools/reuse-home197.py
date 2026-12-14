#!/usr/bin/env python3
"""Verify already-successful197 CPU/oracle evidence after SDL-ONLY harness fixes.
No tests are pretended to run here. Reject any change to runtime, CPU/oracle test,
reference, fixture, compiler runner or other original input. Explicitly permitted
changes are THIS new verifier and the SDL harness which is always tested afresh.
"""
from pathlib import Path
import sys,json,hashlib
R=Path(__file__).resolve().parents[1];old=Path(sys.argv[1]).resolve();mode=sys.argv[2];expected_log=sys.argv[3];expected_inputs=sys.argv[4]
assert mode in ('oracle','native','i686','sanitizers') and not old.is_relative_to(R)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
group={'oracle':'enfocadas','native':'normal','i686':'i686','sanitizers':'sanitizadores'}[mode]
log=old/(group+'-0-home197-'+mode+'.log');err=old/(group+'-0-home197-'+mode+'-stderr.log');inputs=old/('home197-'+mode)/'inputs.json'
assert sha(log)==expected_log and sha(inputs)==expected_inputs and err.read_bytes()==b''
assert 'HOME197_'+mode.upper()+'_PASS' in log.read_text()
previous=json.loads(inputs.read_text());current={str(p.relative_to(R)):sha(p)for d in ('src','tests','tools','reference','qa')for p in (R/d).rglob('*')if p.is_file()}
changed={k for k in previous.keys()|current.keys() if previous.get(k)!=current.get(k)}
assert changed <= {'tests/home197_sdl_tests.cpp','tools/reuse-home197.py','tools/check-home197.py'},changed
assert current.get('tests/home197_tests.cpp')==previous['tests/home197_tests.cpp']
checker=(R/'tools/check-home197.py').read_text()
new=' source=(R/\'tests/console182_sdl_tests.cpp\').read_text();assert source.count(\'std::string(build::version)=="0.182.0"\')==1\n ref=S/\'console182.cpp\';ref.write_text(source.replace(\'std::string(build::version)=="0.182.0"\',\'std::string(build::version)=="0.197.0"\'));flags+=[\'-I\',str(R/\'tests\')]\n run(\'console182-regression\',[\'xvfb-run\',\'-a\',build(\'console182\',ref),S/\'console182-cases\',\'--smoke\'],\'CONSOLE182_SMOKE_CASES_PASS\')'
oldline=" run('rooms158-regression',['xvfb-run','-a',build('rooms158',R/'tests/rooms158_sdl_tests.cpp'),S/'rooms158-cases'],'ROOMS158_SDL_HOST_PASS')"
assert checker.count(new)==1
assert hashlib.sha256(checker.replace(new,oldline).encode()).hexdigest()==previous['tools/check-home197.py']
print('VERIFIED_PRIOR_EXECUTION evidence='+str(log)+' input_differences='+','.join(sorted(changed)))
print('HOME197_'+mode.upper()+'_VERIFIED_REUSE_PASS')

# The only permitted runner edit replaces an obsolete pre-dialogue SDL suite
# with the current console182 integration regression; CPU/oracle branches match.
