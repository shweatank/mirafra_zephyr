#!/usr/bin/env python3
"""Run portable production-helper tests, manifest negative tests and source-map checks."""
import ast,csv,json,pathlib,subprocess,sys,tempfile
B=pathlib.Path(__file__).resolve().parents[1]
for f in (B/'tools').glob('*.py'):ast.parse(f.read_text(),filename=str(f))
with tempfile.TemporaryDirectory(prefix='td-day8-check-') as tmp:
    root=pathlib.Path(tmp);exe=root/'policy-test'
    subprocess.run(['gcc','-std=c11','-Wall','-Wextra','-Werror','-fsanitize=undefined','-I',str(B/'common/include'),str(B/'common/src/td_policy.c'),str(B/'tests/host_policy_test.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
    data=root/'evidence.txt';data.write_text('test evidence\n');manifest=root/'manifest.json'
    cmd=[sys.executable,str(B/'tools/package_manifest.py')]
    subprocess.run(cmd+['create','--root',str(root),'--out',str(manifest),str(data)],check=True)
    subprocess.run(cmd+['verify','--root',str(root),'--manifest',str(manifest)],check=True)
    data.write_text('modified evidence\n')
    bad=subprocess.run(cmd+['verify','--root',str(root),'--manifest',str(manifest)],capture_output=True,text=True)
    assert bad.returncode!=0,'Changed evidence was accepted'
    m=json.loads(manifest.read_text());m['files'][0]['path']='../outside.txt';manifest.write_text(json.dumps(m))
    bad=subprocess.run(cmd+['verify','--root',str(root),'--manifest',str(manifest)],capture_output=True,text=True)
    assert bad.returncode!=0,'Out-of-root path was accepted'
for row in csv.DictReader((B/'SLIDE_CODE_MAP.csv').open()):assert (B/row['source']).is_file(),row['source']
print('PASS: altered-file rejection, path checks, Python syntax and all slide-code links')
