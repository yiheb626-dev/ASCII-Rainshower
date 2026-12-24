"""Assemble a self-contained, offline working tree. Never package source videos or scratch data."""
import zipfile,hashlib
from pathlib import Path
base=Path(__file__).resolve().parent.parent
def deliver():
    path=base/'output/Rainshower-V3.1-Windows-x64.zip'
    path.parent.mkdir(exist_ok=True)
    files=[base/n for n in ('Rainshower.exe','README.md','build.cmd')]
    files+=sorted(base.glob('Rainshower-V3.1-*.md'))
    for d in ('assets','src','tools'):
        files+=sorted(p for p in (base/d).iterdir() if p.is_file() and p.suffix not in ('.tmp','.pyc'))
    with zipfile.ZipFile(path,'x',compression=zipfile.ZIP_DEFLATED,compresslevel=6) as a:
        for p in files:
            a.write(p,'Rainshower-V3.1/'+p.relative_to(base).as_posix())
    with zipfile.ZipFile(path) as a:
        assert len(files)==len(a.infolist()) and a.testzip() is None
        for z,p in zip(a.infolist(),files):
            assert hashlib.sha256(a.read(z)).digest()==hashlib.sha256(p.read_bytes()).digest()
    print(len(files),'files. All CRC and SHA-256 checks passed.',path.stat().st_size)
if __name__=='__main__':
    deliver()
