#!/usr/bin/env python3
"""lp2-nx (2026-12-16): translate one scalar single-precision guest function into plain native C++.

Made for the game's reverb (sub_8270DD10, the audio thread's 60 %: one guest instruction became ~9 host ones in the
generated code: every load and store volatile and byte-swapped, a card per store, every value in double). The input
is the guest disassembly the generator leaves as comments in app/generated/renut_recomp.*.cpp; the output is a C++
body that does the same operations in the same order:
  - GPRs as u32 locals, FPRs as float locals (every value of this function is a single: lfs and single ops only);
    fadds/fsubs/fmuls in float give the same bits as the generated double(float(a op b)) (double > 2p+2 bits);
    fmadds is one fmaf, as the generated FmaddsSingle gives for single inputs (the Xenon's own result);
  - guest memory through plain (not volatile) byte-swapped loads and stores, and the card of each store's page
    (Renut's vertex/index proof) marked the way the hot copies do it (a run per page, flushed before calls and at
    the end);
  - the guest stack frame (r1-relative words) as a local array: it is dead after the return, except the words above
    the frame (the caller's home slots), which are written back to guest memory at the end;
  - calls to the register save/restore helpers dropped (nothing native touches ctx's non-volatile registers); any
    other call goes through ctx with the volatile registers this function changed written back first.
Anything the script does not know stops it (exit 1) instead of guessing.

  python tools/lp2_native_translate.py FUNC_ADDR GENERATED_DIR OUT.inc [--frame 544]
"""
import glob
import re
import sys

SAVE_REST = {0x827320C0, 0x82732820, 0x8273286C, 0x82732110}


def fail(msg):
    print('lp2_native_translate: ' + msg)
    sys.exit(1)


def load_asm(addr, gen_dir):
    name = 'sub_%08X' % addr
    for path in sorted(glob.glob(gen_dir + '/renut_recomp.*.cpp')):
        text = open(path, encoding='utf-8', errors='replace').read()
        m = re.search(r'^DEFINE_REX_FUNC\(' + name + r'\) \{\n(.*?)^\}', text, re.M | re.S)
        if not m:
            continue
        out = []
        for line in m.group(1).split('\n'):
            s = line.strip()
            if re.match(r'^loc_[0-9A-F]{8}:$', s):
                out.append(s)
            elif s.startswith('// ') and re.match(r'^// [a-z]', s):
                out.append(s[3:])
        return out
    fail('function %s not found in %s' % (name, gen_dir))


def simm(s):
    return int(s, 0)


def reg(s, kind='r'):
    if not re.match('^' + kind + r'\d+$', s):
        fail('register expected: ' + s)
    return int(s[1:])


def mem(s):
    m = re.match(r'^(-?\d+)\((r\d+)\)$', s)
    if not m:
        fail('memory operand expected: ' + s)
    return int(m.group(1)), reg(m.group(2))


def mask32(mb, me):
    m = 0
    if mb <= me:
        for b in range(mb, me + 1):
            m |= 1 << (31 - b)
    else:
        for b in list(range(mb, 32)) + list(range(0, me + 1)):
            m |= 1 << (31 - b)
    return m


