"""Independent process per load. Keep partial executions visible."""
from pathlib import Path
import subprocess as sp,sys,csv
out=Path(sys.argv[1])
out.mkdir(exist_ok=True,parents=True)
with (out/'oblique.csv').open('x',encoding='utf8',newline='') as f,(out/'bench.log').open('xb') as log:
    w=csv.writer(f,lineterminator='\n')
    w.writerow('shape,requested,examined,ready,execution,unresolved,prepare_ms,total_ms,envelope_ns,overlay_ns,center_ns,verify_components_ns,plane_ns,peak_bits,work,retained_estimate,ws_before,ws_after,peak_ws,code'.split(','))
    for name in ['cancel','budget','flat','complex','hole','regional']:
        for n in ([100000] if name in ('cancel','budget') else [100,1000,10000,100000]):
            log.write(f'{name} {n}\n'.encode());log.flush()
            r=sp.run(['build/V2/OFF/grid_general_test.exe',name,str(n)],stdout=sp.PIPE,stderr=log)
            row=r.stdout.decode().strip().split(',')
            w.writerow(row+[r.returncode]);f.flush()
            print(row[:8],flush=True)
            assert len(row)==19 and not r.returncode
            if name in ('cancel','budget'):
                assert row[3]=='0' and row[4]==('4' if name=='cancel' else '5')
