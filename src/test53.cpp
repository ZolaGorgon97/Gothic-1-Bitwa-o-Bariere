// proba murow twierdzy: budowa, bramy, strzelcy, szturm, naprawa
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
static void bij(int i) {w.hurt(w.bref(i), 999999, 0, 0);}
static int mury(int o, int t) {int n = 0; for (auto&b : w.B) n += b.on && b.own == o && b.type == t; return n;}
int main() {
    start(0, 1);
    int h = hq(1), r, d;
    w.murKoszt(h, r, d);
    int ore = w.pl[1].ore;
    T(w.stawMury(1, h) && w.pl[1].ore == ore-r, "koszt %d rudy %d drewna", r, d);
    T(!w.stawMury(1, h), "druga budowa naraz niemozliwa");
    T(!w.stawMury(0, h), "cudza twierdza");
    idz(51);
    h = hq(1);
    int nm = mury(1, MUR), nb = mury(1, BRA), nw = mury(1, BAS), st = 0;
    for (auto&b : w.B) st += b.on && b.type == MUR && b.var;
    T(nm>20 && nb >= 2 && nw >= 4, "mur %d, bramy %d, baszty %d, strzelcy na murach %d", nm, nb, nw, st);
    w.murKoszt(h, r, d);
    T(!r, "wszystko stoi: nie ma czego naprawiac");
    V c = w.B[h].p, g{};
    int br = -1;
    for (size_t i = 0; i<w.B.size(); i++)
        if (w.B[i].on && w.B[i].type == BRA && br<0) br = (int)i;
    g = w.B[br].p;
    V k{sinD(w.B[br].kat), cosD(w.B[br].kat)};
    V we{g.x-k.x*900, g.z-k.z*900}, ze{g.x+k.x*900, g.z+k.z*900};
    we = w.freeNear(we, g), ze = w.freeNear(ze, g);
    auto wmur = [&](V p) {return w.mur[int(p.z/CELL)][int(p.x/CELL)] != 0;};
    // swoj przechodzi przez brame w obie strony
    int s = w.addU(1, GUARD, we);
    w.order(s, MOVE, ze);
    float t = 0;
    while (t<25 && w.U[s].ord == MOVE) idz(.5f), t += .5f;
    T(dist(w.U[s].p, ze)<320, "swoj wychodzi brama w %.0f s", t);
    w.order(s, MOVE, we);
    for (t = 0; t<25 && w.U[s].ord == MOVE; t += .5f) idz(.5f);
    T(dist(w.U[s].p, we)<320, "i wraca w %.0f s, od celu %.0f, pole %d, rozkaz %d", t, dist(w.U[s].p, we), w.blk[int(we.z/CELL)][int(we.x/CELL)], w.U[s].ord);
    w.U[s].on = 0;
    // baszty i strzelcy bija wroga
    s = w.addU(0, GUARD, ze);
    w.U[s].trz = 1;
    int hp0 = w.U[s].hp;
    for (auto&u : w.U) if (u.on && u.own == 1) u.on = 0;
    idz(6);
    T(!w.U[s].on || w.U[s].hp<hp0, "strzelcy trafiaja wroga pod murem (%d z %d)", w.U[s].hp, hp0);
    w.U[s].on = 0;
    // wrog musi sie przebic
    std::vector<int>od;
    for (int i = 0; i<12; i++) {
        int q = w.addU(0, GUARD, {ze.x+k.z*(i-6)*90+k.x*300, ze.z-k.x*(i-6)*90+k.z*300});
        w.U[q].hp = w.U[q].maxhp = 6000;
        od.push_back(q);
        w.order(q, AMOVE, c);
    }
    bool przez = 0;
    for (t = 0; t<150 && w.B[h].hp == w.B[h].maxhp; t += .25f) {
        idz(.25f);
        for (int q : od) przez |= w.U[q].on && wmur(w.U[q].p);
    }
    T(!przez, "nikt nie przenika przez mur");
    int stoi = mury(1, MUR)+mury(1, BRA)+mury(1, BAS);
    T(w.B[h].hp<w.B[h].maxhp && stoi<nm+nb+nw, "wrog przebil sie i bije twierdze po %.0f s, zniszczyl %d czesci", t, nm+nb+nw-stoi);
    for (int q : od) w.U[q].on = 0;
    idz(1);
    w.murKoszt(h, r, d);
    T(r>0 && r<World::MURK, "naprawa kosztuje %d rudy %d drewna", r, d);
    T(w.stawMury(1, h), "naprawa ruszyla");
    idz(20);
    T(mury(1, MUR)+mury(1, BRA)+mury(1, BAS) == nm+nb+nw, "wylom naprawiony");
    // atak na budynek za murem wraca do celu po przebiciu
    s = w.addU(0, TROLL, ze);
    w.U[s].hp = w.U[s].maxhp = 90000;
    w.order(s, ATTACK, c, w.bref(h));
    int hh = w.B[h].hp;
    for (t = 0; t<150 && w.B[h].hp >= hh; t += .5f) idz(.5f);
    T(w.B[h].hp<hh, "troll z rozkazem ataku na twierdze przebija mur i dochodzi po %.0f s", t);
    // KOP przy fladze i upadek twierdzy
    bij(h);
    int zost = 0;
    for (int z = 0; z<w.G; z++) for (int x = 0; x<w.G; x++) zost += w.mur[z][x] != 0 || w.blk[z][x] == 4 || w.blk[z][x] == 5;
    T(!mury(1, MUR) && !mury(1, BAS) && !zost, "mury znikaja z twierdza, puste pola: %d", zost);
    // orkowy troll z ulepszeniem rzuca glazami w budynki
    for (int up = 0; up<2; up++) {
        start(3, 1);
        for (auto&u : w.U) u.on = 0;
        w.pl[0].upM[UP_GLAZY] = up;
        int h2 = hq(1);
        V c2 = w.B[h2].p, q2 = w.freeNear({c2.x+(w.S/2>c2.x ? 1 : -1)*3300, c2.z}, c2);
        int tr = w.addU(0, TROLL, q2);
        w.U[tr].hp = w.U[tr].maxhp = 90000;
        w.order(tr, ATTACK, c2, w.bref(h2));
        int hp = w.B[h2].hp;
        float tt = 0;
        for (; tt<60 && w.B[h2].hp >= hp; tt += .1f) idz(.1f);
        float e = w.edge(w.U[tr].p, w.bref(h2));
        int h1 = w.B[h2].hp;
        idz(20);
        T(up ? e>900 : e<500, "ulepszenie %d: pierwsze trafienie z odleglosci %.0f po %.0f s, 20 s ataku: %d", up, e, tt, h1-w.B[h2].hp);
        int wr2 = w.addU(1, GUARD, {w.U[tr].p.x+700, w.U[tr].p.z});
        w.U[wr2].hp = w.U[wr2].maxhp = 9000;
        w.order(tr, ATTACK, w.U[wr2].p, w.uref(wr2));
        idz(.1f);
        w.P.clear();
        bool pocisk = 0;
        for (tt = 0; tt<12 && w.U[wr2].hp == 9000; tt += .05f) {
            idz(.05f);
            for (auto&p : w.P) pocisk |= p.kind == 2 && p.t<0;
        }
        T(!pocisk && w.U[wr2].hp<9000, "w wojsko troll nadal bije wrecz");
    }
    printf("bledow %d\n", zle);
    return zle;
}
