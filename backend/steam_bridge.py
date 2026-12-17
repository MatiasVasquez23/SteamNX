"""SteamNX backend prototype. Run on a trusted PC/server, never inside Switch NRO.
No passwords or Steam Guard codes are collected by this service.
"""
from __future__ import annotations
import json
import os
import secrets
import urllib.parse
import urllib.request
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

PROVIDER = 'https://steamcommunity.com/openid/login'
API = 'https://api.steampowered.com/IPlayerService/GetOwnedGames/v1/'


def login_url(return_to: str, realm: str, state: str) -> str:
    if not return_to.startswith('https://') or not realm.startswith('https://'):
        raise ValueError('HTTPS callback and realm required')
    if not state or len(state) < 16:
        raise ValueError('Strong state required')
    parsed = urllib.parse.urlparse(return_to)
    if not parsed.path.endswith('/callback') or not parsed.netloc == urllib.parse.urlparse(realm).netloc:
        raise ValueError('Callback must be /callback on realm host')
    params = {'openid.ns':'http://specs.openid.net/auth/2.0','openid.mode':'checkid_setup',
      'openid.return_to':return_to + ('&' if '?' in return_to else '?') + urllib.parse.urlencode({'state':state}),
      'openid.realm':realm,'openid.identity':'http://specs.openid.net/auth/2.0/identifier_select',
      'openid.claimed_id':'http://specs.openid.net/auth/2.0/identifier_select'}
    return PROVIDER + '?' + urllib.parse.urlencode(params)


def verify_openid(query: dict, opener=urllib.request.urlopen) -> str:
    """Verify assertion with Valve, then return claimed SteamID. Caller checks state first."""
    allowed = {k:v for k,v in query.items() if k.startswith('openid.')}
    if allowed.get('openid.op_endpoint') != PROVIDER or allowed.get('openid.mode') != 'id_res':
        raise ValueError('Invalid provider or response mode')
    claimed = allowed.get('openid.claimed_id','')
    prefix = 'https://steamcommunity.com/openid/id/'
    if not claimed.startswith(prefix) or not claimed[len(prefix):].isdigit():
        raise ValueError('Invalid claimed identity')
    allowed['openid.mode']='check_authentication'
    payload=urllib.parse.urlencode(allowed).encode()
    with opener(urllib.request.Request(PROVIDER,data=payload,method='POST'),timeout=10) as response:
        result=response.read(4096).decode('utf-8','replace')
    if 'is_valid:true' not in result.splitlines():
        raise ValueError('Valve rejected assertion')
    return claimed[len(prefix):]


def owned_games(steamid: str, api_key: str, opener=urllib.request.urlopen) -> list:
    if not steamid.isdigit() or not api_key:
        raise ValueError('SteamID and API key required')
    url=API+'?'+urllib.parse.urlencode({'key':api_key,'steamid':steamid,
          'include_appinfo':'true','include_played_free_games':'true'})
    with opener(url,timeout=10) as response:
        data=json.load(response)
    return data.get('response',{}).get('games',[])

# Deliberately no public HTTP listener by default: deployment requires a real HTTPS reverse proxy,
# session cookie security, CSRF validation, encrypted secrets and access controls.
if __name__=='__main__':
    print('SteamNX Steam bridge library ready. No server exposed. Configure HTTPS deployment first.')
