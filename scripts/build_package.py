"""Builds robot-dog-package/: one folder with the emulator, simulator, STL files, wiring, code and guides.

    python -m pip install numpy trimesh markdown
    python scripts/build_package.py              (links point at the current commit)
    python scripts/build_package.py --ref main

Open robot-dog-package/index.html in a browser. It needs no internet and no server.
PNG drawings and PDFs need Node with Playwright; without it the old ones are kept.
The program inside comes from web/dog-package/emulator/built (see emulator/build.sh). No robot is touched.
"""
import argparse, base64, json, re, shutil, subprocess, zlib
from pathlib import Path
import markdown, numpy as np, trimesh
import build_schematics as draw

ROOT = Path(__file__).resolve().parents[1]; SRC = ROOT / 'web/dog-package'; OUT = ROOT / 'robot-dog-package'
GIT = 'https://github.com/tylerkolden/desktop-companion-robot'
NOW = [('battery-holder-fit-test', 1, 'Test piece for the battery holder', 'flat, no supports'), ('dog-power-bracket-v3', 1, 'Holds the charger and the switch', 'ports down, as exported, no supports'),
       ('dog-deck-v9', 1, 'The new top plate, in PETG', 'flat, no supports'), ('dog-spot-v1', 1, 'Hides the code-cable hole. Use the ear colour', 'as exported, no supports'),
       ('dog-shell-v5', 1, 'The body cover. Print it last, after everything works', 'open side down, tree supports')]
KEEP = [('dog-body-v9', 1, 'Body', 'flat, no supports'), ('leg-v8', 4, 'Leg', 'horn pocket up, no supports'), ('dog-tail-v1', 1, 'Tail', 'horn pocket up, no supports'),
        ('dog-head-v4-chin', 1, 'Head mount', 'flat, no supports'), ('dog-head-v4-shell', 1, 'Head', 'open side down, tree supports'), ('dog-head-v4-face', 1, 'Face plate', 'back face down, no supports'),
        ('dog-ears-v3-left', 1, 'Left ear', 'outer face down, no supports'), ('dog-ears-v3-right', 1, 'Right ear', 'outer face down, no supports'), ('servo-fit-gauge', 1, 'Test piece for a motor', 'flat, no supports')]
CODE = [('The dog', [('lessons/sketches/Dog/Dog.ino', 'The Dog program: moving, sensing, reacting'), ('lessons/sketches/Dog/Web.ino', 'The phone page and the RobotDog Wi-Fi'),
                     ('lessons/lib/RobotLessons/src/DogLogic.h', 'Poses, tricks, moods and limits. Start here to invent a trick')]),
        ('The computer', [('robot.ps1', 'Builds, uploads and opens the monitor'), ('web/ground-station', 'Laptop dashboard and recorder'), ('docs/COMMANDS.md', 'Every command to copy and paste')]),
        ('This package', [('web/dog-package/emulator', 'Emulator: the stand-in parts around your real program'), ('web/dog-package/page/robot.js', 'Simulator: motors, balance and battery'), ('web/dog-package/page/play.js', 'The Play page'), ('scripts/build_package.py', 'Puts the package together')]),
        ('Parts and drawings', [('cad', 'Editable designs (OpenSCAD) and every STL version'), ('scripts/build_schematics.py', 'Draws the wiring'), ('docs/TEST-LOG.md', 'What has really been seen working')])]
DRAW = [('dog-1-battery-power', 'Battery power'), ('dog-2-messages-motors', 'Messages and motors'), ('dog-3-wall-power', 'Wall power, as the dog is today'), ('dog-4-where-things-go', 'Where everything sits')]


