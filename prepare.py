"""Stage the inputs of the WLDLINGO.DLL (Lingo 1.00, The Major BBS 6.25 / Worldgroup DOS) build in obj/ and ref/.

The sources come from SRC/.  Compiler options are those of the Major BBS 6.2 SDK's MAKDLL.CFG, link options those of
its link step.  Every other input is a genuine vendor file that DOS reads from the build kit (K:, see dos.py).
"""
import io, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC, OBJ, REF = HERE / 'SRC', HERE / 'obj', HERE / 'ref'
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Lingo/'
               'Lingo - WLDLINGO 1.00 DOS.zip')
DLL, MSGFILE = 'WLDLINGO.DLL', 'WLDLINGO.MSG'
SHA = 'fd20f66d3c4825f9607dcaa126845de6548a811b1553422da5ea2a36d000343c'
OBJECTS = ['LINGO', 'LICENSE']                           # link order: one data segment each
CFG = ['-2 -P-c -d -mh! -h -Tt', '-O -DTSC_C -DPHARLAP -K -c', '-O -Ob -Oe -Os -k- -Ol -Op',
       '-weas -wpin -wamb -wamp -wdef -wnod -w-pro', '-wstv -wuse -wcln -wsig -wucp -g255',
       r'-I.;K:\BBSV6\SRC;K:\BC31\INCLUDE;K:\RUN286\INC']
START = r'K:\RUN286\BC3\LIB\C0PHDLL'
LIBS = [r'K:\RUN286\BC3\LIB\PHAPI', r'K:\BBSV6\DLIB\GALIMP', r'K:\BBSV6\DLIB\GSBLIMP']


def member(name):
    """One file of the inner WLDLINGO.ZIP, straight from the release archive (read only)."""
    with zipfile.ZipFile(ARCHIVE) as outer, zipfile.ZipFile(io.BytesIO(outer.read('WLDLINGO.ZIP'))) as inner:
        return inner.read(name)


def put(name, lines):
    (OBJ / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))


def main():
    """Fill ref/ and obj/: the original, sources with DOS line ends, the release's message file, batch files."""
    REF.mkdir(exist_ok=True)
    original = member(DLL)
    assert sha256(original).hexdigest() == SHA, 'not the 1.00 DLL'
    (REF / DLL).write_bytes(original)
    (OBJ / MSGFILE).write_bytes(member(MSGFILE))         # BBSMSX makes the message numbers, WLDLINGO.H, of it
    for f in SRC.iterdir(): (OBJ / f.name).write_bytes(f.read_bytes().replace(b'\n', b'\r\n'))
    put('CC.CFG', CFG)
    put('BUILD.LNK', [START + ' +'] + [o + ' +' for o in OBJECTS[:-1]] + [
        OBJECTS[-1], DLL, 'WLDLINGO.MAP', ' '.join(LIBS) + ' /Twd /s /n', 'WLDLINGO.DEF'])
    put('RUN.BAT', ['@echo off', r'path k:\bc31\bin', r'k:\bbsv6\bbsmsx WLDLINGO > MSX.LOG'] +
        [f'bcc +CC.CFG {o}.C > {o}.LOG' for o in OBJECTS] +
        ['tlink @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto done', 'echo ok > LINK.OK', ':done', 'exit'])
