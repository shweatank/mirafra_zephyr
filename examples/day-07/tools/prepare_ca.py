#!/usr/bin/env python3
"""Convert a user-selected public CA certificate PEM into C string literals."""
import argparse,json,pathlib
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('pem',type=pathlib.Path);p.add_argument('output',type=pathlib.Path)
a=p.parse_args();text=a.pem.read_text(encoding='ascii')
if 'PRIVATE KEY' in text:raise SystemExit('Expected a public CA certificate, not a private key')
if '-----BEGIN CERTIFICATE-----' not in text or '-----END CERTIFICATE-----' not in text:
 raise SystemExit('No PEM certificate found')
a.output.parent.mkdir(parents=True,exist_ok=True)
a.output.write_text('\n'.join(json.dumps(line+'\n') for line in text.splitlines())+'\n')
print('Wrote public certificate include:',a.output)