def pack(name):                       # STL -> shared corners on a 0.01 mm grid, squeezed
    m = trimesh.load(ROOT / f'cad/stl/{name}.stl', process=False); p = np.round(np.asarray(m.vertices) * 100).astype(np.int64)[np.asarray(m.faces)].reshape(-1, 3)
    lo = p.min(0); v, ix = np.unique(p - lo, axis=0, return_inverse=True); ix = ix.reshape(-1, 3)
    ix = ix[(ix[:, 0] != ix[:, 1]) & (ix[:, 1] != ix[:, 2]) & (ix[:, 0] != ix[:, 2])]; raw = v.astype('<u2').tobytes(); raw += ix.astype('<u4').tobytes()
    return dict(nv=len(v), nt=len(ix), lo=(lo / 100).tolist(), b=base64.b64encode(zlib.compress(raw, 9)).decode())


def page_html(md, text=None):         # markdown -> html, with ids and tick boxes
    h = markdown.markdown(text or (ROOT / 'docs' / md).read_text(encoding='utf-8'), extensions=['tables', 'fenced_code', 'toc', 'sane_lists'])
    h = re.sub(r'<li>(<p>)?\[ \] ', lambda m: '<li style="list-style:none;margin-left:-28px">' + (m[1] or '') + '<label><input type="checkbox">', h)
    h = re.sub(r'(<label><input type="checkbox">.*?)(</p>|</li>|\n<)', r'\1</label>\2', h, flags=re.S)
    return h.replace('<table>', '<div class="scroll"><table>').replace('</table>', '</table></div>')


