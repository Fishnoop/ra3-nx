#!/usr/bin/env python3
"""The common case of a pixel shader: no alpha test, every texture at its own scale (tex_scale = 1).

The alpha test's `discard` sits in every translated shader, and a shader that can discard is not tested against the depth
before it runs. The backend picks this variant when the test is off and no texture carries a scale (deko3d_backend.cpp).

usage: schnell.py in.glsl out.glsl
"""
import re, sys


def convert(s):
    a = s.index('  // Alpha test (RB_COLORCONTROL)')
    m = re.compile(r'  if \(alpha\.x > 0\.5\) \{\n.*?\n    if \(!pass\) discard;\n  \}\n', re.S).search(s, a)
    if not m or m.start() - a > 200:
        raise SystemExit('no alpha test')
    s = s[:a] + s[m.end():]
    s, n = re.subn(r'texfix\((texture\w*\([^;]*\)), tex_scale\[\d\]\.[xyzw]\);', r'\1;', s)
    body = s[s.index('void main()'):]
    if 'tex_scale' in body or 'alpha.' in body:
        raise SystemExit('left over: ' + re.search(r'.*(tex_scale|alpha\.).*', body)[0])
    return s


if __name__ == '__main__':
    open(sys.argv[2], 'w').write(convert(open(sys.argv[1]).read()))
