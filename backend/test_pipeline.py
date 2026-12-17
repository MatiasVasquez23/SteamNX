import unittest
from install_planner import InstallRequest,plan_install
from runtime_probe import Runtime,probe
class PipelineTests(unittest.TestCase):
 def test_no_ownership(self): self.assertIn('ownership_not_verified',plan_install(InstallRequest(123,False,'linux',2048,500,True))['blockers'])
 def test_no_client(self): self.assertIn('authorized_steam_download_client_missing',plan_install(InstallRequest(123,True,'linux',2048,500,False))['blockers'])
 def test_space(self): self.assertIn('insufficient_or_unknown_space',plan_install(InstallRequest(123,True,'linux',10,500,True))['blockers'])
 def test_ready_plan(self): self.assertTrue(plan_install(InstallRequest(123,True,'linux',2048,500,True))['ready'])
 def test_missing_runtime(self): self.assertFalse(probe(Runtime(False,False,False,False),'windows-x64')['ready'])
 def test_declared_runtime(self): self.assertTrue(probe(Runtime(True,True,True,True),'windows-x64')['ready'])
 def test_invalid_kind(self): self.assertFalse(probe(Runtime(True,True,True,True),'exe-unknown')['ready'])
if __name__=='__main__': unittest.main()
