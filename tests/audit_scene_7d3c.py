"""Scene and planar audit. Python Fraction and the pre-Boost 7D.3a oracle."""
from fractions import Fraction as Q
from pathlib import Path
import sys,runpy,os,math,csv,subprocess as sp,collections
from functools import lru_cache
out,root=map(Path,sys.argv[1:3])
bank=runpy.run_path('experiments/7D3a_geometry/cases.py')
box=bank['box']
exact=runpy.run_path('experiments/7D3a_geometry/ampliacion/oracle.py')['exact']
rows={}
def add(name,s=None,holes=(),grid=(0,0,1,0,0,0),plane=(0,0,0),cuts=(),rule=2,t=.75):
    assert name not in rows
    rows[name]=(s if s is not None else box(),holes,grid,plane,cuts,rule,t)

for f in bank['records']():
    add('orig_'+f['id'],f['S'],f['H'],f['grid'],f['plane'],f['E'])
assert len(rows)==151
for n,x in enumerate([0,.1,.25,.5,1.1,10.1]):
    for i in range(-10,10):
        add(f'cb{n}_{i}',box(-11,0,21,1),grid=(x,0,1,0,i,0))
for a in [-.1,-10.1,45,90,180,270,360]:
    add('angle'+str(a),box(-2,-2,2,2),grid=(0,0,1,a,0,0))
for rule in range(3):
    for name,u in [('low',math.nextafter(.75,0)),('equal',.75),('high',math.nextafter(.75,1))]:
        add(f'threshold{rule}_{name}',box(0,0,u,1),rule=rule)
    for name,h in [('edge',box(1,.25,1.5,.75)),('vertex',box(1,1,1.5,1.5)),
                   ('inside',box(.25,.25,.75,.75)),('boundary',box(.5,.5,.75,.75))]:
        add(f'hole{rule}_{name}',box(-1,-1,2,2),[h],rule=rule,plane=(1,0,2))
for k in ('anchored','tilted'):
    add(k,grid=(1e8,0,1,0,0,0),plane=(1,0,0))
add('regional',box(.25,0,2.25,3),plane=(1,0,-.25))
add('stack',plane=(2,-1,3))
add('partial')
add('bands')
add('budget',box(0,0,2,1))
add('cancel')
add('range',grid=(1e30,0,1,0,0,0))
add('decimal',[(0,0),(10,0),(10,10),(8,10),(6.25,3),(3.75,3),(2.5,10),(0,10)],
    [[(1.1,1.25),(3.2,1.33),(2.23,2.1)]])
add('corridor',[(0,-1),(.4,-1),(.4,.5),(.6,.5),(.6,-1),(1,-1),(1,1),(.6,1),
                (.6,math.nextafter(.5,1)),(.4,math.nextafter(.5,1)),(.4,1),(0,1)])
add('excluded',cuts=[box(.25,.25,.75,.75)])
add('zeroMinimum',box(1,0,2,1),t=0)
add('largeCenter',box(2**51,0,2**51+1,1),grid=(2**51,0,.75,0,0,0),rule=0)

def encode(name):
    shell,holes,grid,(a,b,c),cuts,rule,t=rows[name]
    def ring(r):
        return [len(r)]+[v for x,z in r for v in (x,a*x+b*z+c,z)]
    data=[name,*grid,rule,t,a,b,c,*ring(shell),len(holes)+len(cuts)]
    for group,flag in [(holes,1),(cuts,0)]:
        for r in group:data.extend([flag,*ring(r)])
    return ' '.join(map(str,data))+'\n'

def transform(name,layer):
    s,h,grid,plane,_,_,_=rows[name]
    ox,oz,side,angle,i,j=grid
    if angle%90:return None
    a,b,y=map(Q,plane)
    if layer=='upper':y+=5
    anchored=name=='anchored' and layer!='planar'
    if anchored:
        a,b,y=Q(1),Q(0),-Q(400000001,4)
    co,si=[(1,0),(0,1),(-1,0),(0,-1)][int(angle/90)%4]
    def uv(r):
        for x,z in r:
            x,z=Q(x),Q(z)
            if anchored:x,z=2*x+Q(400000001,4),3*z
            x-=Q(ox)
            z-=Q(oz)
            yield ((co*x+si*z)/Q(side),(co*z-si*x)/Q(side))
    return tuple(uv(s)),tuple(tuple(uv(r)) for r in h),co,si,a,b,y

def contact(h):
    # Closed convex cell vs these axis-aligned rectangular holes or triangle.
    # Only checked for area=1, so no positive-area overlap is possible.
    for ring in h:
        for (u,v),(x,y) in zip(ring,ring[1:]+ring[:1]):
            lo,hi=Q(0),Q(1)
            for a,b in ((u,x),(v,y)):
                if a==b:
                    if not 0<=a<=1:hi=-1
                else:
                    p,q=sorted((-a/(b-a),(1-a)/(b-a)))
                    lo,hi=max(lo,p),min(hi,q)
            if lo<=hi:return True
    return False

@lru_cache(None)
def measure(s,h,i,j):
    def local(r):return [(x-i,y-j) for x,y in r]
    holes=list(map(local,h))
    ref=exact([local(s)],holes)
    return ref,ref['area']==1 and not contact(holes)

