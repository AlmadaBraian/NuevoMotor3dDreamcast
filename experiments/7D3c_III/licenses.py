"""Optional documentary verification. No extraction, build or installation."""
from common import *
import zipfile,tarfile
locks=json.loads((old.parent/'dependencies.lock.json').read_text())
logs=[]
for name,d in locks.items():
    p=build/('parts' if name=='boost' else '')/d['file']
    if not p.exists():
        subprocess.run(['curl.exe','-fsSL','--retry','2','--max-time','150',d['url'],'-o',str(p)],check=True)
    assert digest(p)==d['sha256'].lower(),name
    print(name,digest(p),flush=True)
    archive=tarfile.open(p) if name=='geos' else zipfile.ZipFile(p)
    keys=archive.getnames() if name=='geos' else archive.namelist()
    for key in keys:
        if key.split('/',1)[-1] in ['LICENSE','LICENSE_1_0.txt','COPYING','LICENSE.GPL','LICENSE.LGPL','include/CGAL/license/Boolean_set_operations_2.h','include/CGAL/Polygon_set_2.h','boost/geometry.hpp','boost/version.hpp','CPP/Clipper2Lib/include/clipper2/clipper.h','CMakeLists.txt','CPP/CMakeLists.txt']:
            content=archive.extractfile(key).read() if name=='geos' else archive.read(key)
            logs.append(dict(name=name,version=d['version'],url=d['url'],sha256=d['sha256'],file=key,file_hash=hashlib.sha256(content).hexdigest(),
                             evidence=' | '.join(l.strip()[:150] for l in content.decode('utf8','replace').splitlines() if any(w in l for w in ('GPL','PUBLIC LICENSE','License','LICENSE','CXX_STANDARD','VERSION 3.0.0')))[:420]))
    archive.close()
save('licenses',logs)
