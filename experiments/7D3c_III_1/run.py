"""Run from repository root with Python -B. Read-only access to III."""
import os, sys, csv, subprocess, time
from pathlib import Path
from fractions import Fraction as F
from itertools import pairwise
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'7D3c_III'))
os.environ['III_OUT']='build/III1'
# Only fixture declarations of the audited version, without its batch driver.
src=(here.parent/'7D3c_III/qualify.py').read_text(encoding='utf8')
exec(src.split('refs={}')[0])
from oracle import _edges
assert len(records)==80
concave=[(0,0),(1,0),(1,1),(.75,1),(.75,.25),(.25,.25),(.25,1),(0,1)]
hole=box(.0625,.375,.1875,.625)
for i,pt in enumerate([(.125,.5),(.1875,.5),(.1875,.625),(.25,.25),
                        (.25,.5),(.5,.5),(math.nextafter(.25,0),.5),
                        (math.nextafter(.25,1),.5),(.75,.5),(0,1)]):
    records.append(dict(item('U'+str(i),[concave],[hole],[box(.125,.5,.875,.875)]),center=pt))
for name in ('A09','A12','A20'):
    c=next(r for r in records if r['id'].startswith(name))
    records.append(item(name+'Hole',c['support'],[box(.0625,.125,.1875,.375)]))
records.append(item('island',[box(0,0,1,1)],[[(.125,.125),(.875,.125),(.5,.875)]]))
records.append(item('pinch',[box(0,0,.5,.5),box(.5,.5,1,1)]))
records.append(item('obliqueHole',[concave],[[(.04,.2),(.21,.23),(.18,.81)]]))
# Vary the half-width one binary64 step. The upper tip rounds to 1
# in all three inputs. The lower tip touches, misses or crosses y=0.
for tag,d in [('hit',.5),('miss',math.nextafter(.5,0)),('cross',math.nextafter(.5,1))]:
    records.append(item('barrier_'+tag,[box(-1,-1,2,2)],
                        [[(.5,.5-d),(.75,.5),(.5,.5+d),(.25,.5)]]))
records.append(item('slantGap', [[(0,0),(1,0),(1,1)],
                                [(0,2**-53),(1-2**-53,1),(0,1)]]))
point_src=(here.parent/'7D3c_III/points.py').read_text(encoding='utf8')
exec(point_src.split('def classify')[0])
assert len(tests)==35
for name,role,ring,point in tests:
    # Query each ring directly, before clipping. World points need not lie in Q.
    records.append(dict(item('query_'+name,[ring]),center=point))
def rational(r):
    return [(q(x),q(y)) for x,y in r]

def mismatch(groups,polys,restricted=False):
    # Compare open arrangement cells. Vertical segments enter via the cuts.
    rings=sum(groups,[])+[r for p in polys for r in p]
    if any(not (0<=x<=1 and 0<=y<=1) for p in polys for r in p for x,y in r):
        return 'outside'
    edges,xs=_edges(rings)
    for a,b in pairwise(xs):
        x=(a+b)/2
        ys=sorted({m*x+k for l,h,m,k in edges if l<x<h and 0<=m*x+k<=1})
        for u,v in pairwise(ys):
            y=(u+v)/2
            def inside(g):
                return any(relation(r,x,y)>0 for r in g)
            s,h,e=groups
            expected=inside(s) and not inside(h) and (not restricted or inside(e))
            count=sum(inside(p[:1]) and not inside(p[1:]) for p in polys)
            if count!=int(expected):
                return f'{x}:{y}'
    return ''

def area(r):
    return abs(sum(x*v-y*u for (x,y),(u,v) in zip(r,r[1:]+r[:1])))/2

def parse(line):
    it=iter(line.split())
    name=next(it)
    def num():return int(next(it))
    def ring():return [(F(next(it)),F(next(it))) for _ in range(num())]
    def group():
        return [[ring()]+[ring() for _ in range(num())] for _ in range(num())]
    result=name,[num() for _ in range(3)],group(),group(),float(next(it)),num()
    assert not list(it)
    return result

def run(method,rows):
    data=''.join(hist.payload([c])+'%.17g %.17g\n'%tuple(c['center']) for c in rows)
    t=time.perf_counter()
    p=subprocess.run([f'build/III1/{method}.exe'],input=data,text=True,capture_output=True,timeout=300)
    elapsed=time.perf_counter()-t
    if p.returncode:
        print(method,p.returncode,p.stderr,p.stdout[-250:])
        p.check_returncode()
    return list(map(parse,p.stdout.splitlines())),elapsed

def write(name,rows):
    dest=Path(os.environ.get('III1_RESULTS','build/III1/replay'))
    dest.mkdir(exist_ok=True,parents=True)
    with (dest/name).open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=rows[0],lineterminator='\n')
        w.writeheader()
        w.writerows(rows)

def groups(c):
    return [[rational(r) for r in c[k]] for k in ('support','holes','exclusions')]

def hits_cell(r):
    # Closed segment against Q by exact parameter clipping, plus containment.
    if relation(r,F(0),F(0))>=0:return True
    for a,b in zip(r,r[1:]+r[:1]):
        lo,hi=F(0),F(1)
        for x,y in zip(a,b):
            if x==y:
                if not 0<=x<=1:hi=-1
            else:
                u,v=sorted((-x/(y-x),(1-x)/(y-x)))
                lo,hi=max(lo,u),min(hi,v)
        if lo<=hi:return True
    return False

