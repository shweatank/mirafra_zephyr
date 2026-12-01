#!/usr/bin/env python3
"""Build v1/v2 signed candidates from isolated source copies. Requires a Zephyr 4.2 west workspace."""
import argparse, pathlib, re, shutil, subprocess, sys
P=pathlib.Path
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--workspace',type=P,required=True)
p.add_argument('--board',default='nrf52840dk/nrf52840')
p.add_argument('--version',default='1.0.0')
p.add_argument('--key',type=P,required=True)
p.add_argument('--build-dir',type=P,required=True)
p.add_argument('--fail-health',action='store_true')
p.add_argument('--flash',action='store_true',help='Initial install only; never use for an OTA candidate')
a=p.parse_args()
if not re.fullmatch(r'\d+\.\d+\.\d+',a.version):p.error('version must be MAJOR.MINOR.PATCH')
ws=a.workspace.resolve();out=a.build_dir.resolve();key=a.key.resolve()
if not key.is_file():p.error('Generate a disposable local ECDSA key first; see SETUP.md')
if not (ws/'bootloader/mcuboot/scripts/imgtool.py').is_file():p.error('workspace must include MCUboot; run west update')
source=out.parent/(out.name+'-source')/'day7_smp'
if source==out or out in source.parents:p.error('build-dir cannot contain its source staging directory')
source.mkdir(parents=True,exist_ok=True)
shutil.copytree(P(__file__).resolve().parents[1]/'01_signed_ota',source,dirs_exist_ok=True)
major,minor,patch=map(int,a.version.split('.'))
(source/'VERSION').write_text(f'VERSION_MAJOR = {major}\nVERSION_MINOR = {minor}\nPATCHLEVEL = {patch}\nVERSION_TWEAK = 0\nEXTRAVERSION =\n')
cmd=['west','build','--sysbuild','-p','always','-d',str(out),'-b',a.board,str(source),'--',
 '-DSB_CONFIG_BOOT_SIGNATURE_TYPE_ECDSA_P256=y',f'-DSB_CONFIG_BOOT_SIGNATURE_KEY_FILE={key}']
if a.fail_health:cmd.append('-DEXTRA_CONF_FILE=fail-health.conf')
print('Building',a.version,'for',a.board,flush=True);subprocess.run(cmd,cwd=ws,check=True)
images=list(out.glob('*/zephyr/zephyr.signed.bin'))
for image in images:
 print('Candidate:',image)
 subprocess.run([sys.executable,str(ws/'bootloader/mcuboot/scripts/imgtool.py'),'verify','-k',str(key),str(image)],check=True)
if not images:raise SystemExit('No signed image found; inspect domains.yaml and build configuration')
if a.flash:subprocess.run(['west','flash','-d',str(out)],cwd=ws,check=True)
