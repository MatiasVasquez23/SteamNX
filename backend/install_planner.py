"""Pure planner: does not download Steam depots or bypass DRM."""
from dataclasses import dataclass
@dataclass(frozen=True)
class InstallRequest:
    appid: int
    owned: bool
    platform: str
    free_mb: int
    required_mb: int
    authorized_client: bool

def plan_install(req: InstallRequest) -> dict:
    blockers=[]
    if req.appid <= 0: blockers.append('invalid_appid')
    if not req.owned: blockers.append('ownership_not_verified')
    if req.platform not in ('linux','windows'): blockers.append('unsupported_platform')
    if req.required_mb <= 0 or req.free_mb < req.required_mb: blockers.append('insufficient_or_unknown_space')
    if not req.authorized_client: blockers.append('authorized_steam_download_client_missing')
    return {'appid':req.appid,'ready':not blockers,'blockers':blockers,
            'action':'delegate_to_authorized_steam_client' if not blockers else 'do_not_download'}
