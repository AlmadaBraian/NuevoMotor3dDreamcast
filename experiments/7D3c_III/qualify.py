"""III: source, conversion, native result and reconstructed result kept separate."""
from common import *
from cases import box
import math,collections
from itertools import product

def rectangle_path(c):
    # Independent Cartesian subdivision on all breakpoints, adjacency by sides only.
    def bounds(r):
        x,y=zip(*r)
        if len(r)!=4 or len(set(x))!=2 or len(set(y))!=2 or set(r)!=set(product(x,y)):return None
        if any(a!=u and b!=v for (a,b),(u,v) in zip(r,r[1:]+r[:1])):return None
        return tuple(map(q,(min(x),min(y),max(x),max(y))))
    groups=[[bounds(r) for r in c[k]] for k in ('support','holes','exclusions')]
    rects=sum(groups,[])
    if None in rects:return None
    def cuts(k):
        return sorted({F(0),F(1)}|{v for r in rects for v in r[k::2] if 0<v<1})
    x,y=cuts(0),cuts(1)
    def inside(g,u,v):
        return any(a<=u<=b and d<=v<=e for a,d,b,e in groups[g])
    live={}
    restricted=F(0)
    for i,j in product(range(len(x)-1),range(len(y)-1)):
        u,v=(x[i]+x[i+1])/2,(y[j]+y[j+1])/2
        if inside(0,u,v) and not inside(1,u,v):
            area=(x[i+1]-x[i])*(y[j+1]-y[j])
            live[i,j]=area
            if inside(2,u,v): restricted+=area
    sizes=[]
    while live:
        todo=[next(iter(live))]
        size=F(0)
        while todo:
            i,j=todo.pop()
            if (i,j) not in live:continue
            size+=live.pop((i,j))
            todo.extend(((i+1,j),(i-1,j),(i,j+1),(i,j-1)))
        sizes.append(size)
    # Closed finite union covers Q if it has full measure; remove all closed holes.
    contact=any(a<=1 and b>=0 and d<=1 and e>=0 for a,d,b,e in groups[1])
    return sorted(sizes),restricted,sum(sizes)==1 and not contact

def item(name,s,h=(),e=()):
    return dict(id=name,support=s,holes=list(h),exclusions=list(e),center=(.5,.5),surface_id=name)
records=hist.input_records()
original=len(records)
for k in ['A09','A12','A20']:
    r=next(c for c in records if c['id'].startswith(k))
    for label,op in [('reverse',lambda a:list(reversed(a))),('cycle',lambda a:a[1:]+a[:1]),
                     ('flipXZ',lambda a:[(y,x) for x,y in a])]:
        records.append(item(k+'_'+label,[op(a) for a in reversed(r['support'])]))
for t,v in [('below',math.nextafter(.75,0)),('equal',.75),('above',math.nextafter(.75,1))]:
    records.append(item('threshold_'+t,[box(0,0,v,1)]))
records.extend([
    item('touchHoleEdge',[box(-1,-1,2,2)],[box(1,.25,1.5,.75)]),
    item('touchHoleVertex',[box(-1,-1,2,2)],[box(1,1,1.5,1.5)]),
    item('holeBeyond',[box(-1,-1,2,2)],[box(math.nextafter(1.,2.),.25,1.5,.75)]),
    item('zeroLine',[box(1,0,2,1)]),item('zeroPoint',[box(1,1,2,2)]),
    item('clipSlope',[[(-1,0),(2,1),(-1,1)]]),
    item('sameA',[box(0,0,.5,1)]),item('sameB',[box(0,0,.5,1)]),
    item('lineOnly',[box(0,0,.25,1),box(.75,0,1,1),box(.25,1,.75,2)]),
    item('directU',[[(0,0),(1,0),(1,1),(.75,1),(.75,.25),(.25,.25),(.25,1),(0,1)]]),
    item('corridor16',[box(0,0,.25,1),box(.75,0,1,1),box(.25,.5,.75,.5+2**-16)]),
    item('largeClip',[box(-1e8,0,.75,1)])])
assert len({c['id'] for c in records})==len(records)
methods['C42']=['clipper',str(2**42)]
def measure(c):
    return exact(c['support'],c['holes'],c['exclusions'],c['center'])
