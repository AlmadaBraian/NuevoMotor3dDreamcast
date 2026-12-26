"""Run after the isolated pre-II baseline, using a fresh output path."""
from pathlib import Path
import os, sys, subprocess, platform
from fractions import Fraction
import csv

os.chdir(Path(__file__).resolve().parents[1])
out = Path(sys.argv[1])
out.mkdir()
os.environ['PATH'] = (r'C:\Qt\6.12.1\mingw_64\bin;C:\Qt\Tools\mingw1510_64\bin;'
                      r'C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Windows\System32;C:\Windows')
def run(name, *args):
    with (out/(name+'.log')).open('wb') as f:
        f.write((subprocess.list2cmdline(args)+'\n').encode())
        f.flush()
        rc = subprocess.call(args, stdout=f, stderr=subprocess.STDOUT)
    print(name, rc, flush=True)
    if rc:
        sys.exit(rc)

print(platform.platform(), sys.version)
run('compiler','g++','--version')
for mode in ['neutral','editor']:
    build = str(Path('build')/out.name/mode)
    run(mode+'_config','cmake','-S','.','-B',build,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release',
        '-DEN_BUILD_EDITOR='+('ON' if mode=='editor' else 'OFF'),'-DBUILD_TESTING=ON',
        '-DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64')
    run(mode+'_build','cmake','--build',build,'-j','3','--target','scene_test','spatial_test',
        'grid_test','grid_contracts_test','grid_review_test','grid_precision_test')
    run(mode+'_ctest','ctest','--test-dir',build,'-C','Release','-R','^(grid_.*|scene|spatial)$','-V')
    run(mode+'_raw',str(Path(build)/'grid_precision_test.exe'))

def lines(mode):
    return (out/(mode+'_raw.log')).read_text().splitlines()[1:]
assert lines('editor')==lines('neutral')
rows = list(csv.DictReader(open('RESULTADOS_BASELINE_7D3C_I.csv', encoding='utf8')))
selected = [r for r in rows if r['grupo'] in ('center','angle','jerarquía Scene')]
actual = [s.split() for s in lines('neutral') if s.startswith(('center ','angle ','hierarchy '))]
assert len(actual)==len(selected)==141
with (out/'comparacion.csv').open('w',encoding='utf8',newline='') as f:
    w=csv.writer(f)
    w.writerow(['grupo','id','estado_I','observado_II','estado_II'])
    for r,a in zip(selected,actual):
        expected=r['esperado_semantico']
        state='verificado'
        if a[0]=='center':
            _,x,k,u,v=a
            assert Fraction(float(x))==Fraction(r['valor_binario_exacto']) and int(k)==int(r['i'])
            assert [Fraction(float(x))+Fraction(u),Fraction(v)]==list(map(Fraction,expected.split()))
        elif a[0]=='angle':
            assert Fraction(float(a[1]))==Fraction(r['valor_binario_exacto'])
            assert Fraction(float(a[2]))%360==Fraction(expected)
        else:
            assert a[1]==r['id']
            if a[1]=='three_level_scaled_rotated':
                assert a[3]=='uncertain'
                state='indeterminado'
            else:
                assert a[3]=='exact' and Fraction(a[2])==Fraction(expected)
        w.writerow([r['grupo'],r['id'],r['estado'],' '.join(a),state])
print('comparison PASS')

# Generate exact binary64 inputs independently, including exponent extremes.
import random
import math
rng=random.Random(146)
def number():
    return math.ldexp(rng.uniform(.5,1),rng.randint(-1073,1023))
cases=[]
for _ in range(500):
    x=number()
    y=number()
    side=number()
    cases.extend([(x,-y,side),(-x,y,side),(x,y,x),(x,math.nextafter(x,0),side)])
payload=''.join(f'{p} {o} {s}\n' for p,o,s in cases)
answers=subprocess.check_output([str(Path(build)/'grid_precision_test.exe'),'indices'],
                                input=payload,text=True).splitlines()
assert len(answers)==len(cases)
with (out/'indices.csv').open('w',newline='',encoding='utf8') as f:
    w=csv.writer(f)
    w.writerow(['p','origin','side','expected','observed'])
    for (p,o,s),answer in zip(cases,answers):
        index=(Fraction(p)-Fraction(o))//Fraction(s)
        expected=str(index) if -2**63<=index<2**63 else 'range'
        w.writerow([p,o,s,expected,answer])
        assert answer==expected, (p,o,s,expected,answer)
print('indices PASS')
