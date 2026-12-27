from pathlib import Path
import csv,runpy,sys,subprocess as sp
out,root=map(Path,sys.argv[1:3])
mode=sys.argv[3]
b=root/mode
binary=b/'bounds_probe.exe'
sp.run(['g++','-std=c++17','-O3','-DNDEBUG','-Isrc','tests/BoundsBench.cpp',b/'liben_grid.a',b/'liben_scene.a','-lpsapi','-o',binary],check=True)
sys.argv=['oracle',str(out/'after'/f'{mode}_bounds.log')]
ref=runpy.run_path('tests/check_bounds.py')
D,Q=ref['D'],ref['Q']
for n in [2,3]:
    path=out/f'{mode}_policies_{n}.csv'
    with path.open('xb') as f:
        sp.run([binary]+(['original'] if n==3 else []),stdout=f,check=True)
    rows=list(csv.DictReader(path.open()))
    assert len(rows)==(12 if n==2 else 3)
    for r in rows:
        c,s=ref['trig'](D(float(r['angle'])))
        ring=[(Q(x*c+z*s),Q(z*c-x*s)) for x,z in [(-2,-2),(n,-2),(n,n),(-2,n)]]
        count=0
        for i in range(-6,6):
            for j in range(-6,6):
                x,z=i+D('.5'),j+D('.5')
                a=ref['area'](ring,i,j)
                inside=-2<=x*c-z*s<=n and -2<=x*s+z*c<=n
                count+=int(a>0 and (a==1,inside,a>=Q(3,4))[int(r['policy'])])
        assert count==int(r['exists']) and r['unknown']=='0' and r['complete']=='1',r
    print(path,'verified',len(rows))
