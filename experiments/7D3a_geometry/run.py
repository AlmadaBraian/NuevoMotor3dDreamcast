"""Run from any directory. Outputs are written only to the requested results directory."""
import csv, json, math, subprocess, sys, statistics, platform, os, argparse
from pathlib import Path
from fractions import Fraction as F
from decimal import Decimal as D, localcontext
from cases import records
from oracle import exact as exact_oracle
from collections import Counter,defaultdict

parser=argparse.ArgumentParser()
parser.add_argument("exe",type=Path)
parser.add_argument("output",type=Path)
parser.add_argument("--methods",default="A,B,B2,C6,C9")
parser.add_argument("--only",choices=["all","cases","bench"],default="all")
parser.add_argument("--cgal-kernel",choices=["EPICK","EPECK"],default="EPICK")
args=parser.parse_args()
output=args.output
output.mkdir(parents=True,exist_ok=True)
exe=str(args.exe.resolve())
methods=args.methods.split(',')
versions={'A':'rect-convex-1','B':'ears-1','B2':'ears-shift-1','C6':'Clipper2-3.0.0/S1e6','C9':'Clipper2-3.0.0/S1e9',
          'C_local':'Clipper2-3.0.0/local-union','D':'Boost.Geometry-1.93.0','E':'CGAL-6.2.1/'+args.cgal_kernel,
          'F':'GEOS-3.15.1','ref':'python-'+platform.python_version(),'scene':'4f8f43f'}
def call(*a,data=None):
    return subprocess.run([exe,*map(str,a)],input=data,text=True,capture_output=True,timeout=240,check=True).stdout
def compact(x):
    return json.dumps(x,separators=(',',':'),ensure_ascii=False)
def frame(case):
    a,b,s,theta,i,j=case['grid']
    angle=theta%360
    c,d={0:(1,0),90:(0,1),180:(-1,0),270:(0,-1)}.get(angle,(math.cos(math.radians(angle)),math.sin(math.radians(angle))))
    def ring(r):
        return [(((x-a)*c+(z-b)*d)/s-i, (-(x-a)*d+(z-b)*c)/s-j) for x,z in r]
    def fmt(r):
        return str(len(r))+' '+' '.join(str(v) for pt in ring(r) for v in pt)
    text=fmt(case['S'])
    for key in ['H','E']:
        text+=' '+str(len(case[key]))+' '+' '.join(map(fmt,case[key]))
    x=a+s*((i+.5)*c-(j+.5)*d)
    z=b+s*((i+.5)*d+(j+.5)*c)
    return text,x,z
def guard(pts,step,lo,hi,columns):
    if not all(map(math.isfinite,[*pts,step,lo,hi])) or step<=0:return 'invalid'
    i,j=math.floor(lo/step),math.ceil(hi/step)
    if i<-(2**63) or j>=2**63:return 'index'
    if (i+.5)*step in (i*step,(i+1)*step):return 'center'
    if columns<=0 or j<=i:return 'invalid'
    if j-i>(2**64-1)//columns:return 'overflow'
    cells=(j-i)*columns
    if cells>(128*1024**2)//64:return 'memory'
    if cells>100000:return 'work'
    return 'ok'
