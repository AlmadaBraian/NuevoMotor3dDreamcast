from common import *
import math
from cases import box
# Controlled dispatch for a bounded rectangular area query. No backend exceptions
# are interpreted as evidence of a geometric property.
def evaluate(x,op='area',cancel=False,budget=1,hook=None):
    if not math.isfinite(x) or not 0<x<=1:return 'invalid','bad width',None
    if op=='skip':return 'not_evaluated','not requested',None
    if op!='area':return 'unsupported','outside rectangle adapter',None
    if cancel:return 'cancelled','stop requested',None
    if budget<1:return 'resources','work budget',None
    value=F(x)
    try:
        observed=hook(value) if hook else value
    except RuntimeError as e:
        return 'internal_error',str(e),value
    if observed is None:return 'uncertain','classification interval straddles edge',value
    if observed!=value:return 'incorrect','contradicts independent width',value
    return 'correct','unit height',value

def fault(v):raise RuntimeError('injected provider fault')
rows=[]
for expected,width,options in [('correct',.75,{}),('invalid',math.nan,{}),
        ('not_evaluated',.5,{'op':'skip'}),('unsupported',.5,{'op':'curves'}),
        ('cancelled',.5,{'cancel':True}),('resources',.5,{'budget':0}),
        ('internal_error',.5,{'hook':fault}),('uncertain',.5,{'hook':lambda v:None}),
        ('incorrect',.5,{'hook':lambda v:v+1})]:
    state,cause,area=evaluate(width,**options)
    assert state==expected
    rows.append(dict(fixture='synthetic_dispatch',requested=expected,observed=state,cause=cause,
                     verified_area=area,dependent_enabled=state=='correct'))
save('states',rows)