def main():
    if len(sys.argv) < 4:
        fail(__doc__)
    addr = int(sys.argv[1], 16)
    asm = load_asm(addr, sys.argv[2])
    out_path = sys.argv[3]
    frame_size = None
    body = []
    used_r, used_f = set(), set()
    frame32, frame64, home_stores = set(), set(), set()
    calls = []
    labels = {l[:-1] for l in asm if l.startswith('loc_')}
    dirty_r, dirty_f = set(), set()
    sp_set = False

    def R(n):
        used_r.add(n)
        return 'r%d' % n

    def F(n):
        used_f.add(n)
        return 'f%d' % n

    def setr(n, expr):
        if n == 1:
            fail('write to r1 outside stwu/addi frame handling: ' + expr)
        body.append('  %s = %s;' % (R(n), expr))
        dirty_r.add(n)

    def setf(n, expr):
        body.append('  %s = %s;' % (F(n), expr))
        dirty_f.add(n)

    def ea(d, ra):
        if ra == 0:
            fail('base register r0 in a d-form access')
        return '%s + %du' % (R(ra), d & 0xFFFFFFFF) if d else R(ra)

    def target(t):
        a = int(t, 16)
        name = 'loc_%08X' % a
        if name in labels:
            return 'goto %s;' % name
        if a in SAVE_REST:
            return 'goto done;'
        fail('branch out of the function: ' + t)

    for line in asm:
        if line.startswith('loc_'):
            body.append(line)
            continue
        parts = line.split(None, 1)
        op = parts[0]
        args = parts[1].split(',') if len(parts) > 1 else []
        if op == 'mflr':
            continue  # only feeds the save helpers
        if op == 'stwu':
            d, ra = mem(args[1])
            if args[0] != 'r1' or ra != 1 or sp_set:
                fail('unexpected stwu: ' + line)
            frame_size = -d
            sp_set = True
            body.append('  /* stwu r1,%d(r1): back chain */ St32(base, sp, entry_r1);' % d)
            continue
        if op == 'addi' and args[0] == 'r1':
            if args[1] != 'r1' or simm(args[2]) != frame_size:
                fail('unexpected r1 change: ' + line)
            continue  # epilogue
        if op == 'addi' and args[0] == 'r12' and args[1] == 'r1':
            continue  # save/restore helper area
        if op in ('addi', 'addis'):
            d, a, v = reg(args[0]), reg(args[1]), simm(args[2])
            v = (v << 16) if op == 'addis' else v
            v &= 0xFFFFFFFF
            if a == 1:
                fail('address of the frame taken: ' + line)
            setr(d, ('%du' % v) if a == 0 else '%s + %du' % (R(a), v))
        elif op == 'lis':
            setr(reg(args[0]), '%du' % ((simm(args[1]) << 16) & 0xFFFFFFFF))
        elif op == 'mr':
            if args[1] == 'r1':
                fail('copy of r1: ' + line)
            setr(reg(args[0]), R(reg(args[1])))
        elif op == 'subf':
            setr(reg(args[0]), '%s - %s' % (R(reg(args[2])), R(reg(args[1]))))
        elif op == 'rlwinm':
            d, s, sh, mb, me = reg(args[0]), reg(args[1]), int(args[2]), int(args[3]), int(args[4])
            rot = R(s) if sh == 0 else 'std::rotl(%s, %d)' % (R(s), sh)
            setr(d, '%s & 0x%08Xu' % (rot, mask32(mb, me)))
        elif op == 'clrlwi':
            setr(reg(args[0]), '%s & 0x%08Xu' % (R(reg(args[1])), 0xFFFFFFFF >> int(args[2])))
        elif op == 'cmplwi':
            if args[0] != 'cr6':
                fail(line)
            a, v = R(reg(args[1])), simm(args[2]) & 0xFFFF
            body.append('  cr6 = Cr{%s < %du, %s > %du, %s == %du};' % (a, v, a, v, a, v))
        elif op == 'mtctr':
            body.append('  ctr = %s;' % R(reg(args[0])))
        elif op in ('lwz', 'stw', 'ld', 'std'):
            r_ = reg(args[0])
            d, ra = mem(args[1])
            if ra == 1:
                if op in ('ld', 'std'):
                    frame64.add(d)
                else:
                    frame32.add(d)
                    if op == 'stw' and frame_size is not None and d >= frame_size:
                        home_stores.add(d)
                if op == 'lwz':
                    setr(r_, 'FrameLoad(frame, %d)' % d)
                elif op == 'ld':
                    setr(r_, 'FrameLoad(frame, %d)' % d)
                else:
                    body.append('  FrameStore(frame, %d, %s);' % (d, R(r_)))
            else:
                if op in ('ld', 'std'):
                    fail('64-bit access outside the frame: ' + line)
                if op == 'lwz':
                    setr(r_, 'Ld32(base, %s)' % ea(d, ra))
                else:
                    body.append('  St32C(base, %s, %s, card);' % (ea(d, ra), R(r_)))
        elif op in ('lfs', 'lfsu', 'stfs', 'stfsu'):
            fr = reg(args[0], 'f')
            d, ra = mem(args[1])
            if ra == 1:
                fail('float in the frame: ' + line)
            if op.endswith('u'):
                body.append('  %s = %s;' % (R(ra), ea(d, ra)))
                dirty_r.add(ra)
                e = R(ra)
            else:
                e = ea(d, ra)
            if op.startswith('l'):
                setf(fr, 'LdF(base, %s)' % e)
            else:
                body.append('  StFC(base, %s, %s, card);' % (e, F(fr)))
        elif op in ('lfsx', 'stfsx'):
            fr, a, b = reg(args[0], 'f'), reg(args[1]), reg(args[2])
            if a == 1 or b == 1:
                fail('indexed frame access: ' + line)
            e = R(b) if a == 0 else '%s + %s' % (R(a), R(b))
            if op == 'lfsx':
                setf(fr, 'LdF(base, %s)' % e)
            else:
                body.append('  StFC(base, %s, %s, card);' % (e, F(fr)))
        elif op == 'fmr':
            setf(reg(args[0], 'f'), F(reg(args[1], 'f')))
        elif op in ('fadds', 'fsubs', 'fmuls'):
            d, a, b = (reg(x, 'f') for x in args)
            sym = {'fadds': '+', 'fsubs': '-', 'fmuls': '*'}[op]
            setf(d, '%s %s %s' % (F(a), sym, F(b)))
        elif op == 'fmadds':
            d, a, c, b = (reg(x, 'f') for x in args)
            setf(d, '__builtin_fmaf(%s, %s, %s)' % (F(a), F(c), F(b)))
        elif op == 'fcmpu':
            if args[0] != 'cr6':
                fail(line)
            a, b = F(reg(args[1], 'f')), F(reg(args[2], 'f'))
            body.append('  cr6 = Cr{%s < %s, %s > %s, %s == %s};' % (a, b, a, b, a, b))
        elif op in ('ble', 'bge', 'blt', 'bgt', 'beq', 'bne'):
            if args[0] != 'cr6':
                fail(line)
            cond = {'ble': '!cr6.gt', 'bge': '!cr6.lt', 'blt': 'cr6.lt', 'bgt': 'cr6.gt', 'beq': 'cr6.eq',
                    'bne': '!cr6.eq'}[op]
            body.append('  if (%s) %s' % (cond, target(args[1])))
        elif op == 'bdnz':
            body.append('  if (--ctr != 0) %s' % target(args[0]))
        elif op == 'b':
            body.append('  ' + target(args[0]))
        elif op == 'bl':
            a = int(args[0], 16)
            if a in SAVE_REST:
                continue
            if not sp_set:
                fail('call before the frame: ' + line)
            calls.append(a)
            for n in sorted(dirty_r):
                if 3 <= n <= 12 or n == 0:
                    body.append('  ctx.r%d.u64 = r%d;' % (n, n))
            for n in sorted(dirty_f):
                if n <= 13:
                    body.append('  ctx.f%d.f64 = double(f%d);' % (n, n))
            body.append('  card.Flush(base); ctx.r1.u64 = sp; sub_%08X(ctx, base); ctx.r1.u64 = entry_r1;' % a)
            for n in sorted(used_r | set(range(3, 13))):
                if 3 <= n <= 12 or n == 0:
                    body.append('  r%d = ctx.r%d.u32;' % (n, n))
                    used_r.add(n)
            dirty_r -= set(range(0, 13))
            dirty_f -= set(range(0, 14))
        else:
            fail('instruction not handled: ' + line)

    # Textual order checks (the function is one prologue, one loop, one epilogue): a frame word is stored before it
    # is loaded (the local frame starts at zero), and an FPR other than the arguments is set before it is read (the
    # entry values are doubles a float local would round).
    first_frame, fset = {}, set()
    for line in asm:
        if line.startswith('loc_'):
            continue
        p = line.split(None, 1)
        a = p[1].split(',') if len(p) > 1 else []
        if p[0] in ('lwz', 'stw', 'ld', 'std') and a[1].endswith('(r1)'):
            first_frame.setdefault(mem(a[1])[0], p[0])
        fr = [x for x in a if re.match(r'^f\d+$', x)]
        if fr and p[0] not in ('stfs', 'stfsu', 'stfsx', 'fcmpu'):
            reads, wr = fr[1:], fr[0]
        else:
            reads, wr = fr, None
        for x in reads:
            if int(x[1:]) not in fset and x not in ('f1',):
                fail('%s read before being set: %s' % (x, line))
        if wr:
            fset.add(int(wr[1:]))
    bad = sorted(d for d, o in first_frame.items() if o in ('lwz', 'ld'))
    if bad:
        fail('frame words loaded before any store: %s' % bad)
    if frame_size is None:
        fail('no frame')
    both = frame32 & frame64
    if both:
        fail('frame words used as 32 and 64 bits: %s' % sorted(both))
    # A volatile FPR read after a call must have been written after it (the call does not hand them back).
    # Checked on the text: after each call, the first use of f0-f13 must be a definition.
    seen_call = False
    defined = set()
    for line in body:
        if 'sub_' in line and '(ctx, base)' in line:
            seen_call, defined = True, set()
            continue
        if not seen_call or line.startswith('loc_'):
            continue
        m = re.match(r'^  f(\d+) = (.*);$', line)
        reads = set(int(x) for x in re.findall(r'\bf(\d+)\b', m.group(2) if m else line))
        for n in reads:
            if n <= 13 and n not in defined:
                fail('f%d read after a call before being set: %s' % (n, line))
        if m:
            defined.add(int(m.group(1)))

    names = ', '.join('r%d = u32(ctx.r%d.u32)' % (n, n) for n in sorted(used_r - {1}))
    fnames = ', '.join('f%d = float(ctx.f%d.f64)' % (n, n) for n in sorted(used_f))
    words = sorted(frame32 | frame64)
    hi = max(words) + 8
    src = []
    src.append('// Generated by tools/lp2_native_translate.py from sub_%08X\'s guest code: do not edit.' % addr)
    src.append('// Calls: %s. Frame %d bytes; home slots written back: %s.' % (
        ', '.join('sub_%08X' % c for c in calls) or 'none', frame_size, sorted(home_stores)))
    src.append('{')
    src.append('  const u32 entry_r1 = ctx.r1.u32;')
    src.append('  const u32 sp = entry_r1 - %du;' % frame_size)
    src.append('  alignas(8) u8 frame[%d] = {};' % hi)
    src.append('  [[maybe_unused]] u32 %s;' % names)
    src.append('  [[maybe_unused]] float %s;' % fnames)
    src.append('  [[maybe_unused]] u32 ctr = 0;')
    src.append('  [[maybe_unused]] Cr cr6{};')
    src.append('  CardRun card;')
    src.extend(body)
    src.append('done:')
    for d in sorted(home_stores):
        src.append('  StHome(base, sp + %du, FrameLoad(frame, %d));' % (d, d))
    src.append('  card.Flush(base);')
    src.append('}')
    open(out_path, 'w', newline='\n').write('\n'.join(src) + '\n')
    print('lp2_native_translate: sub_%08X -> %s: %d guest instructions, %d lines, calls %s, frame %d, home %s' % (
        addr, out_path, sum(1 for l in asm if not l.startswith('loc_')), len(src),
        ['%08X' % c for c in calls], frame_size, sorted(home_stores)))


if __name__ == '__main__':
    main()
