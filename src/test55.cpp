// test55: wieksze worki kopaczy (ulepszenie kopalni)
#include "sim.h"
#include <cstdio>
using namespace sim;
static World w;
static int zle = 0;
#define T(c, ...) do {bool q_ = (c); printf(q_ ? "ok  " : "ZLE "), printf(__VA_ARGS__), puts(""), zle += !q_;} while (0)
static int kopalnia() {  // wlasna kopalnia przy zlozu blisko twierdzy
    V c = w.pl[0].start;
    int s = BD[KOP].size, naj = -1;
    float nd = 1e9f;
    for (int z = s; z<w.G-s; z++)
        for (int x = s; x<w.G-s; x++) {
            V p{(x+s*.5f)*CELL, (z+s*.5f)*CELL};
            float d = dist(p, c);
            if (d>5000 || d>nd || w.zoneOre(p)<0) continue;
            bool ok = 1;
            for (int a = -1; a <= s; a++) for (int b = -1; b <= s; b++) ok = ok && w.in(x+a, z+b) && !w.blk[z+b][x+a];
            if (ok) nd = d, naj = z*w.G+x;
        }
    int k = naj<0 ? -1 : w.addB(0, KOP, naj%w.G, naj/w.G);
    if (k >= 0) w.B[k].hp = w.B[k].maxhp;
    return k;
}
static int zarob(int f, int lvl) {  // ruda w 6 minut; lvl -1: bez kopalni, sami kopacze twierdzy
    int fr[8] = {f, (f+1)%4};
    w.init(0, fr, 0, 7);
    w.pl[0].human = w.pl[1].human = 1;
    int k = lvl<0 ? -1 : kopalnia();
    if (k >= 0) w.B[k].lvl = lvl;
    int a = w.pl[0].ore;
    for (int q = 0; q<30*360; q++) w.tick(1/30.f), w.E.clear();
    return w.pl[0].ore-a;
}
static int kopal(int f, int dod, int lvl = 0) {
    int fr[8] = {f, (f+1)%4};
    w.init(0, fr, 0, 7);
    w.pl[0].human = w.pl[1].human = 1;
    int k = kopalnia();
    w.B[k].dod = dod, w.B[k].lvl = lvl;
    int a = w.pl[0].ore;
    for (int q = 0; q<30*360; q++) w.tick(1/30.f), w.E.clear();
    return w.pl[0].ore-a;
}
int main() {
    const int cn = CECHN, co = CECHO;
    const float cb = CECHB;
    CECHN = CECHO = 0, CECHB = 1;
    for (int f = 0; f<4; f++) {
        int h = zarob(f, -1), a = zarob(f, 0)-h, b = zarob(f, 1)-h, c = zarob(f, 2)-h;
        float x = b/float(std::max(1, a))*100-100, y = c/float(std::max(1, a))*100-100;
        T(a>0 && fabsf(x-WORP[f])<4 && fabsf(y-2*WORP[f])<6, "frakcja %d: ruda %d, %d, %d (+%.0f%%, +%.0f%%)", f, a, b, c, x, y);
    }
    for (int f = 0; f<4; f++) {
        int h = zarob(f, -1), a = kopal(f, 0)-h, b = kopal(f, 2)-h, c = kopal(f, 4)-h;
        T(b>a*1.3f && c>a*1.02f, "frakcja %d: kopalnia %d, z 2 kopaczami %d (+%d%%), z kilofami %d (+%d%%)", f, a, b, b*100/a-100, c, c*100/a-100);
    }
    int bz[4];
    for (int f = 0; f<4; f++) bz[f] = kopal(f, 0)-zarob(f, -1);
    CECHN = cn, CECHO = co, CECHB = cb;
    for (int f = 0; f<4; f++) {
        int a = kopal(f, 0)-zarob(f, -1);
        T(f ? a>bz[f] : a == bz[f], "cecha frakcji %d: ruda z kopalni %d zamiast %d (%+d%%)", f, a, bz[f], a*100/bz[f]-100);
    }
    {   // straznicy Starego Obozu strzelaja do wroga przy kopalni, inne frakcje nie
        for (int f = 0; f<4; f++) {
            int fr[8] = {f, (f+1)%4};
            w.init(0, fr, 0, 7);
            w.pl[0].human = w.pl[1].human = 1;
            int k = kopalnia();
            for (auto&u : w.U) if (u.own == 1) u.on = 0;
            V q = w.freeNear({w.B[k].p.x+900, w.B[k].p.z+900}, w.B[k].p);
            int u = w.addU(1, GOLEM, q);
            w.U[u].maxhp = w.U[u].hp = 5000;
            int strz = 0;
            for (int t = 0; t<30*10; t++) {w.tick(1/30.f); for (auto&p : w.P) strz += p.src == w.bref(k); w.E.clear();}
            T((strz>0) == (f == 0), "frakcja %d: pociski z kopalni %d", f, strz);
        }
    }
    int fr[8] = {0, 1};
    w.init(0, fr, 0, 7);
    w.pl[0].human = w.pl[1].human = 1;
    int k = kopalnia();
    T(k >= 0, "kopalnia stoi");
    if (k<0) return 1;
    w.pl[0].ore = 100, w.pl[0].wood = 900;
    T(!w.ulepsz(0, k), "bez rudy sie nie da");
    w.pl[0].ore = 900;
    T(!w.ulepsz(1, k), "cudzej kopalni nie ulepsze");
    T(w.ulepsz(0, k) && w.pl[0].ore == 900-WORKI_R[0] && w.pl[0].wood == 900-WORKI_D[0], "poziom 1 kosztuje %d i %d", WORKI_R[0], WORKI_D[0]);
    T(!w.ulepsz(0, k), "drugi raz w trakcie sie nie da");
    for (int q = 0; q<30*22; q++) w.tick(1/30.f), w.E.clear();
    T(w.B[k].lvl == 1, "poziom %d po 22 s", w.B[k].lvl);
    w.pl[0].ore = w.pl[0].wood = 900;
    T(w.ulepsz(0, k) && w.pl[0].ore == 900-WORKI_R[1], "poziom 2");
    for (int q = 0; q<30*22; q++) w.tick(1/30.f), w.E.clear();
    w.pl[0].ore = w.pl[0].wood = 900;
    T(w.B[k].lvl == 2 && !w.ulepsz(0, k), "wiecej niz 2 sie nie da");
    w.pl[0].ore = w.pl[0].wood = 900;
    T(w.ulepszDod(0, k, 2) && w.pl[0].ore == 900-DKI_R && !w.ulepszDod(0, k, 1), "kilofy; dwa naraz sie nie da");
    for (int q = 0; q<30*22; q++) w.tick(1/30.f), w.E.clear();
    T(w.B[k].dod == 4 && w.B[k].lvl == 2 && !w.ulepszDod(0, k, 2) && !w.ulepszDod(0, k, 3), "kilofy gotowe raz");
    {   // chata lesniczego: skrzynie i szkolka
        int l = -1;
        V c = w.pl[0].start;
        for (int z = 1; z<w.G-6 && l<0; z++) for (int x = 1; x<w.G-6 && l<0; x++)
            if (dist({float(x)*CELL, float(z)*CELL}, c)<4000 && w.canPlace(0, LES, x, z)) l = w.addB(0, LES, x, z);
        T(l >= 0, "chata lesniczego stoi");
        w.B[l].hp = w.B[l].maxhp;
        w.pl[0].ore = w.pl[0].wood = 900;
        T(!w.ulepszDod(0, l, 2) && w.ulepszDod(0, l, 1), "szkolka");
        for (int q = 0; q<30*22; q++) w.tick(1/30.f), w.E.clear();
        w.pl[0].ore = w.pl[0].wood = 900;
        T(w.B[l].dod == 2 && w.ulepsz(0, l), "skrzynie na drewno");
        T(w.szkolka(w.B[l].p) && !w.szkolka({w.B[l].p.x+9000, w.B[l].p.z}), "szkolka dziala tylko w strefie chaty");
    }
    // komputer sam ulepsza
    w.init(0, fr, -1, 11);
    for (int q = 0; q<30*600 && !w.over; q++) w.tick(1/30.f), w.E.clear();
    int u[2] = {}, dd = 0;
    for (auto&b : w.B) dd += b.on && b.dod;
    for (auto&b : w.B) if (b.on && b.type == KOP && b.own >= 0 && b.own<2) u[b.own] += b.lvl;
    T(u[0]+u[1]>0 && dd>0, "komputer w 10 minut: poziomy %d i %d, budynki z dodatkami %d", u[0], u[1], dd);
    printf("bledow %d\n", zle);
    return zle;
}
