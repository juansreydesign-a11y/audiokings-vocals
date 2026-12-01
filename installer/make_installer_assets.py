"""
Generates wizard_banner.bmp, wizard_small.bmp and icon.ico for the
Audiokings Vocals Inno Setup installer.
Run from the repository root or the installer/ folder – the script writes
the files next to itself regardless of the current directory.
"""
import math, os, struct

HERE = os.path.dirname(os.path.abspath(__file__))

# ── colour palette ────────────────────────────────────────────────
BG1   = (7,  9,  18)      # near-black
BG2   = (20, 10, 42)      # deep violet
ACC_A = (56, 225, 255)    # cyan
ACC_B = (155, 92, 255)    # violet
GOLD  = (245, 184, 61)

def lerp(a, b, t):
    return tuple(int(a[i] + (b[i]-a[i])*t) for i in range(3))

def blend(c1, c2, a):
    return tuple(int(c1[i]*(1-a)+c2[i]*a) for i in range(3))

def clamp(c):
    return tuple(max(0,min(255,v)) for v in c)

# ── BMP writer (24-bit, top-to-bottom pixels) ─────────────────────
def write_bmp(path, w, h, pixels):
    row_size = (w*3 + 3) & ~3
    pixel_data = b''
    for row in reversed(pixels):
        rb = b''.join(bytes([b,g,r]) for r,g,b in row)
        rb += b'\x00'*(row_size - w*3)
        pixel_data += rb
    fs = 54 + len(pixel_data)
    hdr  = b'BM' + struct.pack('<I',fs) + struct.pack('<HH',0,0) + struct.pack('<I',54)
    hdr += struct.pack('<IIIHHIIIIII', 40, w, h, 1, 24, 0, len(pixel_data), 2835, 2835, 0, 0)
    with open(path,'wb') as f:
        f.write(hdr + pixel_data)

# ── wizard_banner.bmp  497 × 314 ─────────────────────────────────
def make_banner():
    W, H = 497, 314
    pix = []
    for y in range(H):
        row = []
        for x in range(W):
            t = x/W*0.4 + y/H*0.6
            px = lerp(BG1, BG2, t)
            if y % 4 == 0:
                px = blend(px, (255,255,255), 0.03)
            # violet orb top-right
            dx,dy = x-W*0.72, y-H*0.25
            orb = max(0.0, 1-(dx*dx+dy*dy)**0.5/(W*0.42))**2
            px = blend(px, ACC_B, orb*0.35)
            # cyan orb bottom-left
            dx2,dy2 = x-W*0.18, y-H*0.78
            orb2 = max(0.0, 1-(dx2*dx2+dy2*dy2)**0.5/(W*0.38))**2
            px = blend(px, ACC_A, orb2*0.25)
            # neon left stripe
            if 18 <= x <= 22:
                px = blend(px, ACC_A, abs(math.sin(y/H*math.pi))*0.9)
            # top divider
            if 2 <= y <= 5:
                px = blend(px, ACC_A, 0.6)
            # bottom gold stripe
            if H-6 <= y <= H-2:
                px = blend(px, GOLD, 0.55)
            # AK logo hint (two vertical bars)
            cx, cy = W//2-60, H//2+10
            if abs(x-cx)<5 and abs(y-cy)<32:
                px = blend(px, ACC_B, 0.8)
            if abs(x-(cx+24))<5 and abs(y-cy)<32:
                px = blend(px, ACC_B, 0.8)
            if abs(x-(cx+36))<5 and abs(y-cy)<32:
                px = blend(px, ACC_A, 0.75)
            row.append(clamp(px))
        pix.append(row)
    write_bmp(os.path.join(HERE,'wizard_banner.bmp'), W, H, pix)
    print('wizard_banner.bmp OK')

# ── wizard_small.bmp  55 × 55 ────────────────────────────────────
def make_small():
    W,H = 55,55
    pix = []
    for y in range(H):
        row = []
        for x in range(W):
            cx,cy = W/2, H/2
            dx,dy = x-cx, y-cy
            r  = (dx*dx+dy*dy)**0.5
            t  = x/W*0.3 + y/H*0.7
            px = lerp(BG1, BG2, t)
            inner = max(0.0, 1-r/(W*0.42))**1.8
            px = blend(px, ACC_B, inner*0.5)
            angle = math.atan2(dy, dx)
            crown_r = W*0.28*(0.7+0.3*abs(math.cos(angle*2.5)))
            ring = abs(r-crown_r)
            if ring < 2.2:
                px = blend(px, GOLD, max(0.0,1-ring/2.2)*0.95)
            row.append(clamp(px))
        pix.append(row)
    write_bmp(os.path.join(HERE,'wizard_small.bmp'), W, H, pix)
    print('wizard_small.bmp OK')

# ── icon.ico  32 × 32 ────────────────────────────────────────────
def make_icon():
    W,H = 32,32
    pix = []
    for y in range(H):
        row = []
        for x in range(W):
            cx,cy = W/2, H/2
            dx,dy = x-cx, y-cy
            r  = (dx*dx+dy*dy)**0.5
            t  = x/W*0.4 + y/H*0.6
            px = lerp(BG1, BG2, t)
            inner = max(0.0,1-r/(W*0.44))**2
            px = blend(px, ACC_B, inner*0.5)
            angle = math.atan2(dy, dx)
            crown_r = W*0.29*(0.7+0.3*abs(math.cos(angle*2.5)))
            ring = abs(r-crown_r)
            if ring < 1.8:
                px = blend(px, GOLD, max(0.0,1-ring/1.8)*0.9)
            row.append(clamp(px))
        pix.append(row)

    row_sz = (W*3+3) & ~3
    bmp_px = b''
    for row in reversed(pix):
        rb = b''.join(bytes([b,g,r]) for r,g,b in row)
        rb += b'\x00'*(row_sz-W*3)
        bmp_px += rb
    and_sz  = (((W+31)//32)*4)*H
    and_msk = b'\x00'*and_sz
    img_sz  = 40+len(bmp_px)+and_sz
    de  = struct.pack('<BBBB',W,H,0,0)+struct.pack('<HH',1,24)+struct.pack('<II',img_sz,22)
    ico = struct.pack('<HHH',0,1,1)
    bi  = struct.pack('<IIIHHIIIIII',40,W,H*2,1,24,0,len(bmp_px)+and_sz,0,0,0,0)
    with open(os.path.join(HERE,'icon.ico'),'wb') as f:
        f.write(ico+de+bi+bmp_px+and_msk)
    print('icon.ico OK')

if __name__ == '__main__':
    make_banner()
    make_small()
    make_icon()
    print('All installer assets generated.')
