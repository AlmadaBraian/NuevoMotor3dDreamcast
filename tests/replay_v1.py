"""Replay the archived synthetic states and the independent III.1 free points."""
import sys,runpy,csv,json,os
from pathlib import Path
out=Path(sys.argv[1])
sys.path.insert(0,'experiments/7D3a_geometry/ampliacion')
bank=runpy.run_path(sys.path[0]+'/run_ampliacion.py')
states=bank['uncertainty_csv_rows']()
with open('RESULTADOS_AMPLIACION_7D3A.csv',encoding='utf-8-sig') as f:
    expected={r['caso']:r for r in csv.DictReader(f) if r['metodo']=='PolicyStatusProbe'}
assert len(states)==len(expected)==8
for r in states:
    assert all(expected[r['caso']][k]==v for k,v in r.items()),r
    assert not json.loads(r['observado'])['publishes_complete_result']
def save(rows,name):
    with (out/name).open('x',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,list(rows[0]),lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
save(states,'states.csv')
sys.path.pop(0)
path=os.environ['PATH']
lab=runpy.run_path('experiments/7D3c_III_1/run.py')
os.environ['PATH']=path
queries=[r for r in lab['records'] if r['id'].startswith('query_')]
answers,elapsed=lab['run']('rational',queries)
result=[lab['check'](q,a) for q,a in zip(queries,answers,strict=True)]
save(result,'free.csv')
assert len(result)==35 and all(r['point_ok'] for r in result)
print('8 synthetic states, 35 free points')
