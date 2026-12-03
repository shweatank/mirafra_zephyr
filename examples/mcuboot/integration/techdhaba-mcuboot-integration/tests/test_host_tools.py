import importlib.util
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from image_tools import corrupt, image_info, MAGIC
import labctl

def fixture():
    b=bytearray(128)
    struct.pack_into('<IIHHII',b,0,MAGIC,0,32,0,80,0)
    struct.pack_into('<BBHI',b,20,2,0,3,4)
    return bytes(b)

class ImageTests(unittest.TestCase):
    def test_version_and_bounds(self):
        i=image_info(fixture());self.assertEqual(i['version'],'2.0.3+4');self.assertEqual(i['payload_size'],80)
    def test_short_header_rejected(self):
        with self.assertRaises(ValueError):image_info(b'\x00'*8)
    def test_bad_magic_rejected(self):
        with self.assertRaises(ValueError):image_info(b'\x00'*128)
    def test_bad_header_size_rejected(self):
        b=bytearray(fixture());struct.pack_into('<H',b,8,8)
        with self.assertRaises(ValueError):image_info(b)
    def test_truncated_payload_rejected(self):
        with self.assertRaises(ValueError):image_info(fixture()[:50])
    def test_encrypted_flags_rejected(self):
        b=bytearray(fixture());struct.pack_into('<I',b,16,4)
        with self.assertRaises(ValueError):image_info(b)
    def test_corruption_changes_one_payload_byte_only(self):
        with tempfile.TemporaryDirectory() as d:
            a=Path(d)/'source.bin';b=Path(d)/'bad.bin';a.write_bytes(fixture())
            corrupt(a,b)
            self.assertEqual(a.read_bytes(),fixture())
            changes=[i for i,(x,y) in enumerate(zip(a.read_bytes(),b.read_bytes())) if x!=y]
            self.assertEqual(changes,[72]);self.assertEqual(b.read_bytes()[:32],a.read_bytes()[:32])
    def test_input_overwrite_refused(self):
        with tempfile.TemporaryDirectory() as d:
            a=Path(d)/'a';a.write_bytes(fixture())
            with self.assertRaises(ValueError):corrupt(a,a)
    def test_bad_hash_rejected_before_commands(self):
        with patch.object(labctl,'run_command') as run:
            with self.assertRaises(ValueError):labctl.activate('dev','bad')
            run.assert_not_called()
    def test_test_precedes_reset(self):
        with patch.object(labctl,'run_command') as run:
            labctl.activate('dev','a'*64)
            self.assertEqual(run.call_args_list[0].args[0][3:5],['image','test'])
            self.assertEqual(run.call_args_list[1].args[0][-1],'reset')
    def test_rejected_test_never_resets(self):
        with patch.object(labctl,'run_command',side_effect=RuntimeError('rejected')) as run:
            with self.assertRaises(RuntimeError):labctl.activate('dev','a'*64)
            self.assertEqual(run.call_count,1)
    def test_permanent_activation_uses_confirm(self):
        with patch.object(labctl,'run_command') as run:
            labctl.activate('dev','a'*64,permanent=True)
            self.assertEqual(run.call_args_list[0].args[0][3:5],['image','confirm'])
if __name__=='__main__':unittest.main()
