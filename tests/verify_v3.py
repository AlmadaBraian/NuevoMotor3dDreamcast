"""Run from repository root with the V.2 toolchain on PATH."""
from pathlib import Path
import subprocess as sp
import sys

out=Path(sys.argv[1])
out.mkdir(parents=True,exist_ok=True)
modes=['OFF','ON']
if len(sys.argv)>2 and sys.argv[2]=='measure':
    code=Path('tests/bench_v2.py').read_text(encoding='utf8').replace('build/V2','build/V3')
    for k in range(1,4):
        sp.run([sys.executable,'-B','-c',code,out/f'measure{k}'],check=True)
    sys.exit()
for mode in modes:
    root=Path('build/V3')/mode
    cache=(root/'CMakeCache.txt').read_text()
    assert 'EN_BUILD_EDITOR:BOOL='+mode in cache and 'CMAKE_BUILD_TYPE:STRING=Release' in cache
    for policy in (1,2):
        data=Path(f'resultados7D3C_V2/final/OFF_edge_{policy}.log').read_text().splitlines()[0]
        r=sp.run([root/'grid_general_test.exe','probe'],input=data+'\n',capture_output=True,text=True,check=True)
        (out/f'{mode}_edge_{policy}.log').write_text(data+'\n'+r.stdout+r.stderr,encoding='utf8',newline='\n')
        # Generated layers omit certified discards. Direct inspect is checked by CTest.
        target=[s for s in r.stdout.splitlines() if s.startswith('edge 0 0 ')]
        assert target==(['edge 0 0 1 2 0 1/2 0 1 1 1/2'] if policy==1 else []),target
        assert r.stdout.startswith('run edge 1 '),r.stderr

def run(name,*args):
    code=Path('tests/'+name+'.py').read_text(encoding='utf8').replace('build/V2','build/V3')
    sp.run([sys.executable,'-B','-X','utf8','-c',code,*args],check=True)

run('verify_v2',out/'final',*modes)
run('replay_v2',out/'regression',*modes)
if len(sys.argv)>2 and sys.argv[2]=='geometry':
    sys.exit()
with (out/'ON_ctest.log').open('xb') as log:
    sp.run(['ctest','--test-dir','build/V3/ON','-C','Release','-j','1','-V','--no-tests=error'],stdout=log,stderr=sp.STDOUT,check=True)
for k in range(1,4):
    run('bench_v2',out/f'measure{k}')
