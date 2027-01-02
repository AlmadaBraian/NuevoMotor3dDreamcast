from pathlib import Path
import subprocess,re,hashlib,csv
import sys
out=Path(sys.argv[1])
out.mkdir(parents=True,exist_ok=True)
assert not (out/'boost_headers.txt').exists()
def sha(x):return hashlib.sha256(x.read_bytes()).hexdigest()
for m in ['OFF','ON']:
 root=Path('build/V4')/m
 cache=(root/'CMakeCache.txt').read_text()
 assert 'EN_BUILD_EDITOR:BOOL='+m in cache
 deps=subprocess.check_output(['ninja','-C',root,'-t','deps']).decode(errors='replace')
 sections=re.split(r'(?m)^(\S+): #deps .*$',deps)
 headers=set()
 for name,block in zip(sections[1::2],sections[2::2]):
  if name.startswith('CMakeFiles/en_grid.dir/'):
   headers.update(line.split('boost_1_93_0/')[-1].strip() for line in block.splitlines() if 'boost_1_93_0/' in line)
 assert len(headers)>1000
 print(m,len(headers))
 if m=='OFF':
  ref=headers
  (out/'boost_headers.txt').write_text('\n'.join(sorted(ref))+'\n',encoding='utf8',newline='\n')
 else:assert headers==ref
 with (out/(m+'_dependencies.txt')).open('x',encoding='utf8',newline='\n') as f:
  for line in cache.splitlines():
   if line.startswith(('CMAKE_BUILD_TYPE:','EN_BUILD_EDITOR:','CMAKE_CXX_FLAGS_RELEASE:','CMAKE_CXX_COMPILER:','EN_GRID_BOOST_ARCHIVE:')):print(line,file=f)
  for tool in ['grid_general_test','grid_generation_test','grid_precision_test','grid_certificate_test','authoring_v4','reconstruct_v4']+(['grid_generation_bench'] if m=='OFF' else []):
   exe=root/(tool+'.exe')
   dlls=re.findall(r'DLL Name: (\S+)',subprocess.check_output(['objdump','-p',exe]).decode(errors='replace'))
   print(exe.name,sha(exe),*dlls,file=f)
   assert not any(re.search('qt|opengl',dll,re.I) for dll in dlls)
  print('headers',len(headers),'LICENSE_1_0.txt',sha(Path('build/III/boost_1_93_0/LICENSE_1_0.txt')),file=f)
