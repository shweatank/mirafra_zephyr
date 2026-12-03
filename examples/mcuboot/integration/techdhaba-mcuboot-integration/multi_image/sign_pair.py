#!/usr/bin/env python3
"""Create reciprocal signed dependency TLVs for two raw, linked image binaries."""
import argparse
import subprocess
import sys
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--imgtool',required=True);p.add_argument('--key',required=True)
p.add_argument('--raw0',required=True);p.add_argument('--raw1',required=True)
p.add_argument('--slot0-size',required=True);p.add_argument('--slot1-size',required=True)
p.add_argument('--header-size',default='0x200');p.add_argument('--out',type=Path,required=True)
a=p.parse_args();a.out.mkdir(parents=True,exist_ok=True)
for index,raw,slot in [(0,a.raw0,a.slot0_size),(1,a.raw1,a.slot1_size)]:
    other=1-index
    subprocess.run([sys.executable,a.imgtool,'sign','--key',a.key,'--align','4',
        '--header-size',a.header_size,'--pad-header','--slot-size',slot,'--version','2.0.0+0',
        '--dependencies',f'({other},2.0.0)',raw,str(a.out/f'image{index}.signed.bin')],check=True)
# Raw binaries must exclude any existing MCUboot header; slot sizes are per-image.
