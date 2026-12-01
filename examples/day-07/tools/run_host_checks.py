#!/usr/bin/env python3
"""Compile and exercise the real common C policy; validate pack structure and command scripts."""
import ast, pathlib, subprocess,tempfile,json,csv
B=pathlib.Path(__file__).resolve().parents[1]
for f in (B/'tools').glob('*.py'):ast.parse(f.read_text(),filename=str(f))
with tempfile.TemporaryDirectory(prefix='td-day7-tests-') as tmp:
 exe=pathlib.Path(tmp)/'logic-test'
 subprocess.run(['gcc','-std=c11','-Wall','-Wextra','-Werror','-fsanitize=undefined',
  '-I',str(B/'common/include'),str(B/'common/src/td_logic.c'),str(B/'tests/host_logic_test.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
 r=subprocess.run(['python3',str(B/'tools/decode_telemetry.py'),'785634121efbffff'],capture_output=True,text=True,check=True)
 assert json.loads(r.stdout)['temp_mC']==-1250
 for path in B.rglob('*'):
  if path.is_file() and path.suffix in {'.pem','.key'}:raise AssertionError('Private-key-shaped file in pack: '+str(path))
 for row in csv.DictReader((B/'SLIDE_CODE_MAP.csv').open()):
  if row['source']:
   for path in row['source'].split(';'):
    assert (B/path).is_file(),path
print('PASS: source map, Python syntax, payload decoder and no PEM/key files')
