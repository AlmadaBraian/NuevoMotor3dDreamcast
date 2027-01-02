"""Release fixture replay. Run at the repository root with python -B."""
import csv
import os
import runpy
import subprocess
import sys
from fractions import Fraction as F
from pathlib import Path

build=Path(sys.argv[2]) if len(sys.argv)>2 else Path('build/IV')
original_path=os.environ['PATH']
os.environ['III_OUT']=str(build)
lab=runpy.run_path('experiments/7D3c_III_1/run.py')
# The historical lab sets its own compiler path. Use the caller's for IV.
os.environ['PATH']=original_path
cases=[r for r in lab['records'] if not r['id'].startswith('query_')]
assert len(cases)==100
encode=lab['hist'].encode
data=''.join(r['id']+'\n'+encode(r['support'])+'\n'+encode(r['holes'])+'\n' for r in cases)
rows=[]
for mode in ('OFF','ON'):
    binary=build/mode/'grid_generation_test.exe'
    result=subprocess.run([binary,'replay'],input=data,capture_output=True,text=True,check=True)
    for c,line in zip(cases,result.stdout.splitlines(),strict=True):
        # Point probes in III.1 could move. Production always uses the nominal center.
        c=dict(c,center=(.5,.5))
        ref=lab['measure'](c)
        name,*fields=line.split()
        assert name==c['id']
        state='blocked'
        if fields!=['blocked']:
            area,location,full,owners,central,*parts=fields
            sc,hc=ref['surface_center'],ref['hole_center']
            expected=(4 if hc==0 else 3 if hc>0 else 2 if sc==0 else 1 if sc>0 else 0)
            complete=ref['area']==1 and not any(map(lab['hits_cell'],lab['groups'](c)[1]))
            checks={'area':F(area)==ref['area'],'location':int(location)==expected,
                    'full':int(full)==complete,
                    'parts':sorted(map(F,parts))==ref['components'],
                    'central':(F(central) if central!='-' else None)==ref['central_component']}
            state=','.join(k for k,v in checks.items() if not v) or 'ok'
        rows.append([mode,name,state,' '.join(fields)])
dest=Path(sys.argv[1])
with dest.open('w',encoding='utf8',newline='') as f:
    writer=csv.writer(f,lineterminator='\n')
    writer.writerow(['editor','case','status','area class full owners central parts'])
    writer.writerows(rows)
bad=[r[:3] for r in rows if r[2]!='ok']
print(len(rows),'evaluations',len(bad),'unverified',bad)
sys.exit(bool(bad))
