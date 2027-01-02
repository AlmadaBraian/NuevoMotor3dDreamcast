"""Independent numerical cross-check of bounded outputs. Run after grid_bounds_test."""
from decimal import Decimal as D, getcontext
from fractions import Fraction as Q
from pathlib import Path
import math,sys,struct,collections
getcontext().prec=100
pi=D('3.1415926535897932384626433832795028841971693993751058209749445923078164062862089986280348253421170679')
def trig(d):
    a=d*pi/180
    def component(k):
        return sum((-1)**i*a**(2*i+k)/math.factorial(2*i+k) for i in range(48))
    return component(0),component(1)

def area(r,i,j):
    # Clip the surface in grid coordinates, opposite to the C++ cell clipping.
    for axis,v,sign in ((0,i,1),(0,i+1,-1),(1,j,1),(1,j+1,-1)):
        new=[]
        for p,q in zip(r,r[1:]+r[:1]):
            a,b=sign*(p[axis]-v),sign*(q[axis]-v)
            if a>=0:new.append(p)
            if a*b<0:new.append(tuple(x+(y-x)*a/(a-b) for x,y in zip(p,q)))
        r=new
    return abs(sum(x*v-y*u for (x,y),(u,v) in zip(r,r[1:]+r[:1])))/2 if r else D(0)

def f32(x):return D(struct.unpack('f',struct.pack('f',x))[0])
def inside(pair,num):
    a,b=map(Q,pair)
    assert a<=Q(num)<=b,(pair,num)
rows=collections.defaultdict(dict)
seen=set()
for line in Path(sys.argv[1]).read_text(encoding='utf8').splitlines():
    tag,*v=line.split()
    if tag=='three_level_scaled_rotated':
        c,s=trig(f32(.1));u,w=trig(f32(-.2))
        x=D(10)**6+c*f32(1.0001)*(D('.25')+u/8)-s*w/8
        inside(v,x)
        seen.add(tag)
    if tag=='decimal':
        pts=[(1.1,1.25),(3.2,1.33),(2.23,2.1)]
        hole=abs(sum(Q(x)*Q(b)-Q(y)*Q(a) for (x,y),(a,b) in zip(pts,pts[1:]+pts[:1])))/2
        assert Q(v[0])==100-(Q(11,2)+Q(5,2))*7/2-hole
        seen.add(tag)
    if tag=='corridor':
        assert Q(v[0])==1-(Q(.6)-Q(.4))*(1-Q(1,2**53))
        seen.add(tag)
    if tag in ('cell','tilt'):
        key=float(v.pop(0)) if tag=='cell' else 'tilted'
        i,j,e=map(int,v[:3])
        assert (i,j) not in rows[key]
        rows[key][i,j]=(e,v[3:])
assert seen=={'decimal','corridor','three_level_scaled_rotated'}
assert set(rows)=={-.1,-10.1,45.,'tilted'}
for key,cells in rows.items():
    if key=='tilted':
        c,s=trig(D(15))
        ring=[(D('.25')+2*c*x+3*s*z,-2*s*x+3*c*z) for x,z in [(0,0),(1,0),(1,1),(0,1)]]
    else:
        c,s=trig(D(key))
        ring=[(x*c+y*s,y*c-x*s) for x,y in [(-2,-2),(2,-2),(2,2),(-2,2)]]
    # Exact clipping of the high-precision reference vertices. A subcell
    # wholly inside must have area one even after several intersections.
    ring=[(Q(x),Q(z)) for x,z in ring]
    count=0
    for i in range(-5,6):
        for j in range(-5,6):
            a=area(ring,i,j)
            if (i,j) not in cells:
                assert a==0
                continue
            e,limits=cells[i,j]
            inside(limits[:2],a)
            assert e==(1 if a>=D('.75') else 2)
            count+=e==1
            if key=='tilted':
                inside(limits[2:],(c*(i+D('.25'))-s*(j+D('.5'))))
    print(key,len(cells),count)
