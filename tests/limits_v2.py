"""An edge through a cell diagonal leaves the area unresolved."""
import subprocess
import sys
from pathlib import Path

for mode in ('OFF', 'ON'):
    for policy in (1, 2):
        data = f'edge 45 0 0 {policy} 0 1 4 0 0 -2 2 0 -2 2 0 2 0 0 2\n'
        r = subprocess.run([Path('build/V2') / mode / 'grid_general_test.exe', 'probe'],
                           input=data, capture_output=True, text=True, check=True)
        rows = r.stdout.splitlines()
        target, = [s for s in rows if s.startswith('edge 0 0 ')]
        assert rows[0].startswith('run edge 0 ') and 'partial cell evidence' in r.stderr
        assert target == f"edge 0 0 {1 if policy == 1 else 3} 2 -1 ? 0 -1 -1"
        (Path(sys.argv[1]) / f'{mode}_edge_{policy}.log').write_text(
            data + r.stdout + r.stderr, encoding='utf8', newline='\n')
        print(mode, policy, target)
