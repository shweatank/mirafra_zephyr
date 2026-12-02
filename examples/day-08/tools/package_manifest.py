#!/usr/bin/env python3
"""Create or verify an explicit release-file integrity manifest. Not a signature."""
import argparse,hashlib,json,pathlib,sys
P=pathlib.Path
def contained(root,path):
    resolved=path.resolve(strict=True)
    if not resolved.is_relative_to(root):raise ValueError('File escapes selected root: '+str(path))
    if not resolved.is_file():raise ValueError('Not a regular file: '+str(path))
    return resolved
def record(root,path):
    resolved=contained(root,path);data=resolved.read_bytes()
    return {'path':resolved.relative_to(root).as_posix(),'bytes':len(data),'sha256':hashlib.sha256(data).hexdigest()}
def main(argv=None):
    p=argparse.ArgumentParser(description=__doc__);sub=p.add_subparsers(dest='command',required=True)
    c=sub.add_parser('create');c.add_argument('--root',type=P,required=True);c.add_argument('--out',type=P,required=True);c.add_argument('files',nargs='+',type=P)
    v=sub.add_parser('verify');v.add_argument('--root',type=P,required=True);v.add_argument('--manifest',type=P,required=True)
    a=p.parse_args(argv);root=a.root.resolve(strict=True)
    try:
        if a.command=='create':
            entries=sorted((record(root,path) for path in a.files),key=lambda x:x['path'])
            if len({e['path'] for e in entries})!=len(entries):raise ValueError('Duplicate input file')
            if a.out.resolve() in [contained(root,path) for path in a.files]:raise ValueError('Manifest cannot include itself')
            a.out.parent.mkdir(parents=True,exist_ok=True)
            a.out.write_text(json.dumps({'schema':1,'files':entries},indent=2)+'\n')
            print('Created manifest with',len(entries),'files');return 0
        m=json.loads(a.manifest.read_text())
        if m.get('schema')!=1 or not isinstance(m.get('files'),list):raise ValueError('Unsupported manifest schema')
        seen=set()
        for expected in m['files']:
            rel=P(expected['path'])
            if rel.is_absolute() or '..' in rel.parts or rel.as_posix() in seen:raise ValueError('Invalid or duplicate relative path')
            seen.add(rel.as_posix());actual=record(root,root/rel)
            if actual!=expected:raise ValueError('Integrity mismatch: '+str(rel))
        print('PASS:',len(m['files']),'files match their recorded lengths and SHA-256');return 0
    except (OSError,ValueError,KeyError,TypeError) as err:
        print('FAIL:',err,file=sys.stderr);return 1
if __name__=='__main__':raise SystemExit(main())
