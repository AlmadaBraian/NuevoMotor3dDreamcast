from common import *
src=(old/'component_probe.cpp').read_bytes().split(b'int main(')[0]
(build/'adapter.inc').write_bytes(src)
lib,=list((build/'hist').rglob('libClipper2.a'))
run('compile_trace',['g++','-std=c++17','-O3','-DNDEBUG','-ffp-contract=off','-Ibuild/III',
     '-Ibuild/III/boost_1_93_0','-Ibuild/III/Clipper2-Clipper2_3.0.0/CPP/Clipper2Lib/include',
     lab/'trace.cpp',lib,'-lpsapi','-o',build/'trace.exe'])
records=[r for r in hist.input_records() if r['case'][:3] in
         ('A01','A02','A09','A12','A13','A14','A15','A18','A19','A20','C10','C11','C16')]
for r in records[:]:
    if r['case'].startswith('A09'):
        records.append({**r,'id':'A09_reordered','support':list(reversed(r['support']))})
methods['C42']=['clipper',str(2**42)]
rows=[]
for method,(_,scale) in methods.items():
    result=run('trace',[build/'trace.exe',scale],hist.payload(records))
    for line in result.splitlines():
        key,stage,count,area=line.split()
        rows.append(dict(case=key,method=method,stage=stage,raw_paths=count,reported_area=area))
save('trace',rows)
print('traces',len(rows))