def links(h, ref, web):               # point the repo's own links at the right place
    def fix(m):
        a, u = m[1], m[2]
        if u.startswith(('http', '#')): return m[0]
        if u.startswith('wiring/images/'): return f'{a}="{"wiring/" if web else "../wiring/"}{u.rsplit("/", 1)[1]}"'
        if u.startswith('../README.md#shopping-list'): return f'{a}="#parts"'
        if u.startswith('docs/ROBOT-DOG-GUIDE.md#'): return f'{a}="#{u.split("#")[1]}"'
        if u.startswith('ROBOT-DOG-REFERENCE.md'): return f'{a}="#{(u.split("#") + ["reference"])[1]}"'
        if u.startswith('ROBOT-DOG-GUIDE.md'): return f'{a}="#guide"'
        return f'{a}="{GIT}/blob/{ref}/docs/{u}"'
    return re.sub(r'(href|src)="([^"]+)"', fix, h)


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--ref'); ref = ap.parse_args().ref or subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip()
    for d in ('js', 'stl/print-now', 'stl/already-printed', 'wiring', 'guide', 'code'): (OUT / d).mkdir(parents=True, exist_ok=True)
    for f in (draw.battery, draw.signals, draw.wall, draw.places): f()
    for f in ('style.css', 'page.js', 'play.js', 'robot.js', 'three.min.js', 'three.LICENSE.txt'): shutil.copy(SRC / 'page' / f, OUT / 'js' / f)
    wasm = {k: base64.b64encode(zlib.compress((SRC / f'emulator/built/{k}.wasm').read_bytes(), 9)).decode() for k in ('new', 'old')}
    (OUT / 'js/program.js').write_text('// The Dog program, compiled for the browser: "new" is this repository\'s, "old" is what was on the dog on 11 December 2026.\nwindow.DOG_PROGRAM=' + json.dumps(wasm) + ';\n')
    (OUT / 'js/parts.js').write_text('// The printed parts, packed from cad/stl.\nwindow.DOG_PARTS=' + json.dumps({n: pack(n) for n, *_ in NOW[1:] + KEEP[:-1] if n != 'dog-ears-v3-right'}) + ';\n')

    def files(rows, folder):
        out = ''
        for i, (n, q, what, how) in enumerate(rows):
            f = f'{i + 1}-{n}.stl' if folder == 'print-now' else f'{n}.stl'; shutil.copy(ROOT / f'cad/stl/{n}.stl', OUT / 'stl' / folder / f)
            out += f'<li><div><b>{what}</b><span>{n}. Print {q}: {how}.</span></div><a href="stl/{folder}/{f}" download data-file="{f}">Get the STL</a></li>'
        return out
    for f in ('lessons/sketches/Dog/Dog.ino', 'lessons/sketches/Dog/Web.ino', 'lessons/lib/RobotLessons/src/DogLogic.h'): shutil.copy(ROOT / f, OUT / 'code')
    kind = lambda p: 'tree' if (ROOT / p).is_dir() else 'blob'
    code = ''.join(f'<h3>{t}</h3><ul class="files">' + ''.join(f'<li><div><b>{what}</b><span>{p}</span></div><a href="{GIT}/{kind(p)}/{ref}/{p}">Open on GitHub</a></li>' for p, what in rows) + '</ul>' for t, rows in CODE)
    guide, refer = page_html('ROBOT-DOG-GUIDE.md'), page_html('ROBOT-DOG-REFERENCE.md')
    readme = (ROOT / 'README.md').read_text(encoding='utf-8'); parts = page_html('', readme[readme.index('## Shopping list'):readme.index('## Learn the basics first')])
    toc = '<ul class="toc">' + ''.join(f'<li><a href="#{i}">{t}</a></li>' for i, t in re.findall(r'<h2 id="([^"]+)">(.*?)</h2>', guide)) + '</ul>'
    toc_ref = '<ul class="toc">' + ''.join(f'<li><a href="#{i}">{t}</a></li>' for i, t in re.findall(r'<h2 id="([^"]+)">(.*?)</h2>', refer)) + '</ul>'
    html = (SRC / 'page/index.html').read_text(encoding='utf-8')
    for k, v in dict(PARTS=links(parts, ref, True), GUIDE=links(guide, ref, True).replace('<h2', toc + '<h2', 1), REFERENCE=links(refer, ref, True).replace('<h2', toc_ref + '<h2', 1), PRINT_NOW=files(NOW, 'print-now'), PRINT_KEEP=files(KEEP, 'already-printed'), CODE=code, TREE=f'{GIT}/tree/{ref}',
                     WIRING=''.join(f'<h3>Drawing {i + 1}: {t}</h3><div class="scroll"><img class="fig" style="min-width:720px" src="wiring/{n}.svg" alt="Drawing {i + 1}: {t}. The same connections are in the reference tables."></div>' for i, (n, t) in enumerate(DRAW))).items(): html = html.replace('{{' + k + '}}', v)
    (OUT / 'index.html').write_text(html, encoding='utf-8')
    for n, h in (('hands-on-guide', guide), ('reference', refer), ('shopping-list', parts)):
        (OUT / f'guide/{n}.html').write_text(f'<!DOCTYPE html><html lang="en"><meta charset="utf-8"><title>Robot dog: {n}</title><link rel="stylesheet" href="../js/style.css"><body><main><section class="on doc">{re.sub(r'<a href="#[^"]*">(.*?)</a>', r'\1', links(h, ref, False))}</section></main></body></html>', encoding='utf-8')
    try: subprocess.run(['node', str(SRC / 'print.cjs'), str(ROOT / 'docs/wiring/images'), str(OUT)], check=True)
    except (OSError, subprocess.CalledProcessError) as e: print('No new PNG or PDF files:', e)
    for n, _ in DRAW:
        for x in ('svg', 'png'): shutil.copy(ROOT / f'docs/wiring/images/{n}.{x}', OUT / 'wiring')
    for f in (OUT / 'guide').glob('*.html'): f.unlink()
    (OUT / 'START-HERE.txt').write_text('ROBOT DOG: THE COMPLETE PACKAGE\n\nOpen index.html in Chrome or Edge. It works without internet.\n\nstl/print-now        the five new parts, in printing order\nstl/already-printed  the parts you have, in case you need another\nwiring               four drawings, as SVG and PNG\nguide                the hands-on guide, the reference and the shopping list, as PDFs to print\ncode                 a copy of the Dog program to read (upload from the repository, not from here)\njs                   the emulator and simulator\n\n'
                                          f'Made from {GIT}/tree/{ref}\nRebuild with: python scripts/build_package.py\n', encoding='utf-8')
    print('built', OUT, f'{sum(f.stat().st_size for f in OUT.rglob("*") if f.is_file()) / 1e6:.1f} MB')


if __name__ == '__main__': main()
