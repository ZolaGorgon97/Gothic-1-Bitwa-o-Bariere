// oddzialy odzyskuja poleglych, zdolnosc Sniacego, opcje przed meczem
#include "sim.h"
#include <cstdio>
using namespace sim;
static World w;
static int zle = 0;
#define T(c,...) do{bool k_=(c);zle+=!k_;printf("%s ",k_?"ok ":"ZLE");printf(__VA_ARGS__);puts("");}while(0)
static void start(int a, int b, int op = 0) {
    int f[8] = {a, b};
    w.tryb = 0, w.MOCE = 0, w.opcje(op);
    w.init(1, f, 0, 5);
    for (auto&g : w.B) if (g.on && g.type == GNI) g.on = 0, w.mark(g.cx, g.cz, BD[GNI].size, 0);
    for (int i = 0; i<2; i++) w.pl[i].human = 1, w.pl[i].ore = w.pl[i].wood = 50000, w.pl[i].capB = 250, w.recount(i);
}
static void idz(float s) {for (float t = 0; t<s && !w.over; t += .05f) w.tick(.05f), w.E.clear();}
static void bij(int l, int zost) {
    auto id = w.sklad(l);
    for (size_t k = 0; k<id.size() && (int)w.sklad(id.back()).size()>zost; k++) w.hurt(w.uref(id[k]), 999999, 1, 0), w.E.clear();
}
static int zywy(int od) {for (size_t i = 0; i<w.U.size(); i++) if (w.U[i].on && w.U[i].od == od && w.U[i].dow) return (int)i; for (size_t i = 0; i<w.U.size(); i++) if (w.U[i].on && w.U[i].od == od) return (int)i; return -1;}
int main() {
    setvbuf(stdout, 0, _IONBF, 0);
    for (int fa = 0; fa<4; fa++)
        for (int t : {(int)INF, (int)ARCH, (int)BEAST, (int)GUARD, (int)LORD, (int)MAGE, (int)GOLEM}) {
            start(fa, 0);
            V s = w.pl[0].start;
            int a = w.oddzial(0, t, {s.x+1500, s.z}), od = w.U[a].od, M = (int)w.sklad(a).size();
            for (int i : w.sklad(a)) w.awansuj(w.U[i]);
            float zd = 0;
            for (int i : w.sklad(a)) zd += w.U[i].maxhp;
            bij(a, std::max(1, M/3));
            int l = zywy(od), n0 = (int)w.sklad(l).size();
            idz(4);
            int n1 = (int)w.sklad(zywy(od)).size();
            idz(110);
            l = zywy(od);
            auto id = w.sklad(l);
            int dow = 0, poz = 0;
            float z2 = 0;
            std::vector<int>wz;
            for (int i : id) dow += w.U[i].dow, poz += w.U[i].poz, z2 += w.U[i].maxhp, wz.push_back(w.U[i].wz);
            std::sort(wz.begin(), wz.end());
            bool rozne = std::unique(wz.begin(), wz.end()) == wz.end();
            T(n1 == n0 && (int)id.size() == M && dow == (t == GOLEM ? 0 : 1) && poz == M && rozne && fabsf(z2-zd)<zd*.02f,
                "frakcja %d wojsko %d: %d z %d, po 4 s %d, potem %d, dowodcow %d, zdrowie %.0f z %.0f", fa, t, n0, M, n1, (int)id.size(), dow, z2, zd);
        }
    start(1, 0);
    V s = w.pl[0].start;
    int a = w.oddzial(0, INF, {s.x+1500, s.z}), od = w.U[a].od, M = (int)w.sklad(a).size();
    bij(a, 5);
    idz(60);
    T((int)w.sklad(zywy(od)).size() == 5, "oddzial 1. poziomu nie wraca do pelna");
    for (int i : w.sklad(zywy(od))) w.awansuj(w.U[i]);
    w.pl[0].capB = -999, w.recount(0);
    idz(60);
    T((int)w.sklad(zywy(od)).size() == 5, "bez miejsca w populacji nikt nie wraca");
    w.pl[0].capB = 250, w.recount(0);
    w.rozkaz(w.sklad(zywy(od)), MOVE, {s.x+1500, s.z+2200});
    idz(100);
    {
        float d = 0;
        int l = zywy(od);
        for (int i : w.sklad(l)) d = std::max(d, dist(w.U[i].p, w.U[l].p));
        T((int)w.sklad(l).size() == M && d<1100, "w marszu tez wraca (%d), oddzial razem: %.0f", (int)w.sklad(l).size(), d);
    }
    // Sniacy
    start(3, 0);
    s = w.pl[0].start;
    int sn = w.addU(0, SNI, {s.x+1200, s.z}), e = w.oddzial(1, GUARD, {s.x+2300, s.z});
    auto ile = [&](int o, int t) {int n = 0; for (auto&u : w.U) n += u.on && u.own == o && u.type == t && !u.dom; return n;};
    int n0 = ile(1, GUARD);
    for (auto&u : w.U) if (u.on && u.own == 1) u.hp = u.maxhp = 99999;
    idz(12);
    T(ile(0, GUARD) == 0 && ile(1, GUARD) == n0, "sam z siebie nikogo nie przejmuje (%d strzalow w locie)", (int)w.P.size());
    int c = e;
    for (size_t i = 0; i<w.U.size(); i++) if (w.U[i].on && w.U[i].own == 1 && w.U[i].type == GUARD && !w.U[i].dom) c = (int)i;
    T(!w.zdolnosc(sn, 1, w.U[c].p) && w.zdolnosc(sn, 2, w.U[c].p), "zdolnosc dziala od 1. poziomu");
    int p = ile(0, GUARD);
    T(p>0 && p<=8 && p+ile(1, GUARD) == n0, "przejal %d z %d", p, n0);
    T(!w.zdolnosc(sn, 2, w.U[c].p), "potem sie odnawia: %.0f s", w.U[sn].zd3T);
    int h = w.addU(0, HERO0, s);
    w.U[h].poz = 9;
    T(!w.zdolnosc(h, 2, s), "inni bohaterowie jej nie maja");
    // opcje
    for (int k = 0; k<SURN*LIMN*MNON*4; k++) {
        Opcje o{k&3, k/4%SURN, k/4/SURN%LIMN, k/4/SURN/LIMN}, q = opcO(opcZ(o));
        if (memcmp(&o, &q, sizeof o)) {T(0, "opcje %d", k); break;}
    }
    for (int m = 0; m<MNON; m++) {
        start(2, 3, opcZ({0, 2, 1, m}));
        int n = ile(0, INF);
        w.pl[0].capB = 0, w.recount(0);
        T(n == ileF(2, INF)*(m+1) && w.pl[0].pop == popS(INF) && w.STR == 1500 && w.LIMP == 100, "mnoznik %d: %d zolnierzy, populacja %d", m+1, n, w.pl[0].pop);
        idz(20);
        float d = 0;
        int l = -1;
        for (size_t i = 0; i<w.U.size(); i++) if (w.U[i].on && w.U[i].own == 0 && w.U[i].dow) l = (int)i;
        w.rozkaz(w.sklad(l), MOVE, {w.pl[0].start.x+2500, w.pl[0].start.z+2500});
        idz(40);
        for (int i : w.sklad(l)) d = std::max(d, dist(w.U[i].p, w.U[l].p));
        T(d<2200, "  szyk po marszu: najdalszy %.0f od dowodcy", d);
    }
    w.opcje(0);
    printf("bledow %d\n", zle);
    return zle;
}
