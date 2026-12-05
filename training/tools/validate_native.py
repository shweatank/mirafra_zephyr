#!/usr/bin/env python3
"""Build/run complete portable examples and changed solution variants.

External build output is required. Results retain real commands and logs. Equal
source/config trees share a build only when their relevant content hash matches.
"""
import argparse, concurrent.futures, hashlib, json, os, re, subprocess, time
from pathlib import Path

def digest(p):
    h=hashlib.sha256()
    for f in sorted(p.rglob('*')):
        if not f.is_file(): continue
        if f.suffix not in {'.c','.h','.conf','.yaml','.yml','.overlay','.dtsi'} and f.name not in {'CMakeLists.txt','Kconfig'}: continue
        h.update(str(f.relative_to(p)).encode()); h.update(f.read_bytes())
    return h.hexdigest()

def main():
    ap=argparse.ArgumentParser(); ap.add_argument('--zephyr',type=Path,required=True)
    ap.add_argument('--build-root',type=Path,required=True);ap.add_argument('--jobs',type=int,default=3)
    ap.add_argument('--solutions',action='store_true'); ap.add_argument('--resume',action='store_true');args=ap.parse_args()
    train=Path(__file__).resolve().parents[1]; repo=train.parent
    args.build_root.mkdir(parents=True,exist_ok=True)
    logs=train/'validation/native-logs';logs.mkdir(parents=True,exist_ok=True)
    topics=json.loads((train/'curriculum.json').read_text())
    groups={}
    previous={}
    if args.resume and (train/'validation/native-results.json').exists():
        previous={r['hash']:r for r in json.loads((train/'validation/native-results.json').read_text())['results'] if r['status']=='passed'}
    for t in topics:
        if not t['native']: continue
        root=train/t['folder']
        paths=[root/'examples'/x for x in ['minimal','practical']]
        if args.solutions: paths += [root/'solutions'/f'exercise-{n:02d}'/'reference' for n in [1,2,3]]
        for p in paths:
            h=digest(p)
            groups.setdefault(h,{'source':p,'paths':[],'slug':t['slug']})['paths'].append(str(p.relative_to(repo)))
    env=os.environ.copy();env.update(ZEPHYR_BASE=str(args.zephyr.resolve()),ZEPHYR_TOOLCHAIN_VARIANT='host')
    def job(item):
        h,g=item; key=h[:12]; b=args.build_root/key; src=g['source']
        if h in previous:
            r=previous[h];r['paths']=g['paths'];return r
        module_list=str(src/'module') if (src/'module/zephyr/module.yml').exists() else ''
        command=['cmake','-S',str(src),'-B',str(b),'-GNinja','-DBOARD=native_sim/native/64','-DZEPHYR_MODULES='+module_list]
        started=time.time();r={'hash':h,'paths':g['paths'],'configure_command':command,'board':'native_sim/native/64','zephyr':'v4.2.0','hardware_tested':False}
        try:
            cfg=subprocess.run(command,env=env,capture_output=True,text=True,timeout=100)
            (logs/f'{key}-configure.txt').write_text(cfg.stdout+cfg.stderr)
            r['configure_rc']=cfg.returncode
            if cfg.returncode: r['status']='configure-failed';return r
            cmd=['cmake','--build',str(b),'-j','3'];r['build_command']=cmd
            build=subprocess.run(cmd,env=env,capture_output=True,text=True,timeout=180)
            (logs/f'{key}-build.txt').write_text(build.stdout+build.stderr);r['build_rc']=build.returncode
            if build.returncode: r['status']='build-failed';return r
            cmd=[str(b/'zephyr/zephyr.exe'),'-no-color','-stop_at=8']
            if g['slug'] in {'storage','capstone'} and ('CONFIG_NVS=y' in (src/'prj.conf').read_text()):
                (b/'lab-flash.bin').unlink(missing_ok=True)
                cmd.append('-flash='+str(b/'lab-flash.bin'))
            r['run_command']=cmd
            run=subprocess.run(cmd,env=env,capture_output=True,text=True,timeout=35)
            output=run.stdout+run.stderr;(logs/f'{key}-run.txt').write_text(output)
            r['run_rc']=run.returncode;r['console']=output
            fatal='CONFIG_TD_INJECT_FATAL=y' in (src/'prj.conf').read_text()
            if fatal:
                r['behavior_check']='intentional-fatal';ok=run.returncode!=0 and 'fatal' in output.lower()
            elif 'CONFIG_ZTEST=y' in (src/'prj.conf').read_text():
                r['behavior_check']='ztest-success';ok=run.returncode==0 and 'PROJECT EXECUTION SUCCESSFUL' in output
            elif g['slug']=='networking':
                r['behavior_check']='echo-match';ok=run.returncode==0 and 'match=1' in output
            elif g['slug']=='storage':
                r['behavior_check']='persistent-roundtrip';ok=run.returncode==0 and ('stored_boot_count=1' in output or 'loaded_threshold=30000' in output)
                second=subprocess.run(cmd,env=env,capture_output=True,text=True,timeout=35)
                (logs/f'{key}-second-run.txt').write_text(second.stdout+second.stderr)
                r['second_console']=second.stdout+second.stderr
                ok=ok and second.returncode==0 and ('stored_boot_count=2' in second.stdout or 'loaded_threshold=31000' in second.stdout)
            elif g['slug']=='capstone' and 'CONFIG_SETTINGS=y' in (src/'prj.conf').read_text():
                r['behavior_check']='capstone-validity-and-persistence';ok=run.returncode==0 and ('invalid=1 dropped=0' in output or 'invalid=1 dropped=6' in output)
                second=subprocess.run(cmd,env=env,capture_output=True,text=True,timeout=35)
                (logs/f'{key}-second-run.txt').write_text(second.stdout+second.stderr)
                r['second_console']=second.stdout+second.stderr
                ok=ok and 'loaded_threshold=31000' in second.stdout
            else:
                r['behavior_check']='bounded-execution-log';ok=run.returncode==0 and 'ASSERTION FAIL' not in output and 'FATAL ERROR' not in output
            r['status']='passed' if ok else 'behavior-check-failed'
        except Exception as e: r['status']='runner-error';r['error']=str(e)
        finally: r['elapsed_s']=round(time.time()-started,2)
        print(key,r['status'],g['paths'][0],flush=True)
        return r
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results=list(pool.map(job,groups.items()))
    data={'zephyr':'v4.2.0','zephyr_commit':'413b789deb391d3a37d06b463288a5fe765ee57e','board':'native_sim/native/64','unique_builds':len(results),'project_paths':sum(len(x['paths']) for x in results),'passed':sum(x['status']=='passed' for x in results),'results':results}
    (train/'validation/native-results.json').write_text(json.dumps(data,indent=2)+'\n')
    print(json.dumps({k:v for k,v in data.items() if k!='results'},indent=2))
    return 0 if all(x['status']=='passed' for x in results) else 1

if __name__=='__main__': raise SystemExit(main())
