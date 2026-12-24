#!/usr/bin/env python3
"""Vertex shaders without data dependent branches.

`if (cond) { r0.x = v.x; ... }` becomes `r0.x = mix(r0.x, v.x, q);` with q = the condition: the same values, no jump. On the
console, vertices of one batch that took different sides of such a branch came out wrong (RA3: the terrain shader B756 at
the cliffs, where some corners face away from the light: whole tiles black, different ones in each frame).
Loops keep their form (their counts are constants); the branches inside them are replaced as well.

usage: flach.py in.glsl out.glsl
"""
import re, sys

IF = re.compile(r'^(\s*)if \((.*)\) \{\s*$')
IF1 = re.compile(r'^(\s*)if \((.*)\) (\w+) = ([^;]*);\s*$')
DECL = re.compile(r'^\s*(?:vec[234]|float|int|uint|bool|[iu]vec[234]) (\w+)\s*(?:=.*)?;\s*$')
ASSIGN = re.compile(r'^(\s*)(\w+(?:\[\d+\])?(?:\.[xyzw]+)?) = (.*);\s*$')


def flatten(text):
    out, stack, local, n = [], [], [set()], 0
    inside = False
    for line in text.split('\n'):
        if line.startswith('void main'):
            inside = True
        if not inside:
            out.append(line)
            continue
        cond = next((q for kind, q in reversed(stack) if q), None)
        m = IF.match(line)
        if m:
            q = 'fq%d' % n
            n += 1
            out.append('%s{ bool %s = %s(%s);' % (m[1], q, cond + ' && ' if cond else '', m[2]))
            stack.append(('if', q))
            local.append(set())
            continue
        m = IF1.match(line)
        if m:
            c = '%s(%s)' % (cond + ' && ' if cond else '', m[2])
            out.append('%s%s = mix(%s, %s, %s);' % (m[1], m[3], m[3], m[4], c))
            continue
        s = line.strip()
        if s.startswith('}'):
            if s != '}':
                raise SystemExit('unexpected: ' + line)
            if stack:
                stack.pop()
                local.pop()
            out.append(line)
            continue
        opens = line.count('{') - line.count('}')
        if opens > 0 and not line.startswith('void main'):
            if cond and s.startswith('for'):
                raise SystemExit('loop in a branch')
            for _ in range(opens):
                stack.append(('block', None))
                local.append(set())
            out.append(line)
            continue
        if opens < 0:
            for _ in range(-opens):
                if stack:
                    stack.pop()
                    local.pop()
            out.append(line)
            continue
        if not cond:
            out.append(line)
            continue
        m = DECL.match(line)
        if m:
            local[-1].add(m[1])
            out.append(line)
            continue
        m = ASSIGN.match(line)
        if not m:
            raise SystemExit('unexpected in a branch: ' + line)
        name = re.match(r'\w+', m[2])[0]
        if any(name in l for l in local):
            out.append(line)
        else:
            out.append('%s%s = mix(%s, %s, %s);' % (m[1], m[2], m[2], m[3], cond_of(m[2], cond)))
    return '\n'.join(out)


def cond_of(target, q):
    base, _, sw = target.partition('.')
    width = len(sw) if sw else (4 if re.match(r'(r\d+|o\d+|oPos|r\[)', base) else 1)
    return q if width == 1 else 'bvec%d(%s)' % (width, q)


if __name__ == '__main__':
    src = open(sys.argv[1]).read()
    open(sys.argv[2], 'w').write(flatten(src))
