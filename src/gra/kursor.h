#pragma once
// Kursor malowany jak godla frakcji (atlas RTS_KUR z kursory.py), osobny komplet dla kazdego obozu; pole zalezy od tego, co zrobi klikniecie
enum Kurs {KU_ZWYKLY, KU_SWOJ, KU_WROG, KU_ATAK, KU_MARSZ, KU_BUDUJ, KU_NIE, KU_DREWNO, KU_RUDA, KU_CZAR, KU_CZARNIE, KU_CEL,
    KU_ZBIORKA, KU_PATROL, KU_ZAJMIJ, KU_SYGNAL};

static int kursPole() {
    bool panel = mx >= VW-PW() || (!powt && nadMoc()) || nadOdt() || nadZad() || nadPowt() || nadSam() || nadOsa() || nadPw();
    if (mode != 1 || (panel && !drag && !fDrag)) return KU_ZWYKLY;
    if (placing) {
        int s = BD[plB].size;
        V g = ground(mx, my);
        if (!W.canPlace(me, plB, int(floorf(g.x/CELL))-s/2, int(floorf(g.z/CELL))-s/2)) return KU_NIE;
        return plB == LES ? KU_DREWNO : plB == KOP ? KU_RUDA : KU_BUDUJ;
    }
    if (keyD[VK_MENU] && S.mecz) return KU_SYGNAL;
    if (zdS >= 0) return KU_CZAR;
    if (mocS >= 0) {
        V g = ground(mx, my);
        return widac(g) || (mocS == PW_SUPER && odkryte(g)) ? KU_CZAR : KU_CZARNIE;
    }
    if (amoveMode) return amoveMode == 2 ? KU_PATROL : KU_MARSZ;
    if (drag) return KU_ZWYKLY;
    static DWORD puszczony = 0;  // po rozkazie przez chwile widac cel marszu
    if (rb) puszczony = GetTickCount();
    bool wojsko = 0, budynek = 0;
    for (int r : sel) {
        if (auto*u = W.gu(r)) wojsko |= u->own == me;
        else if (auto*b = W.gb(r)) budynek |= b->own == me && (b->type == HQ || b->type == KOS || b->type == MAG || b->type == SUP);
    }
    int t = pick(mx, my), o = -1;
    V p;
    float R;
    W.tinfo(t, p, o, R);
    if (t && o >= 0) {
        Bld*b = W.gb(t);
        if (b && flaga(b->type)) {
            if (o != me && wojsko) return KU_ZAJMIJ;
        } else if (W.wr(o, me)) return wojsko ? KU_ATAK : KU_WROG;
        if (!wojsko && !budynek && o == me) return KU_SWOJ;
    }
    if (wojsko && GetTickCount()-puszczony<350) return KU_CEL;
    return budynek && !wojsko && !t ? KU_ZBIORKA : KU_ZWYKLY;
}

// proba: mysz nad celem, kolejne stany kursora trafiaja do dziennika
static void kursorProba() {
    static int krok = -1;
    int k = int(W.time/1.5f)%8;
    if (mode != 1) return;
    std::vector<int>wo;
    int wr = 0, moj = 0;
    for (size_t i = 0; i<W.B.size(); i++) {
        Bld&b = W.B[i];
        if (!b.on || (b.type != BRA && b.type != HQ)) continue;
        float a, c;
        if (!proj(OX()+b.p.x, 90, b.p.z, a, c) || a<50 || c<50 || a>VW-PW()-50 || c>VH-50) continue;
        if (W.wr(b.own, me)) wr = W.bref((int)i);
        else moj = W.bref((int)i);
    }
    for (size_t i = 0; i<W.U.size(); i++)
        if (W.U[i].on && W.U[i].own == me && !W.U[i].dom && W.U[i].type != WORK) wo.push_back(W.uref((int)i));
    sel = k == 1 || k == 7 ? std::vector<int>() : wo;
    amoveMode = k == 2 ? 1 : k == 3 ? 2 : 0;
    placing = k == 4;
    plB = DOM;
    mocS = k == 5 ? 0 : -1;
    int c = k == 7 && moj ? moj : wr ? wr : moj;
    if (auto*b = W.gb(c)) {
        float x, y;
        if (proj(OX()+b->p.x, 90, b->p.z, x, y)) mx = (int)x, my = (int)y;
    }
    if (k == 6) mx = VW/2, my = VH-120;
    if (k != krok) krok = k, lg("kursor krok %d pole %d wrog %d moj %d wojsko %zu mysz %d,%d", k, kursPole(), wr, moj, wo.size(), mx, my);
}

static void kursorRys() {
    static const bool PR = TST && getenv("KUR");
    if (PR) kursorProba();
    static int pole = 0, px = -1, py = -1;
    static DWORD kiedy = 0;
    DWORD n = GetTickCount();
    if (n-kiedy >= 60 || abs(mx-px)+abs(my-py)>3) pole = kursPole(), kiedy = n, px = mx, py = my;
    if (texKu == texF || !texKu) {
        icon(63, (float)mx, (float)my, 44*K, amoveMode ? 0xFFFF6050 : 0xFFFFFFFF);
        return;
    }
    bool sr = pole == KU_CEL || pole == KU_ATAK || pole == KU_MARSZ;  // te znaki celuja srodkiem, dlon czubkiem palca
    float s = (sr ? 68 : 88)*K, d = sr ? s/2 : 4*K, e = .5f/1024;
    int f = mode == 1 || mode == 2 ? W.pl[me].fac : facSel;
    if (f<0 || f>3) f = 0;
    float u = f%2*.5f+pole%4*.125f, v = f/2*.5f+pole/4*.125f;
    tile(texKu, mx-d, my-d, s, s, u+e, v+e, u+.125f-e, v+.125f-e, 0xFFFFFFFF);
}
