// proba wersji 5.1: zachwianie, wzory obrazen z Gothica 1, podejscie w szyku
#include "sim.h"
#include <cstdio>
#include <cstdlib>
using namespace sim;
static World w;
static int zle = 0;
#define T(c,...) do{bool k_=(c);zle+=!k_;printf("%s ",k_?"ok ":"ZLE");printf(__VA_ARGS__);puts("");}while(0)
static void start(int a, int b, int tryb = 0, int m = 0) {
    w.tryb = tryb;
    w.MOCE = 0;
    int f[8] = {a, b};
    w.init(m, f, 0, 77);
    for (auto&u : w.U)
        if (u.own == NEU && !tryb) u.on = 0;
    for (auto&o : w.OZ)
        if (o.t >= World::OZ_CHATA)
            for (int z = -2; z <= 2; z++)
                for (int x = -2; x <= 2; x++) w.blk[int(o.p.z/CELL)+z][int(o.p.x/CELL)+x] = 0;
    for (auto&b : w.B)
        if (b.on && b.type == GNI) b.on = 0, w.mark(b.cx, b.cz, BD[GNI].size, 0);
    for (int i = 0; i<2; i++) {
        w.pl[i].human = 1;
        w.pl[i].ore = w.pl[i].wood = 50000;
        w.pl[i].capB = 250;
        w.recount(i);
    }
}

static void idz(float s) {
    for (float t = 0; t<s && !w.over; t += .05f) {
        w.tick(.05f);
        w.E.clear();
    }
}

static int bud(int o, int t) {
    V s = w.pl[o].start;
    int cx = int(s.x/CELL), cz = int(s.z/CELL);
    for (int r = 7; r<24; r++)
        for (int a = -r; a <= r; a++)
            for (int q = 0; q<4; q++) {
                int x = cx+(q<2 ? a : q == 2 ? r : -r), z = cz+(q<2 ? (q ? r : -r) : a);
                if (w.canPlace(o, t, x, z)) {
                    int k = w.addB(o, t, x, z);
                    w.recount(o);
                    return k;
                }
            }
    return -1;
}

static V srodek() {return w.freeNear({w.S*.4f, w.S*.4f}, w.pl[0].start);}

