from pathlib import Path
import os,sys,subprocess,csv,json,time,platform,hashlib
root=Path(__file__).resolve().parents[2]
os.chdir(root)
lab=Path('experiments/7D3c_III')
old=Path('experiments/7D3a_geometry/ampliacion')
sys.path.insert(0,str(old.resolve()))
import run_native as hist
from oracle import exact,relation,q,F
out=Path(os.environ.get('III_OUT','resultados7D3C_III'))
out.mkdir(exist_ok=True)
build=Path('build/III')
os.environ['PATH']=r'C:\Qt\6.12.1\mingw_64\bin;C:\Qt\Tools\mingw1510_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Windows\System32;C:\Windows'
methods={'Boost':['boost','1'],'C6':['clipper','1000000'],'C9':['clipper','1000000000']}
def run(label,cmd,data=None):
    args=list(map(str,cmd))
    start=time.perf_counter()
    r=subprocess.run(args,input=data,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True,encoding='utf8',errors='replace',timeout=600)
    with (out/'commands.log').open('a',encoding='utf8',newline='\n') as log:
        print(label,subprocess.list2cmdline(args),r.returncode,round(time.perf_counter()-start,4),file=log)
        if r.stderr: print(r.stderr.strip(),file=log)
    if data is None or r.returncode:
        (out/(label+'.log')).write_bytes(('\n'.join(l.rstrip() for l in r.stdout.splitlines()).strip()+'\n').encode())
    r.check_returncode()
    return r.stdout
def save(name,rows):
    with (out/(name+'.csv')).open('x',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=rows[0],lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
def native(records,method):
    args=methods[method]
    result=run('overlay',[build/'hist/component_probe.exe',*args],hist.payload(records))
    parsed=hist.parse_rows(result,'Clipper2' if method.startswith('C') else 'Boost',int(args[1]))
    assert set(parsed)=={r['id'] for r in records}
    return parsed
def digest(path):
    with path.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