def quant(v,scale):
    if scale==1:return q(v)
    x=float(v)*scale
    if abs(x)>1e15:raise OverflowError
    return F(math.floor(abs(F(x))+F(1,2))*(1 if x>=0 else -1),scale)
def converted(c,scale):
    return {**c,**{k:[[(quant(x,scale),quant(y,scale)) for x,y in r] for r in c[k]]
                      for k in ('support','holes','exclusions')}}
def fmt(values):return ';'.join(map(str,values)) or '-'
def supported(a):return a['surface_center']>=0 and a['hole_center']<0
refs={}
fallback=[]
for i,c in enumerate(records):
    key=c['id']
    ref=refs[key]=measure(c)
    if i<original:
        assert ref['area']==c['expected']['area'] and len(ref['components'])==c['expected']['components'],key
    t=time.perf_counter_ns()
    rect=rectangle_path(c)
    us=(time.perf_counter_ns()-t)/1000
    if rect is not None:
        assert rect[:2]==(ref['components'],ref['restricted']),key
        if key in ('touchHoleEdge','touchHoleVertex','holeBeyond'):
            assert rect[2]==(key=='holeBeyond') and ref['area']==1
    if key.startswith('A20'):assert ref['components']==[F(3,8)]*2
    if key.startswith(('A13','A14','A15','A16','A17','directU')):assert ref['components']==[F(5,8)]
    if key.startswith('A02'):assert supported(ref) and ref['central_component'] is None
    if key=='lineOnly':assert ref['components']==[F(1,4)]*2
    fallback.append(dict(case=key,scope=c['surface_id'],reference=fmt(ref['components']),source_area=ref['area'],
                         source_support=supported(ref),unique_center_area=ref['central_component'],restricted=ref['restricted'],
                         complete=rect[2] if rect else 'not_evaluated',alternative='verified' if rect else 'unsupported',
                         rect_us=us))
save('reference',fallback)
rows=[]
for m,args in methods.items():
    scale=int(args[1])
    native_rows=native(records,m)
    for c in records:
        key=c['id']
        a=refs[key]
        n=native_rows[key]
        row=dict(case=key,method=m,state=n['native_state'],reason=n.get('message',''),area=a['area'],parts=fmt(a['components']))
        if n['native_state']!='ok':
            row['state']='unsafe_conversion' if 'quantization_range' in n.get('message','') else 'internal_error'
            rows.append(row)
            continue
        represented=converted(c,scale)
        source=measure(represented)
        timings={}
        result=exact(n['outers'],n['holes'],center=c['center'],timings=timings)
        # Classify each property separately. Regularization loses zero-measure contacts.
        row.update(input_exact=all(represented[k]==c[k] for k in ('support','holes','exclusions')),
                   converted_area=source['area'],converted_parts=fmt(source['components']),
                   reported=F(n['reported_area']),reported_ok=F(n['reported_area'])==a['area'],
                   output_area=result['area'],area_ok=result['area']==a['area'],
                   direct_n=len(n['direct_components']),count_ok=len(n['direct_components'])==len(a['components']),
                   reconstructed=fmt(result['components']),components_ok=result['components']==a['components'],
                   converted_topology_ok=len(source['components'])==len(a['components']),
                   overlay_count_ok=len(result['components'])==len(source['components']),
                   hole_count=len(n['holes']),result_support=supported(result),source_support=supported(a),
                   output_support_ok=supported(result)==supported(a),
                   restricted=F(n['reported_restricted']),restricted_ok=F(n['reported_restricted'])==a['restricted'],
                   min75_ok=(result['area']>=F(3,4))==(a['area']>=F(3,4)),
                   positive_ok=(result['area']>0)==(a['area']>0),
                   **timings)
        rows.append(row)
save('overlay',rows)
print('reference',len(records),'rectangular',sum(r['alternative']=='verified' for r in fallback))
for m in methods:
    group=[r for r in rows if r['method']==m and r['state']=='ok']
    print(m,len(group),{k:sum(not r[k] for r in group) for k in group[0] if k.endswith('_ok')})
