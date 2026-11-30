#!/usr/bin/env python3
"""Re-sign original payload with another key or version; never changes MCUboot."""
import argparse
import subprocess
import sys
import tempfile
from pathlib import Path
from image_tools import image_info
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('source', type=Path); p.add_argument('output', type=Path)
p.add_argument('--imgtool', type=Path, required=True); p.add_argument('--key', type=Path, required=True)
p.add_argument('--slot-size', type=lambda x:int(x,0), required=True, help='Actual slot size from generated DTS')
p.add_argument('--version'); p.add_argument('--security-counter', type=int)
a=p.parse_args()
if a.source.resolve()==a.output.resolve(): p.error('do not overwrite original image')
b=a.source.read_bytes(); info=image_info(b)
if a.slot_size<=len(b): p.error('slot must have room for image and trailer')
with tempfile.TemporaryDirectory() as tmp:
    raw=Path(tmp)/'payload.bin'
    raw.write_bytes(b[info['header_size']:info['header_size']+info['payload_size']])
    cmd=[sys.executable,str(a.imgtool),'sign','--key',str(a.key),'--align','4',
         '--header-size',str(info['header_size']),'--pad-header','--slot-size',str(a.slot_size),
         '--version',a.version or info['version']]
    if a.security_counter is not None: cmd += ['--security-counter',str(a.security_counter)]
    cmd += [str(raw),str(a.output)]
    subprocess.run(cmd,check=True)
# New protected TLVs are generated; dependencies from the old file are NOT copied.
# Use only the single-image reference profile for this re-signing exercise.
