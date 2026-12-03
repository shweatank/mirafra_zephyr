#!/usr/bin/env python3
"""Build one variant from an initialized Zephyr v4.2.0 workspace."""
import argparse
import os
import subprocess
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--board', default='nrf52840dk/nrf52840')
p.add_argument('--variant', choices=['app1', 'app2'], required=True)
p.add_argument('--feature', action='append', choices=['ble', 'settings', 'custom', 'fail'], default=[])
p.add_argument('--key', type=Path, required=True, help='ECDSA P256 lab private key; never committed')
p.add_argument('--antirollback', action='store_true', help='Separate OVERWRITE-ONLY provisioning experiment')
p.add_argument('--out', type=Path)
p.add_argument('--dry-run', action='store_true')
a = p.parse_args()
if not a.key.is_file(): p.error('generate the lab key first')
if 'custom' in a.feature and a.board != 'nrf52840dk/nrf52840': p.error('custom geometry is restricted to the reference nRF52840 DK')
if 'custom' in a.feature and a.antirollback: p.error('custom writer is restricted to MOVE swap')
if 'fail' in a.feature and a.variant == 'app1': p.error('failure profile is for an App2 trial')
base = os.environ.get('ZEPHYR_BASE')
if not base: p.error('source zephyr/zephyr-env.sh in an initialized Zephyr v4.2.0 workspace')
version = Path(base, 'VERSION').read_text()
if not all(line in version for line in ['VERSION_MAJOR = 4', 'VERSION_MINOR = 2', 'PATCHLEVEL = 0']):
    p.error('this repository targets Zephyr 4.2.0; use the pinned workspace')
out = (a.out or ROOT / ('build-' + a.variant + '-' + '-'.join(a.feature or ['serial']))).resolve()
profiles = [ROOT / 'firmware/profiles' / (a.variant + '.conf')]
profiles += [ROOT / 'firmware/profiles' / (v + '.conf') for v in a.feature]
if a.antirollback: profiles.append(ROOT / 'firmware/profiles/antirollback-app.conf')
cmd = ['west', 'build', '--sysbuild', '-p', 'always', '-b', a.board, '-d', str(out),
       str(ROOT / 'firmware'), '--', '-DEXTRA_CONF_FILE=' + ';'.join(map(str, profiles)),
       '-DSB_CONFIG_BOOT_SIGNATURE_KEY_FILE=' + str(a.key.resolve())]
if a.antirollback:
    cmd += ['-DSB_CONFIG_MCUBOOT_MODE_OVERWRITE_ONLY=y', '-DSB_CONFIG_MCUBOOT_MODE_SWAP_USING_MOVE=n',
            '-Dmcuboot_EXTRA_CONF_FILE=' + str(ROOT / 'firmware/sysbuild/mcuboot-antirollback.conf')]
print(' '.join(cmd), flush=True)
if not a.dry_run:
    subprocess.run(cmd, check=True)
    for path in out.rglob('zephyr.signed.bin'): print('SIGNED APPLICATION:', path)
