// ==========================================================================
// Karta z obrazkiem
// Mapa albo frakcja do wyboru w menu.
// ==========================================================================
// karta z obrazkiem i podpisem (mapa, frakcja)
static bool karta(float x, float y, float w, float h, int ic, const char*t, bool on, int ban = -1) {
    bool o = over(x, y, w, h);
    rect(x+2*K, y+2*K, w-4*K, h-4*K, on ? 0xFF34140C : o ? 0xFF241C14 : 0xE00A0807);
    nine(tSlot, x, y, w, h, .3f, 30*K, on ? 0xFFFFFFFF : 0xFFB0ACA4);
    float z = std::min(w-12*K, h-32*K);
    icon(ic, x+(w-z)/2, y+6*K, z, on || o ? 0xFFFFFFFF : 0xFFC4C0B8);
    if (ban >= 0) icon(ban, x+w-63*K, y+3*K, 72*K);  // flaga frakcji
    if (on) frame(x+2*K, y+2*K, w-4*K, h-4*K, 0xFFC08838, 2*K);
    float s = 20*K;
    while (tw(t, s)>w-16*K && s>11*K) s *= .96f;
    text(x+w/2, y+h-28*K+(20*K-s)*.5f, t, s, on ? 0xFFFFE8A8 : o ? 0xFFFFF4D8 : 0xFFC8B48C, 1);
    return click(x, y, w, h);
}
