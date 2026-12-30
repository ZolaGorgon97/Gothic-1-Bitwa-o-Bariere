// przejscia miedzy budynkami: losowa gesta zabudowa, zadnych zamknietych miejsc; uwiezione jednostki wychodza
#include "sim.h"
#include <cstdio>
#include <cstdlib>
using namespace sim;
static World w;
static int zle = 0;
#define T(c,...) do{bool k_=(c);zle+=!k_;printf("%s ",k_?"ok ":"ZLE");printf(__VA_ARGS__);puts("");}while(0)
static std::vector<char>zasieg(V s) {  // pola osiagalne dla gracza 0
    w.chO = 0;
    int G = w.G;
    std::vector<char>d(G*G, 0);
    std::vector<int>q{int(s.z/CELL)*G+int(s.x/CELL)};
    d[q[0]] = 1;
    for (size_t i = 0; i<q.size(); i++) {
        int x = q[i]%G, z = q[i]/G;
        for (int k = 0; k<4; k++) {
            int a = x+(k == 0)-(k == 1), b = z+(k == 2)-(k == 3);
            if (w.fr(a, b) && !d[b*G+a]) d[b*G+a] = 1, q.push_back(b*G+a);
        }
    }
    w.chO = -1;
    return d;
}
int main() {
    int pul = 0, bud = 0, prob = 0, mini = 99;
    for (int m = 0; m<4; m++)
        for (int sd = 1; sd <= 6; sd++) {
            for (int mur = 0; mur<2; mur++) {
                int f[8] = {sd%3, 1, 2, 3, 0, 1, 2, 3};
                w = World();
                w.init(m, f, 0, sd*31);
                srand(sd*7+m);
                int h = -1;
                for (size_t i = 0; i<w.B.size(); i++) if (w.B[i].on && w.B[i].own == 0 && w.B[i].type == HQ) h = int(i);
                V c = w.B[h].p, s = w.freeNear({c.x, c.z+1300}, c);
                w.pl[0].ore = w.pl[0].wood = 90000;
                auto przed = zasieg(s);
                static const int BU[] = {DOM, KOP, KOS, MAG, LES, WIE, KUZ, DOM};
                int n = 0;
                for (int k = 0; k<6000; k++) {  // gracz stawia, gdzie tylko sie da
                    int t = BU[rand()%8], x = int(c.x/CELL)-26+rand()%48, z = int(c.z/CELL)-26+rand()%48;
                    if (!w.canPlace(0, t, x, z)) continue;
                    w.wytnij(x, z, BD[t].size);
                    w.addB(0, t, x, z), n++;
                }
                if (mur) w.stawMury(0, h);
                auto po = zasieg(w.freeNear(s, s));
                int z0 = 0;
                w.chO = 0;
                for (int i = 0; i<w.G*w.G; i++) z0 += przed[i] && !po[i] && w.fr(i%w.G, i/w.G);
                w.chO = -1;
                pul += z0; bud += n; prob++; mini = std::min(mini, n);
                if (z0) printf("  mapa %d seed %d mury %d: %d zamknietych pol, %d budynkow\n", m, sd, mur, z0, n);
            }
        }
    printf("prob %d, budynkow srednio %d, najmniej %d\n", prob, bud/prob, mini);
    T(!pul, "zadnych zamknietych miejsc (pol: %d)", pul);
    // stary zapis: bohater zamkniety miedzy budynkami
    int f[8] = {0, 1};
    w = World();
    w.init(0, f, 0, 77);
    for (auto&u : w.U) if (u.own == NEU) u.on = 0;
    int h = 0;
    while (!(w.B[h].on && w.B[h].own == 0 && w.B[h].type == HQ)) h++;
    V c = w.B[h].p, g = w.freeNear({c.x, c.z-2600}, c);
    int x = int(c.x/CELL)+9, z = int(c.z/CELL)-2;
    for (auto&t : w.T) if (dist(t.p, {x*200.f, z*200.f})<2600) t.wood = 0;
    w.mark(x-6, z-6, 16, 0);
    w.addB(0, DOM, x-4, z), w.addB(0, DOM, x+2, z), w.addB(0, KOS, x-2, z-6), w.addB(0, KOP, x-2, z+4);
    w.mark(x-3, z-1, 2, 2), w.mark(x+2, z-1, 2, 2);
    int i = w.addU(0, INF, {(x+.5f)*CELL, (z+1.5f)*CELL});
    w.U[i].p = {(x+.5f)*CELL, (z+1.5f)*CELL};
    auto d = zasieg(g);
    T(!d[(z+1)*w.G+x], "jednostka jest zamknieta");
    w.order(i, MOVE, g);
    float t = 0;
    for (; t<25 && dist(w.U[i].p, g)>300; t += .05f) w.tick(.05f), w.E.clear();
    T(dist(w.U[i].p, g) <= 300, "wychodzi i dochodzi do celu (%.0f s, zostalo %.0f)", t, dist(w.U[i].p, g));
    // cale wojsko przechodzi przez gesta baze z jednej strony na druga
    int zost = 0, ile = 0;
    float naj = 0;
    for (int sd = 1; sd <= 5; sd++) {
        w = World();
        w.init(sd%4, f, 0, sd*31);
        for (auto&u : w.U) if (u.own == NEU) u.on = 0;
        for (h = 0; !(w.B[h].on && w.B[h].own == 0 && w.B[h].type == HQ);) h++;
        c = w.B[h].p;
        srand(sd);
        for (int k = 0; k<6000; k++) {
            static const int BU[] = {DOM, KOP, KOS, MAG, LES, WIE, KUZ, DOM};
            int t = BU[rand()%8], x = int(c.x/CELL)-26+rand()%48, z = int(c.z/CELL)-26+rand()%48;
            if (w.canPlace(0, t, x, z)) w.wytnij(x, z, BD[t].size), w.addB(0, t, x, z);
        }
        for (auto&b : w.B) if (b.on) b.age = 99;
        V a = w.freeNear({c.x-3600, c.z}, c), e = w.freeNear({c.x+3600, c.z}, c);
        std::vector<int>v;
        for (int k = 0; k<40; k++) v.push_back(w.addU(0, k%5 ? INF : GOLEM, w.freeNear({a.x+(k%6)*90.f, a.z+(k/6)*90.f}, a)));
        for (int k : v) w.order(k, MOVE, w.freeNear({e.x+(k%6)*90.f, e.z+(k/6%6)*90.f}, e));
        float t = 0;
        int n = 99;
        for (; t<90 && n; t += .05f) {
            w.tick(.05f), w.E.clear();
            n = 0;
            for (int k : v) n += w.U[k].on && w.U[k].ord == MOVE;
        }
        for (int k : v) zost += w.U[k].on && dist(w.U[k].p, e)>1500;
        ile += (int)v.size();
        naj = std::max(naj, t);
    }
    T(!zost, "przemarsz przez gesta baze: utknelo %d z %d, najdluzej %.0f s", zost, ile, naj);
    printf("zlych: %d\n", zle);
    return zle;
}
