#!/usr/bin/env python3
"""075 STATIC checks only. Never imports build helpers or runs a subprocess.
This is NOT a C++ parser/type checker, native test, sanitizer, oracle or ABI check.
"""
from pathlib import Path
import ast
import hashlib
import json
import re

R=Path(__file__).resolve().parents[1]
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
checks=0
def need(ok,message):
    global checks
    checks+=1
    if not ok:raise AssertionError(message)

c=json.loads((R/'tools/source_round75.json').read_text())
baseline=json.loads((R/'qa/baseline75.json').read_text())
need(c['validation_mode']=='static-only' and 'extraction_command' not in c,'explicit no-build extraction mode')
need(c['not_run'].startswith('NO_COMPILATION_BY_USER'),'unambiguous native QA status')
scopes={'src','tests','tools','assets','reference'}
changed=set()
for name,digest in baseline.items():
    p=R/name
    if name.split('/')[0]=='bin':
        if (R/'bin').exists():need(p.is_file() and sha(p)==digest,'protected binary '+name)
        continue # source-only extracted archives deliberately contain no bin/
    if name.split('/')[0] not in scopes and p.suffix not in {'.md','.json','.sh'} and p.name!='Makefile':
        if p.exists():need(sha(p)==digest,'other protected root '+name)
        continue
    need(p.is_file(),'missing retained source '+name)
    if sha(p)!=digest:changed.add(name)
need(changed==set(c['allowed_changes']),'exact existing-file allowlist '+str(sorted(changed)))
added={str(p.relative_to(R)) for d in scopes for p in (R/d).rglob('*') if p.is_file() and '__pycache__' not in p.parts and str(p.relative_to(R)) not in baseline}
need(added==set(c['allowed_additions']),'exact additions allowlist '+str(sorted(added)))
if (R/'bin').exists():
    need({str(p.relative_to(R)) for p in (R/'bin').rglob('*') if p.is_file()}=={n for n in baseline if n.startswith('bin/')},'no newly generated binaries')
for name in ['tools/source_round.py','tests/source_round_tests.py','tools/check-station75.py']:
    ast.parse((R/name).read_text(),filename=name)
    need(True,'Python AST '+name)
# Lexical balance and local include existence only; do NOT label this C++ syntax QA.
pattern=r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\''
for name in ['src/yard_departure_commit.hpp','src/station_expedition.hpp','src/yard_session.hpp','src/yard_transit.hpp','src/expedition_handoff.hpp','tests/station75_tests.cpp']:
    p=R/name;text=p.read_text()
    for inc in re.findall(r'^\s*#include\s+"([^"]+)"',text,re.M):
        need((p.parent/inc).is_file(),'local include '+name+' '+inc)
    clean=re.sub(pattern,'',text)
    stack=[];pairs={')':'(',']':'[','}':'{'}
    for ch in clean:
        if ch in '([{':stack.append(ch)
        elif ch in ')]}':
            need(bool(stack) and stack[-1]==pairs[ch],'lexical delimiter '+name)
            stack.pop()
    need(not stack,'closed lexical delimiters '+name)
# Freeze checksums of the historical strict binding and disk publication sequence;
# these are text invariants, not a behavioral proof of the extracted implementation.
proof=json.loads((R/'qa/static-contract75.json').read_text())
handoff=(R/'src/expedition_handoff.hpp').read_text()
for key,start,end in [('historical_bind',' static void bind(', '\n void pending()'),('disk_publication','struct HandoffTransaction {','\n} // namespace vy::expedition')]:
    fragment=handoff[handoff.index(start):handoff.index(end)]
    need(hashlib.sha256(fragment.encode()).hexdigest()==proof[key],key+' unchanged')
# Required source invariants, deliberately labelled lexical/manual-review aids.
for name,tokens in {
 'src/yard_departure_commit.hpp':['source->settled() || recipient','SessionArchive::decode(SessionArchive::encode(*source))','candidate->takeDeparture()','source.swap(candidate)','recipient = std::move(delivery)'],
 'src/station_expedition.hpp':['source->arrived_->settled()','source->arrived_,out->held_','out->surfaceHistory_=std::move(source->origin_)','yard::Session::revisit(systemSeed_,*session_,*held_)','const yard::Session&session()const','if(held_)return false'],
 'src/yard_session.hpp':['candidate->live_->tool=current.tool()','candidate->origin_->yard.visit_.clock=0'],
}.items():
    text=(R/name).read_text()
    for token in tokens:need(token in text,'review invariant '+token)
for folder in ['ship-flight-1.6.11','handoff-native-072','transit-1.6.11']:
    p=R/'reference'/folder;m=json.loads((p/'manifest.json').read_text())
    for name,digest in m['files'].items():need(sha(p/name)==digest,'historical fixture '+name)
    for name,digest in m['source'].items():
        f=R/'reference/original-1.6.11/src/game'/name if folder=='ship-flight-1.6.11' else R/name
        need(sha(f)==digest,'historical authority '+name)
# No new native result is manufactured from the prepared C++ test's PASS string.
print('STATION75_STATIC_ONLY_PASS checks='+str(checks)+' CXX_COMPILE=NOT_RUN NATIVE_TESTS=NOT_RUN SANITIZERS=NOT_RUN NO_SUBPROCESS=1')
