"""Safe launch planning only. Requires separately installed, verified runtime."""
from pathlib import Path
from .pe_probe import inspect_pe, PEError

def plan(executable, runtime_name, runtime_verified=False):
    info=inspect_pe(executable)
    if runtime_name not in ('autorun','winebox64_nx'):
        return {'launchable':False,'reason':'unknown_runtime','binary':info}
    if info['architecture'] not in ('x86','x86-64'):
        return {'launchable':False,'reason':'unsupported_architecture','binary':info}
    if not runtime_verified:
        return {'launchable':False,'reason':'runtime_not_verified_on_device','binary':info}
    return {'launchable':True,'reason':'eligible_for_manual_runtime_integration_not_executed','binary':info,
            'runtime':runtime_name}
