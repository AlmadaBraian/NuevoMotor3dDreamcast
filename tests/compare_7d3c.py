"""Compare fresh precision evidence to the immutable I and II inputs."""
from pathlib import Path
from fractions import Fraction as F
import csv,sys,subprocess,re,collections
out,build=map(Path,sys.argv[1:3])
source=list(csv.DictReader(Path('RESULTADOS_BASELINE_7D3C_I.csv').read_text(encoding='utf8').splitlines()))
base=[r for r in source if r['grupo'] in ('center','angle','jerarquía Scene')]
indices=list(csv.DictReader(Path('resultados7D3C_II_final/indices.csv').read_text().splitlines()))
assert len(base)==141 and len(indices)==2000
data=''.join('{p} {origin} {side}\n'.format(**r) for r in indices)
def measure(mode):
    lines=(out/f'{mode}_precision.log').read_text(encoding='utf8').splitlines()
    actual=[r.split() for r in lines if r.startswith(('center ','angle ','hierarchy '))]
    for r,line in zip(base,actual,strict=True):
        status='correcto'
        if line[0]=='center':
            _,x,i,u,v=line
            assert F(float(x))==F(r['valor_binario_exacto']) and int(i)==int(r['i'])
            if [F(float(x))+F(u),F(v)]!=list(map(F,r['esperado_semantico'].split())):status='incorrecto'
        elif line[0]=='angle':
            assert F(float(line[1]))==F(r['valor_binario_exacto'])
            if F(float(line[2]))%360!=F(r['esperado_semantico']):status='incorrecto'
        else:
            assert line[1]==r['id']
            if line[3]=='uncertain':
                status='indeterminado justificado' if line[1]=='three_level_scaled_rotated' else 'incorrecto'
            elif F(line[2])!=F(r['esperado_semantico']):status='incorrecto'
        yield [mode,r['grupo'],r['id'],r['estado'],status]
    replies=subprocess.check_output([build/mode/'grid_precision_test.exe','indices'],input=data,text=True).splitlines()
    counts=collections.Counter()
    for r,a in zip(indices,replies,strict=True):
        x,o,s=(F(float(r[k])) for k in ('p','origin','side'))
        i=(x-o)//s
        reference=str(i) if -2**63<=i<2**63 else 'range'
        assert reference==r['expected']
        counts['fuera de rango' if reference=='range' else 'representable']+=1
        if reference!=a:yield [mode,'index',r['p'],reference,'incorrecto']
    print(mode,'indices',counts)
    review=(out/f'{mode}_review.log').read_text()
    assert all(f'H0{i} PASS' in review for i in range(1,8))
    for name in ('integral.csv','probe.txt','review.log','precision.log'):
        assert (out/f'OFF_{name}').read_bytes()==(out/f'ON_{name}').read_bytes(),name
    for dll in re.findall(r'DLL Name: (\S+)',(out/f'{mode}_imports.log').read_text(errors='replace')):
        assert not dll.lower().startswith(('qt','opengl','libgl','libegl')),dll
        print(mode,'import',dll)
    raw=(out/f'{mode}_probe.txt').read_text().splitlines()
    cells={r[0]:r[1:] for r in map(str.split,raw) if r[1]=='base'}
    assert cells['anchored'][21:]==cells['regional'][21:]
    assert cells['partial'][4]=='0' and cells['partial'][16]=='1'
    assert all(cells['angle'+a][2]=='-' for a in ['-0.1','-10.1','45'])
    # Map each cell of the symmetric square into the unrotated world lattice.
    for a in (90,180,270,360):
        entries=cells['angle'+str(a)][21:]
        world=set()
        for entry in entries:
            i,j,exists,coverage,height=map(int,entry.split(':'))
            for _ in range(a//90):
                i,j=-j-1,i
            world.add((i,j,exists,coverage,height))
        assert world=={(i,j,1,1,0) for i in range(-2,2) for j in range(-2,2)}
    for k in range(6):
        assert all(cells[f'cb{k}_{i}'][1]=='1' for i in range(-10,10))
    print(mode,'CB02 6 x 20, regional, partial and unsupported guards checked')

rows=[r for mode in ('OFF','ON') for r in measure(mode)]
with (out/'precision.csv').open('x',encoding='utf8',newline='') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow(['editor','group','id','I','V'])
    w.writerows(rows)
print(collections.Counter(r[-1] for r in rows))
assert not any(r[-1]=='incorrecto' for r in rows)

# Analytic unit square. Both diagonals, reversed winding, fragment order, cyclic shift.
square=[(0,0),(1,0),(1,1),(0,1)]
samples={}
for i in range(4):
    a,b,c,d=square[i:]+square[:i]
    for j,paths in enumerate([[[a,b,c,d]],[[a,b,c],[a,c,d]],[[a,b,d],[b,c,d]]]):
        for k in range(2):
            rings=paths if k==0 else [r[::-1] for r in paths[::-1]]
            samples[f's{i}_{j}_{k}']=' '.join([str(len(rings))]+[
                str(len(r))+' '+' '.join(f'{x} {y}' for x,y in r) for r in rings]+['0'])
data=''.join(f'{name} {payload}\n' for name,payload in samples.items())
for mode in ('OFF','ON'):
    response=subprocess.check_output([build/mode/'grid_generation_test.exe','replay'],input=data,text=True)
    for name,line in zip(samples,response.splitlines(),strict=True):
        print(mode,line)
        assert line.split()==[name,'1','1','1','1','1','1']
