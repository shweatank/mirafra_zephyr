#!/usr/bin/env python3
"""Send length-checked chunks to the custom shell writer; install pyserial first."""
import argparse
import hashlib
import time
from pathlib import Path
from image_tools import image_info
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--port',required=True);p.add_argument('--baud',type=int,default=115200)
p.add_argument('image',type=Path);p.add_argument('--stop-after',type=int)
a=p.parse_args()
b=a.image.read_bytes();image_info(b)
if a.stop_after is not None and not 0<a.stop_after<len(b):p.error('stop-after must lie inside image')
import serial
with serial.Serial(a.port,a.baud,timeout=.1) as port:
    def command(text, token, timeout=30):
        port.reset_input_buffer()
        port.write((text+'\r\n').encode());port.flush()
        deadline=time.monotonic()+timeout;rx=bytearray()
        while time.monotonic()<deadline:
            rx.extend(port.read(1024))
            if token.encode() in rx:return
        raise RuntimeError(f'no acknowledgement for {text[:32]}: {rx[-400:]!r}')
    command(f'dfu begin {len(b)} {hashlib.sha256(b).hexdigest()}', 'DFU_OK BEGIN')
    limit=a.stop_after or len(b)
    for offset in range(0,limit,128):
        chunk=b[offset:min(offset+128,limit)]
        command(f'dfu data {offset} {chunk.hex()}', f'DFU_OK DATA {offset+len(chunk)}')
    if a.stop_after:
        print('Stopped intentionally; no finish, pending request or reset sent.')
    else:
        command('dfu finish', 'DFU_OK FINISH')
        print('Transfer verified and marked TEST; use lab reset, then check and confirm App2.')
