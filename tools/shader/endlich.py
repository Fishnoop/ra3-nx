#!/usr/bin/env python3
"""Pixel shaders: plain arithmetic, with the infinities stopped where they arise.

On the Xenos 0 * infinity = 0, so the translation tests every product for NaN (xmul, xmad, xdot...): two more instructions
per component. Infinities only come from reciprocals, logarithms and inverse square roots of 0 and from exponentials.
Limiting those results to +-2^60 gives the same picture (0 * 2^60 = 0; a saturated result stays saturated; exp2 of a huge
negative number is 0) and lets every product be a plain one.

usage: endlich.py in.glsl out.glsl
"""
import re, sys

HEAD = '''vec4 xmul(vec4 a, vec4 b) { return a * b; }
float xmuls(float a, float b) { return a * b; }
vec4 xmad(vec4 a, vec4 b, vec4 c) { return a * b + c; }
float xmads(float a, float b, float c) { return a * b + c; }
float xclampinf(float v) { return clamp(v, -1.152921504606847e18, 1.152921504606847e18); }
float frcp(float v) { return clamp(1.0 / v, -1.152921504606847e18, 1.152921504606847e18); }
float frsq(float v) { return min(inversesqrt(v), 1.152921504606847e18); }
float flog(float v) { return max(log2(v), -1.152921504606847e18); }
float fexp(float v) { return min(exp2(v), 1.152921504606847e18); }'''
OLD = re.compile(r'^(vec4 xmul|float xmuls|vec4 xmad|float xmads|float xclampinf)\(.*$', re.M)


def end(s, i):
    d = 0
    for k in range(i, len(s)):
        d += s[k] == '('
        d -= s[k] == ')'
        if d == 0:
            return k
    raise SystemExit('parentheses')


def body(s):
    s = re.sub(r'\binversesqrt\(', 'frsq(', s)
    s = re.sub(r'\blog2\(', 'flog(', s)
    s = re.sub(r'\bexp2\(', 'fexp(', s)
    out, pos = '', 0
    for m in re.finditer(r'\(1\.0 / ', s):  # "(1.0 / r0.x)", "(1.0 / abs(...))"
        if m.start() < pos:
            raise SystemExit('nested reciprocal')
        e = end(s, m.start())
        out += s[pos:m.start()] + 'frcp(' + s[m.end():e] + ')'
        pos = e + 1
    return out + s[pos:]


if __name__ == '__main__':
    src = open(sys.argv[1]).read()
    if 'float frcp(' in src:
        raise SystemExit('already converted')
    if len(OLD.findall(src)) != 5:
        raise SystemExit('unexpected head')
    first = OLD.search(src).start()
    src = OLD.sub('', src)
    src = src[:first] + HEAD + '\n' + src[first:].lstrip('\n')
    at = src.index('void main()')
    open(sys.argv[2], 'w').write(src[:at] + body(src[at:]))
