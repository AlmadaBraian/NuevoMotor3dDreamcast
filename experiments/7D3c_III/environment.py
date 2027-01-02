from common import *
import re,winreg
key=winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE,r'HARDWARE\DESCRIPTION\System\CentralProcessor\0')
lines=[platform.platform(),sys.version,winreg.QueryValueEx(key,'ProcessorNameString')[0].strip(),
       'logical CPUs '+str(os.cpu_count())]
for arg in [['cmake','--version'],['ninja','--version'],['g++','-dumpmachine']]:
    lines.append(subprocess.check_output(arg,text=True).strip())
for exe in ['hist/component_probe.exe','native.exe','bridge.exe','trace.exe']:
    path=build/exe
    lines.append(exe+' '+digest(path))
    response=subprocess.check_output(['objdump','-p',path],text=True)
    lines.extend(l.strip() for l in response.splitlines() if 'DLL Name:' in l)
deps=subprocess.check_output(['ninja','-C',str(build/'hist'),'-t','deps'],text=True)
headers=sorted(set(p.split('boost_1_93_0/boost/')[1].split('/')[0] for p in deps.replace(chr(92),'/').splitlines() if 'boost_1_93_0/boost/' in p))
lines.append('Boost header families in historical target: '+' '.join(headers))
(out/'environment.txt').write_bytes(('\n'.join(lines)+'\n').encode())
print(len(headers),'header families')
