#!/usr/bin/env python3
"""Build one program with its compile.txt and run every line of its testset.txt.

Usage: python3 run_testset.py <program> [--c99] [--out DIR]

Each testset line is split shell-style and passed as argv (stdin is /dev/null,
TZ=UTC, 10 s timeout). For test N, stdout goes to DIR/<program>/N.out and the
exit status to DIR/<program>/N.rc. The binary is built in a temporary directory,
so the program folder is not modified.
"""
import argparse, os, re, shlex, subprocess, sys, tempfile

here = os.path.dirname(os.path.abspath(__file__))
ap = argparse.ArgumentParser()
ap.add_argument('program')
ap.add_argument('--c99', action='store_true', help='use compile_c99.txt instead of compile.txt')
ap.add_argument('--out', default=os.path.join(here, 'test-outputs'))
a = ap.parse_args()
pdir = os.path.join(here, a.program)
cmd = open(os.path.join(pdir, 'compile_c99.txt' if a.c99 else 'compile.txt')).read().strip()
tmp = tempfile.mkdtemp()
binary = os.path.join(tmp, a.program)
cmd = re.sub(r'-o\s+\S+', '-o ' + shlex.quote(binary), cmd, count=1)
subprocess.run(cmd, shell=True, cwd=pdir, check=True)
odir = os.path.join(a.out, a.program)
os.makedirs(odir, exist_ok=True)
env = dict(os.environ, TZ='UTC', LC_ALL='C')
lines = open(os.path.join(pdir, 'testset.txt'), errors='surrogateescape').read().split('\n')
if lines and lines[-1] == '':
    lines = lines[:-1]
for i, line in enumerate(lines, 1):
    try:
        args = shlex.split(line)
    except ValueError:
        args = line.split()
    try:
        r = subprocess.run([binary] + args, cwd=pdir, stdin=subprocess.DEVNULL,
                           capture_output=True, timeout=10, env=env)
        out, rc = r.stdout, str(r.returncode)
    except subprocess.TimeoutExpired as e:
        out, rc = e.stdout or b'', 'TIMEOUT'
    open(os.path.join(odir, '%d.out' % i), 'wb').write(out)
    open(os.path.join(odir, '%d.rc' % i), 'w').write(rc + '\n')
print('%s: ran %d tests, outputs in %s' % (a.program, len(lines), odir))
