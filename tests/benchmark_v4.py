"""Serial processes. Pass an empty destination and a new CSV path."""
from pathlib import Path
import csv,subprocess as sp,sys,time
out=Path(sys.argv[1])
out.mkdir(parents=True,exist_ok=True)
binary=Path('build/V4/OFF/grid_general_test.exe')
with Path(sys.argv[2]).open('x',encoding='utf8',newline='') as f,(out/'bench.log').open('xb') as log:
    w=csv.writer(f,lineterminator='\n')
    w.writerow(('repeat,shape,requested,examined,ready,execution,unresolved,prepare_ms,total_ms,'
                'envelope_ns,overlay_ns,center_ns,verify_components_ns,plane_ns,peak_bits,work,'
                'retained_estimate,ws_before,ws_after,peak_ws,commit_before,commit_after,'
                'peak_commit,commit_released,ws_released,code').split(','))
    for k in range(1,4):
        for name in ['cancel','budget','flat','complex','hole','regional']:
            for n in ([100000] if name in ('cancel','budget') else [100,1000,10000,100000]):
                log.write(f'{k} {name} {n}\n'.encode())
                log.flush()
                r=sp.run([binary,name,str(n),'memory'],stdout=sp.PIPE,stderr=log)
                row=r.stdout.decode().strip().split(',')
                w.writerow([k,*row,r.returncode])
                f.flush()
                assert len(row)==24 and not r.returncode
                if name in ('cancel','budget'):
                    assert row[3]=='0' and row[4]==('4' if name=='cancel' else '5')
                else:
                    assert row[2:6]==[str(n),'1','2','0']
        print('oblique',k,flush=True)
with (out/'relative.csv').open('x',encoding='utf8',newline='') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow(['version','repeat','runs','ready','ms'])
    data=b'aligned -15 100000000.25 0 2 1 1 4 0 0 0 0.375 0 0 0.375 0 1 0 0 1\n'
    for k in range(1,4):
        for version in ('V3','V4'):
            exe=Path('build')/version/'OFF/grid_general_test.exe'
            start=time.perf_counter_ns()
            r=sp.run([exe,'probe'],input=data*32,capture_output=True,check=True)
            elapsed=(time.perf_counter_ns()-start)/1e6
            count=r.stdout.count(b'run aligned 1 ')
            w.writerow([version,k,32,count,elapsed])
            assert count==(32 if version=='V4' else 0)
code=Path('tests/bench_7d3c.py').read_text(encoding='utf8').replace('in (1,2):','in (1,2,3):')
sp.run([sys.executable,'-B','-c',code,'build/V4',out/'cardinal.csv'],check=True)
