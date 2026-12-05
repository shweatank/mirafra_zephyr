#!/usr/bin/env python3
"""Build the signed STM32F407 MCUboot/application pair with sysbuild."""
import argparse,hashlib,json,os,subprocess
from pathlib import Path
from validate_native import digest

def main():
 ap=argparse.ArgumentParser();ap.add_argument('--workspace',type=Path,required=True);ap.add_argument('--sdk',type=Path,required=True);ap.add_argument('--build-root',type=Path,required=True);a=ap.parse_args()
 train=Path(__file__).resolve().parents[1];repo=train.parent;root=train/'36-mcuboot'
 logs=train/'validation/boot-logs';logs.mkdir(exist_ok=True)
 modules=[a.workspace/p for p in ['modules/hal/cmsis','modules/hal/cmsis_6','modules/hal/stm32','modules/crypto/mbedtls','modules/lib/zcbor','bootloader/mcuboot']]
 env=os.environ.copy();env.update(ZEPHYR_BASE=str(a.workspace/'zephyr'),ZEPHYR_TOOLCHAIN_VARIANT='zephyr',ZEPHYR_SDK_INSTALL_DIR=str(a.sdk))
 groups={}
 for p in [root/'examples'/s for s in ['minimal','practical']]+[root/'solutions'/f'exercise-{n:02d}'/'reference' for n in [1,2,3]]:
  h=digest(p);groups.setdefault(h,{'src':p,'paths':[]})['paths'].append(str(p.relative_to(repo)))
 results=[]
 for h,g in groups.items():
  b=a.build_root/h[:12];cmd=['cmake','-S',str(a.workspace/'zephyr/share/sysbuild'),'-B',str(b),'-GNinja','-DAPP_DIR='+str(g['src']),'-DBOARD=stm32f4_disco','-DZEPHYR_MODULES='+';'.join(map(str,modules))]
  r={'hash':h,'paths':g['paths'],'configure_command':cmd,'board':'stm32f4_disco','physical_execution':False}
  cp=subprocess.run(cmd,env=env,capture_output=True,text=True,timeout=120);(logs/f'{h[:12]}-configure.txt').write_text(cp.stdout+cp.stderr);r['configure_rc']=cp.returncode
  if cp.returncode:r['status']='configure-failed';results.append(r);continue
  cmd=['cmake','--build',str(b),'-j','4'];r['build_command']=cmd
  cp=subprocess.run(cmd,env=env,capture_output=True,text=True,timeout=240);(logs/f'{h[:12]}-build.txt').write_text(cp.stdout+cp.stderr);r['build_rc']=cp.returncode
  if cp.returncode:r['status']='build-failed';results.append(r);continue
  bins=list(b.glob('*/zephyr/zephyr.signed.bin'))
  r['signed_artifacts']=[{'name':str(f.relative_to(b)),'size':f.stat().st_size,'sha256':hashlib.sha256(f.read_bytes()).hexdigest()} for f in bins]
  r['status']='built-and-signed' if bins else 'missing-signed-image'
  if bins:
   verify=['python',str(a.workspace/'bootloader/mcuboot/scripts/imgtool.py'),'verify','-k',str(a.workspace/'bootloader/mcuboot/root-rsa-2048.pem'),str(bins[0])]
   cp=subprocess.run(verify,text=True,capture_output=True,timeout=30)
   r['signature_verify_command']=verify;r['signature_verify_rc']=cp.returncode;r['signature_verify_output']=cp.stdout+cp.stderr
   if cp.returncode:r['status']='signature-verification-failed'
  # Retain non-secret resolved evidence for both images, excluding binaries and keys.
  for label in ['mcuboot',g['src'].name]:
   for f in ['zephyr/.config','zephyr/zephyr.dts']:
    p=b/label/f
    if p.exists():(logs/f'{h[:12]}-{label}-{Path(f).name.lstrip(".")}').write_text(p.read_text())
  results.append(r);print(h[:12],r['status'],flush=True)
 d={'zephyr':'v4.2.0','sdk':'0.17.2','unique_builds':len(results),'built_and_signed':sum(r['status']=='built-and-signed' for r in results),'physical_execution':False,'rollback_tested':False,'results':results}
 (train/'validation/boot-results.json').write_text(json.dumps(d,indent=2)+'\n');return 0 if d['built_and_signed']==len(results) else 1
if __name__=='__main__':raise SystemExit(main())
