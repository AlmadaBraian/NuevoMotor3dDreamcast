"""Recompute historical component reconstruction before testing any new path."""
from common import *
prior=[json.loads(l) for l in (old/'data/OBSERVACIONES_BACKENDS_AMPLIACION_7D3A.jsonl').read_text('utf8').splitlines()]
cases={r['id']:r for r in hist.input_records()}
rows=[]
for a in prior:
    if a['case'][:3] not in ('A09','A12','A20'): continue
    c=cases[a['case']]
    source=exact(c['support'],c['holes'],c['exclusions'])
    def rings(k):return [[(F(x),F(y)) for x,y in ring] for ring in a['output_'+k]]
    result=exact(rings('outers'),rings('holes'))
    expected=c['expected']
    assert source['area']==expected['area'] and len(source['components'])==expected['components']
    assert result['components']==list(map(F,a['observed']['post_boolean_exact_components']))
    rows.append(dict(case=c['case'],method=a['method'],source_area=source['area'],source_components=len(source['components']),
                     historical_rings=len(rings('outers')),recovered_area=result['area'],recovered_components=len(result['components'])))
assert len(rows)==9
save('recovered',rows)
for mode in ('neutral','editor'):
    for item in ('config','build','ctest'):
        name=mode+'_'+item+'.log'
        data=(Path('build/regression_III')/name).read_text('utf8')
        if item=='ctest':
            assert '100% tests passed' in data and all(f'H{i:02} PASS' in data for i in range(1,8))
        (out/name).write_bytes(('\n'.join(l.rstrip() for l in data.strip().splitlines())+'\n').encode())
for name in ('comparacion.csv','indices.csv'):
    assert (Path('build/regression_III')/name).read_text('utf8')==(Path('resultados7D3C_II_final')/name).read_text('utf8')
print('9 historical reconstructions, both regression configurations and both II CSV verified')
