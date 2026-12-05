#!/usr/bin/env python3
"""Compile FRDM-RW612 examples using the release-pinned NXP HAL and blobs."""
import argparse,concurrent.futures,hashlib,json,os,subprocess
from pathlib import Path
from validate_native import digest

def main():
 ap=argparse.ArgumentParser();ap.add_argument('--workspace',type=Path,required=True);ap.add_argument('--sdk',type=Path,required=True);ap.add_argument('--build-root',type=Path,required=True);a=ap.parse_args()
 train=Path(__file__).resolve().parents[1];repo=train.parent;root=train/'33-ble';logs=train/'validation/ble-logs';logs.mkdir(exist_ok=True)
 mods=[a.workspace/p for p in ['modules/hal/cmsis','modules/hal/cmsis_6','modules/hal/nxp','modules/crypto/mbedtls']]
 env=os.environ.copy();env.update(ZEPHYR_BASE=str(a.workspace/'zephyr'),ZEPHYR_TOOLCHAIN_VARIANT='zephyr',ZEPHYR_SDK_INSTALL_DIR=str(a.sdk))
 groups={}
 for p in [root/'examples'/s for s in ['minimal','practical']]+[root/'solutions'/f'exercise-{n:02d}'/'reference' for n in [1,2,3]]:
  h=digest(p);groups.setdefault(h,{'src':p,'paths':[]})['paths'].append(str(p.relative_to(repo)))
 def work(item):
  h,g=item;b=a.build_root/h[:12]
  cmd=['cmake','-S',str(g['src']),'-B',str(b),'-GNinja','-DBOARD=frdm_rw612','-DZEPHYR_MODULES='+';'.join(map(str,mods))]
  r={'hash':h,'paths':g['paths'],'board':'frdm_rw612','configure_command':cmd,'radio_tested':False,'physical_execution':False}
  cp=subprocess.run(cmd,env=env,text=True,capture_output=True,timeout=120);r['configure_rc']=cp.returncode;(logs/f'{h[:12]}-configure.txt').write_text(cp.stdout+cp.stderr)
  if cp.returncode:r['status']='configure-failed';return r
  cmd=['cmake','--build',str(b),'-j','3'];r['build_command']=cmd
  cp=subprocess.run(cmd,env=env,text=True,capture_output=True,timeout=240);r['build_rc']=cp.returncode;(logs/f'{h[:12]}-build.txt').write_text(cp.stdout+cp.stderr);r['status']='built' if cp.returncode==0 else 'build-failed';print(h[:12],r['status'],flush=True);return r
 with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:results=list(pool.map(work,groups.items()))
 blobs=[]
 for p in (a.workspace/'modules/hal/nxp/zephyr/blobs/rw61x').glob('*ble*.bin'):
  blobs.append({'name':p.name,'sha256':hashlib.sha256(p.read_bytes()).hexdigest()})
 d={'zephyr':'v4.2.0','sdk':'0.17.2','hal_nxp_revision':'7a52cbb7cb56db3a276cbd617db3ea7cc3435d12','unique_builds':len(results),'built':sum(r['status']=='built' for r in results),'project_paths':sum(len(r['paths']) for r in results),'radio_tested':False,'blobs':blobs,'results':results}
 (train/'validation/ble-results.json').write_text(json.dumps(d,indent=2)+'\n');return 0 if d['built']==len(results) else 1
if __name__=='__main__':raise SystemExit(main())
