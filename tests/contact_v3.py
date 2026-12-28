"""Independent analytic checks for rotated half-planes."""
import subprocess as sp
import sys
from decimal import Decimal as D, getcontext
from fractions import Fraction as F
from pathlib import Path

getcontext().prec=80
data="""third 30 0 0 1 0 1 4 0 0 -2 2 0 -2 2 0 2 0 0 2
neg -45 0 0 1 0 1 4 -2 0 0 2 0 0 2 0 2 -2 0 2
obtuse 135 0 0 1 0 1 4 -2 0 0 2 0 0 2 0 2 -2 0 2
opposite -135 0 0 1 0 1 4 0 0 -2 2 0 -2 2 0 2 0 0 2
"""
for mode in ['OFF','ON']:
    r=sp.run([Path('build/V3')/mode/'grid_general_test.exe','probe'],input=data,text=True,capture_output=True,check=True)
    with (Path(sys.argv[1])/(mode+'_contacts.log')).open('x',encoding='utf8',newline='\n') as f:
        f.write(data+r.stdout+r.stderr)
    assert 'neg 0 0 1 2 0 1/2 0 1 1 1/2' in r.stdout
    for label in ('obtuse','opposite'):
        assert label+' 0 0 1 2 0 1/2 0 1 1 1/2' in r.stdout
    assert 'run third 1 ' in r.stdout and not r.stderr
    # x>=0 iff U>=V/sqrt(3). Area = 1 - sqrt(3)/6.
    row,=[line for line in r.stdout.splitlines() if line.startswith('third 0 0 ')]
    lo,hi=map(F,row.split()[6].split(':'))
    assert 0<=lo<=hi<=1 and (6*(1-hi))**2<=3<=(6*(1-lo))**2
    print(mode,row.split()[3:6],1-D(3).sqrt()/6,r.stderr.count('uncertified'))
