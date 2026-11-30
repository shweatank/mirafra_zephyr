#!/usr/bin/env python3
"""Explicit, fail-fast MCUmgr workflow. No shell command interpolation."""
import argparse
import json
import subprocess
import sys
import time
from pathlib import Path
from image_tools import corrupt

def run_command(cmd, dry=False):
    print(json.dumps(cmd), flush=True)
    if not dry:
        subprocess.run(cmd, check=True)

def activate(connection, image_hash, permanent=False, dry=False):
    if len(image_hash) != 64 or any(c not in '0123456789abcdefABCDEF' for c in image_hash):
        raise ValueError('provide the actual 64-character SHA256 from image list')
    mode = 'confirm' if permanent else 'test'
    run_command(['mcumgr', '-c', connection, 'image', mode, image_hash], dry)
    run_command(['mcumgr', '-c', connection, 'reset'], dry)

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--connection', default='dev')
    p.add_argument('--dry-run', action='store_true')
    sub = p.add_subparsers(dest='op', required=True)
    q = sub.add_parser('upload'); q.add_argument('image', type=Path)
    sub.add_parser('list')
    q = sub.add_parser('activate'); q.add_argument('hash'); q.add_argument('--permanent', action='store_true')
    sub.add_parser('confirm'); sub.add_parser('reset')
    q = sub.add_parser('corrupt'); q.add_argument('source'); q.add_argument('destination')
    q = sub.add_parser('interrupt'); q.add_argument('image', type=Path); q.add_argument('--after', type=float, default=1)
    a = p.parse_args()
    prefix = ['mcumgr', '-c', a.connection]
    if a.op == 'corrupt':
        if a.dry_run: print(f'Would corrupt {a.source} into {a.destination}')
        else: print(corrupt(a.source, a.destination))
        return
    if a.op == 'activate': activate(a.connection, a.hash, a.permanent, a.dry_run); return
    if a.op in ('upload', 'interrupt'):
        if not a.image.is_file(): p.error('image file does not exist')
        cmd = prefix + ['image', 'upload', str(a.image)]
        if a.op == 'upload': run_command(cmd, a.dry_run); return
        if a.after <= 0: p.error('--after must be positive')
        print(json.dumps(cmd), flush=True)
        if a.dry_run: return
        proc = subprocess.Popen(cmd)
        try:
            try:
                rc = proc.wait(timeout=a.after)
            except subprocess.TimeoutExpired:
                proc.terminate()
                try: proc.wait(timeout=3)
                except subprocess.TimeoutExpired: proc.kill(); proc.wait()
                print('Upload process interrupted; no test request or reset was sent.')
            else:
                raise RuntimeError(f'Upload exited early (rc={rc}); interruption was not demonstrated')
        finally:
            if proc.poll() is None: proc.kill(); proc.wait()
        return
    tail = {'list': ['image', 'list'], 'confirm': ['image', 'confirm'], 'reset': ['reset']}[a.op]
    run_command(prefix + tail, a.dry_run)
if __name__ == '__main__': main()
