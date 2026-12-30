// pomiar balansu: wojska za te sama cene bija sie na rownym polu; arena frakcja budzet; arena b = bohaterowie
#include "sim.h"
#include <cstdio>
#include <cstdlib>
using namespace sim;
static World w;
static const char*N[] = {"kop", "INF", "ARCH", "BEAST", "GUARD", "LORD", "MAGE", "GOLEM", "DEMON"};
static void pole(int a, int b, int s) {
    int f[8] = {a, b};
    w.MOCE = 0;
    w.init(0, f, 0, s);
    for (auto&u : w.U) u.on = 0;
    for (auto&l : w.L) l.t = 1e9f;
    for (int i = 0; i<2; i++) w.pl[i].human = 1, w.pl[i].capB = 900, w.recount(i);
}
// zwraca: ile wartosci zostalo stronie 0 (plus) albo 1 (minus), w procentach budzetu
static float czas, zost[2];
static float bitwa(int f0, int t0, int n0, int f1, int t1, int n1, int s, int poz0 = 0) {
    pole(f0, f1, s);
    V c = w.freeNear({w.S*.4f, w.S*.4f}, w.pl[0].start);
    std::vector<int>a[2];
    for (int o = 0; o<2; o++)
        for (int k = 0, n = o ? n1 : n0; k<n; k++) {
            V p{c.x+(k-(n-1)*.5f)*500, c.z+(o ? 1100.f : -1100.f)};
            w.oddzial(o, o ? t1 : t0, w.freeNear(p, p));
        }
    float m[2] = {};
    for (size_t i = 0; i<w.U.size(); i++) {
        Unit&u = w.U[i];
        if (!u.on || u.own>1) continue;
        if (!u.own)
            while (u.poz<poz0) u.poz++, u.hp = u.maxhp += int(u.maxhp*pozB(u.type)/(1+pozB(u.type)*(u.poz-1))+.5f);
        a[u.own].push_back((int)i);
        m[u.own] += u.maxhp;
    }
    for (int o = 0; o<2; o++)
        for (int i : a[o]) w.order(i, AMOVE, {w.U[i].p.x, c.z+(o ? -900.f : 900.f)});
    float h[2];
    for (czas = 0; czas<240; czas += .05f) {
        if (int(czas*20)%80 == 79)  // kto skonczyl, idzie na najblizszego wroga
            for (size_t i = 0; i<w.U.size(); i++) {
                Unit&u = w.U[i];
                if (!u.on || u.own<0 || u.own>1 || u.tgt) continue;
                float bd = 1e9f;
                V q{};
                for (auto&x : w.U)
                    if (x.on && x.own == 1-u.own && dist(x.p, u.p)<bd) bd = dist(x.p, u.p), q = x.p;
                if (bd<1e8f) w.order((int)i, AMOVE, q);
            }
        w.tick(.05f);
        w.E.clear();
        h[0] = h[1] = 0;
        for (auto&u : w.U)
            if (u.on && u.own<2 && u.own >= 0) h[u.own] += u.hp;
        if (!h[0] || !h[1]) break;
    }
    zost[0] = h[0]/m[0]*100;
    zost[1] = h[1]/m[1]*100;
    return h[0]/m[0]-h[1]/m[1];
}
int main(int c, char**v) {
    if (getenv("KBM")) KBM = atof(getenv("KBM"));
    if (getenv("KLM")) KLM = atof(getenv("KLM"));
    if (getenv("KLP")) KLP = atof(getenv("KLP"));
    if (v[1][0] == 'd') {
        for (int n : {1, 2, 4, 8, 12}) {
            bitwa(0, atoi(v[2]), 1, 0, atoi(v[3]), n, 5, atoi(v[4]));
            printf("%s x%d: %.0f s, bohater %.0f%%, wrog %.0f%%\n", v[3], n, czas, zost[0], zost[1]);
        }
        return 0;
    }
    int kos[9];
    for (int t = 1; t<9; t++) kos[t] = kosR(t)+kosD(t);
    if (v[1][0] == 'b') {
        for (int h : {(int)HERO0, (int)GOMEZ, HERO0+2, HERO0+1})
            for (int z : {0, 4, 9}) {
                printf("bohater %d poziom %d:", h-HERO0, z+1);
                for (int t : {INF, ARCH, GUARD, LORD}) {
                    int n = 0;
                    while (n<12 && bitwa(0, h, 1, 0, t, n+1, 5, z)>0) n++;
                    printf(" %s %d (%d)", N[t], n, n*kos[t]);
                }
                puts("");
            }
        return 0;
    }
    int f = atoi(v[1]), B = atoi(v[2]);
    if (c>3) {  // tylko pary zmienianych kontr
        printf("f%d KBM %.1f KLM %.1f KLP %.1f:", f, KBM, KLM, KLP);
        for (auto&q : {std::pair<int, int>{BEAST, MAGE}, {ARCH, LORD}, {LORD, INF}, {LORD, BEAST}, {LORD, GUARD}}) {
            int a = q.first, b = q.second, n = std::max(1, int(float(B)/kos[a]+.5f)), m = std::max(1, int(float(n*kos[a])/kos[b]+.5f));
            float r = 0;
            for (int s = 0; s<3; s++) r += (bitwa(f, a, n, f, b, m, s*7+3)-bitwa(f, b, m, f, a, n, s*5+2))*100/6;
            printf(" %s-%s %4.0f", N[a], N[b], r);
        }
        puts("");
        return 0;
    }
    printf("f%d koszt:", f);
    for (int t = 1; t<9; t++) printf(" %s %d", N[t], kos[t]);
    puts("");
    for (int a = 1; a<9; a++) {
        printf("%-6s", N[a]);
        float su = 0;
        for (int b = 1; b<9; b++) {
            int n = std::max(1, int(float(B)/kos[a]+.5f)), m = std::max(1, int(float(n*kos[a])/kos[b]+.5f));
            float r = 0;
            for (int s = 0; s<2; s++) r += (bitwa(f, a, n, f, b, m, s*7+3)-bitwa(f, b, m, f, a, n, s*5+2))*25;
            su += r;
            printf(" %5.0f", r);
        }
        printf(" | %5.0f\n", su/8);
    }
}
