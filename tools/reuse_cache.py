"""lp2-nx (2026-12-04): reuse of per-shader work across runs of tools/switch_shaders.ps1.

switch_shaders.ps1 wipes its SPIR-V folder and converted every shader again on each run (42,818 of them for LP2: hours).
Each step's output depends only on its input bytes and the tools, so it is kept in a content-addressed folder that no
run wipes: key = md5(the step's own tools, STEP_FILES + input). A changed shader or a changed tool of that step
gives a new key, so nothing stale is ever reused. REUSE_CACHE=0 turns it off.
"""
import hashlib
import os
import shutil
import threading

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENABLED = os.environ.get('REUSE_CACHE', '1') != '0'
# What each step's output depends on (besides its input): only these files, so an edit elsewhere in tools/ keeps it.
STEP_FILES = {
    'spv2glsl': ['tools/deko3d_shaders.py', 'tools/deko3d_glsl.py', 'out/deko3d_tools/spirv-cross-build/spirv-cross.exe'],
    'glsl_opt': ['tools/deko3d_glsl_opt.py'],
}
_KEYS = {}


def tools_key(step):
    if step not in _KEYS:
        h = hashlib.md5(step.encode())
        for rel in STEP_FILES[step]:
            p = os.path.join(ROOT, rel)
            h.update(rel.encode())
            if rel.endswith('.py'):
                with open(p, 'rb') as f:
                    h.update(f.read())
            else:
                st = os.stat(p)
                h.update(f':{st.st_size}:{int(st.st_mtime)}'.encode())
        _KEYS[step] = h.hexdigest()
    return _KEYS[step]


def key(step, *parts):
    h = hashlib.md5(tools_key(step).encode())
    for p in parts:
        h.update(p if isinstance(p, bytes) else str(p).encode())
        h.update(b'\0')
    return h.hexdigest()


def path(cache_dir, k, ext):
    return os.path.join(cache_dir, k[:2], k + ext)


def get(cache_dir, k, ext, dst):
    """Copy the cached output to dst; True if it was there."""
    if not ENABLED:
        return False
    src = path(cache_dir, k, ext)
    if os.path.isfile(src):
        shutil.copyfile(src, dst)
        return True
    return False


def put(cache_dir, k, ext, src):
    if not ENABLED or not os.path.isfile(src):
        return
    dst = path(cache_dir, k, ext)
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    tmp = dst + '.tmp%d_%d' % (os.getpid(), threading.get_ident())
    shutil.copyfile(src, tmp)
    os.replace(tmp, dst)


def exe_key(step, exe, *parts):
    """A key that depends only on one executable (size, mtime) and the input: for uam's DKSH, which no .py changes."""
    st = os.stat(exe)
    h = hashlib.md5(f'{step}:{os.path.basename(exe)}:{st.st_size}:{int(st.st_mtime)}'.encode())
    for p in parts:
        h.update(p if isinstance(p, bytes) else str(p).encode())
        h.update(b'\0')
    return h.hexdigest()
