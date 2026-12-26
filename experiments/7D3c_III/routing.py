"""A bounded experimental fallback. Deliberately no authority over unsupported shapes."""
from common import *
from fractions import Fraction
import itertools, math
# Independent signed half-space test, limited here to known convex rings.
from cases import box
def halfspaces(poly,p):
    x,y=map(q,p)
    v=[(q(a),q(b)) for a,b in poly]
    cross=[(a-x)*(d-y)-(b-y)*(c-x) for (a,b),(c,d) in zip(v,v[1:]+v[:1])]
    if min(cross)<0<max(cross):return -1
    return 0 if 0 in cross else 1

def read(name):
    with (out/(name+'.csv')).open(encoding='utf8') as f:return list(csv.DictReader(f))
# The independent alternative consumes original geometry, never a damaged overlay.
lo,hi=math.nextafter(.5,0),math.nextafter(.5,1)
diag=[(0,0),(1,0),(1,1)]
shapes=dict(edge=box(.5,.25,.75,.75),vertex=box(.5,.5,.75,.75),inside=box(.25,.25,.75,.75),
            outside=box(.625,.625,.75,.75),low=box(0,0,lo,1),high=box(0,0,hi,1),diagonal=diag,
            diagonalRev=diag[::-1],diagonalLow=[(0,0),(1,0),(1,math.nextafter(1.,0.))],
            diagonalHigh=[(0,0),(1,0),(1,math.nextafter(1.,2.))])
loc=[]
for r in read('points'):
    key=r['case']
    if '_' in key and not key.startswith('neighbor'):
        ring,p=shapes[key.split('_')[1]],(.5,.5)
    elif key.startswith('neighbor'):
        ring,p=box(0,0,.5,1),(lo if key.endswith('below') else hi,.5)
    else:
        x={'negative':-1.,'regional':0.,'world':1e8}[key]
        ring,p=box(x,x,x+1,x+1),(x+.5,x+.5)
    alternate=halfspaces(ring,p)
    assert alternate==int(r['reference'])
    loc.append(dict(case=key,backend=r['backend'],backend_state=r['state'],alternate=alternate,
                    agrees=alternate==int(r['reference'])))
save('predicate_route',loc)
# Candidate output vs independent rectangle decomposition, by property.
reference={r['case']:r for r in read('reference')}
rows=[]
for r in read('overlay'):
    ref=reference[r['case']]
    scope=ref['alternative']=='verified'
    status='unsupported'
    if scope:
        status='matched_parts' if r['components_ok']=='True' else 'source_only'
    rows.append(dict(case=r['case'],method=r['method'],area_partition=status,
                     complete=ref['complete'],center_area=ref['unique_center_area'] if scope else 'not_evaluated',
                     enable_general=False))
save('routing',rows)
# Check nominal 45 degrees with equal half-steps. Transcendental values are
# never re-imported as authoritative. z^2=1/2 is an exact algebraic test.
line=next(l for l in (out/'bridge.log').read_text().splitlines() if l.startswith('angle 45 '))
x,z=map(float,line.split()[6:8])
assert F(z)**2!=F(1,2)
rows=[]
for m,s in [('Boost',1),('C6',10**6),('C9',10**9),('C42',2**42)]:
    u,v=(F(x),F(z)) if s==1 else (F(round(x*s),s),F(round(z*s),s))
    assert v*v!=F(1,2)
    rows.append(dict(method=m,angle=45,x=u,z=v,x_equal=u==F(.1),z_square_error=v*v-F(1,2),use='display_only'))
save('rotation',rows)
print('routing control OK',len(loc),len(reference))
