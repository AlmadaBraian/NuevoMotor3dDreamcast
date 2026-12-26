from common import *
for key,d in json.loads((old.parent/'dependencies.lock.json').read_text()).items():
    if key in ('boost','clipper2'):
        assert digest(build/('parts' if key=='boost' else '')/d['file'])==d['sha256'].lower()
print(platform.platform(),platform.machine(),sys.version)
run('compiler',['g++','--version'])
run('configure',['cmake','-S',old,'-B',build/'hist','-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DDEPS='+build.resolve().as_posix()])
run('compile',['cmake','--build',build/'hist','--target','component_probe','-j','2','--verbose'])
records=[r for r in hist.input_records() if r['case'][:3] in ('A09','A12','A20')]
assert len(records)==3
prior=list(csv.DictReader(open('RESULTADOS_BACKENDS_AMPLIACION_7D3A.csv',encoding='utf-8-sig')))
rows=[]
for m,label in zip(methods,('Boost.Geometry','Clipper2-S1e6','Clipper2-S1e9')):
    observed=native(records,m)
    new,_=hist.make_backend_rows(records,observed,label,'historical',int(methods[m][1]))
    for r in new:
        p,=[x for x in prior if (x['caso'],x['metodo'])==(r['caso'],r['metodo'])]
        fields=['area_status','componentes_status','centro_status','estado','politicas_status']
        rows.append(dict(case=r['caso'],method=r['metodo'],prior=p['estado'],**{k:r[k] for k in fields},match=all(p[k]==r[k] for k in fields)))
save('replay',rows)
assert len(rows)==18 and all(r['match'] for r in rows)
print('replay',len(rows))
