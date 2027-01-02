"""Explicit, opt-in fetch of the two historical archives into ignored build/III."""
import json,hashlib,subprocess,zipfile
from pathlib import Path
lock=json.loads(Path('experiments/7D3a_geometry/dependencies.lock.json').read_text())
root=Path('build/III')
root.mkdir(parents=True,exist_ok=True)
for name in ('clipper2','boost'):
    d=lock[name]
    archive=root/d['file']
    if name=='boost':
        from concurrent.futures import ThreadPoolExecutor
        parts=root/'parts'
        parts.mkdir(exist_ok=True)
        archive=parts/d['file']
        def get(start):
            end=min(start+1048576,d['size_bytes'])-1
            path=parts/str(start)
            if not path.exists() or path.stat().st_size!=end-start+1:
                subprocess.run(['curl.exe','-fsSL','--retry','3','--max-time','18','-r',f'{start}-{end}',
                                d['url'],'-o',str(path)],check=True)
            if path.stat().st_size!=end-start+1: raise ValueError(path)
            return path
        with ThreadPoolExecutor(6) as pool, archive.open('wb') as f:
            for path in pool.map(get,range(0,d['size_bytes'],1048576)):
                f.write(path.read_bytes())
    if not archive.exists():
        subprocess.run(['curl.exe','-fsSL','--retry','2','--max-time','360',d['url'],'-o',str(archive)],check=True)
    with archive.open('rb') as f:
        digest=hashlib.file_digest(f,'sha256').hexdigest()
    print(name,archive.stat().st_size,digest,flush=True)
    if digest!=d['sha256'].lower(): raise ValueError('Unexpected archive')
    with zipfile.ZipFile(archive) as z:
        for member in z.namelist():
            if member.startswith(('boost_1_93_0/boost/','Clipper2-Clipper2_3.0.0/CPP/')) or member.endswith(('LICENSE','LICENSE_1_0.txt')):
                z.extract(member,root)
    print('extracted',name,flush=True)
