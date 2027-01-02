from common import *
import statistics
lib,=list((build/'hist').rglob('libClipper2.a'))
run('compile_native',['g++','-std=c++17','-O3','-DNDEBUG','-ffp-contract=off',
     '-Ibuild/III/boost_1_93_0','-Ibuild/III/Clipper2-Clipper2_3.0.0/CPP/Clipper2Lib/include',
     lab/'native.cpp',lib,'-lpsapi','-o',build/'native.exe'])
fields='state count mismatches init_us prepare_union_us boolean_us extract_us class_us check_us fallback_us total_us retained_bytes start_ws end_ws peak_ws checksum'.split()
rows=[]
for n in [100,1000,10000,100000]:
    for rep in range(3):
        for method in list(methods)[rep:]+list(methods)[:rep]:
            for cancel,budget,state in ([(-1,n,'complete'),(17,n,'cancelled'),(-1,31,'resources')]
                                        if n==100 and not rep else [(-1,n,'complete')]):
                begin=time.perf_counter()
                result=run('bench',[build/'native.exe','bench',methods[method][1],n,cancel,budget],'').split()
                elapsed=time.perf_counter()-begin
                assert len(result)==len(fields) and result[0]==state and int(result[1])==min(n,budget,cancel if cancel>=0 else n)
                rows.append(dict(method=method,n=n,rep=rep,external_ms=elapsed*1000,**dict(zip(fields,result))))
save('bench',rows)
for m in methods:
    for n in (100,1000,10000,100000):
        data=[r for r in rows if r['method']==m and r['n']==n and r['state']=='complete']
        ts=[round(float(r['total_us'])/1000,3) for r in data]
        print(m,n,min(ts),statistics.median(ts),max(ts),max(int(r['peak_ws']) for r in data),sum(int(r['mismatches']) for r in data))
