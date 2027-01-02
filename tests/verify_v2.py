"""Compare V.2 against the 7D.3a vertical arrangement, independent of Boost."""
from decimal import Decimal as D,getcontext
from fractions import Fraction as F
from pathlib import Path
import csv,sys,subprocess,runpy,math,collections
from functools import lru_cache
getcontext().prec=80
pi=D('3.1415926535897932384626433832795028841971693993751058209749445923078164062862089986')
oracle=runpy.run_path('experiments/7D3a_geometry/ampliacion/oracle.py')['exact']
out=Path(sys.argv[1])
out.mkdir(parents=True,exist_ok=True)
@lru_cache(None)
def trig(angle):
    if angle==0:return F(1),F(0)
    x=D(float(angle))*pi/180
    def part(k):return F(sum((-1)**i*x**(2*i+k)/math.factorial(2*i+k) for i in range(42)))
    c,s=part(0),part(1)
    if angle==45:s=c
    return c,s
def box(a,b,c,d):return [(a,b),(c,b),(c,d),(a,d)]
square=box(-2,-2,2,2)
notch=[(-1.75,-1.3),(2,-1.3),(2,2),(.65,2),(.65,-.35),(.35,-.35),(.35,2),(-1.75,2)]
thin=[(0,-1),(.4,-1),(.4,.5),(.6,.5),(.6,-1),(1,-1),(1,1),(.6,1),
      (.6,math.nextafter(.5,1)),(.4,math.nextafter(.5,1)),(.4,1),(0,1)]
hole=box(-1.25,-.6,-.8,.43)
cases={}
def add(name,d,s,h=(),anchor=False,origin=(.0625,-.125),slope=False):
    cases[name]=d,s,h,anchor,origin,slope
for theta in [-.1,-10.1,45]:add('sq'+str(theta),theta,square,origin=(0,0))
add('orig03',33,box(-2,-2,3,3),origin=(0,0))
add('triangle',20,[(-1,-1),(2,.25),(.125,2)])
add('concave',-10.1,notch)
add('reversed',-10.1,list(reversed(notch)))
add('cycle',-10.1,notch[3:]+notch[:3])
add('with_hole',-10.1,notch,[hole],slope=True)
add('double_hole',23,notch,[hole,box(.8,.2,1.3,.4)])
add('decimal',13,square,[[(.1,.25),(1.2,.33),(.23,1.1)]])
add('ulp',-.1,thin)
add('bridge',-.1,thin,origin=(.015625,-.015625))
add('split',-.1,[(.55 if x==.65 else .45 if x==.35 else x,z) for x,z in notch])
add('tilted',0,box(0,0,1,1),anchor=True,origin=(1e8,0),slope=True)
add('hierarchy',-10.1,notch,[hole],anchor=True,origin=(1e8+.125,.0625),slope=True)
add('contact',45,box(0,0,1,1),origin=(0,0))
def encode(name,p):
    d,s,h,anchor,(x,z),slope=cases[name]
    a=[name+'_'+str(p),d,x,z,p,int(anchor),1+len(h)]
    for ring in [s,*h]:
        a.append(len(ring))
        for u,v in ring:a.extend([u,u if slope else 0,v])
    return ' '.join(map(str,a))+'\n'
def frame(name):
    d,s,h,anchor,(x,z),slope=cases[name]
    c,w=trig(d)
    a,b=trig(15)
    def ring(path):
        r=[]
        for u,v in path:
            u,v=F(u),F(v)
            if anchor:u,v=10**8+F(1,4)+2*a*u+3*b*v,-2*b*u+3*a*v
            u-=F(x);v-=F(z)
            r.append((u*c+v*w,v*c-u*w))
        return r
    return ring(s),[ring(k) for k in h]