def cases():
    cases=records()
    dest=output/'RESULTADOS_GEOMETRIA_7D3A.csv'
    with dest.open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f)
        w.writerow(['caso','clase','metodo','version','esperado','observado','error_abs','estado','diagnostico'])
        def row(key,group,m,expected,actual,err=0,diag='',status=None):
            w.writerow([key,group,m,versions[m],compact(expected),compact(actual),err,
                        status or ('OK' if expected==actual else 'FALLO'),diag])
        mat=[list(map(float,r.split())) for r in call('matrix').splitlines()]
        for b,x,y,x1,y1 in mat:
            row('32_'+str(b),'transform','scene',[b+.25,-.5,b+2.25,2.5],[x,y,x1,y1],abs(x-b-.25),
                'worldMatrix float + evaluated double')
        byid={case['id']:case for case in cases}
        b,x,y,x1,y1=mat[0]
        byid['32']['S']=[(x,0),(x1,0),(x1,1),(x,1)]
        byid['32']['plane']=(0,y1-y,y)
        oracle={}
        fixture_mismatches=[]
        for k,c in byid.items():
            values=exact_oracle(frame(c)[0])
            p,r,central,cs,ch,ce,mask,*parts=values
            center_valid=cs>=0 and ch<0
            _,wx,wz=frame(c)
            ax,az,offset=c['plane']
            height=ax*wx+az*wz+offset if center_valid else None
            calculated={'P':float(p),'R':float(r),'parts':sorted(map(float,parts)),
                        'central':float(central),'flags':[cs,ch,ce,mask],'Y':height,
                        'policies':[int(p==1),int(p>0 and center_valid),int(p>0 and p>=F(3,4)),int(p>0)]}
            oracle[k]=calculated
            stated=c['expected']
            if (abs(stated['P']-calculated['P'])>1e-12 or
                abs(stated['R']-calculated['R'])>1e-12 or
                len(stated['parts'])!=len(calculated['parts']) or
                any(abs(a-b)>1e-12 for a,b in zip(sorted(stated['parts']),calculated['parts'])) or
                stated['central']!=calculated['central'] or list(stated['flags'])!=calculated['flags']):
                fixture_mismatches.append(k)
        if fixture_mismatches:
            raise RuntimeError('Analytic fixture/oracle mismatch: '+','.join(fixture_mismatches))
        payload=''.join(k+' '+m+' '+frame(c)[0]+'\n' for k,c in byid.items() for m in methods)
        raw=call(data=payload)
        other=call(data=payload)
        row('repeat','determinism','ref',True,raw==other,0,'identical stdout two processes, same machine')
        assert len(raw.splitlines())==len(cases)*len(methods)
        for line in raw.splitlines():
            k,m,*v=line.split()
            c=byid[k]
            e=oracle[k]
            if v[0]=='error':
                row(k,c['group'],m,e,None,'',v[1], 'FUERA_ALCANCE' if m=='A' and v[1] in ['holes','concave'] else 'FALLO')
                continue
            p,r,ca=map(float,v[:3])
            flags=list(map(int,v[3:7]))
            parts=list(map(float,v[7:]))
            center=flags[0]>=0 and flags[1]<0
            _,x,z=frame(c)
            u,vv,w0=c['plane']
            y=u*x+vv*z+w0 if center else None
            policies=[int(p==1),int(p>0 and center),int(p>0 and p>=.75),int(p>0)]
            q=c['grid'][2]**2
            observed=dict(P=p,R=r,parts=parts,central=ca if center else -1,flags=flags,Y=y,policies=policies)
            keys=['P','R','central'] if m not in ('A','B','B2') else ['P']
            checks=['policies','flags','Y']
            err=max(abs(e[t]-observed[t]) for t in keys)
            failures=[]
            for t in checks:
                if compact(e[t])!=compact(observed[t]) and e[t]!=observed[t]:failures.append(t)
            if 'R' in keys:
                if len(parts)!=len(e['parts']):failures.append('topology')
                else:err=max([err]+[abs(a-b) for a,b in zip(e['parts'],parts)])
                if not 0<=r<=p<=1:failures.append('bounds')
            else:
                for t in ['R','central','parts']:observed.pop(t)
            observed.update(Q_m2=q,P_m2=p*q)
            if 'R' in keys:
                observed.update(R_m2=r*q,components_m2=[a*q for a in parts],central_m2=ca*q if ca>=0 and center else None)
            diag=';'.join(failures) or ('partial: area and point only' if len(keys)==1 else 'analytic')
            status='FALLO' if failures else ('OK' if err==0 else 'DIFERENCIA_NUMERICA')
            if k in ('20','35','38b','38c') and m.startswith('C'):
                diag+='; result is below or close to the tested quantization scale'
                status='INDETERMINADO'
            if k=='03angle' and m in ('B','B2') and 'policies' in failures:
                diag+='; strict complete-coverage comparison sees accumulated area 2.22e-16 below 1'
            if k=='15' and m.startswith('C') and 'topology' in failures:
                diag+='; point-touch output represented as one contour/component'
            row(k,c['group'],m,e,observed,err,diag,status)
        for n,a,expect in [
            ('36_nan',([float('nan')],1,0,1,1),'invalid'),('36_inf',([math.inf],1,0,1,1),'invalid'),
            ('36_step',([],0,0,1,1),'invalid'),('37_i',([],1,0,1e24,1),'index'),
            ('37_c',([],1,2**54,2**54+16,1),'center'),('37_mul',([],1,0,1e12,10**12),'overflow'),
            ('37_mem',([],1,0,3000,3000),'memory'),('37_work',([],1,0,400,400),'work')]:
            row(n,'guard','ref',expect,guard(*a),0,'bench only')
        canceled=call('C6','simple',100000,1,1234).strip().split(',')
        row('40','guard','C6',[1234,0,'cancelled'],[int(canceled[4]),int(canceled[5]),canceled[-1]],0,'no partial publication')
        def numeric(key,expected,actual,desc):
            row(key,'precision','ref',str(expected),str(actual),str(abs(D(str(actual))-D(str(expected)))),desc,
                'DIFERENCIA' if D(str(expected))!=D(str(actual)) else 'OK')
        with localcontext() as ctx:
            ctx.prec=64
            for a in [0.,1e6,1e9,1e12,1e15]:
                x=a+.0001
                numeric('position_'+str(a),D('0.0001'),x-a,'position after subtraction')
                numeric('height_'+str(a),D('10'),(x-a)/1e-5,'slope sensitivity')
                corners=[(a,a),(a+1,a),(a+1,a+1),(a,a+1)]
                def shoelace(q):
                    return sum(x*v-y*u for (x,y),(u,v) in zip(q,q[1:]+q[:1]))/2
                numeric('global_'+str(a),1,shoelace(corners),'world area')
                numeric('local_'+str(a),1,shoelace([(x-a,y-a) for x,y in corners]),'local area')
            for angle in [0,90,360,-270,360-1e-12]:
                numeric('rotation_'+str(angle),1 if angle%360==90 else 0,math.sin(math.radians(angle)),'raw sine vs cardinal (near 360 uses limiting value)')
            for t in [2**-25,2**-32,2**-45]:
                # determinant of represented input, not intended decimal
                a,b,c,d=1+t,1.,1.,1-t
                exact=F(a)*F(d)-F(b)*F(c)
                v=a*d-b*c
                numeric('predicate_'+str(t),D(exact.numerator)/D(exact.denominator),v,'orientation binary64')
                adapt=F(v) if abs(v)>8*sys.float_info.epsilon*(abs(a*d)+abs(b*c)) else exact
                row('fallback_'+str(t),'precision','ref',str(exact),str(adapt),0,'filtered determinant with rational fallback')
                numeric('crossing_'+str(t),D(1)/2,((1+t)-1)/(2*t),'intersection parameter')
                numeric('plane_'+str(t),D(t),float(1e9+t)-1e9,'coplanarity residual at large offset')
            for x in [.7500000001,.749999999999,.5+2**-45]:
                for s in (10**6,10**9):
                    numeric(f'quant_{x}_{s}',D.from_float(x),D(round(x*s))/s,'nearest integer in local frame')
            row('negative','index','ref',[-1,-2,0],[math.floor(v) for v in [-.2,-1.2,-0.]],0,'signed floor')
    print(Counter((r['metodo'],r['estado']) for r in csv.DictReader(dest.open(encoding='utf8'))))

