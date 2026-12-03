#!/usr/bin/env python3
"""Coordinate an externally controlled power relay; defaults to a non-executing plan."""
import argparse
import json
import subprocess
import time
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--connection',default='dev')
p.add_argument('--off-command',type=json.loads,required=True,help='JSON argv list, e.g. ["relayctl","off"]')
p.add_argument('--on-command',type=json.loads,required=True)
p.add_argument('--delay-ms',type=int,default=100)
p.add_argument('--arm',action='store_true')
a=p.parse_args()
for cmd in (a.off_command,a.on_command):
    if not isinstance(cmd,list) or not cmd or not all(isinstance(x,str) for x in cmd):p.error('commands must be JSON arrays of strings')
if not 0<=a.delay_ms<=60000:p.error('delay must be 0..60000 ms')
print(json.dumps({'reset':['mcumgr','-c',a.connection,'reset'], 'delay_ms':a.delay_ms,
                  'off':a.off_command,'on':a.on_command,'armed':a.arm}))
if a.arm:
    # Begin only AFTER a complete App2 upload and an explicit test request.
    subprocess.run(['mcumgr','-c',a.connection,'reset'],check=True)
    time.sleep(a.delay_ms/1000)
    try:
        subprocess.run(a.off_command,check=True,timeout=10)
        time.sleep(1)
    finally:
        subprocess.run(a.on_command,check=True,timeout=10)
    print('Capture boot logs; timing alone does not prove the cut occurred during swap.')