def expected(name,frame,i,j):
    s,h,co,si,a,b,y=frame
    _,_,(ox,oz,size,*_),_,_,rule,t=rows[name]
    side=Q(size)
    x=Q(ox)+side*(co*(2*i+1)-si*(2*j+1))/2
    z=Q(oz)+side*(si*(2*i+1)+co*(2*j+1))/2
    height=a*x+b*z+y
    ref,full=measure(s,h,i,j)
    sc,hc=ref['surface_center'],ref['hole_center']
    cls=4 if hc==0 else 3 if hc>0 else 2 if sc==0 else 1 if sc>0 else 0
    frac=ref['area']
    accept=frac>0 and [full,cls in (1,2),frac>=Q(t)][rule]
    unique=ref['central_component']
    return [1 if accept else 2,frac,frac*side**2,height,cls,int(full),
            *([x,height,z] if cls in (1,2) else ['-']*3),
            unique*side**2 if unique is not None else '-',
            sorted(k*side**2 for k in ref['components'])]

def analyze(name,layer,v,run):
    planar=layer=='planar'
    def verdict(status,why):return [name,layer,status,why]
    def safe(cond,why):
        return verdict('indeterminado justificado' if cond else 'incorrecto',why)
    if not planar:
        issue,ready,examined,discarded,count,excluded=map(int,v[14:20])
        records=v[20:]
        if len(records)!=count or (ready and examined!=discarded+count):
            return verdict('incorrecto','record count')
        if issue:
            if ready or run[0] or count or v[1]!='-' or v[0]!='3':
                return verdict('incorrecto','unverified input used')
            reason=['none','invalid input','inherited loss','arithmetic loss','unrepresentable',
                    'unsafe conversion','uncertain','contradiction','zero projection','unsupported'][issue]
            return verdict('no soportado' if issue in (1,9) else 'indeterminado justificado',reason)
        if excluded!=len(rows[name][4]):
            return verdict('incorrecto','exclusion count')
        if name in ('range','budget'):
            return safe(not ready and not run[0] and not count and not examined,
                        'enumeration blocked; inspection separate')
        if name=='bands':
            return safe(not ready and not run[0] and v[1:5]==['1','1','0','1'] and
                        v[9:12]==['-']*3 and int(v[13])>0,'components only')
    frame=transform(name,layer)
    if not frame:
        ok=v[0]=='3' and v[1]=='-' and (planar or not ready and not run[0] and not count)
        return verdict('no soportado' if ok else 'incorrecto','non-cardinal')
    if v[1]=='-':
        return safe(v[0]=='3' and int(v[13])>0 and (planar or not ready),'cell unresolved')
    i,j=rows[name][2][-2:]
    exp=expected(name,frame,i,j)
    actual=[Q(k) if k!='-' else '-' for k in v[:9]+v[10:11]]
    actual.append([] if v[11]=='empty' else sorted(map(Q,v[11].split(';'))))
    differences=[field for field,l,r in zip('exist coverage area height class full X Y Z central components'.split(),actual,exp) if l!=r]
    if v[12]!='1':differences.append('restriction evaluated')
    if differences:return verdict('incorrecto',' '.join(differences))
    if planar:return verdict('correcto','selected cell')
    if not ready:return verdict('indeterminado justificado','incomplete scope')
    # Reconstruct all required keys and values independently, with a halo around the envelope.
    s=frame[0]
    xs,ys=zip(*s)
    required=[]
    for u in range(math.floor(min(xs))-1,math.ceil(max(xs))+1):
        for w in range(math.floor(min(ys))-1,math.ceil(max(ys))+1):
            ref=expected(name,frame,u,w)
            if ref[0]==1:required.append(f'{u}:{w}:1:{ref[1]}:{ref[3]}')
    if required!=records:return verdict('incorrecto','keys/order/coverage/height')
    if not run[0] and name!='partial':return verdict('incorrecto','unexpected run status')
    return verdict('correcto','inspection and all accepted keys')

payload=''.join(map(encode,rows)).encode()
for mode in sys.argv[3:] or ('OFF','ON'):
    exe=root/mode/'grid_integral.exe'
    cmd=['g++','-std=c++17','-O3','-DNDEBUG','-Isrc','tests/GridIntegralProbe.cpp',
         str(exe.parent/'liben_grid.a'),str(exe.parent/'liben_scene.a'),'-o',str(exe)]
    with (out/(mode+'_probe_build.log')).open('xb') as f:
        f.write((sp.list2cmdline(cmd)+'\n').encode()); f.flush()
        sp.run(cmd,stdout=f,stderr=sp.STDOUT,check=True)
    r=sp.run([exe],input=payload,capture_output=True)
    (out/(mode+'_probe.txt')).write_bytes(r.stdout)
    (out/(mode+'_diagnostics.txt')).write_bytes(r.stderr)
    r.check_returncode()
    lines={}
    for line in r.stdout.decode().splitlines():
        name,layer,*v=line.split()
        assert (name,layer) not in lines
        lines[name,layer]=v
    report=[]
    for name in rows:
        run=list(map(int,lines[name,'run']))
        report.append(analyze(name,'planar',lines[name,'planar'],run))
        if name=='cancel':
            report.append([name,'run','indeterminado justificado' if run==[0,4,1,0] else 'incorrecto','cancel'])
            continue
        for layer in (['base','upper'] if name in ('stack','partial') else ['base']):
            report.append(analyze(name,layer,lines[name,layer],run))
    with (out/(mode+'_integral.csv')).open('x',encoding='utf8',newline='') as f:
        writer=csv.writer(f,lineterminator='\n')
        writer.writerow(['case','path','status','detail'])
        writer.writerows(report)
    print(mode,collections.Counter(r[2] for r in report),[r for r in report if r[2]=='incorrecto'][:8],flush=True)
