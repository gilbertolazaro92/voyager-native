#!/usr/bin/env python3
"""Integrity-only check for reference transition; not native1.6.11 gameplay QA."""
from pathlib import Path
import json,hashlib
R=Path(__file__).resolve().parents[1]
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
a=json.loads((R/'reference/active-version.json').read_text());assert a['version']=='1.6.11'and a['scope']=='REFERENCE_SWITCH_ONLY_NATIVE_DELTA_PENDING'
m=json.loads((R/'qa/reference-1.6.11-integrity.json').read_text())
for n,h in m['preserved_preexisting'].items():assert(R/n).is_file()and sha(R/n)==h,n
for n,h in m['new_reference'].items():assert(R/n).is_file()and sha(R/n)==h,n
assert json.loads((R/a['source_directory']/'package.json').read_text())['version']=='1.6.11'
for n in ['reference-1.6.11-syntax-errors.log','reference-1.6.11-build-errors.log','reference-1.6.11-smoke-built-errors.log']:assert not(R/'qa'/n).read_bytes(),n
assert 'TODAS LAS PRUEBAS PASARON'in(R/'qa/reference-1.6.11-smoke-built.log').read_text()
print('REFERENCE_1_6_11_INTEGRITY_PASS native_sources_tests_assets_runtimes_and_legacy_reference=UNCHANGED mining_delta=PENDING')
