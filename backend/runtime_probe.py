"""Probe declared runtime components; never execute untrusted games."""
from dataclasses import dataclass
@dataclass(frozen=True)
class Runtime:
    wine: bool
    box64: bool
    linux_abi: bool
    gpu_bridge: bool

def probe(runtime: Runtime, kind: str) -> dict:
    missing=[]
    if kind not in ('arm64','linux-x64','windows-x64'):
        return {'ready':False,'missing':['unsupported_binary_type']}
    if kind != 'arm64':
        if not runtime.box64: missing.append('box64')
        if not runtime.linux_abi: missing.append('linux_abi')
    if kind == 'windows-x64' and not runtime.wine: missing.append('wine')
    if kind != 'arm64' and not runtime.gpu_bridge: missing.append('gpu_bridge')
    return {'ready':not missing,'missing':missing}
