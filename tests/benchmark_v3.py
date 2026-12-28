"""Consolidate isolated OFF measurements and time complete edge probes."""
import csv
import subprocess as sp
import sys
import time
from pathlib import Path

out=Path(sys.argv[1])
with (out/'edges.csv').open('x',newline='',encoding='utf8') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow(['version','policy','repeat','probes','ready','elapsed_ms'])
    for rep in range(1,4):
        for policy in (1,2):
            data=Path(f'resultados7D3C_V2/final/OFF_edge_{policy}.log').read_bytes().splitlines()[0]+b'\n'
            for version in ('V2','V3'):
                exe=Path('build')/version/'OFF/grid_general_test.exe'
                start=time.perf_counter_ns()
                r=sp.run([exe,'probe'],input=data*32,capture_output=True,check=True)
                elapsed=(time.perf_counter_ns()-start)/1e6
                ready=r.stdout.count(b'run edge 1 ')
                assert r.stdout.count(b'run edge ')==32
                assert ready==(32 if version=='V3' else 0)
                w.writerow([version,policy,rep,32,ready,elapsed])
with Path(sys.argv[2]).open('x',newline='',encoding='utf8') as f:
    w=csv.writer(f,lineterminator='\n')
    for k in range(4):
        path=out/f'measure{k}' if k else Path('resultados7D3C_V2/measure')
        with (path/'oblique.csv').open(encoding='utf8') as source:
            head,*rows=csv.reader(source)
        if not k:
            w.writerow(['version','repeat']+head)
            original=head
        assert head==original and len(rows)==18
        for row in rows:
            assert row[-1]=='0'
            w.writerow(['V3' if k else 'V2',k or 1]+row)