def cycles(r):
    # Only decompose exact repeated vertices. Reject oppositely wound loops.
    seen={}
    for j,v in enumerate(r):
        if v in seen:
            i=seen[v]
            return cycles(r[i:j])+cycles(r[j:]+r[:i])
        seen[v]=j
    if len(r)<3 or not area(r):raise ValueError('degenerate cycle')
    return [r]

def split_faces(polys):
    out=[]
    for shell,*holes in polys:
        faces=[[r] for r in cycles(shell)]
        if sum(area(p[0]) for p in faces)!=area(shell):
            raise ValueError('nested cycle')
        for h in holes:
            owners=[p for p in faces if all(relation(p[0],x,y)>0 for x,y in h)]
            if len(owners)!=1:raise ValueError('hole ownership')
            owners[0].append(h)
        out.extend(faces)
    return out

def check(c,result,adapt=True):
    name,cls,p,r,us,peak=result
    assert name==c['id']
    g=groups(c)
    if name.startswith('query_'):
        expected=relation(g[0][0],*map(q,c['center']))
        return dict(case=name,SHE=cls[0],reference=expected,point_ok=cls[0]==expected)
    ref=measure(c)
    if name.startswith('barrier_') or name=='slantGap':
        assert len(ref['components'])==(1 if name=='barrier_miss' else 2)
    pt=[ref[k+'_center'] for k in ('surface','hole','exclusion')]
    w=mismatch(g,p)
    wr=mismatch(g,r,True)
    def sizes(polys):
        return sorted(area(poly[0])-sum(map(area,poly[1:])) for poly in polys)
    parts=sizes(p)
    # Per-face test also checks that the output grouping does not merge a pinch.
    single=all(len(exact(poly[:1],poly[1:])['components'])==1 for poly in p)
    x,y=map(q,c['center'])
    matches=[size for size,poly in zip([sizes([i])[0] for i in p],p)
             if relation(poly[0],x,y)>=0 and not any(relation(h,x,y)>=0 for h in poly[1:])]
    central=matches[0] if len(matches)==1 and cls[0]>=0 and cls[1]<0 else None
    row=dict(case=name,parts=fmt(parts),expected=fmt(ref['components']),
                area_ok=sum(parts)==ref['area'],parts_ok=single and parts==ref['components'],
                P_witness=w,R_witness=wr,R_area_ok=sum(sizes(r))==ref['restricted'],
                SHE=' '.join(map(str,cls)),reference=' '.join(map(str,pt)),point_ok=cls==pt,
                central_ok=central==ref['central_component'],owners=len(matches),
                complete='unknown' if w else ref['area']==1 and not any(map(hits_cell,g[1])))
    if adapt:
        try:
            faces=split_faces(p)
            alt=row if faces==p else check(c,(name,cls,faces,r,us,peak),False)
            row.update(adapted=alt['parts'],adapted_owners=alt['owners'],
                       adapted_ok=all(alt[k] for k in ('area_ok','parts_ok','central_ok'))
                       and not alt['P_witness'])
        except ValueError as ex:
            row.update(adapted=str(ex),adapted_ok='blocked')
    return row

def controls():
    rows=[]
    def probe(label,c,polys):
        w=mismatch(groups(c),polys)
        assert w
        rows.append(dict(fault=label,witness=w))
    def rect(*coords):return rational(box(*coords))
    probe('equal_area_shift',item('shift',[box(0,0,.5,1)]),[[rect(.5,0,1,1)]])
    probe('moved_hole',item('shift',[box(0,0,1,1)],[box(.25,.25,.5,.5)]),
          [[rect(0,0,1,1),rect(.5,.25,.75,.5)]])
    a,b,d=[next(c for c in records if c['id'].startswith(k)) for k in ('A09','A12','A20')]
    probe('missing_ulp',a,[[r] for r in groups(a)[0][:2]])
    probe('filled_gap',b,[[rect(0,0,1,1)]])
    pinch=[[rational([(0,0),(1,0),(1,1),(.75,1),(.5,0),(.25,1),(0,1)])]]
    assert not mismatch(groups(d),pinch)
    assert not check(d,(d['id'],[-1,-1,-1],pinch,[],0,0))['parts_ok']
    rows.append(dict(fault='merged_pinch',witness='components'))
    for c in records:
        if c['id'].startswith('touchHole'):
            full=[[rect(0,0,1,1)]]
            assert not mismatch(groups(c),full) and hits_cell(groups(c)[1][0])
            rows.append(dict(fault=c['id'],witness='closed hole intersects Q'))
    write('controls.csv',rows)

if __name__=='__main__':
    controls()
    bench=[]
    for method in ('exact','rational'):
        for i in range(5):
            results,t=run(method,records)
            if i==0:
                start=time.perf_counter()
                rows=[check(c,r) for c,r in zip(records,results,strict=True)]
                check_s=time.perf_counter()-start
                print(method,'check_s',check_s,flush=True)
                write(method+'.csv',rows)
                first=[r[:4] for r in results]
            assert first==[r[:4] for r in results]
            bench.append(dict(method=method,run=i+1,n=len(results),wall_ms=t*1000,
                              check_s=check_s if not i else '',
                              kernel_us=sum(r[4] for r in results),peak_bytes=max(r[5] for r in results)))
        write('times.csv',bench)
