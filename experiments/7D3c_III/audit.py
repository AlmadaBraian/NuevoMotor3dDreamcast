"""Check experiment invariants, not a blanket pass for the backends."""
from common import *
from statistics import median
from collections import Counter
import re,math
def load(name):
    with (out/(name+'.csv')).open(encoding='utf8') as f:
        return list(csv.DictReader(f))
def test():
    a=load('overlay')
    assert len(load('replay'))==18 and all(r['match']=='True' for r in load('replay'))
    assert len(a)==320 and len(load('reference'))==80 and len(load('conversion'))==2292
    assert len(load('states'))==9 and len(load('points'))==140
    assert all(r['requested']==r['observed'] for r in load('states'))
    assert all(r['mismatches']=='0' for r in load('bench'))
    assert Counter(r['state'] for r in load('bench'))=={'complete':36,'resources':3,'cancelled':3}
    assert len(load('licenses'))>=8 and len(load('convex'))==9
    for r in load('reference'):
        if r['case'] in ['touchHoleEdge','touchHoleVertex','holeBeyond']:
            assert F(r['source_area'])==1 and (r['complete']=='True')==(r['case']=='holeBeyond')
    assert all(r['source_area']=='1/2' for r in load('reference') if r['case'] in ('sameA','sameB'))
    summary=[]
    for m in ('Boost','C6','C9','C42'):
        data=[r for r in a if r['method']==m]
        ok=[r for r in data if r['state']=='ok']
        points=[r for r in load('points') if r['backend']==m and r['state']!='blocked']
        for field in ['input_exact','reported_ok','area_ok','count_ok','components_ok','output_support_ok','min75_ok','positive_ok','restricted_ok','point_class','point_meaning']:
            seq=points if field.startswith('point') else ok
            if field=='point_class': correct=sum(r['state']=='correct' for r in seq)
            elif field=='point_meaning': correct=sum(r['expected_meaning']==r['observed_meaning'] for r in seq)
            else:correct=sum(r[field]=='True' for r in seq)
            summary.append(dict(backend=m,property=field,evaluated=len(seq),equal=correct,different=len(seq)-correct,
                                blocked=(35 if seq is points else 80)-len(seq)))
        # Each relationship is independent of how many native paths were emitted.
        for r in ok:
            if r['case'].startswith(('A13','A14','A15','A16','A17','directU')):
                assert r['reconstructed']=='5/8'
            if r['case'].startswith('A20'):assert r['reconstructed']=='3/8;3/8'
            if r['case'].startswith(('C09','C10','C11','C14','C15','C16')):
                assert r['reconstructed']=='1'
        for r in load('conversion'):
            if r['case'].startswith(('local_','regionalChain_')):assert r['end']=='exact'
    save('summary',summary)
    timings=[]
    for m in methods:
        for n in (100,1000,10000,100000):
            g=[r for r in load('bench') if r['method']==m and int(r['n'])==n and r['state']=='complete']
            assert len(g)==3
            ms=[float(r['total_us'])/1000 for r in g]
            timings.append(dict(method=m,n=n,min_ms=min(ms),median_ms=median(ms),max_ms=max(ms),
                max_peak_ws=max(int(r['peak_ws']) for r in g),retained=int(g[0]['retained_bytes']),
                **{k:median(float(r[k]) for r in g) for k in g[0] if k.endswith('_us')}))
    save('timing_summary',timings)
    print('Checks passed. Counts describe observations only.')
if __name__=='__main__':test()
