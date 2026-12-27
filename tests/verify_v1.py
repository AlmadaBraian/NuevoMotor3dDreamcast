from pathlib import Path
import subprocess as sp,sys,csv,collections
out=Path('resultados7D3C_V1')/'after'
out.mkdir(exist_ok=True)
def run(name,*args):
    with (out/(name+'.log')).open('xb') as f:
        print(name,flush=True)
        sp.run(args,stdout=f,stderr=sp.STDOUT,check=True)
for mode in sys.argv[1:]:
    b=Path('build/V1')/mode
    assert 'EN_BUILD_EDITOR:BOOL='+mode in (b/'CMakeCache.txt').read_text()
    if mode=='OFF':run('OFF_ctest','ctest','--test-dir',b,'-C','Release','-j','1','-V','--no-tests=error')
    for test in ('precision','review','bounds'):
        run(mode+'_'+test,b/('grid_'+test+'_test.exe'))
    run(mode+'_oracle',sys.executable,'-B','tests/check_bounds.py',out/(mode+'_bounds.log'))
    run(mode+'_audit',sys.executable,'-B','-X','utf8','tests/audit_scene_7d3c.py',out,'build/V1',mode)
    run(mode+'_imports','objdump','-p',b/'grid_generation_test.exe')
    rows=list(csv.DictReader((out/(mode+'_integral.csv')).open()))
    print(collections.Counter(r['status'] for r in rows))
    assert len(rows)==628 and not any(r['status']=='incorrecto' for r in rows)
    if mode=='ON':
        run('replay',sys.executable,'-B','tests/run_generation.py',out/'replay.csv','build/V1')
        run('compare',sys.executable,'-B','-X','utf8','tests/compare_7d3c.py',out,'build/V1')
