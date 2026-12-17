import os,struct,tempfile,unittest
from pathlib import Path
from .pe_probe import inspect_pe,PEError
from .launcher_plan import plan

def fake_pe(machine,magic):
    data=bytearray(512);data[:2]=b'MZ';struct.pack_into('<I',data,0x3c,128)
    data[128:132]=b'PE\0\0';struct.pack_into('<H',data,132,machine)
    struct.pack_into('<H',data,148,224);struct.pack_into('<H',data,152,magic)
    return bytes(data)
class Tests(unittest.TestCase):
 def setUp(self):
    self.tmp=tempfile.TemporaryDirectory();self.path=Path(self.tmp.name)/'test.exe'
 def tearDown(self): self.tmp.cleanup()
 def test_x86(self):
    self.path.write_bytes(fake_pe(0x14c,0x10b));self.assertEqual(inspect_pe(self.path)['architecture'],'x86')
 def test_x64(self):
    self.path.write_bytes(fake_pe(0x8664,0x20b));self.assertEqual(inspect_pe(self.path)['architecture'],'x86-64')
 def test_arm(self):
    self.path.write_bytes(fake_pe(0xaa64,0x20b));self.assertFalse(plan(self.path,'autorun',True)['launchable'])
 def test_bad_file(self):
    self.path.write_bytes(b'junk');
    with self.assertRaises(PEError):inspect_pe(self.path)
 def test_bad_signature(self):
    self.path.write_bytes(fake_pe(0x8664,0x20b).replace(b'PE\0\0',b'NO\0\0'))
    with self.assertRaises(PEError):inspect_pe(self.path)
 def test_unverified_runtime(self):
    self.path.write_bytes(fake_pe(0x8664,0x20b));self.assertFalse(plan(self.path,'autorun')['launchable'])
 def test_verified_runtime_plan(self):
    self.path.write_bytes(fake_pe(0x8664,0x20b));self.assertTrue(plan(self.path,'autorun',True)['launchable'])
 def test_unknown_runtime(self):
    self.path.write_bytes(fake_pe(0x8664,0x20b));self.assertFalse(plan(self.path,'other',True)['launchable'])
if __name__=='__main__':unittest.main()
