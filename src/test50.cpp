// proba wersji 4.9: kuznia, ulepszenia i moce frakcji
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

static V srodek() {return w.freeNear({w.S*.4f, w.S*.4f}, w.pl[0].start);}  // ile zdrowia zabierze 1 cios a w b
static int cios(int a, int fa, int c) {
    start(fa, fa == 0 ? 1 : 0);
    V p = srodek();
    int i = w.addU(0, a, p), j = w.addU(1, c, {p.x+100, p.z});
    w.U[j].maxhp = w.U[j].hp = 1000000;
    w.U[j].sen = 99;
    w.U[j].stan = 1;
    w.order(i, ATTACK, p, w.uref(j));
    int s = 0;
    for (int k = 0; k<600; k++) {
        w.tick(.05f);
        w.U[j].sen = 99;
        w.E.clear();
    }
    s = 1000000-w.U[j].hp;
    return s;
}


static int bronCios(int a, int fa, int k0, int n) {  // obrazenia od a w INF po wykupieniu n ulepszen od k0
    start(fa, fa == 0 ? 1 : 0);
    for (int i = 0; i<n; i++) w.pl[0].upM[k0+i] = 1;
    V p = srodek();
    int i = w.addU(0, a, p), j = w.addU(1, LORD, {p.x+100, p.z}), h = w.U[j].hp = w.U[j].maxhp = 1000000;
    for (int k = 0; k<6; k++) w.pl[0].upM[k0] |= 0;
    w.order(i, ATTACK, p, w.uref(j));
    for (int k = 0; k<4000; k++) w.U[j].sen = 99, w.U[j].stan = 1, w.tick(.05f), w.E.clear();
    return h-w.U[j].hp;
}
static int pancCios(int n) {
    start(0, 1);
    for (int i = 0; i<n; i++) w.pl[1].upM[UP_PANC+i] = 1;
    V p = srodek();
    int i = w.addU(0, INF, p), j = w.addU(1, LORD, {p.x+100, p.z});
    w.U[j].hp = w.U[j].maxhp = 1000000;
    w.order(i, ATTACK, p, w.uref(j));
    for (int k = 0; k<4000; k++) w.U[j].sen = 99, w.U[j].stan = 1, w.tick(.05f), w.E.clear();
    return 1000000-w.U[j].hp;
}
static V tlum(int o, int n, int t = INF) {  // oddzialy wroga w jednym miejscu, bez wlasnego zdania
    V p = srodek();
    for (int i = 0; i<n; i++) w.oddzial(o, t, {p.x+i*300, p.z});
    return p;
}
static int hp(int o) {int s = 0; for (auto&u : w.U) if (u.on && u.own == o && u.type != WORK) s += u.hp; return s;}
int main() {
    using W0 = World;
    {
        Unit u;
        u.type = INF;
        T(W0::styl(u) == 0, "zwiadowca zaczyna jako nowicjusz");
        u.poz = 2;
        T(W0::styl(u) == 1, "po dwoch awansach jest wyszkolony");
        u.type = GUARD;
        T(W0::styl(u) == 2, "straznik z awansami to mistrz");
    }
    for (int t : {(int)INF, (int)GUARD, (int)LORD}) for (int aw : {0, 2}) {
        start(0, 1);
        for (auto&u : w.U) u.on = 0;
        for (auto&t : w.T) t.wood = 0;
        V p = w.freeNear({w.S*.4f, w.S*.4f}, w.pl[0].start);
        std::vector<int>id;
        for (int k = 0; k<8; k++) {
            V q = w.freeNear({p.x+(k%4)*700-1000, p.z+(k/4)*800-400}, p);
            for (int s = 0; s<2; s++) id.push_back(w.addU(s, t, {q.x+(s ? 120.f : -120.f), q.z}));
        }
        for (int i : id) w.U[i].hp = w.U[i].maxhp = 1000000, w.U[i].poz = aw;
        idz(3);
        int h0 = 0, skok = 0, krk = 0, n = 0, zla = 0, maxs = 0;
        float kr = 0, dal = 0;
        for (int i : id) h0 += w.U[i].hp;
        for (float s = 0; s<60; s += .025f) {
            static int po[4100];
            for (int i : id) po[i] = w.U[i].manT>0 ? w.U[i].man : 0;
            w.tick(.025f), w.E.clear();
            for (int i : id) {
                Unit&u = w.U[i];
                n++, kr += u.okr != 0;
                int m = u.manT>0 ? u.man : 0;
                if (m != po[i]) skok += m == 2, krk += m == 1;
                zla += !w.fr(int(u.p.x/CELL), int(u.p.z/CELL));
                maxs = std::max(maxs, u.cios+1);
                if (u.tgt) dal = std::max(dal, w.edge(u.p, u.tgt));
            }
        }
        int h1 = 0;
        for (int i : id) h1 += w.U[i].hp;
        float na = 60.f/id.size();
        printf("    typ %d awans %d styl %d: na minute %.1f odskokow, %.1f krokow, krazenie %.0f%%, seria do %d, obrazenia/s %.1f, najdalej %.0f\n",
            t, aw, W0::styl(w.U[id[0]]), skok*na/60, krk*na/60, kr*100/n, maxs, (h0-h1)/60.f/id.size(), dal);
        T(skok && krk && kr/n>.15f, "walczacy kraza, cofaja sie i odskakuja");
        T(!zla, "nikt nie wskoczyl w przeszkode");
    }
    {
        start(0, 1);
        for (auto&u : w.U) u.on = 0;
        for (auto&t : w.T) t.wood = 0;
        V p = w.freeNear({w.S*.4f, w.S*.4f}, w.pl[0].start);
        auto a = w.sklad(w.oddzial(0, GUARD, p)), b = w.sklad(w.oddzial(1, INF, {p.x+900, p.z}));
        w.rozkaz(a, ATTACK, w.U[b[0]].p, w.uref(b[0]));
        float s = 0;
        for (; s<120; s += 1) {
            idz(1);
            bool z = 0;
            for (auto&u : w.U) z |= u.on && u.own == 1 && u.type == INF;
            if (!z) break;
        }
        auto roz = [&] {
            float m = 0;
            int n = 0;
            for (int i : a)
                if (w.U[i].on) m = std::max(m, dist(w.U[i].p, w.U[i].home)), n++;
            return m;
        };
        int zyje = 0, dwa = 0;
        for (int i : a) zyje += w.U[i].on;
        T(s<119 && zyje>1, "straznicy wygrali w %.0f s, zyje %d", s, zyje);
        bool byl = 0;
        for (int k = 0; k<120; k++) {
            idz(.1f);
            for (int i : a) byl |= w.U[i].on && w.U[i].ord == AMOVE;
        }
        for (int i : a)
            for (int j : a)
                if (i<j && w.U[i].on && w.U[j].on && dist(w.U[i].home, w.U[j].home)<90) dwa++;
        T(byl && roz()<90 && !dwa, "po walce oddzial wraca do szyku: najdalej od miejsca %.0f, wspolnych miejsc %d", roz(), dwa);
    }
    {  // bitwa oddzialow: czy jest miejsce na krazenie i odskoki
        start(0, 1);
        for (auto&u : w.U) u.on = 0;
        for (auto&t : w.T) t.wood = 0;
        V p = w.freeNear({w.S*.4f, w.S*.4f}, w.pl[0].start);
        for (int k = 0; k<4; k++)
            for (int s = 0; s<2; s++)
                for (int j : w.sklad(w.oddzial(s, k%2 ? GUARD : INF, {p.x-500+(k/2)*1000+(s ? 480 : -480), p.z+(k%2 ? 350 : -350)})))
                    w.U[j].hp = w.U[j].maxhp = 100000;
        idz(6);
        int n = 0, kr = 0, sk = 0, bije = 0, por = 0;
        float od = 0;
        for (float s = 0; s<20; s += .025f) {
            w.tick(.025f), w.E.clear();
            for (auto&u : w.U)
                if (u.on && u.od) n++, kr += u.okr != 0, sk += u.cof != 0, bije += u.atk>0;
            if (int(s*40)%40) continue;
            for (auto&u : w.U) {
                if (!u.on || !u.od) continue;
                float m = 1e9f;
                for (auto&q : w.U)
                    if (q.on && &q != &u) m = std::min(m, dist(u.p, q.p));
                od += m, por++;
            }
        }
        printf("    bitwa: krazy %.0f%%, cofa sie %.1f%%, bije %.0f%%, sredni odstep %.0f\n", kr*100.f/n, sk*100.f/n, bije*100.f/n, od/por);
        T(kr+sk>n/7 && od/por>100, "w bitwie jest miejsce na manewry");
    }
    printf("bledow: %d\n", zle);
    return zle;
}
