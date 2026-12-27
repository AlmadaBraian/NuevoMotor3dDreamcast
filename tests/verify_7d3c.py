"""Full verification of the Windows editor grid. Run from the repository root."""
import sys, os, subprocess as sp, csv, re, json, platform, time
from pathlib import Path
out=Path(sys.argv[1])
root=Path(sys.argv[2])
out.mkdir(parents=True,exist_ok=True)
os.environ['CTEST_PARALLEL_LEVEL']='1'

def run(name,*args,required=True,data=None):
    cmd=list(map(str,args))
    start=time.monotonic()
    print(name,flush=True)
    with (out/(name+'.log')).open('xb') as f:
        r=sp.run(cmd,input=data,stdout=f,stderr=sp.STDOUT)
    with (out/'commands.log').open('a',encoding='utf8',newline='\n') as log:
        print(r.returncode,round(time.monotonic()-start,3),sp.list2cmdline(cmd),file=log)
    if required:r.check_returncode()
    return r.returncode

if __name__=='__main__':
    root.mkdir(parents=True,exist_ok=False)
    (out/'environment.txt').write_text(f'{platform.platform()} {platform.machine()} {os.cpu_count()} threads\n{sys.version}\n')
    for tool in ['cmake','g++','ninja']:
        run(tool,tool,'--version')
    failures=[]
    for mode in ['OFF','ON']:
        b=root/mode
        run(mode+'_config','cmake','-S','.','-B',b,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release',
            '-DEN_BUILD_EDITOR='+mode,'-DBUILD_TESTING=ON')
        cache=(b/'CMakeCache.txt').read_text()
        assert 'EN_BUILD_EDITOR:BOOL='+mode in cache and 'CMAKE_BUILD_TYPE:STRING=Release' in cache
        run(mode+'_build','cmake','--build',b,'--parallel','3','--target','all','grid_generation_bench')
        tests=['ctest','--test-dir',b,'-C','Release']
        run(mode+'_plan',*tests,'--show-only=json-v1')
        planned=json.loads((out/(mode+'_plan.log')).read_bytes())['tests']
        assert len(planned)==(8 if mode=='OFF' else 23)
        for t in planned:
            if t['name']=='import_model':
                assert any(p['name']=='TIMEOUT' and p['value']==45 for p in t['properties'])
        if run(mode+'_ctest',*tests,'-j','1','-V','--no-tests=error',required=False):
            failures.append(mode)
        run(mode+'_precision',b/'grid_precision_test.exe')
        run(mode+'_review',b/'grid_review_test.exe')
        run(mode+'_imports','objdump','-p',b/'grid_generation_test.exe')
    if run('replay',sys.executable,'-B','-X','utf8','tests/run_generation.py',out/'replay.csv',root,required=False):
        failures.append('replay')
    print('failed',failures)
    sys.exit(bool(failures))
