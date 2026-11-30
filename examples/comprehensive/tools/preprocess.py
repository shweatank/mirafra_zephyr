"""Replay one actual compilation as preprocessing. Usage: preprocess.py BUILD SOURCE_SUFFIX."""
import json,pathlib,shlex,subprocess,sys
build=pathlib.Path(sys.argv[1]);suffix=sys.argv[2]
entries=json.loads((build/'compile_commands.json').read_text())
matches=[e for e in entries if e['file'].endswith(suffix)]
if len(matches)!=1: raise SystemExit(f"Expected one compilation entry, found {len(matches)}")
e=matches[0];args=e.get('arguments') or shlex.split(e['command']);out=[];i=0
while i<len(args):
 a=args[i]
 if a in ['-o','-MF','-MT','-MQ']:i+=2;continue
 if a in ['-c','-MD','-MMD','-MP']:i+=1;continue
 out.append(a);i+=1
out.append('-E')
raise SystemExit(subprocess.run(out,cwd=e['directory']).returncode)
