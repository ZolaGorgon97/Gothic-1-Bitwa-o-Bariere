// proba: porazka dopiero po utracie wszystkich baz (twierdza albo flaga z wlasnym budynkiem)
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

static int hq(int o) {
    for (size_t i = 0; i<w.B.size(); i++)
        if (w.B[i].on && w.B[i].own == o && w.B[i].type == HQ) return (int)i;
    return -1;
}
static int flaga1(int o) {  // najblizsza zwykla flaga
    int k = -1;
    float bd = 1e9f;
    for (size_t i = 0; i<w.B.size(); i++)
        if (w.B[i].on && w.B[i].type == FLA && !w.B[i].var && w.B[i].own == NEU && dist(w.B[i].p, w.pl[o].start)<bd)
            bd = dist(w.B[i].p, w.pl[o].start), k = (int)i;
    return k;
}
static int obok(int o, int f, int t) {
    int cx = w.B[f].cx, cz = w.B[f].cz;
    for (int r = 5; r<20; r++)
        for (int x = -r; x <= r; x++)
            for (int z = -r; z <= r; z++)
                if ((abs(x) == r || abs(z) == r) && w.canPlace(o, t, cx+x, cz+z)) return w.addB(o, t, cx+x, cz+z);
    return -1;
}
static void bij(int i) {w.hurt(w.bref(i), 999999, 0, 0);}
int main() {
    start(0, 1);
    bij(hq(1));
    T(w.over && w.winner == 0 && !w.pl[1].alive, "jedyna twierdza pada: koniec");

    start(0, 1);
    int f = flaga1(1);
    w.przejmij(w.B[f], 1);
    T(w.bazy(1) == 1, "sama flaga bez budynku nie jest baza");
    bij(hq(1));
    T(w.over, "zostala tylko pusta flaga: koniec");

    start(0, 1);
    f = flaga1(1);
    w.przejmij(w.B[f], 1);
    int k = obok(1, f, KOS);
    T(k >= 0 && w.bazy(1) == 2, "twierdza i flaga z koszarami: baz %d", w.bazy(1));
    int zoln = w.addU(1, GUARD, w.B[f].p);
    w.E.clear();
    bij(hq(1));
    bool ev = 0;
    for (auto&e : w.E) ev |= e.k == EV_BEZTW && e.a == 1 && e.b == 1;
    T(!w.over && w.pl[1].alive && w.pl[1].bezTw && ev, "twierdza pada, druga baza trzyma mecz");
    T(w.U[zoln].on && w.B[k].on, "wojsko i koszary zostaja");
    idz(5);
    T(!w.over, "mecz trwa dalej");
    bij(k);
    idz(.2f);
    T(w.over && w.winner == 0, "ostatni budynek przy fladze pada: koniec");

    start(0, 1);
    f = flaga1(1);
    w.przejmij(w.B[f], 1);
    k = obok(1, f, KOS);
    bij(hq(1));
    w.przejmij(w.B[f], 0);
    idz(.2f);
    T(w.over && w.winner == 0, "flaga ostatniej bazy przejeta: koniec");

    start(0, 1);
    f = flaga1(1);
    w.przejmij(w.B[f], 1);
    k = obok(1, f, KOS);
    bij(hq(1));
    T(w.ulepsz(1, f), "odbudowa twierdzy z flagi");
    bij(k);
    idz(1);
    T(!w.over, "flaga w trakcie odbudowy trzyma mecz");
    idz(BD[HQ].time+3);
    T(!w.over && hq(1) >= 0 && !w.pl[1].bezTw, "twierdza odbudowana");
    bij(hq(1));
    T(w.over, "i znowu ostatnia");

    start(0, 1);  // komputer sam sie odbudowuje
    w.pl[1].human = 0;
    f = flaga1(1);
    w.przejmij(w.B[f], 1);
    obok(1, f, KOP), obok(1, f, KOS);
    w.pl[1].ore = 300, w.pl[1].wood = 700;
    for (int i = 0; i<4; i++) w.addU(1, WORK, w.B[f].p);
    bij(hq(1));
    float t = 0;
    while (t<900 && hq(1)<0 && !w.over) idz(5), t += 5;
    T(hq(1) >= 0, "komputer odbudowal twierdze po %.0f s (ruda %d, drewno %d)", t, w.pl[1].ore, w.pl[1].wood);
    printf("bledow %d\n", zle);
    return zle;
}
