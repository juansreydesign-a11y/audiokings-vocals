// Prints every control box of the interface as text lines:  group|name|parent|x|y|w|h|kind
#include <cstdio>
#include "../Source/Layout.h"
using namespace akl;

static void P(const char* group, const char* name, const char* parent, const Box& b, const char* kind)
{
    std::printf("%s|%s|%s|%d|%d|%d|%d|%s\n", group, name, parent, b.x, b.y, b.w, b.h, kind);
}

int main()
{
    // panels
    P("panel", "eqPanel", "window", eqPanel, "panel");       P("panel", "meterPanel", "window", meterPanel, "panel");
    P("panel", "secInput", "window", secInput, "panel");     P("panel", "secComp", "window", secComp, "panel");
    P("panel", "secPultec", "window", secPultec, "panel");   P("panel", "secFx", "window", secFx, "panel");
    P("panel", "secReverb", "window", secReverb, "panel");   P("panel", "secDelay", "window", secDelay, "panel");
    P("panel", "secDeEss", "window", secDeEss, "panel");     P("panel", "secAir", "window", secAir, "panel");
    P("panel", "secOut", "window", secOut, "panel");

    // header
    P("header", "learn", "window", learnBtn, "button"); P("header", "apply", "window", applyBtn, "button");
    P("header", "logo", "window", headLogo, "image");

    // console
    static const char* kn[kNumConsoleKnobs] = { "sens","noise","compress","w1176","w670","pbass","pbassatt","pbassf",
        "ptreb","ptrebatt","ptrebf","fx","revtone","decay","revmix","delay","delaytone","delaymix","airlow","airhigh",
        "output","deess","deessf","deessr","deessq","mk1176","mk670" };
    static const char* par[kNumConsoleKnobs] = { "secInput","secInput","secComp","secComp","secComp","secPultec","secPultec","secPultec",
        "secPultec","secPultec","secPultec","secFx","secReverb","secReverb","secReverb","secDelay","secDelay","secDelay","secAir","secAir",
        "secOut","secDeEss","secDeEss","secDeEss","secDeEss","secComp","secComp" };
    for (int i = 0; i < kNumConsoleKnobs; ++i) P("console", kn[i], par[i], consoleKnob[i], i == 0 ? "knobL" : "knob");
    P("console", "ledMeter", "secInput", ledMeter, "meter");
    P("console", "autoBtn1176", "secComp", autoBtn1176, "button"); P("console", "autoBtn670", "secComp", autoBtn670, "button");
    P("console", "capRatio", "secComp", capRatio, "text");  P("console", "ratioBtns", "secComp", ratioBtns, "button");
    P("console", "capTc", "secComp", capTc, "text");        P("console", "tcBtns", "secComp", tcBtns, "button");
    P("console", "capPultecLow", "secPultec", capPultecLow, "text"); P("console", "capPultecHi", "secPultec", capPultecHi, "text");
    P("console", "fxBar", "secFx", fxBar, "meter");
    P("console", "capRevType", "secReverb", capRevType, "text"); P("console", "revBtns", "secReverb", revBtns, "button");
    P("console", "capDlyTime", "secDelay", capDlyTime, "text");  P("console", "dlyBtns", "secDelay", dlyBtns, "button");
    P("console", "deMode", "secDeEss", deModeBtns, "button");    P("console", "deListen", "secDeEss", deListenBtn, "button");
    P("console", "deBarCap", "secDeEss", deBarCap, "text");      P("console", "deBar", "secDeEss", deBar, "meter");
    P("console", "deBarValue", "secDeEss", deBarValue, "text");

    // tabs
    static const char* tn[kNumPages] = { "EQ","COMP","PULTEC","MEQ-5","DE-ESS","AIR","FX","REVERB","DELAY" };
    for (int i = 0; i < kNumPages; ++i) P("tabs", tn[i], "eqPanel", tab(i), "button");
    P("tabs", "LP", "eqPanel", lpBtn, "button");

    // pages (knob cells) -------------------------------------------------------------------
    auto cell = [&](const char* g, const char* n, int c, int r) { P(g, n, "eqPanel", gridCell(c, r), "knobP"); };
    // COMP
    cell("page:COMP","compress",0,0); cell("page:COMP","w1176",1,0); cell("page:COMP","attack",2,0); cell("page:COMP","release",3,0);
    cell("page:COMP","w670",0,1); cell("page:COMP","mk1176",1,1); cell("page:COMP","mk670",2,1);
    P("page:COMP","auto1176","eqPanel",compAuto1,"button"); P("page:COMP","auto670","eqPanel",compAuto2,"button");
    P("page:COMP","transfer","eqPanel",{compTransfer.x, compTransfer.y, compTransfer.w, compTransfer.h + 16},"graph");
    P("page:COMP","strip1","eqPanel",compStrip1,"graph"); P("page:COMP","strip2","eqPanel",compStrip2,"graph");
    P("page:COMP","cap1","eqPanel",compCap1,"text"); P("page:COMP","rev","eqPanel",compRev,"button");
    P("page:COMP","cap2","eqPanel",compCap2,"text"); P("page:COMP","link","eqPanel",compLink,"button"); P("page:COMP","ac","eqPanel",compAc,"button");
    P("page:COMP","cap3","eqPanel",compCap3,"text"); P("page:COMP","ratio","eqPanel",compRatio,"button");
    P("page:COMP","cap4","eqPanel",compCap4,"text"); P("page:COMP","tc","eqPanel",compTc,"button");
    // PULTEC
    P("page:PULTEC","graph","eqPanel",pageGraph,"graph");
    cell("page:PULTEC","pbass",0,0); cell("page:PULTEC","pbassatt",1,0); cell("page:PULTEC","pbassf",2,0); cell("page:PULTEC","ptube",3,0);
    cell("page:PULTEC","ptreb",0,1); cell("page:PULTEC","ptrebatt",1,1); cell("page:PULTEC","ptrebf",2,1); cell("page:PULTEC","ptrebbw",3,1);
    // MEQ-5
    P("page:MEQ-5","graph","eqPanel",pageGraph,"graph");
    cell("page:MEQ-5","meqlm",0,0); cell("page:MEQ-5","meqlmf",1,0); cell("page:MEQ-5","mequm",2,0); cell("page:MEQ-5","mequmf",3,0);
    cell("page:MEQ-5","meqhm",0,1); cell("page:MEQ-5","meqhmf",1,1); P("page:MEQ-5","on","eqPanel",meqOnBtn,"button");
    // DE-ESS
    P("page:DE-ESS","graph","eqPanel",pageGraph,"graph");
    cell("page:DE-ESS","deess",0,0); cell("page:DE-ESS","deessf",1,0); cell("page:DE-ESS","deessr",2,0); cell("page:DE-ESS","deessq",3,0);
    cell("page:DE-ESS","deessatk",0,1); cell("page:DE-ESS","deessrel",1,1); cell("page:DE-ESS","deessglo",2,1); cell("page:DE-ESS","deessguhi",3,1);
    P("page:DE-ESS","mode","eqPanel",deMode2,"button"); P("page:DE-ESS","listen","eqPanel",deListen2,"button");
    // AIR
    P("page:AIR","graph","eqPanel",pageGraph,"graph");
    cell("page:AIR","airlow",0,0); cell("page:AIR","airhigh",1,0); cell("page:AIR","airlf",2,0); cell("page:AIR","airhf",3,0); cell("page:AIR","airboost",0,1);
    // FX
    P("page:FX","graph","eqPanel",pageGraph,"graph");
    cell("page:FX","fx",0,0); cell("page:FX","fxsat",1,0); cell("page:FX","fxpc",2,0); cell("page:FX","fxch",3,0);
    cell("page:FX","fxdist",0,1); cell("page:FX","fxfl",1,1); cell("page:FX","fxcham",2,1);
    // REVERB
    P("page:REVERB","canvas","eqPanel",spaceCanvas,"graph"); P("page:REVERB","cap","eqPanel",spaceCap,"text"); P("page:REVERB","types","eqPanel",spaceBtns,"button");
    cell("page:REVERB","revtone",0,0); cell("page:REVERB","decay",1,0); cell("page:REVERB","revmix",2,0); cell("page:REVERB","revpre",3,0);
    cell("page:REVERB","revwidth",0,1); cell("page:REVERB","revsc",1,1); cell("page:REVERB","revschp",2,1);
    // DELAY
    P("page:DELAY","canvas","eqPanel",spaceCanvas,"graph"); P("page:DELAY","cap","eqPanel",spaceCap,"text"); P("page:DELAY","times","eqPanel",spaceBtns,"button");
    cell("page:DELAY","delay",0,0); cell("page:DELAY","delaytone",1,0); cell("page:DELAY","delaymix",2,0); cell("page:DELAY","dlywidth",3,0);
    cell("page:DELAY","dlyhp",0,1); cell("page:DELAY","dlysc",1,1); cell("page:DELAY","dlyscht",2,1);

    // meters
    P("meters","scopeIn","meterPanel",scopeInBtn,"button"); P("meters","scopeOut","meterPanel",scopeOutBtn,"button");
    P("meters","scope","meterPanel",scopeRect,"graph");
    return 0;
}
