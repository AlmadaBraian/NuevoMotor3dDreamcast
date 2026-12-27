"""Run the unmodified V/V.1 checks, redirecting their hardcoded work paths only."""
from pathlib import Path
import subprocess as sp,sys
out=Path(sys.argv[1])
out.mkdir(parents=True,exist_ok=True)
modes=sys.argv[2:]
original=Path('tests/verify_v1.py').read_text(encoding='utf8')
script=original.replace("Path('resultados7D3C_V1')",f"Path({out.as_posix()!r})").replace("build/V1","build/V2")
sp.run([sys.executable,'-B','-X','utf8','-c',script,*modes],check=True)
for mode in modes:
    sp.run([sys.executable,'-B','tests/verify_policies_v1.py',out,'build/V2',mode],check=True)
if 'ON' in modes:
    sp.run([sys.executable,'-B','-X','utf8','tests/replay_v1.py',out],check=True)
