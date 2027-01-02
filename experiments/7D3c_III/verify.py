"""Read-only verification from repository root, including the coordination updates."""
import hashlib
from pathlib import Path
manifest=Path('MANIFIESTO_7D3C_III.sha256')
seen=set()
for line in manifest.read_text('utf8').splitlines():
    h,f=line.split('  ',1)
    if f in seen or Path(f).is_absolute() or '..' in Path(f).parts:
        raise ValueError(f)
    seen.add(f)
    if hashlib.sha256(Path(f).read_bytes()).hexdigest()!=h:
        raise ValueError('SHA-256 mismatch: '+f)
print(len(seen),'verified; manifest SHA-256',hashlib.sha256(manifest.read_bytes()).hexdigest())
