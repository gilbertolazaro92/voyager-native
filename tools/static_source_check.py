#!/usr/bin/env python3
"""Parametrized SOURCE checks. No compiler, native executable or subprocess.
C++ delimiters/member lists are lexical coverage aids, NOT syntax/type/behavior QA.
"""
from pathlib import Path
import ast
import hashlib
import json
import re
import sys

R=Path(__file__).resolve().parents[1]
active=json.loads((R/'reference/active-version.json').read_text())['port_source_version'].split('.')[1]
config=Path(sys.argv[1]) if len(sys.argv)>1 else Path('tools/source_round'+active+'.json')
assert not config.is_absolute() and '..' not in config.parts
c=json.loads((R/config).read_text());n=c['round'];q=R/'qa';checks=0
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def need(ok,why):
    global checks
    checks+=1
    if not ok:raise AssertionError(why)

need(c['validation_mode']=='static-only' and 'extraction_command' not in c,'explicit no-build policy')
need(c['not_run'].startswith('NO_COMPILATION_BY_USER'),'native QA must not be reported as PASS')
baseline=json.loads((q/('baseline'+n+'.json')).read_text());changed=set();roots={'src','tests','tools','assets','reference'}
for name,digest in baseline.items():
    p=R/name
    if name.startswith('bin/'):
        if (R/'bin').exists():need(p.is_file() and sha(p)==digest,'protected binary '+name)
        continue
    if name.split('/')[0] not in roots and p.suffix not in {'.md','.json','.sh'} and p.name!='Makefile':
        if p.exists():need(sha(p)==digest,'protected other root '+name)
        continue
    need(p.is_file(),'missing baseline '+name)
    if sha(p)!=digest:changed.add(name)
need(changed==set(c['allowed_changes']),'existing changes '+str(sorted(changed)))
added={str(p.relative_to(R))for d in roots for p in(R/d).rglob('*')if p.is_file()and'__pycache__'not in p.parts and str(p.relative_to(R))not in baseline}
need(added==set(c['allowed_additions']),'additions '+str(sorted(added)))
if (R/'bin').exists():need({str(p.relative_to(R))for p in(R/'bin').rglob('*')if p.is_file()}=={p for p in baseline if p.startswith('bin/')},'no new binary')
review=json.loads((q/c['static_contract']).read_text())
for name in review['python']:
    ast.parse((R/name).read_text(),filename=name);need(True,'Python AST '+name)
pattern=r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\''
for name in review['cxx']:
    p=R/name;text=p.read_text()
    for inc in re.findall(r'^\s*#include\s+"([^"]+)"',text,re.M):need((p.parent/inc).is_file(),'local include '+name+' '+inc)
    clean=re.sub(pattern,'',text);stack=[];pairs={')':'(',']':'[','}':'{'}
    for ch in clean:
        if ch in '([{':stack.append(ch)
        elif ch in ')]}':
            need(bool(stack)and stack[-1]==pairs[ch],'lexical delimiter '+name);stack.pop()
    need(not stack,'closed delimiters '+name)
for proof in review['fragments']:
    text=(R/proof['file']).read_text();fragment=text[text.index(proof['start']):(text.index(proof['end']) if proof['end'] else len(text))]
    need(hashlib.sha256(fragment.encode()).hexdigest()==proof['sha256'],'unchanged fragment '+proof['file'])
for name,tokens in review['required_tokens'].items():
    text=(R/name).read_text()
    for token in tokens:need(token in text,'review marker '+name+': '+token)
# Numeric member coverage from the declaration-only prefixes. Explicit schema
# inventory, not C++ reflection; unsupported future syntax must fail for review.
def doubles(file,start,end):
    text=(R/file).read_text();part=text[text.index(start):text.index(end,text.index(start))];out=set()
    for match in re.finditer(r'\bdouble\s+([^;{}]+);',part):
        for item in match[1].split(','):
            member=item.strip().split('=')[0].strip()
            need(bool(re.fullmatch(r'[A-Za-z_]\w*',member)),'manual member review needed '+member)
            out.add(member)
    return out
for table in review['member_tables']:
    declared=set()
    for part in table['sources']:declared|=doubles(*part)
    schema=(R/table['schema_file']).read_text();rows=re.findall(r'\{"(\w+)",&ship::'+table['class']+r'::(\w+)\}',schema)
    need(all(a==b for a,b in rows),'member label mismatch')
    need(len(rows)==len(set(a for a,b in rows)),'duplicate member labels')
    need(set(a for a,b in rows)==declared,'schema numeric member coverage '+table['class'])
for folder in review['fixture_manifests']:
    p=R/'reference'/folder;m=json.loads((p/'manifest.json').read_text())
    for name,digest in m['files'].items():need(sha(p/name)==digest,'fixture '+name)
    for name,digest in m['source'].items():
        source=R/'reference/original-1.6.11/src/game'/name if folder=='ship-flight-1.6.11' else R/name
        need(sha(source)==digest,'original authority '+name)
print('ROUND'+n+'_STATIC_ONLY_PASS checks='+str(checks)+' CXX_COMPILE=NOT_RUN NATIVE_TESTS=NOT_RUN SANITIZERS=NOT_RUN NO_SUBPROCESS=1')
