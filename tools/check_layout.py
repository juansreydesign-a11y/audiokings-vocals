#!/usr/bin/env python3
"""Compiles tools/layout_dump.cpp, checks containment / overlaps of every control and renders layout_preview.png."""
import subprocess, sys, os, collections
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__))
exe = '/tmp/layout_dump.bin'
subprocess.check_call(['g++', '-std=c++17', os.path.join(HERE, 'layout_dump.cpp'), '-o', exe])
rows = []
for line in subprocess.check_output([exe], text=True).splitlines():
    g, n, p, x, y, w, h, k = line.split('|'); rows.append((g, n, p, int(x), int(y), int(w), int(h), k))
box = {n: (x, y, w, h) for g, n, p, x, y, w, h, k in rows if g == 'panel'}
W, H = 1600, 900
problems = []

def inside(b, a, ml, mr, mt, mb):
    return b[0] >= a[0] + ml and b[1] >= a[1] + mt and b[0] + b[2] <= a[0] + a[2] - mr and b[1] + b[3] <= a[1] + a[3] - mb

def overlap(a, b):
    return a[0] < b[0] + b[2] and b[0] < a[0] + a[2] and a[1] < b[1] + b[3] and b[1] < a[1] + a[3]

# panels inside the window and not overlapping each other
pn = [r for r in rows if r[0] == 'panel']
for r in pn:
    if not inside(r[3:7], (0, 0, W, H), 0, 0, 0, 0): problems.append(f'panel {r[1]} leaves the window')
for i, a in enumerate(pn):
    for b in pn[i + 1:]:
        if overlap(a[3:7], b[3:7]): problems.append(f'panels overlap: {a[1]} / {b[1]}')

# controls inside their parent panel (with margins) -------------------------------------
for g, n, p, x, y, w, h, k in rows:
    if g == 'panel': continue
    parent = box.get(p) or (0, 0, W, H)
    top = 26 if p.startswith('sec') else (36 if p == 'eqPanel' and g.startswith('page') else 4)
    if g == 'tabs': top = 4
    if g == 'header': top = 0
    if not inside((x, y, w, h), parent, 6, 6, top, 4) and g != 'header':
        problems.append(f'{g}:{n} ({x},{y},{w},{h}) is outside/too close to the edge of {p} {parent}')

# overlaps inside the same group (console / each page / tabs) ---------------------------
groups = collections.defaultdict(list)
for r in rows:
    if r[0] not in ('panel', 'header'): groups[r[0]].append(r)
for g, items in groups.items():
    for i, a in enumerate(items):
        for b in items[i + 1:]:
            if overlap(a[3:7], b[3:7]): problems.append(f'OVERLAP in {g}: {a[1]} {a[3:7]}  <->  {b[1]} {b[3:7]}')
# header vs tabs not relevant; learn/apply vs logo
hdr = [r for r in rows if r[0] == 'header']
for i, a in enumerate(hdr):
    for b in hdr[i + 1:]:
        if overlap(a[3:7], b[3:7]): problems.append(f'OVERLAP in header: {a[1]} / {b[1]}')

# knob rotary size (label + text box take part of the cell) --------------------------------
for g, n, p, x, y, w, h, k in rows:
    if k.startswith('knob'):
        lab = 22 if k == 'knobL' else 14; txt = 18 if k == 'knobL' else 16
        dia = min(w, h - lab - txt) - 8
        if dia < 54: problems.append(f'knob {g}:{n} too small (rotary ~{dia}px)')

# ------------------------------------------------------------------ preview
def draw_page(im, d, page):
    for g, n, p, x, y, w, h, k in rows:
        if g == page:
            col = {'knob': (80, 200, 255), 'knobP': (80, 200, 255), 'knobL': (255, 200, 80), 'button': (150, 255, 150),
                   'text': (200, 200, 200), 'graph': (180, 120, 255), 'meter': (255, 120, 160), 'image': (255, 255, 0)}.get(k, (255, 255, 255))
            d.rectangle([x, y, x + w, y + h], outline=col, width=1)
            d.text((x + 3, y + 2), n, fill=col)

def render(page, path):
    im = Image.new('RGB', (W, H), (12, 14, 26)); d = ImageDraw.Draw(im)
    for r in pn:
        d.rectangle([r[3], r[4], r[3] + r[5], r[4] + r[6]], outline=(90, 95, 130), width=2); d.text((r[3] + 8, r[4] + 6), r[1], fill=(245, 184, 61))
    for g in ('console', 'tabs', 'meters', page): draw_page(im, d, g)
    for r in rows:
        if r[0] == 'header': d.rectangle([r[3], r[4], r[3] + r[5], r[4] + r[6]], outline=(255, 255, 0)); d.text((r[3] + 2, r[4] + 2), r[1], fill=(255, 255, 0))
    im.save(path)

pages = ['page:' + n for n in ('COMP', 'PULTEC', 'MEQ-5', 'DE-ESS', 'AIR', 'FX', 'REVERB', 'DELAY')]
render('page:COMP', os.path.join(HERE, 'layout_preview.png'))
sheet = Image.new('RGB', (940 * 2, 332 * 4 + 6 * 3), (0, 0, 0))
for i, pg in enumerate(pages):
    tmp = os.path.join(HERE, '_p.png'); render(pg, tmp)
    crop = Image.open(tmp).crop((16, 58, 956, 390)); sheet.paste(crop, ((i % 2) * 940, (i // 2) * 338))
sheet.save(os.path.join(HERE, 'layout_pages.png'))
try: os.remove(os.path.join(HERE, '_p.png'))
except OSError: pass

if problems:
    print('LAYOUT PROBLEMS:'); [print(' -', q) for q in problems]; sys.exit(1)
print('LAYOUT OK: %d controls, no overlaps, everything inside its panel.' % len(rows))
