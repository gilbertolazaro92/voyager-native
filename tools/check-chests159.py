#!/usr/bin/env python3
"""159 uses the common158 matrix, isolated by explicit plan/baseline/corpus."""
from pathlib import Path
import runpy,sys
sys.argv.append('159')
runpy.run_path(str(Path(__file__).with_name('check-rooms158.py')),run_name='__main__')