@lru_cache(None)
def expected(name,i,j):
    s,h=frame(name)
    local=lambda r:[(x-i,y-j) for x,y in r]
    ref=oracle([local(s)],list(map(local,h)))
    a,b=ref['surface_center'],ref['hole_center']
    cls=4 if b==0 else 3 if b>0 else 2 if a==0 else 1 if a>0 else 0
    d,_,_,anchor,(ox,oz),slope=cases[name]
    c,w=trig(d)
    u,v=F(i)+F(1,2),F(j)+F(1,2)
    x,z=F(ox)+c*u-w*v,F(oz)+w*u+c*v
    if anchor:
        ca,sa=trig(15)
        x=ca*(x-10**8-F(1,4))-sa*z
    return ref,cls,x if slope else 0

def includes(pair,v):
    parts=list(map(F,pair.split(':')))
    return parts[0]<=v<=parts[-1]
def partsMatch(parts,values):
    # Matching by contained area, allowing equal components.
    if not parts:return not values
    return any(includes(parts[0],v) and partsMatch(parts[1:],values[:i]+values[i+1:]) for i,v in enumerate(values))

payload=''.join(encode(name,p) for name in cases for p in range(3))
for mode in sys.argv[2:]:
    with (out/(mode+'.log')).open('xb') as f:
        r=subprocess.run([Path('build/V2')/mode/'grid_general_test.exe','probe'],input=payload.encode(),stdout=subprocess.PIPE,stderr=f)
    (out/(mode+'.txt')).write_bytes(r.stdout)
    r.check_returncode()
    runs={}
    for line in r.stdout.decode().splitlines():
        a,*v=line.split()
        if a=='run':
            key,ready,n,reject,num=v
            runs[key]=(int(ready),int(n),int(reject),int(num),{})
        else:
            i,j,*props=v
            assert (int(i),int(j)) not in runs[a][-1]
            runs[a][-1][int(i),int(j)]=props
    assert len(runs)==len(cases)*3
    rows=[]
    for key,(ready,n,reject,num,cells) in runs.items():
        name,p=key.rsplit('_',1)
        ring,_=frame(name)
        xx,yy=zip(*ring)
        bad=[];pending=[];multiple=0;live=0
        if len(cells)!=num or n!=reject+num:bad.append('counts')
        keys={(i,j) for i in range(math.floor(min(xx))-1,math.ceil(max(xx))+1)
              for j in range(math.floor(min(yy))-1,math.ceil(max(yy))+1)}
        for i,j in sorted(keys|set(cells)):
            ref,cls,y=expected(name,i,j)
            area=ref['area']
            accept=area>0 and (area==1,cls in (1,2),area>=F(3,4))[int(p)]
            v=cells.get((i,j))
            if not v:
                if accept:bad.append((i,j,'missing'))
                continue
            e,center,full,cov,height,owners,numParts,*parts=v
            if e=='1':live+=1
            if e=='3' or '?' in (cov,height) or '-1' in (center,full,numParts):pending.append((i,j))
            if e!='3' and int(e)!=(1 if accept else 2):bad.append((i,j,'decision'))
            if center!='-1' and int(center)!=cls:bad.append((i,j,'class'))
            if full!='-1' and int(full)!=(area==1):bad.append((i,j,'full'))
            if cov!='?' and not includes(cov,area):bad.append((i,j,'area'))
            if height!='?' and not includes(height,y):bad.append((i,j,'height'))
            if owners!='-1' and int(owners)!=int(cls in (1,2)):bad.append((i,j,'owner'))
            if int(numParts)>1:multiple+=1
            if numParts!='-1' and not partsMatch(parts,ref['components']):bad.append((i,j,'parts'))
        if ready and pending:bad.append('false completion')
        rows.append([key,n,live,multiple,len(pending),'incorrecto' if bad else 'indeterminado' if pending or not ready else 'correcto',str(bad)])
    with (out/(mode+'.csv')).open('x',encoding='utf8',newline='') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow(['case_policy','examined','existing','multiple','pending','status','differences'])
        w.writerows(rows)
    print(mode,collections.Counter(a[-2] for a in rows),[a for a in rows if a[-2]=='incorrecto'][:2])
    assert not any(a[-2]=='incorrecto' for a in rows)
