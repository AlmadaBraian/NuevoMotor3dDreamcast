"""Derive evidence-linked diagnostics without changing original observations."""
from common import *

def load(name):
    return list(csv.DictReader((out/(name+'.csv')).open(encoding='utf8')))
rows=[]
def note(source,r,op,state,cause,action):
    rows.append(dict(source=source,case=r['case'],backend=r.get('method',r.get('backend')),property=op,
                     state=state,cause=cause,consequence='block dependent use only',alternative=action))
for r in load('overlay'):
    if r['state']!='ok':
        note('overlay',r,'conversion','unevaluable',r['reason'],'try verified local frame')
        continue
    for field in ('reported_ok','area_ok','count_ok','components_ok','min75_ok','positive_ok','output_support_ok','restricted_ok'):
        if r[field]=='False':
            if field=='output_support_ok':
                reason='output membership differs from source'
                alt='classify on original boundaries'
            elif field=='count_ok' and r['components_ok']=='True':
                reason='native paths are not semantic components'
                alt='reconstruct connectivity'
            elif r['input_exact']=='False':
                reason='conversion differs; later loss also possible'
                alt='return to source'
            elif field=='reported_ok' and r['area_ok']=='True':
                reason='scalar differs despite matching reconstructed area'
                alt='retain verified area separately'
            else:
                reason='native pipeline differs from reference'
                alt='independent exact evaluation'
            note('overlay',r,field,'incorrect',reason,alt)
for r in load('points'):
    if r['state']!='correct':
        note('points',r,'location',r['state'],r['reason'] or 'class differs on source ring','convex halfspaces within domain')
save('diagnostics',rows)
print(len(rows))
