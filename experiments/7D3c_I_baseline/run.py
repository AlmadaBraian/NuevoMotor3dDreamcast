"""Run from a Windows checkout. Output directory must be fresh or the initial inventory only."""
from pathlib import Path
import os
import platform
import shlex
import subprocess
import sys

root = Path(__file__).resolve().parents[2]
os.chdir(root)
log = Path(sys.argv[1] if len(sys.argv) > 1 else 'resultados7D3C_I')
log.mkdir(exist_ok=True)
build = Path('build') / log.name
build.mkdir(exist_ok=False)
os.environ['PATH'] = (r'C:\Qt\6.12.1\mingw_64\bin;C:\Qt\Tools\mingw1510_64\bin;'
                      r'C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Windows\System32;C:\Windows')
with (log/'commands.log').open('x', encoding='utf8', newline='\n') as commands:
    print(platform.platform(), sys.version, os.environ['PATH'], sep='\n', file=commands)
    def run(name, args):
        cmd = shlex.split(args)
        print(name, subprocess.list2cmdline(cmd), file=commands, flush=True)
        result = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        with (log/(name+'.log')).open('xb') as f:
            f.write(result.stdout.replace(b'\r\n', b'\n'))
        print('exit', result.returncode, file=commands, flush=True)
        print(name, result.returncode, flush=True)
        result.check_returncode()

    for tool in ('cmake','ninja','g++'):
        run(tool, tool+' --version')
    flags = 'g++ -std=c++17 -O3 -DNDEBUG -ffp-contract=off '
    run('build_centers',flags+f'-Isrc experiments/7D3c_I_baseline/centers.cpp src/grid/Grid.cpp -o {build.as_posix()}/centers.exe')
    run('centers',f'{build.as_posix()}/centers.exe')
    run('build_transform',flags+'-Isrc/scene experiments/7D3a_geometry/ampliacion/transform_probe.cpp '
        +f'src/scene/Scene.cpp -o {build.as_posix()}/transform.exe')
    run('transform',f'{build.as_posix()}/transform.exe')
    for name, editor in [('neutral','OFF'),('editor','ON')]:
        directory = (build/name).as_posix()
        run(name+'_config',f'cmake -S . -B {directory} -G Ninja -DCMAKE_BUILD_TYPE=Release '
            f'-DEN_BUILD_EDITOR={editor} -DBUILD_TESTING=ON -DCMAKE_PREFIX_PATH=C:/Qt/6.12.1/mingw_64')
        run(name+'_build',f'cmake --build {directory} -j 3 --verbose --target grid_test grid_contracts_test grid_review_test')
        run(name+'_ctest',f'ctest --test-dir {directory} -C Release -R ^grid_ -V')
