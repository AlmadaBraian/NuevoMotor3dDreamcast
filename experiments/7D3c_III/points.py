from common import *
from cases import box
import math,collections
methods['C42']=['clipper',str(2**42)]
tests=[]
for role in ('outer','hole','exclusion'):
    for label,ring in [('edge',box(.5,.25,.75,.75)),('vertex',box(.5,.5,.75,.75)),
                       ('inside',box(.25,.25,.75,.75)),('outside',box(.625,.625,.75,.75)),
                       ('low',box(0,0,math.nextafter(.5,0),1)),('high',box(0,0,math.nextafter(.5,1),1)),
                       ('diagonal',[(0,0),(1,0),(1,1)]),('diagonalRev',[(1,1),(1,0),(0,0)]),
                       ('diagonalLow',[(0,0),(1,0),(1,math.nextafter(1.,0.))]),
                       ('diagonalHigh',[(0,0),(1,0),(1,math.nextafter(1.,2.))])]:
        tests.append((role+'_'+label,role,ring,(.5,.5)))
for label,x in [('below',math.nextafter(.5,0)),('above',math.nextafter(.5,1))]:
    tests.append(('neighbor_'+label,'outer',box(0,0,.5,1),(x,.5)))
for label,x in [('negative',-1.),('regional',0.),('world',1e8)]:
    tests.append((label,'outer',box(x,x,x+1,x+1),(x+.5,x+.5)))
def classify(r,p):
    return relation([(q(x),q(y)) for x,y in r],*map(q,p))
def meaning(role,c):
    return ('supported' if c<0 else 'hole') if role=='hole' else (
        ('restricted' if c>=0 else 'outside') if role=='exclusion' else ('supported' if c>=0 else 'outside'))
data=''.join(f'{key} {x!r} {y!r} '+hist.encode([r]).split('\n',1)[1]+'\n' for key,role,r,(x,y) in tests)
rows=[]
for m,(_,s) in methods.items():
    observed=run('point',[build/'native.exe','class',s],data).splitlines()
    assert len(observed)==len(tests)
    for (key,role,r,p),line in zip(tests,observed):
        name,v,*reason=line.split()
        assert key==name
        ref=classify(r,p)
        expected={'edge':0,'vertex':0,'inside':1,'outside':-1,'low':-1,'high':1,
                  'diagonal':0,'diagonalRev':0,'diagonalLow':-1,'diagonalHigh':1,
                  'below':1,'above':-1}.get(name.split('_')[-1],1)
        assert ref==expected
        row=dict(case=key,backend=m,role=role,reference=ref,observed=v,
                 state='blocked' if reason else 'correct' if int(v)==ref else 'incorrect',
                 expected_meaning=meaning(role,ref),observed_meaning='unavailable' if reason else meaning(role,int(v)),
                 reason=' '.join(reason))
        rows.append(row)
save('points',rows)
for m in methods:
    print(m,collections.Counter(r['state'] for r in rows if r['backend']==m))
