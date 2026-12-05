#!/usr/bin/env python3
"""Compile STM32F407 teaching projects without claiming physical execution."""
import argparse, concurrent.futures, json, os, subprocess
from pathlib import Path
from validate_native import digest

def main():
 ap=argparse.ArgumentParser();ap.add_argument('--workspace',type=Path,required=True);ap.add_argument('--sdk',type=Path,required=True);ap.add_argument('--build-root',type=Path,required=True);ap.add_argument('--jobs',type=int,default=3);ap.add_argument('--resume',action='store_true');a=ap.parse_args()
 train=Path(__file__).resolve().parents[1];repo=train.parent
 logs=train/'validation/arm-logs';logs.mkdir(exist_ok=True)
 modules=[a.workspace/'modules/hal'/x for x in ['cmsis','cmsis_6','stm32']]
 env=os.environ.copy();env.update(ZEPHYR_BASE=str(a.workspace/'zephyr'),ZEPHYR_TOOLCHAIN_VARIANT='zephyr',ZEPHYR_SDK_INSTALL_DIR=str(a.sdk))
 groups={};old={}
 if a.resume and (train/'validation/arm-results.json').exists():old={r['hash']:r for r in json.loads((train/'validation/arm-results.json').read_text())['results'] if r['status']=='built'}
 for t in json.loads((train/'curriculum.json').read_text()):
  if t['board']!='stm32f4_disco' or t['slug']=='mcuboot':continue
  root=train/t['folder']
  for p in [root/'examples'/f for f in ['minimal','practical']]+[root/'solutions'/f'exercise-{n:02d}'/'reference' for n in [1,2,3]]:
   h=digest(p);groups.setdefault(h,{'src':p,'paths':[]})['paths'].append(str(p.relative_to(repo)))
 def work(item):
  h,g=item;p=g['src'];b=a.build_root/h[:12]
  if h in old:r=old[h];r['paths']=g['paths'];return r
  mods=modules+([p/'module'] if (p/'module/zephyr/module.yml').exists() else [])
  cmd=['cmake','-S',str(p),'-B',str(b),'-GNinja','-DBOARD=stm32f4_disco','-DZEPHYR_MODULES='+';'.join(str(x) for x in mods)]
  r={'hash':h,'paths':g['paths'],'board':'stm32f4_disco','configure_command':cmd,'hardware_tested':False,'simulator_tested':False}
  try:
   cp=subprocess.run(cmd,env=env,text=True,capture_output=True,timeout=120);r['configure_rc']=cp.returncode;(logs/f'{h[:12]}-configure.txt').write_text(cp.stdout+cp.stderr)
   if cp.returncode:r['status']='configure-failed'
   else:
    cmd=['cmake','--build',str(b),'-j','3'];r['build_command']=cmd
    cp=subprocess.run(cmd,env=env,text=True,capture_output=True,timeout=180);r['build_rc']=cp.returncode;(logs/f'{h[:12]}-build.txt').write_text(cp.stdout+cp.stderr);r['status']='built' if cp.returncode==0 else 'build-failed'
  except Exception as e:r['status']='runner-error';r['error']=str(e)
  print(h[:12],r['status'],g['paths'][0],flush=True);return r
 with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:results=list(pool.map(work,groups.items()))
 d={'zephyr':'v4.2.0','zephyr_commit':'413b789deb391d3a37d06b463288a5fe765ee57e','sdk':'0.17.2','unique_builds':len(results),'project_paths':sum(len(r['paths']) for r in results),'built':sum(r['status']=='built' for r in results),'physical_execution':False,'results':results}
 (train/'validation/arm-results.json').write_text(json.dumps(d,indent=2)+'\n');print(json.dumps({k:v for k,v in d.items() if k!='results'},indent=2))
 return 0 if d['built']==d['unique_builds'] else 1
if __name__=='__main__':raise SystemExit(main())
