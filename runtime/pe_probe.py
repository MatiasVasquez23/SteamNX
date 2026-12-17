"""Read-only PE architecture probe. No execution or DRM bypass."""
from pathlib import Path
import struct

class PEError(ValueError): pass

def inspect_pe(path):
    path=Path(path)
    with path.open('rb') as f:
        header=f.read(64)
        if len(header)<64 or header[:2]!=b'MZ': raise PEError('missing MZ header')
        offset=struct.unpack_from('<I',header,0x3c)[0]
        if offset>16*1024*1024: raise PEError('PE header offset out of range')
        f.seek(offset)
        coff=f.read(24)
        if len(coff)<24 or coff[:4]!=b'PE\x00\x00': raise PEError('missing PE signature')
        machine=struct.unpack_from('<H',coff,4)[0]
        optional_size=struct.unpack_from('<H',coff,20)[0]
        if optional_size<2 or optional_size>4096: raise PEError('invalid optional header size')
        magic=f.read(2)
        if magic not in (b'\x0b\x01',b'\x0b\x02'): raise PEError('unsupported optional header')
        arches={0x14c:'x86',0x8664:'x86-64',0xaa64:'arm64'}
        arch=arches.get(machine,'unsupported')
        return {'architecture':arch,'pe_format':'PE32+' if magic==b'\x0b\x02' else 'PE32',
                'runtime':'autorun-or-winebox64' if arch in ('x86','x86-64') else 'native-or-unsupported',
                'executable':str(path)}
