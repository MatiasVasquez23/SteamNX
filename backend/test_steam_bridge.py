import io
import unittest
from urllib.parse import parse_qs,urlparse
from steam_bridge import login_url,verify_openid,owned_games
class FakeResponse(io.BytesIO):
    def __enter__(self): return self
    def __exit__(self,*args): self.close()
class Tests(unittest.TestCase):
    def test_login_url(self):
        url=login_url('https://example.org/callback','https://example.org/','a'*32)
        q=parse_qs(urlparse(url).query)
        self.assertEqual(q['openid.mode'],['checkid_setup'])
        self.assertIn('state=',q['openid.return_to'][0])
    def test_http_rejected(self):
        with self.assertRaises(ValueError): login_url('http://example.org/callback','https://example.org/','a'*32)
    def test_bad_provider(self):
        with self.assertRaises(ValueError): verify_openid({'openid.op_endpoint':'https://evil.test','openid.mode':'id_res'})
    def test_valve_valid(self):
        q={'openid.op_endpoint':'https://steamcommunity.com/openid/login','openid.mode':'id_res','openid.claimed_id':'https://steamcommunity.com/openid/id/76561198000000000'}
        self.assertEqual(verify_openid(q,lambda *a,**kw:FakeResponse(b'ns:http://specs.openid.net/auth/2.0\nis_valid:true\n')),'76561198000000000')
    def test_valve_invalid(self):
        q={'openid.op_endpoint':'https://steamcommunity.com/openid/login','openid.mode':'id_res','openid.claimed_id':'https://steamcommunity.com/openid/id/76561198000000000'}
        with self.assertRaises(ValueError): verify_openid(q,lambda *a,**kw:FakeResponse(b'is_valid:false\n'))
    def test_owned_games(self):
        data=b'{"response":{"game_count":1,"games":[{"appid":123,"name":"TEST ONLY"}]}}'
        self.assertEqual(owned_games('76561198000000000','dummy',lambda *a,**kw:FakeResponse(data))[0]['appid'],123)
    def test_invalid_steamid(self):
        with self.assertRaises(ValueError): owned_games('not-id','dummy')
if __name__=='__main__': unittest.main()