static int jedn(int o, int t, V p) {int i = w.addU(o, t, p); w.U[i].hp = w.U[i].maxhp = 1000000; return i;}
// a bije b przez sek sekund; zwraca: srednia i najwieksze obrazenia, ile zachwian, najdluzsze, najkrotsza przerwa
struct Wyn{float sr = 0; int mx = 0, mn = 1<<30, n = 0, ch = 0, blok = 0; float dl = 0, przer = 99;};
static Wyn bij(int fa, int a, int fb, int b, float sek, bool obrona) {
    start(fa, fb);
    V p = srodek();
    int i = jedn(0, a, p), j = jedn(b >= WILK && b<HERO0 && b != ELITA ? 1 : 1, b, {p.x+120, p.z});
    w.U[j].maxhp = UD[b].hp;
    w.order(i, ATTACK, p, w.uref(j));
    Wyn r;
    float t0 = -9, bl = 0, cw = 0;
    long long su = 0;
    for (float t = 0; t<sek; t += .05f) {
        int h = w.U[j].hp;
        if (!obrona) w.U[j].cd = 9, w.U[j].blok = .01f;
        w.tick(.05f);
        w.E.clear();
        int d = h-w.U[j].hp;
        if (d>0) su += d, r.n++, r.mx = std::max(r.mx, d), r.mn = std::min(r.mn, d);
        if (w.U[j].chw>cw+.01f) {
            r.ch++, r.dl = std::max(r.dl, w.U[j].chw);
            if (t0>0) r.przer = std::min(r.przer, t-t0);
            t0 = t;
        }
        cw = w.U[j].chw;
        if (w.U[j].blok>bl+.1f) r.blok++;
        bl = w.U[j].blok;
    }
    r.sr = r.n ? float(su)/r.n : 0;
    return r;
}
// oddzial idzie na wroga: jak bardzo zmienia sie uklad szeregow, zanim ktos dojdzie na zwarcie, i z jakiej odleglosci sie lamie
static void szyk(int typ, int ord, float&blad, float&odl, float&po) {
    start(0, 1);
    V p = srodek();
    int f = w.oddzial(0, typ, p), od = w.U[f].od, g = w.oddzial(1, GUARD, w.freeNear({p.x+1750, p.z+300}, p));
    for (auto&u : w.U) if (u.on && u.own == 1) u.hp = u.maxhp = 100000, u.trz = 1;
    std::vector<int>I;
    for (size_t i = 0; i<w.U.size(); i++) if (w.U[i].on && w.U[i].od == od) I.push_back((int)i), w.U[i].hp = w.U[i].maxhp = 100000;
    if (ord) w.rozkaz(I, AMOVE, w.U[g].p);
    std::vector<V>R;
    blad = odl = po = 0;
    bool zl = 0;
    int kr = 0;
    for (float t = 0; t<14; t += .05f) {
        w.tick(.05f);
        w.E.clear();
        float m = 1e9f;
        bool cel = 0;
        for (int i : I) if (w.U[i].tgt) cel = 1, m = std::min(m, w.edge(w.U[i].p, w.U[i].tgt));
        if (!cel) continue;
        if (R.empty()) for (int i : I) R.push_back({w.U[i].p.x-w.U[f].p.x, w.U[i].p.z-w.U[f].p.z});
        float b = 0;
        for (size_t k = 0; k<I.size(); k++) b = std::max(b, len(w.U[I[k]].p.x-w.U[f].p.x-R[k].x, w.U[I[k]].p.z-w.U[f].p.z-R[k].z));
        if (!zl) {
            if (m<World::ZWARC+20) zl = 1, odl = m;
            else blad = std::max(blad, b);
        } else if (++kr<80) po = std::max(po, b);
    }
}
int main() {
    printf("--- obrazenia (srednia, najmniejsze, najwieksze)\n");
    const char*N[] = {"kopacz", "piechota", "lucznik", "wilk", "straz", "magnat"};
    int A[] = {INF, GUARD, LORD, ARCH, BEAST}, B[] = {INF, GUARD, LORD};
    float M[5][3];
    for (int a = 0; a<5; a++)
        for (int b = 0; b<3; b++) {
            Wyn r = bij(0, A[a], 1, B[b], 150, 0);
            M[a][b] = r.sr;
            printf("%-9s w %-9s %5.1f %3d %3d  ciosow %d, zachwian %d\n", N[A[a]], N[B[b]], r.sr, r.mn, r.mx, r.n, r.ch);
        }
    T(M[0][1]<M[0][0] && M[0][2]<M[0][0], "slaby cios traci na ciezkim pancerzu (%.1f / %.1f / %.1f)", M[0][0], M[0][1], M[0][2]);
    float u0 = 1-M[0][2]/M[0][0], u1 = 1-M[2][2]/M[2][0];
    T(u0>u1, "mocny cios przebija pancerz latwiej: piechota traci %.0f%%, magnat %.0f%%", u0*100, u1*100);
    printf("--- zachwianie\n");
    Wyn c = bij(0, GUARD, 1, INF, 60, 0), o = bij(0, GUARD, 3, INF, 60, 0), d = bij(0, INF, 1, DEMON, 60, 0), z = bij(0, GUARD, 1, ZOMBI, 60, 0);
    T(c.ch>5 && fabsf(c.dl-.32f)<.06f, "czlowiek: %d zachwian, dlugosc %.2f s", c.ch, c.dl);
    T(o.ch>5 && fabsf(o.dl-.6f)<.06f, "ork: %d, %.2f s", o.ch, o.dl);
    T(z.dl>.9f, "zombie chwieje sie najdluzej: %.2f s", z.dl);
    T(c.przer>1.5f, "nie da sie trzymac wroga w ciaglym zachwianiu: przerwa %.2f s", c.przer);
    T(d.ch<c.ch, "demon chwieje sie rzadziej: %d", d.ch);
    printf("--- obrona\n");
    Wyn w1 = bij(0, BEAST, 1, GUARD, 120, 1), w2 = bij(0, INF, 1, GUARD, 120, 1);
    T(!w1.blok, "ugryzien nie da sie zablokowac bronia (%d)", w1.blok);
    T(w2.blok>0, "ciosy bronia mozna zablokowac (%d)", w2.blok);
    start(0, 1);
    V p = srodek();
    int i = jedn(0, TROLL, p), j = jedn(1, GUARD, {p.x+150, p.z});
    w.U[j].man = 2, w.U[j].manT = .4f, w.U[j].dir = 270;
    T(w.paruje(w.U[j], TROLL, 1), "odskok chroni nawet przed trollem");
    T(!w.paruje(w.U[j], TROLL, -1), "ale nie przed ciosem w plecy");
    printf("--- szyk\n");
    int TY[] = {INF, GUARD, ARCH};
    for (int t : TY)
        for (int r = 0; r<2; r++) {
            float b, od, po;
            szyk(t, r, b, od, po);
            if (t == ARCH) printf("    lucznicy %s: %.0f\n", r ? "atak" : "sami", b);
            else T(b<170 && od>0, "%s %s: przed zwarciem szyk rozchodzi sie o %.0f cm, lamie sie %.0f cm od wroga (potem %.0f)", N[t], r ? "atak w marszu" : "sami zauwazyli", b, od, po);
        }
    printf("bledow %d\n", zle);
    return zle;
}
