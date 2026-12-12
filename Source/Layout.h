#pragma once
// ============================================================================
// Audiokings Vocals - interface geometry (base size 1600 x 900).
// Pure C++ (no JUCE) so tools/check_layout.cpp can verify, automatically, that
// every control sits inside its panel and that nothing overlaps.
// The editor reads ALL positions from here.
// ============================================================================

namespace akl
{
struct Box
{
    int x, y, w, h;
    constexpr int r() const { return x + w; }
    constexpr int b() const { return y + h; }
};

constexpr int kW = 1600, kH = 900;

// ---------------------------------------------------------------- panels
constexpr Box eqPanel    {  16,  58, 940, 332 };
constexpr Box meterPanel { 964,  58, 620, 332 };

constexpr Box secInput   {  16, 400, 300, 234 };
constexpr Box secComp    { 326, 400, 430, 234 };
constexpr Box secPultec  { 766, 400, 548, 234 };
constexpr Box secFx      {1324, 400, 260, 234 };
constexpr Box secReverb  {  16, 646, 390, 228 };
constexpr Box secDelay   { 416, 646, 390, 228 };
constexpr Box secDeEss   { 816, 646, 356, 228 };
constexpr Box secAir     {1182, 646, 220, 228 };
constexpr Box secOut     {1412, 646, 172, 228 };

// ---------------------------------------------------------------- header
constexpr Box headLogo   {  16,   6,  46,  46 };
constexpr Box learnBtn   { 330,  14,  78,  30 };
constexpr Box applyBtn   { 412,  14, 112,  30 };

// ------------------------------------------------- console knobs (index = knobs[] order)
// 0 sens  1 noise  2 compress  3 w1176  4 w670  5 pbass  6 pbassatt  7 pbassf
// 8 ptreb 9 ptrebatt 10 ptrebf 11 fx 12 revtone 13 decay 14 revmix 15 delay 16 delaytone
// 17 delaymix 18 airlow 19 airhigh 20 output 21 deess 22 deessf 23 deessr 24 deessq
// 25 mk1176 26 mk670
constexpr int kNumConsoleKnobs = 27;
constexpr Box consoleKnob[kNumConsoleKnobs] = {
    /* 0  sens      */ {  22, 430, 140, 196 },
    /* 1  noise     */ { 232, 470,  76, 120 },
    /* 2  compress  */ { 334, 430,  96, 126 },
    /* 3  w1176     */ { 434, 430,  76, 126 },
    /* 4  w670      */ { 592, 430,  76, 126 },
    /* 5  pbass     */ { 780, 448,  82, 150 },
    /* 6  pbassatt  */ { 864, 448,  82, 150 },
    /* 7  pbassf    */ { 948, 448,  82, 150 },
    /* 8  ptreb     */ {1052, 448,  82, 150 },
    /* 9  ptrebatt  */ {1136, 448,  82, 150 },
    /* 10 ptrebf    */ {1220, 448,  82, 150 },
    /* 11 fx        */ {1374, 436, 160, 160 },
    /* 12 revtone   */ { 114, 680,  92, 150 },
    /* 13 decay     */ { 208, 680,  92, 150 },
    /* 14 revmix    */ { 304, 680,  84, 150 },
    /* 15 delay     */ { 514, 680,  92, 150 },
    /* 16 delaytone */ { 608, 680,  92, 150 },
    /* 17 delaymix  */ { 704, 680,  84, 150 },
    /* 18 airlow    */ {1190, 680, 100, 150 },
    /* 19 airhigh   */ {1294, 680, 100, 150 },
    /* 20 output    */ {1448, 680, 100, 150 },
    /* 21 deess     */ { 822, 680,  84, 126 },
    /* 22 deessf    */ { 908, 680,  84, 126 },
    /* 23 deessr    */ { 994, 680,  84, 126 },
    /* 24 deessq    */ {1080, 680,  84, 126 },
    /* 25 mk1176    */ { 512, 430,  76, 126 },
    /* 26 mk670     */ { 670, 430,  76, 126 },
};

// ---------------------------------------------------------------- console extras
constexpr Box ledMeter     { 170, 436,  54, 184 };          // input LEDs (title + bar + status)
constexpr Box autoBtn1176  { 434, 560, 154,  18 };
constexpr Box autoBtn670   { 592, 560, 154,  18 };
constexpr Box capRatio     { 334, 584,  70,  20 };
constexpr Box ratioBtns    { 406, 584, 340,  20 };
constexpr Box capTc        { 334, 608,  70,  20 };
constexpr Box tcBtns       { 406, 608, 340,  20 };

constexpr Box capPultecLow { 780, 430, 250,  14 };
constexpr Box capPultecHi  {1052, 430, 250,  14 };
constexpr int pultecDividerX = 1041;                          // vertical line between the two groups

constexpr Box fxBar        {1352, 608, 204,  14 };

constexpr Box capRevType   {  24, 678,  84,  12 };
constexpr Box revBtns      {  24, 694,  84, 116 };            // 4 vertical buttons
constexpr Box capDlyTime   { 424, 678,  84,  12 };
constexpr Box dlyBtns      { 424, 694,  84, 132 };            // 5 vertical buttons

constexpr Box deModeBtns   { 822, 812, 130,  22 };
constexpr Box deListenBtn  { 958, 812,  72,  22 };
constexpr Box deBarCap     { 822, 842,  90,  14 };
constexpr Box deBar        { 822, 858, 262,  12 };
constexpr Box deBarValue   {1090, 852,  74,  18 };

// ---------------------------------------------------------------- big panel (pages)
constexpr int kNumPages = 9;     // EQ COMP PULTEC MEQ-5 DE-ESS AIR FX REVERB DELAY
constexpr Box tab(int i)       { return { 30 + i * 70, 66, 66, 24 }; }
constexpr Box lpBtn            { 838, 66, 100, 24 };

constexpr Box pageGraph        {  30, 102, 530, 276 };
constexpr Box pageGrid         { 570, 102, 372, 276 };

constexpr int gridCellW = 93, gridCellH = 118, gridRowPitch = 122;
constexpr Box gridCell(int col, int row)
{
    return { pageGrid.x + col * gridCellW, pageGrid.y + row * gridRowPitch, gridCellW, gridCellH };
}

// COMP page, left column below the curves
constexpr Box compTransfer { 66, 108, 226, 150 };             // transfer curves (axis labels are drawn below)
constexpr Box compStrip1   { 314, 108, 236,  70 };
constexpr Box compStrip2   { 314, 184, 236,  70 };
constexpr Box compCap1     {  30, 274, 100,  20 };
constexpr Box compRev      { 134, 274, 200,  20 };
constexpr Box compCap2     {  30, 298, 100,  20 };
constexpr Box compLink     { 134, 298, 250,  20 };
constexpr Box compAc       { 392, 298, 110,  20 };
constexpr Box compCap3     {  30, 322, 100,  20 };
constexpr Box compRatio    { 134, 322, 300,  20 };
constexpr Box compCap4     {  30, 346, 100,  20 };
constexpr Box compTc       { 134, 346, 300,  20 };
constexpr Box compAuto1    { 572 + 3 * 93 - 2 + 2, 224 + 14, 89, 30 };      // inside grid cell (3,1)
constexpr Box compAuto2    { 572 + 3 * 93 - 2 + 2, 224 + 52, 89, 30 };

// buttons that sit under the grid (DE-ESS page)
constexpr Box pageBtnRow   { 570, 348, 372, 24 };
constexpr Box deMode2      { 570, 348, 150, 24 };
constexpr Box deListen2    { 726, 348,  90, 24 };

// MEQ-5 on/off lives in grid cell (2,1)
constexpr Box meqOnBtn     { 570 + 2 * 93 + 4, 224 + 40, 85, 30 };

// REVERB / DELAY pages: particle room on top, type / time buttons below
constexpr Box spaceCanvas  {  30, 102, 530, 204 };
constexpr Box spaceCap     {  30, 316,  62,  24 };
constexpr Box spaceBtns    {  96, 316, 464,  24 };

// ---------------------------------------------------------------- meters panel (right)
constexpr Box scopeInBtn   { 1252, 104, 44, 22 };
constexpr Box scopeOutBtn  { 1252, 130, 44, 22 };
constexpr Box scopeRect    { 1329, 100, 150, 150 };           // vectorscope circle
} // namespace akl
