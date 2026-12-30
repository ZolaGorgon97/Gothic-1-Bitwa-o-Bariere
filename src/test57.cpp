// bohater wraca z poziomem, wspolne ulepszenia, straz budynkow, orkowie bez murow, wytrwalosc
#include "sim.h"
#include <cstdio>
using namespace sim;
static World w;
static int zle = 0;
#define T(c,...) do{bool k_=(c);zle+=!k_;printf("%s ",k_?"ok ":"ZLE");printf(__VA_ARGS__);puts("");}while(0)
static void start(int a, int b) {
    int f[8] = {a, b};
    w.tryb = 0, w.MOCE = 0;
    w.init(1, f, 0, 5);
    for (auto&g : w.B) if (g.on && g.type == GNI) g.on = 0, w.mark(g.cx, g.cz, BD[GNI].size, 0);
    for (int i = 0; i<2; i++) w.pl[i].human = 1, w.pl[i].ore = w.pl[i].wood = 50000, w.pl[i].capB = 250, w.recount(i);
}
static void idz(float s) {for (float t = 0; t<s && !w.over; t += .05f) w.tick(.05f), w.E.clear();}
static int staw(int o, int t) {
    V c = w.pl[o].start;
    for (int z = 1; z<w.G-10; z++) for (int x = 1; x<w.G-10; x++)
        if (dist({x*200.f, z*200.f}, c)<4300 && w.canPlace(o, t, x, z)) {int i = w.addB(o, t, x, z); w.B[i].hp = w.B[i].maxhp; w.B[i].age = 99; return i;}
    return -1;
}
static int straz(int b, int t) {int n = 0; for (auto&u : w.U) n += u.on && u.dom == w.bref(b) && u.type == t; return n;}
int main() {
    setvbuf(stdout, 0, _IONBF, 0);
    start(1, 0);
    int h = w.addU(0, HERO0, w.pl[0].start), z = w.addU(1, GUARD, {w.pl[0].start.x+900, w.pl[0].start.z});
    for (int i = 0; i<40; i++) w.dosw(w.uref(h), 400);
    int poz = w.U[h].poz, xp = w.U[h].xp, mh = w.U[h].maxhp;
    w.hurt(w.uref(h), 9999999, 1, w.uref(z));
    T(!w.U[h].on && poz>2, "bohater z poziomem %d zginal", poz+1);
    int h2 = w.addU(0, HERO0, w.pl[0].start);
    T(w.U[h2].poz == poz && w.U[h2].xp == xp && w.U[h2].maxhp == mh, "wraca z poziomem %d, zdrowie %d z %d", w.U[h2].poz+1, w.U[h2].maxhp, mh);
    int g = w.addU(1, GOMEZ, w.pl[1].start);
    T(!w.U[g].poz, "wrog nie dostaje cudzego poziomu");
    // wspolne ulepszenia
    int d1 = staw(0, DOM), d2 = staw(0, DOM), k1 = staw(0, KOP), k2 = staw(0, KOP);
    int hp = w.B[d2].maxhp, cap = w.pl[0].cap;
    T(d1>=0 && d2>=0 && k1>=0 && k2>=0, "budynki stoja");
    if (zle) return 1;
    w.recount(0), cap = w.pl[0].cap;
    T(w.ulepsz(0, d1) && !w.ulepsz(0, d2) && w.chata(0)<0, "chaty: jedno ulepszenie naraz");
    T(w.ulepsz(0, k1) && !w.ulepsz(0, k2) && w.ulepszDod(0, k2, 2), "kopalnie: to samo nie, inne tak");
    w.hurt(w.bref(d1), 9999999, 0, 0);
    idz(40);
    int d3 = staw(0, DOM), k3 = staw(0, KOP);
    T(w.B[d2].lvl == 1 && w.B[d2].maxhp == 2*hp && w.B[d3].lvl == 1 && w.B[d3].maxhp == 2*hp, "chaty: wszystkie i nowa, choc ulepszana padla");
    T(w.B[k1].lvl == 1 && w.B[k2].lvl == 1 && w.B[k3].lvl == 1 && w.B[k1].dod == 4 && w.B[k3].dod == 4, "kopalnie: worki i kilofy wszedzie");
    T(w.pl[0].cap>cap, "limit rosnie z %d do %d", cap, w.pl[0].cap);
    T(!w.pl[1].lvlG[DOM], "wrog bez zmian");
    // straz
    int ko = staw(0, KOS), ma = staw(0, MAG), pop = w.pl[0].pop;
    idz(20);
    T(straz(ko, GUARD) == STRK && straz(ma, GUARD) == STRM, "straz koszar %d, wiezy %d", straz(ko, GUARD), straz(ma, GUARD));
    w.recount(0), pop = w.pl[0].pop;
    std::vector<int>zd;
    for (size_t i = 0; i<w.U.size(); i++) if (w.U[i].on && w.U[i].dom) w.U[i].on = 0, zd.push_back((int)i);
    w.recount(0);
    T(w.pl[0].pop == pop && zd.size()>6, "straz nie zajmuje miejsca w populacji (%d, %d)", pop, w.pl[0].pop);
    for (int i : zd) w.U[i].on = 1;
    idz(60);
    float da = 0;
    for (auto&u : w.U) if (u.on && u.dom == w.bref(ko)) da = std::max(da, dist(u.p, w.B[ko].p));
    T(da<1900, "straz zostaje przy koszarach (najdalej %.0f)", da);
    // orkowie
    start(3, 0);
    int hq = -1;
    for (size_t i = 0; i<w.B.size(); i++) if (w.B[i].on && w.B[i].own == 0 && w.B[i].type == HQ) hq = (int)i;
    T(!w.stawMury(0, hq), "orkowie nie stawiaja murow");
    idz(25);
    T(straz(hq, GUARD) == STRO, "twierdzy orkow broni %d wojownikow", straz(hq, GUARD));
    T(!w.badaj(1, UP_WYTRW) && w.badaj(0, UP_WYTRW), "wytrwalosc tylko dla orkow, w twierdzy");
    idz(UPS[UP_WYTRW].time+1);
    T(w.upMa(0, UP_WYTRW), "wytrwalosc gotowa");
    float ob[2] = {}, wr[2] = {};
    int u = w.addU(0, GUARD, w.pl[0].start);
    for (int k = 0; k<2; k++) w.pl[0].upM[UP_WYTRW] = k, ob[k] = w.poPancerzu(60, ARCH, w.U[u]), wr[k] = w.poPancerzu(60, INF, w.U[u]);
    T(ob[1]<ob[0]*.7f && wr[0] == wr[1], "strzaly %.0f -> %.0f, wrecz %.0f -> %.0f", ob[0], ob[1], wr[0], wr[1]);
    // leczenie poza walka od 2. poziomu
    int l1 = w.addU(0, INF, {w.pl[0].start.x+1500, w.pl[0].start.z}), l2 = w.addU(0, INF, {w.pl[0].start.x+1800, w.pl[0].start.z});
    w.U[l2].poz = 1;
    w.U[l1].maxhp = w.U[l2].maxhp = 1000, w.U[l1].hp = w.U[l2].hp = 500;
    w.hurt(w.uref(l1), 1, 1, 0), w.hurt(w.uref(l2), 1, 1, 0);
    int p2 = w.U[l2].hp;
    idz(3);
    T(w.U[l2].hp == p2, "zaraz po ciosie sie nie leczy");
    idz(30);
    T(w.U[l1].hp<=500 && w.U[l2].hp>p2+100 && w.U[l2].hp<1000, "poziom 1: %d, poziom 2: %d po 33 s", w.U[l1].hp, w.U[l2].hp);
    idz(60);
    int hr = w.addU(0, HERO0, {w.pl[0].start.x+2100, w.pl[0].start.z});
    w.U[hr].poz = 0, w.U[hr].hp = w.U[hr].maxhp/2;
    idz(25);
    T(w.U[hr].hp>w.U[hr].maxhp*6/10 && w.U[hr].hp<w.U[hr].maxhp, "bohater na 1. poziomie leczy sie: %d z %d", w.U[hr].hp, w.U[hr].maxhp);
    T(w.U[l2].hp == 1000, "leczy sie do pelna (%d)", w.U[l2].hp);
    printf("bledow %d\n", zle);
    return zle;
}
