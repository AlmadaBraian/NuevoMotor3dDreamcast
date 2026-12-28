"""Relative yaw vs. a direct, unrotated representation and the historical rational oracle."""
from fractions import Fraction as F
from pathlib import Path
import csv, math, runpy, subprocess as sp, sys

out=Path(sys.argv[1])
out.mkdir(exist_ok=True,parents=True)
modes=sys.argv[2:] or ['OFF','ON']
oracle=runpy.run_path('experiments/7D3a_geometry/ampliacion/oracle.py')['exact']
quarters='--quarters' in modes
if quarters:
    modes.remove('--quarters')
    modes=modes or ['OFF','ON']

def box(x,y,w,h):
    return [(x,y),(w,y),(w,h),(x,h)]

# Local coordinates before the exact diagonal scale (2,3).
rect=box(0,0,.375,1)
fork=[(0,0),(.125,0),(.125,.5),(.375,.5),(.375,0),(.5,0),(.5,1),(0,1)]
cases={'aligned':[rect],'reverse':[rect[::-1]],'cycle':[rect[2:]+rect[:2]],
       'split':[fork], 'hole':[box(0,0,.5,1),box(.125,.125,.375,.25)],
       'triangle':[[(0,0),(.5,0),(0,1)]],'edge':[box(.25,0,.75,1)]}
if '--continuity' in modes:
    modes.remove('--continuity')
    if not modes:
        modes=['OFF','ON']
    low=.125
    high=math.nextafter(low,1)
    left,right=.1875,.3125
    two=[(0,0),(left,0),(left,.5),(right,.5),(right,0),(.5,0),(.5,1),(0,1)]
    joined=[(0,0),(left,0),(left,low),(right,low),(right,0),(.5,0),
            (.5,1),(right,1),(right,high),(left,high),(left,1),(0,1)]
    # On X the scale of two is lossless for both adjacent doubles.
    cross=[(z,x) for x,z in joined]
    cases={'two':[two],'joined':[joined],'reverse_joined':[joined[::-1]],'cross':[cross]}

def payload(name,paths,policy,anchor,turn=0):
    row=[name,90*turn+(-15 if anchor else 0),100000000.25 if anchor else 0,0,policy,int(anchor),len(paths)]
    for ring in paths:
        row.append(len(ring))
        for x,z in ring:
            row.extend([x if anchor else 2*x,0,z if anchor else 3*z])
    return ' '.join(map(str,row))+'\n'

def reference(paths,policy,anchor):
    expected={}
    for i in range(-1,3):
        for j in range(-1,4):
            # The plain payload serializes an already scaled binary64.
            # The entity payload scales the original binary64 in the scene.
            rings=[[(2*F(x)-i,(3*F(z) if anchor else F(3*z))-j) for x,z in ring] for ring in paths]
            r=oracle(rings[:1],rings[1:])
            a,b=r['surface_center'],r['hole_center']
            cls=4 if b==0 else 3 if b>0 else 2 if a==0 else 1 if a>0 else 0
            area=r['area']
            if area>0 and (area==1,cls in (1,2),area>=F(3,4))[policy]:
                expected[i,j]=(cls,int(area==1),area,int(cls in (1,2)),sorted(r['components']))
    return expected

def check(mode):
    binary=Path('build/V4')/mode/'grid_general_test.exe'
    with (out/(mode+'_relative.csv')).open('x',newline='',encoding='utf8') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow(['case','policy','hierarchy','examined','discarded','live','multiple','status'])
        for name,paths in cases.items():
            for trial in range(9 if quarters else 3):
                policy=trial%3
                turn=(-1,1,2)[trial//3] if quarters else 0
                for anchor in (False,True):
                    expected=reference(paths,policy,anchor)
                    # A clockwise quarter turn maps the unit square with
                    # lower corner (i,j) to the one at (j,-i-1).
                    for _ in range(turn%4):
                        expected={(j,-i-1):v for (i,j),v in expected.items()}
                    label=name+('_q'+str(turn) if quarters else '')
                    data=payload(label,paths,policy,anchor,turn)
                    r=sp.run([binary,'probe'],input=data,capture_output=True,text=True,check=True)
                    with (out/(mode+'_relative.log')).open('a',encoding='utf8',newline='\n') as log:
                        log.write(data+r.stdout+r.stderr)
                    head,*rows=r.stdout.splitlines()
                    _,key,ready,n,discarded,count=head.split()
                    assert key==label and ready=='1' and not r.stderr,(data,r.stderr)
                    assert int(n)==int(discarded)+len(rows) and len(rows)==int(count)
                    actual={}
                    for row in rows:
                        _,i,j,e,cls,full,cov,y,owners,num,*parts=row.split()
                        assert e=='1' and F(y)==0 and int(num)==len(parts)
                        actual[int(i),int(j)]=(int(cls),int(full),F(cov),int(owners),sorted(map(F,parts)))
                    assert actual==expected and len(actual)==len(rows),(data,actual,expected)
                    w.writerow([label,policy,int(anchor),n,discarded,count,sum(len(t[-1])>1 for t in actual.values()),'ok'])
    print(mode,len(cases)*(18 if quarters else 6),'exact comparisons')

for mode in modes:
    check(mode)
if modes==['OFF','ON'] and '--continuity' not in sys.argv and not quarters:
    for name in ('contact_v3','verify_v3'):
        code=Path('tests/'+name+'.py').read_text(encoding='utf8').replace('build/V3','build/V4')
        sp.run([sys.executable,'-B','-X','utf8','-c',code,out,'geometry'],check=True)
