"""
Generates the installer artwork from Assets/logo.png (black ink + alpha):
  wizard_banner.bmp   (164x314 + 246x459 + 328x628)  left image of the Welcome / Finished pages
  wizard_small.bmp    (55x55 + 110x110)              top-right image of the inner pages
  icon.ico                                           installer / uninstaller icon
Run:  python installer/make_installer_assets.py      (needs Pillow)
"""
import math, os
from PIL import Image, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
LOGO = Image.open(os.path.join(HERE, '..', 'Assets', 'logo.png')).convert('RGBA')
ALPHA = LOGO.split()[3]

BG1, BG2 = (6, 8, 16), (28, 14, 54)           # near-black -> deep violet
CYAN, VIOLET, WHITE = (56, 225, 255), (155, 92, 255), (244, 246, 252)

def lerp(a, b, t): return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))

def tinted(size, colour, opacity=1.0):
    """Logo ink painted in `colour`, scaled to `size` x `size`."""
    a = ALPHA.resize((size, size), Image.LANCZOS).point(lambda v: int(v * opacity))
    img = Image.new('RGBA', (size, size), colour + (0,)); img.putalpha(a); return img

def background(w, h):
    img = Image.new('RGB', (w, h)); px = img.load()
    for y in range(h):
        for x in range(w):
            t = (x / w) * 0.35 + (y / h) * 0.65
            px[x, y] = lerp(BG1, BG2, t)
    glow = Image.new('RGB', (w, h), (0, 0, 0)); gd = ImageDraw.Draw(glow)
    gd.ellipse([w * 0.1, h * 0.12, w * 1.0, h * 0.62], fill=(70, 40, 150))
    gd.ellipse([-w * 0.4, h * 0.55, w * 0.7, h * 1.05], fill=(10, 90, 120))
    glow = glow.filter(ImageFilter.GaussianBlur(w * 0.22))
    return Image.blend(img, Image.composite(glow, img, glow.convert('L')), 0.55)

def banner(w, h):
    img = background(w, h); d = ImageDraw.Draw(img)
    s = int(w * 0.86)
    ink = tinted(s, WHITE)
    img.paste(ink, ((w - s) // 2, int(h * 0.20)), ink)                          # white emblem
    for i in range(14):                                                          # equaliser bars (static frame)
        bw = (w - 2 * int(w * 0.08)) / 14.0
        bh = int(h * (0.05 + 0.07 * abs(math.sin(i * 0.9 + 1))))
        x0 = int(w * 0.08 + i * bw); c = lerp(VIOLET, CYAN, i / 13.0)
        d.rectangle([x0, int(h * 0.90) - bh, x0 + int(bw) - 3, int(h * 0.90)], fill=c)
    d.rectangle([0, 0, 3, h], fill=CYAN)                                         # neon edge
    return img

def small(n):
    img = background(n, n); s = int(n * 0.84)
    ink = tinted(s, WHITE); img.paste(ink, ((n - s) // 2, (n - s) // 2), ink); return img

def save_bmp(img, name): img.convert('RGB').save(os.path.join(HERE, name), 'BMP')

for w, h, suffix in ((164, 314, ''), (246, 459, '@1.5x'), (328, 628, '@2x')):
    save_bmp(banner(w, h), 'wizard_banner%s.bmp' % suffix)
for n, suffix in ((55, ''), (110, '@2x')):
    save_bmp(small(n), 'wizard_small%s.bmp' % suffix)

# icon: gold-on-dark emblem, several sizes
icon = background(256, 256).convert('RGBA'); ink = tinted(236, (245, 184, 61)); icon.alpha_composite(ink, (10, 10))
icon.save(os.path.join(HERE, 'icon.ico'), sizes=[(16, 16), (24, 24), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)])
print('installer artwork generated')
