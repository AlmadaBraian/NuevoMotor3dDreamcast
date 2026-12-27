"""Measure existing generation pipeline. Keep nonzero exits and raw observations."""
from pathlib import Path
import csv,subprocess,sys
root=Path(sys.argv[1])
exe=root/'OFF/grid_generation_bench.exe'
with Path(sys.argv[2]).open('x',encoding='utf8',newline='') as file:
    writer=csv.writer(file,lineterminator='\n')
    writer.writerow(('repeat,exit_code,classification,shape,candidates,examined,execution,prepare_ms,total_ms,'
                     'envelope_ns,overlay_ns,center_ns,verify_components_ns,plane_ns,peak_bits,work,'
                     'estimated_bytes,ws_before,ws_after,peak_ws,preparation').split(','))
    for repeat in (1,2):
        for shape in ['cancel','flat','complex','offset','decimal']:
            sizes={'cancel':[100000],'decimal':[100],'offset':[100,1000]}.get(shape,[100,1000,10000,100000])
            for n in sizes:
                r=subprocess.run([exe,str(n),shape],text=True,stdout=subprocess.PIPE)
                values=next(csv.reader([r.stdout.strip()]))
                assert len(values)==18 and values[0]==shape and int(values[1])==n
                count,execution=map(int,values[2:4])
                status='incorrecto'
                if shape=='cancel' and execution==4 and not r.returncode and count<n:
                    status='cancelacion controlada'
                elif execution==2 and count==n and not r.returncode:
                    status='completo'
                elif execution==5 and r.returncode and 'unresolved' in values[-1]:
                    status='indeterminado justificado'
                writer.writerow([repeat,r.returncode,status,*values])
                file.flush()
                print(repeat,shape,n,count,status,flush=True)
