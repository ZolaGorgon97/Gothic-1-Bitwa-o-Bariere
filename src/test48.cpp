// proby zasad 4.8: kolejki, patrol, trzymanie pozycji, osady, czas kroku
#include <cstdio>
#include <chrono>
#include "sim.h"
#include "siec.h"
using namespace sim;
static World W;
static int zle = 0;
static void spr(bool ok, const char*n) {printf("%s %s\n", ok ? "ok " : "ZLE", n); zle += !ok;}
static void idz(float s) {for (int i = 0; i<int(s/.025f); i++) W.tick(.025f), W.E.clear();}
static V sr(int od) {V c{}; int n = 0; for (auto&u : W.U) if (u.on && u.od == od && u.own == 0) c.x += u.p.x, c.z += u.p.z, n++; return {c.x/n, c.z/n};}
static net::Roz roz(int t, int a, V p, int od, int c = 0) {
    net::Roz r; r.typ = t; r.a = a; r.p = p; r.c = c;
    for (size_t i = 0; i<W.U.size(); i++) if (W.U[i].on && W.U[i].own == 0 && W.U[i].od == od) r.u.push_back(W.uref((int)i));
    return r;
}
int main(int c, char**v) {
    int f[8] = {0, 1, 2, 3, 0, 1, 2, 3};
    if (c>1) {  // pomiar: mapa, sekundy
        int m = atoi(v[1]), T = atoi(v[2]);
        W.init(m, f, -1, 77, 2);
        for (int s = 0; s<T; s += 60) {
            auto a = std::chrono::steady_clock::now();
            double mx = 0;
            for (int i = 0; i<2400 && !W.over; i++) {
                auto x = std::chrono::steady_clock::now();
                W.tick(.025f), W.E.clear();
                mx = std::max(mx, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now()-x).count());
            }
            int n = 0;
            for (auto&u : W.U) n += u.on;
            printf("%d min: %.3f ms/krok, najdluzszy %.1f, jednostek %d, budynkow %zu\n", s/60+1, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now()-a).count()/2400, mx, n, W.B.size());
            fflush(stdout);
        }
        printf("odcisk %08x\n", W.odcisk());
        return 0;
    }
    W.nauka = 1;
    W.init(0, f, 0, 77, 0);
    W.nauka = 1;
    int od = 0;
    for (auto&u : W.U) if (u.on && u.own == 0 && u.od) od = u.od;
    V s = sr(od), k{W.S*.5f-s.x, W.S*.5f-s.z};
    float l = len(k.x, k.z);
    k = {k.x/l, k.z/l};
    V a = W.freeNear({s.x+k.x*900, s.z+k.z*900}, s), b = W.freeNear({a.x-k.z*1200, a.z+k.x*1200}, a);
    net::wykonaj(W, 0, roz(net::R_ROZKAZ, MOVE, a, od));
    net::wykonaj(W, 0, roz(net::R_ROZKAZ, MOVE, b, od, 1));
    net::wykonaj(W, 0, roz(net::R_ROZKAZ, MOVE, s, od, 1));
    spr(W.KO_.size() == 1 && W.KO_[0].n == 2, "kolejka ma dwa rozkazy");
    bool pa = 0, pb = 0, ps = 0;
    for (int i = 0; i<60; i++) {
        idz(1);
        V q = sr(od);
        if (dist(q, a)<350) pa = 1;
        if (pa && dist(q, b)<350) pb = 1;
        if (pb && dist(q, s)<350) ps = 1;
    }
    spr(pa && pb && ps, "oddzial przeszedl przez wszystkie miejsca po kolei");
    spr(W.KO_.empty(), "pusta kolejka znika");
    net::wykonaj(W, 0, roz(net::R_ROZKAZ, MOVE, a, od, 2));
    int ra = 0, rs = 0; bool ta = 0;
    for (int i = 0; i<90; i++) {
        idz(1);
        V q = sr(od);
        if (!ta && dist(q, a)<350) ta = 1, ra++;
        if (ta && dist(q, s)<450) ta = 0, rs++;
    }
    printf("patrol: %d razy tam, %d z powrotem\n", ra, rs);
    spr(ra>1 && rs>1, "patrol chodzi tam i z powrotem");
    net::wykonaj(W, 0, roz(net::R_STOP, 0, {}, od));
    idz(1);
    spr(W.KO_.empty(), "stop konczy patrol");
    idz(3);
    // trzymanie pozycji: wrog w odleglosci 900 nie wyciaga oddzialu
    for (int pr = 0; pr<2; pr++) {
        net::wykonaj(W, 0, roz(net::R_STOP, pr ? 2 : 1, {}, od));
        V q = sr(od);
        int w = W.addU(1, GOLEM, W.freeNear({q.x+k.x*1100, q.z+k.z*1100}, q));
        W.U[w].hp = W.U[w].maxhp = 90000;
        W.U[w].sen = 999;
        idz(6);
        float d = dist(sr(od), q);
        printf("tryb %d: przesuniecie %.0f\n", pr, d);
        spr(pr ? d>300 : d<150, pr ? "swobodnie: atakuje sam" : "trzyma pozycje");
        W.U[w].on = 0;
        idz(8);
    }
    for (int m = 0; m<NMAP; m++) {
        W.~World(); memset((void*)&W, 0, sizeof W); new((void*)&W)World;
        W.init(m, f, 0, 5, 1);
        int n = 0, fl = 0;
        for (auto&o : W.OS) n += W.osadaIle(o), fl += o.fl != 0;
        printf("mapa %d: osad %zu, garnizon %d, flag %d, wszystkich jednostek %zu; charaktery", m, W.OS.size(), n, fl, W.U.size());
        for (int i = 0; i<W.np; i++) printf(" %d", W.pl[i].chr);
        puts("");
        if (W.OS.empty()) continue;
        Osa&o = W.OS[0];
        spr(o.fl ? W.osadaZ(o.fl&0xFFF) : 1, "flagi pilnuje garnizon");
        for (auto&u : W.U) if (u.on && u.own == NEU && u.mine == o.leg) W.hurt(W.uref(int(&u-&W.U[0])), 99999, 0, 0);
        idz(1);
        spr(W.OS[0].stan == 1 && W.OS[0].kto == 0, "wybor nagrody dla zwyciezcy");
        net::Roz r; r.typ = net::R_OSADA; r.b = m&1;
        spr(!net::wykonaj(W, 1, r), "inny gracz nie odbierze nagrody");
        int ore = W.pl[0].ore, u0 = W.count(0, GUARD, 0);
        spr(net::wykonaj(W, 0, r), "nagroda odebrana");
        spr(m&1 ? W.count(0, GUARD, 0)>u0 : W.pl[0].ore == ore+500, m&1 ? "najemnicy dolaczyli" : "skrzynia rudy");
        spr(!net::wykonaj(W, 0, r), "drugi raz sie nie da");
    }
    printf("bledow: %d\n", zle);
}
