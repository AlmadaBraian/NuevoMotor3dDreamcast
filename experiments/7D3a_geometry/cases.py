"""Neutral fixtures. P, R and components are analytic fractions of Q."""
import random
def box(a=0,b=0,c=1,d=1):
    return [(a,b),(c,b),(c,d),(a,d)]
def records():
    rows=[]
    big=box(-2,-2,3,3)
    def add(idx, s=big, p=1, h=(), e=(), r=0, comp=None, support=True, central=None,
            center=(-0+1,-1,-1,0), group='7C', plane=(0,0,0), y=None, grid=(0,0,1,0,0,0), note=''):
        a,b,l,t,i,j=grid
        if comp is None: comp=[p] if p else []
        if central is None:central=p if support else -1
        if y is None and support:y=plane[2]
        rows.append(dict(id=str(idx),group=group,S=s,H=h,E=e,grid=grid,plane=plane,note=note,
            expected=dict(P=p,R=r,parts=sorted(comp),central=central,flags=center,Y=y,
            policies=[int(p==1),int(p>0 and support),int(p>=.75),int(p>0)])))
    for i in range(2):
        for j in range(3):add(f'01_{i}_{j}',box(0,0,2,3),grid=(0,0,1,0,i,j))
    add('02a',box(.25,0,1.25,1),.75)
    add('02b',box(.25,0,1.25,1),.25,grid=(0,0,1,0,1,0),support=False,center=(-1,-1,-1,0))
    add('03',box(-1,0,0,1),grid=(0,0,1,90,0,0))
    add('03b',box(-1,0,0,1),grid=(0,0,1,-270,0,0))
    add('04',box(-2,-3,-1,-2),grid=(0,0,1,0,-2,-3))
    add('05',[(0,0),(1,0),(0,1)],.5,center=(0,-1,-1,0))
    add('06',[(0,0),(1,0),(1,.5),(.5,.5),(.5,1),(0,1)],.75,center=(0,-1,-1,0))
    def u(y):return [(0,-1),(1,-1),(1,1),(.75,1),(.75,y),(.25,y),(.25,1),(0,1)]
    def split(idx,s=big,h=(),p=.5,comp=(.25,.25),g='7C',hf=-1):
        add(idx,s,p,h=h,comp=comp,group=g,support=False,center=(1 if hf>=0 else -1,hf,-1,0))
    split('07',u(-.1))
    add('08',p=.9375,h=[box(.125,.125,.375,.375)])
    split('09',h=[box(.25,-.5,.75,1.5)],hf=1)
    add('10',p=.96,h=[box(.4,.4,.6,.6)],support=False,center=(1,1,-1,0))
    for n in ['11','39']:add(n,box(1,0,2,1),0,support=False,center=(-1,-1,-1,0))
    add('12',box(0,0,.5,1),.5,center=(0,-1,-1,0))
    add('13',p=.875,h=[box(.5,.25,.75,.75)],support=False,center=(1,0,-1,0))
    add('14',e=[box(.5,.25,.75,.75)],r=.125,center=(1,-1,0,1))
    # Triangular notch pinches the bottom of Q at one point.
    split('15',[(0,-1),(1,-1),(1,1),(.75,1),(.5,0),(.25,1),(0,1)],p=.75,comp=(.375,.375))
    split('16',u(0))
    add('17',[(0,0),(.5,0),(1,0),(1,1),(.5,1),(0,1)],group='synthetic')
    add('18',box())
    for n,w in [('19',.0001),('20',2**-45)]:
        split(n,u(w),p=.5+.5*w,comp=[.5+.5*w],g='synthetic' if n=='20' else '7C')
    add('21',e=[box(0,0,.25,1)],r=.25)
    mid=box(.25,.25,.75,.75)
    add('22',e=[mid],r=.25,center=(1,-1,1,1))
    for key,e,r,mask in [
        ('23',[box(0,0,.75,1),box(.25,0,1,1)],1,3),
        ('24',[mid,mid],.25,3),('25',[box(),mid],1,3),
        ('26',[box(0,0,.75,1),box(.25,0,1,1),mid],1,7),
        ('26line',[box(0,0,.5,1),box(.5,0,1,1)],1,3),
        ('26point',[box(0,0,.5,.5),box(.5,.5,1,1)],.5,3)]:
        add(key,e=e,r=r,center=(1,-1,0 if key.startswith('26') and len(key)>2 else 1,mask),group='H04')
    for key,e,r in [('27a',mid,0),('27b',box(0,0,.75,.75),.3125)]:
        add(key,p=.75,h=[mid],e=[e],r=r,support=False,center=(1,1,1,1),group='H04')
    for k,h in [('28a',-2),('28b',3),('29a',1),('29b',1)]:add(k,plane=(0,0,h))
    add('30',plane=(2,-1,-3),y=-2.5)
    add('31',box(4,0,6,2),grid=(4,0,1,0,0,0),plane=(0,0,-2),note='entity')
    add('32',box(.25,0,2.25,1),grid=(.25,0,1,0,0,0),plane=(0,3,-.5),y=1,note='hierarchy')
    b=10**9
    add('33',box(b+.25,b,b+1.25,b+1),.75,grid=(b,b,1,0,0,0))
    for k,l in [('34a',1e-4),('34b',1e5)]:add(k,box(0,0,l,l),grid=(0,0,l,0,0,0))
    add('35',box(0,0,2**-35,1),2**-35,support=False,center=(-1,-1,-1,0),group='synthetic')
    add('38',box(0,0,.75,1),.75)
    add('38b',box(0,0,.75-2**-40,1),.75-2**-40)
    add('38c',box(0,0,.75+2**-40,1),.75+2**-40)
    add('07central',[(0,-1),(1,-1),(1,1),(.875,1),(.875,-.25),(.625,-.25),(.625,1),(0,1)],
        p=.75,comp=[.625,.125],central=.625)
    add('04holevertex',p=.9375,h=[box(.5,.5,.75,.75)],support=False,center=(1,0,-1,0))
    add('03angle',big,grid=(0,0,1,33,0,0))
    rng=random.Random(73143)
    for n in range(32):
        # integer occupancy of 16x16 elementary squares is exact for these inputs.
        coords=[tuple(sorted(rng.sample(range(17),2))) for _ in range(8)]
        e=[box(a/16,c/16,b/16,d/16) for (a,b),(c,d) in zip(coords[::2],coords[1::2])]
        covered={(i,j) for (a,b),(c,d) in zip(coords[::2],coords[1::2]) for i in range(a,b) for j in range(c,d)}
        for suffix,regions in [('f',e),('r',e[::-1]),('d',e+[e[0]])]:
            membership=[1 if a<.5<c and b<.5<d else 0 if a<=.5<=c and b<=.5<=d else -1 for ((a,b),_,(c,d),_) in regions]
            mask=sum(1<<i for i,x in enumerate(membership) if x>=0)
            add(f'random{n}{suffix}',e=regions,r=len(covered)/256,center=(1,-1,max(membership),mask),group='H04')
    return rows
