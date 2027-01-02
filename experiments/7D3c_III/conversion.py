from common import *
import math
run('compile_bridge',['g++','-std=c++17','-ffp-contract=off','-O3','-DNDEBUG','-Isrc',lab/'bridge.cpp',
                      *['src/grid/'+s+'.cpp' for s in ['Grid','Precision','Preparation']],
                      'src/scene/Scene.cpp','src/scene/Spatial.cpp','-o',build/'bridge.exe'])
lines=run('bridge',[build/'bridge.exe']).splitlines()
rows=[]
def test(label,x,value):
    for method,scale in [('Boost',1),('C6',10**6),('C9',10**9),('C42',2**42)]:
        binary=F(float(value))
        y=float(binary)*scale
        if method=='Boost':
            rep=binary
        elif not math.isfinite(y) or abs(y)>1e15:
            rep=None
        else:
            n=math.floor(abs(F(y))+F(1,2))
            rep=F(n if y>=0 else -n,scale)
        rows.append(dict(case=label,backend=method,authority=x,binary64=binary,represented=rep,
            cast='exact' if x==binary else 'loss',conversion='blocked' if rep is None else 'exact' if rep==binary else 'loss',
            end='blocked' if rep is None else 'exact' if rep==x else 'loss'))
for line in lines:
    kind,*a=line.split()
    if kind=='env': assert a[0]=='53' and a[2:]==['1','1']
    if kind=='center':
        x,k,off,v,z=map(float,a)
        expected=(F(int(k))+F(1,2))*(F(3,4) if x==2**51 else 1)
        assert F(off)==expected
        key=f'{x}_{int(k)}'
        test('world_'+key,F(x)+expected,v)
        test('local_'+key,expected,off)
        test('localZ_'+key,F(z),z)
    if kind=='angle':
        d,r,p,equal,before=map(float,a[:5])
        assert F(d)%360==F(r)%360
        assert bool(equal)==(F(d)%360==359) and bool(before)==(F(d)%360<359)
        if d%90==0:
            for j,shift in enumerate({0:(1,1),90:(-1,1),180:(-1,-1),270:(1,-1)}[d%360]):
                test(f'cardinal{d}_{j}',(F(.1) if not j else 0)+F(shift,2),float(a[5+j]))
    if kind=='chain':
        origin=F(float(a[0]))
        test('worldChain_'+a[0],origin+F(1,4),float(a[2]))
        test('regionalChain_'+a[0],F(1,4),float(a[3]))
        test('inherited_'+a[0],origin+F(1,4),float(a[5]))
for n in [2**53-1,2**53,2**53+1,-2**53-1,2**63-1,-2**63]:
    test('integer_'+str(n),F(n),float(n))
save('conversion',rows)
print(len(rows),lines[-2:])
