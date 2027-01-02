"""Compare existing output with exact binary inputs. No product calculations are replaced."""
import csv
import sys
import re
from collections import Counter
from fractions import Fraction as F
from pathlib import Path

logs = Path(sys.argv[1])
output = Path(sys.argv[2])
rows = []
def emit(group, key, source, binary, i, j, expected, observed, state, cause, log):
    rows.append([group,key,source,binary,i,j,expected,observed,state,cause,log])

def lines(name):
    return (logs/name).read_text(encoding='utf8').splitlines()

origins = {0:'0',.1:'0.1',.25:'0.25',.5:'0.5',1.1:'1.1',10.1:'10.1'}
accepted = Counter()
samples = set()
for number,line in enumerate(lines('centers.log'),1):
    kind,x,*args = line.split()
    value = float(x)
    binary = F.from_float(value)
    log = 'centers.log#'+str(number)
    if kind == 'center':
        i = int(args[0])
        expected = binary + F(2*i+1,2)
        samples.add((value,i))
        observed = ' '.join(args[1:])
        if observed:
            matches = [F.from_float(float(v)) for v in args[1:]] == [expected,F(1,2)]
            state = 'correcto' if matches else 'incorrecto'
            cause = 'comparación racional X y Z'
            accepted[value] += 1
        else:
            state = 'no evaluable'
            cause = ('suma X no representable, guarda de traslación' if F(float(expected)) != expected
                     else 'rechazo sin diagnóstico específico')
        emit(kind,'X'+origins[value]+'_'+str(i),origins[value],binary,i,0,
             str(expected)+' 1/2',observed or 'sin valor',state,cause,log)
    else:
        assert kind == 'angle'
        expected = binary % 360
        label = 'nextafter(-1,0)' if -1 < value < -.99 else str(value)
        if args:
            state = 'correcto' if F(float(args[0])) == expected else 'incorrecto'
            cause = 'comparación módulo 360'
        else:
            state = 'no evaluable'
            cause = ('normalización no reversible' if F(float(expected)) != expected
                     else 'rechazo sin diagnóstico específico')
        emit(kind,label,label,binary,'','',expected,args[0] if args else 'Unevaluable',state,cause,log)
assert samples == {(x,i) for x in origins for i in range(-10,10)}
print('Centros con valor',[(x,accepted[x]) for x in origins])

objectives = [
    ('O=2^-54 x=1','evitar índice 1, piso exacto 0','proyección sin valor'),
    ('O=2^51 s=0.75','no aceptar desplazamiento 0.5, esperado 3/8','centro sin valor'),
    ('-1 y nextafter(-1,0)','no colisionar','359 y vecino sin contexto'),
    ('P=Q=1, Hole','Invalid','contradicción área y centro'),
    ('P=0 Interior','Invalid','contradicción área y centro'),
    ('P=0.75 Interior componentes 0.25 y 0.5','Incomplete','falta área central'),
    ('Area recibe Location y cancelación','sin valor ni evidencia parcial, ambos diagnósticos','tipo incompatible descartado')]
for mode in ('neutral','editor'):
    name = mode+'_ctest.log'
    text = '\n'.join(lines(name))
    for n,(source,expected,reason) in enumerate(objectives,1):
        key = 'H%02d'%n
        line, = [l for l in lines(name) if ' '+key+' ' in l]
        passed = line.endswith('PASS')
        emit('protección '+mode,key,source,'','','',expected,line,
             'protección verificada' if passed else 'fallo',reason if passed else 'revisar registro',name)
    for suite in ('grid_foundations','grid_contracts','grid_review'):
        line, = [l for l in lines(name) if 'Test #' in l and ': '+suite+' ' in l]
        emit('CTest',suite,mode,'','','','Passed',line,'aprobada' if 'Passed' in line else 'fallo',
             'suite Release',name)

historic = Path(__file__).resolve().parents[1]/'7D3a_geometry/ampliacion/data/TRANSFORMACIONES_AMPLIACION_7D3A.csv'
with historic.open(encoding='utf-8-sig') as f:
    cases = {r['caso']:r['esperado_x_analitico'] for r in csv.DictReader(f)}
translations = [10**8,-10**8,10**6,10**8,10**8,10**6,10**7,10**8,-10**8]
for n,line in enumerate(lines('transform.log')):
    key,*data = line.split()
    assert len(data) == 12 and key == list(cases)[n]
    expected = cases[key]
    for method,x in zip(('Scene','double','long double','regional'),(data[0],data[1],data[2],data[9])):
        shift = translations[n] if method == 'regional' else 0
        world = F(x)+shift
        state = ('comparación sin oráculo exacto' if not expected else
                 'correcto' if world == F(expected) else 'incorrecto')
        cause = {'correcto':'X coincide con referencia analítica',
                 'incorrecto':'pérdida en composición float',
                 'comparación sin oráculo exacto':'escala y rotación, solo contraste'}[state]
        emit('jerarquía '+method,key,'traslación raíz '+str(translations[n]),'','','',
             expected or 'referencia extendida '+data[2],x if not shift else x+' + ('+str(shift)+')',
             state,cause,'transform.log#'+str(n+1))
assert len(rows)==188
with output.open('x',encoding='utf8',newline='') as f:
    writer = csv.writer(f,lineterminator='\n')
    writer.writerow('grupo id entrada valor_binario_exacto i j esperado_semantico observado estado causa evidencia'.split())
    writer.writerows(rows)
print(Counter((r[0],r[8]) for r in rows))
