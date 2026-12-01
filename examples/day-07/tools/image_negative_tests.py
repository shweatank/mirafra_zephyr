#!/usr/bin/env python3
"""Prove local signature verification rejects corruption and a different key. Does not touch hardware."""
import argparse,pathlib,subprocess,sys,tempfile
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--imgtool',type=pathlib.Path,required=True)
p.add_argument('--image',type=pathlib.Path,required=True)
p.add_argument('--key',type=pathlib.Path,required=True)
a=p.parse_args()
def run(*args,valid=True):
 result=subprocess.run([sys.executable,str(a.imgtool),*map(str,args)],capture_output=True,text=True)
 if (result.returncode==0)!=valid:raise SystemExit('Unexpected verification result: '+result.stdout+result.stderr)
run('verify','-k',a.key,a.image)
with tempfile.TemporaryDirectory(prefix='td-day7-negative-') as tmp:
 tmp=pathlib.Path(tmp);wrong=tmp/'wrong-key.pem'
 run('keygen','-k',wrong,'-t','ecdsa-p256')
 run('verify','-k',wrong,a.image,valid=False)
 data=bytearray(a.image.read_bytes())
 if len(data)<64:raise SystemExit('image too short')
 # MCUboot header: little-endian ih_hdr_size at offset 8.
 header_size=int.from_bytes(data[8:10],'little')
 if header_size>=len(data):raise SystemExit('header size is outside the image')
 data[header_size]^=1;bad=tmp/'corrupt.bin';bad.write_bytes(data)
 run('verify','-k',a.key,bad,valid=False)
print('PASS: baseline accepted; wrong key and modified payload rejected locally')
