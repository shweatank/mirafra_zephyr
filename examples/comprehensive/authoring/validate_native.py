from pathlib import Path
import os,subprocess,json,concurrent.futures,time
R=Path('/workspace/scratch/464b911bdd1c/output/zephyr_masterclass');D=R/'validation';D.mkdir(exist_ok=True)
ids=['01_boot','03_threads','04_mutex','05_msgq','06_zbus','07_workqueue','12_ztest','13_debug','14_edge_pipeline','15_ai_review','17_events','18_fifo','19_ringbuf','20_memory','21_dynamic_threads','22_periodic','23_condvar','24_virtual_driver','29_pipe','30_sensor_capstone','31_poll','32_spinlock']
env=os.environ.copy();env.update(ZEPHYR_BASE='/tmp/techdhaba-zephyr-v4.2.0',ZEPHYR_TOOLCHAIN_VARIANT='host')
def run(slug):
 build='/tmp/td-native-'+slug
 cfg=['python','-m','cmake','-S',str(R/'projects'/slug),'-B',build,'-GNinja','-DBOARD=native_sim/native/64','-DBUILD_VERSION=v4.2.0','-DZEPHYR_MODULES=','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
 a=subprocess.run(cfg,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
 log=a.stdout; result={'project':slug,'target':'native_sim/native/64','configure':a.returncode,'build':None,'run':None}
 if a.returncode==0:
  b=subprocess.run(['python','-m','cmake','--build',build,'-j','2'],env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
  log+='\n'+b.stdout;result['build']=b.returncode
  if b.returncode==0:
   c=subprocess.run([build+'/zephyr/zephyr.exe','-no-color','-stop_at=6'],env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=20)
   result['run']=c.returncode; result['console']=c.stdout
   (D/(slug+'_console.txt')).write_text(c.stdout)
 (D/(slug+'_build.log')).write_text(log)
 return result
results=[]
with concurrent.futures.ThreadPoolExecutor(max_workers=3) as pool:
 for result in pool.map(run,ids):
  results.append(result); print(json.dumps({k:v for k,v in result.items() if k!='console'}),flush=True)
(D/'native_results.json').write_text(json.dumps(results,indent=2))