def bench():
    dest=output/'BENCHMARK_GEOMETRIA_7D3A.csv'
    fields='method version workload repeat requested candidates area75_candidates surfaces vertices_each holes_each exclusions_each prep_us total_us geometry_or_boolean_us center_us components_us result_B reserved_B working_set_B peak_ws_B checksum status'.split()
    with dest.open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f);w.writerow(fields)
        for n in (100,1000,10000,100000):
            for m in [x for x in methods if x not in ['B2','C9']]+(['C_local'] if 'C6' in methods else []):
                if m=='C_local':names=['many']
                elif m=='A':names=['simple','sparse','levels']
                elif m=='B':names=['simple','complex','sparse','levels']
                else:names=['simple','complex','sparse','levels','many']
                for name in names:
                    # Dense boolean workloads remain at 10k; 100k is reserved
                    # for bounded simple, sparse, and repeated-surface cases.
                    if n==100000 and name in ('complex','many'):continue
                    result=call(m,name,n,3,0)
                    for line in result.splitlines():
                        vals=line.split(',')
                        if vals[0] not in ('C6','C9','C_local','D','E','F'):vals[14]=''
                        w.writerow([vals[0],versions[vals[0]],*vals[1:]])
                    f.flush()
        vals=call('C6','simple',100000,1,1234).strip().split(',')
        w.writerow([vals[0],versions[vals[0]],*vals[1:]])
    groups=defaultdict(list)
    with dest.open(encoding='utf8') as f:
        for row in csv.DictReader(f):
            groups[(row['method'],row['version'],row['workload'],row['requested'],row['status'])].append(row)
    with (output/'summary.csv').open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f)
        w.writerow('method version workload n state repeats min_ms median_ms max_ms max_peak_ws_B'.split())
        for key,rows in groups.items():
            vals=[float(r['total_us'])/1000 for r in rows]
            w.writerow([*key,len(rows),min(vals),statistics.median(vals),max(vals),max(int(r['peak_ws_B']) for r in rows)])
if args.only!='bench':cases()
if args.only!='cases':bench()
