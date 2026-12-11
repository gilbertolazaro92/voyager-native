#!/usr/bin/env python3
"""160 selects its own plan, original oracle, baseline159 and risk matrix."""
from pathlib import Path
import runpy,sys
sys.argv.append('160')
runpy.run_path(str(Path(__file__).with_name('check-rooms158.py')),run_name='__main__')
