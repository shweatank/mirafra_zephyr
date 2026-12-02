#!/usr/bin/env python3
"""Build each Day8 native app/test independently, optionally execute the resulting binaries."""
import argparse,json,os,pathlib,subprocess
P=pathlib.Path;B=P(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--workspace',type=P,required=True);p.add_argument('--build-root',type=P,required=True)
p.add_argument('--run',action='store_true');a=p.parse_args();root=a.build_root.resolve();root.mkdir(parents=True,exist_ok=True)
env=os.environ.copy();env['ZEPHYR_TOOLCHAIN_VARIANT']='host'
names=sorted(x.name for x in B.iterdir() if x.is_dir() and x.name[:2].isdigit())+['tests/driver','tests/policy']
results=[]
for name in names:
    out=root/name;stem=name.replace('/','-')
    cmd=['west','build','-p','always','-b','native_sim/native/64',str(B/name),'-d',str(out),'-o=-j4']
    with (root/(stem+'-build.log')).open('w') as log:r=subprocess.run(cmd,cwd=a.workspace,env=env,stdout=log,stderr=subprocess.STDOUT)
    entry={'app':name,'build_pass':r.returncode==0}
    if a.run and not r.returncode:
        args=[] if name.startswith('tests/') else ['-no-rt','-stop_at=3']
        try:
            r=subprocess.run([str(out/'zephyr/zephyr.exe'),*args],capture_output=True,text=True,timeout=20)
            entry['exit_code']=r.returncode;(root/(stem+'-run.log')).write_text(r.stdout+r.stderr)
        except subprocess.TimeoutExpired:entry['run_timeout']=True
    results.append(entry);print(name,entry,flush=True)
(root/'results.json').write_text(json.dumps(results,indent=2)+'\n')
raise SystemExit(0 if all(x['build_pass'] and not x.get('run_timeout') and x.get('exit_code',0)==0 for x in results) else 1)
