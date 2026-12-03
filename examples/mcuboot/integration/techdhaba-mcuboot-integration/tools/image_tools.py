"""Host image parser; supports unencrypted conventional MCUboot image format."""
import struct
from pathlib import Path
MAGIC = 0x96F3B83D

def image_info(blob):
    if len(blob) < 32:
        raise ValueError('image shorter than MCUboot header')
    magic, load, header, protected, payload, flags = struct.unpack_from('<IIHHII', blob)
    if magic != MAGIC or header < 32 or payload == 0 or header + payload > len(blob):
        raise ValueError('invalid image header/bounds')
    if flags != 0:
        raise ValueError('this lab accepts conventional unencrypted image flags=0 only')
    major, minor, revision, build = struct.unpack_from('<BBHI', blob, 20)
    return dict(header_size=header, payload_size=payload, protected_size=protected,
                version=f'{major}.{minor}.{revision}+{build}')

def corrupt(source, destination):
    src, dst = Path(source), Path(destination)
    if src.resolve() == dst.resolve():
        raise ValueError('output must differ from original')
    blob = bytearray(src.read_bytes())
    info = image_info(blob)
    blob[info['header_size'] + info['payload_size'] // 2] ^= 1
    dst.write_bytes(blob)
    return info
