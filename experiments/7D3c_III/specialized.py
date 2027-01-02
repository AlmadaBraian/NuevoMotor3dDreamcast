"""Independent exact convex specialization for ordered simple convex input only."""
from common import *
from cases import box
import math,tracemalloc,statistics

def orient(a,b,c):
    return (b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])

def clip(vertices):
    points=[(q(x),q(y)) for x,y in vertices]
    if len(set(points))!=len(points) or len(points)<3:return None
    signs={v>0 for a,b in zip(points,points[1:]+points[:1]) for p in points if (v:=orient(a,b,p))}
    if len(signs)!=1:return None
    for axis,edge,sign in [(0,0,1),(1,0,1),(0,1,-1),(1,1,-1)]:
        result=[]
        for a,b in zip(points,points[1:]+points[:1]):
            ia=(a[axis]-edge)*sign>=0
            ib=(b[axis]-edge)*sign>=0
            if ia:result.append(a)
            if ia!=ib:
                t=(edge-a[axis])/(b[axis]-a[axis])
                result.append(tuple(x+t*(y-x) for x,y in zip(a,b)))
        points=result
    return abs(sum((a[0]*b[1]-a[1]*b[0] for a,b in zip(points,points[1:]+points[:1])),F(0)))/2

slope=[(-1,0),(2,1),(-1,1)]
# A20 split on x=1/2 below Q. Each half decomposes into rectangle and triangle.
items=[('slope',slope,F(1,2)),('slope_reversed',slope[::-1],F(1,2)),
       ('touch',box(1,0,2,1),0),('negative',box(-1,0,.75,1),F(3,4)),
       ('ulp',box(.4,.5,.6,math.nextafter(.5,1)),(q(.6)-q(.4))*F(1,2**53)),
       ('A20_left_strip',box(0,0,.25,1),F(1,4)),
       ('A20_left_tri',[(.25,0),(.5,0),(.25,1)],F(1,8)),
       ('A20_right_strip',box(.75,0,1,1),F(1,4)),
       ('A20_right_tri',[(.5,0),(.75,0),(.75,1)],F(1,8))]
rows=[]
for key,r,expected in items:
    area=clip(r)
    assert area==expected==exact([r])['area']
    rows.append(dict(case=key,area=area,expected=expected))
a20=next(c for c in hist.input_records() if c['id'].startswith('A20'))
assert clip(a20['support'][0]) is None
assert sum(row['area'] for row in rows[-4:])==F(3,4)
save('convex',rows)
# Observer-only timings, Python allocation high-water measured separately.
samples=[]
for name,fn in [('clip',lambda:clip(slope)),('arrangement',lambda:exact([slope])['area'])]:
    for n in (100,1000):
        for j in range(3):
            begin=time.perf_counter_ns()
            values=[fn() for _ in range(n)]
            elapsed=(time.perf_counter_ns()-begin)/1e6
            assert values==[F(1,2)]*n
            del values
            tracemalloc.start()
            results=[fn() for _ in range(n)]
            live,peak=tracemalloc.get_traced_memory()
            tracemalloc.stop()
            del results
            samples.append(dict(method=name,n=n,rep=j,ms=elapsed,live_python=live,peak_python=peak))
save('alternative_bench',samples)
