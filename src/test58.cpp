// mur stoi, a wrog potem robi twierdze z pobliskiej flagi i tez stawia mur: nic sie nie krzyzuje i nie ma dziur
#include "sim.h"
#include <cstdio>
#include <cstdlib>
using namespace sim;
static World w;
static std::vector<char>zal;
static std::vector<int>sk;
static int kon;
static bool zalej(V od, V c, V c2) {  // czy bez bram da sie wyjsc daleko
    zal.assign(w.G*w.G, 0);
    std::vector<int>q{int(od.z/CELL)*w.G+int(od.x/CELL)};
    zal[q[0]] = 1;
    sk.assign(w.G*w.G, -1);
    for (size_t i = 0; i<q.size(); i++) {
        int x = q[i]%w.G, z = q[i]/w.G;
        V p{(x+.5f)*CELL, (z+.5f)*CELL};
        if (dist(p, c)>8200 && dist(p, c2)>8200) {kon = q[i]; return 1;}
        for (int d = 0; d<4; d++) {
            int a = x+(d == 0)-(d == 1), b = z+(d == 2)-(d == 3), k = w.in(a, b) ? w.blk[b][a] : 2;
            if (k != 2 && k != 3 && k != 9 && k != 4 && k != 5 && !zal[b*w.G+a]) zal[b*w.G+a] = 1, sk[b*w.G+a] = q[i], q.push_back(b*w.G+a);
        }
    }
    return 0;
}
static V blisko4(V c) {  // wolne pole tuz przy twierdzy, na pewno w jej murze
    V n{};
    float d = 1e9f;
    for (int i = 0; i<4; i++) {
        V p = w.freeNear({c.x+(i == 0 ? 1200.f : i == 1 ? -1200.f : 0), c.z+(i == 2 ? 1200.f : i == 3 ? -1200.f : 0)}, c);
        if (dist(p, c)<d) d = dist(p, c), n = p;
    }
    return n;
}
static void slad(int r) {
    V c = w.gb(r)->p;
    int ost = -1;
    for (int q = kon; q >= 0; q = sk[q]) {  // ostatnie pole sladu poza pierscieniem, liczac od konca
        V e{(q%w.G+.5f)*CELL, (q/w.G+.5f)*CELL};
        float na = 9, R = 0;
        for (auto&p : w.murP) if (p.hq == r && p.t != BAS) {
            float d = fabsf(atan2f(p.p.x-c.x, p.p.z-c.z)-atan2f(e.x-c.x, e.z-c.z));
            if (d>3.14159f) d = 6.28319f-d;
            if (d<na) na = d, R = dist(p.p, c);
        }
        if (dist(e, c)>R) {ost = q; continue;}
        break;
    }
    for (int q = ost, i = 0; q >= 0 && !i; i++) {
        V e{(q%w.G+.5f)*CELL, (q/w.G+.5f)*CELL};
        printf("    przejscie %d %d\n", q%w.G, q/w.G);
        for (auto&p : w.murP) if (p.hq == r && dist(p.p, e)<1100) printf("      typ %d (%.1f %.1f) kat %.2f stoi %d\n", p.t, p.p.x/CELL, p.p.z/CELL, p.a, w.gb(p.b) != 0);
        for (int z = -5; z<6; z++) {printf("      "); for (int x = -5; x<6; x++) {int X = q%w.G+x, Y = q/w.G+z; printf("%c", !x && !z ? '*' : w.in(X, Y) ? "0123456789"[w.blk[Y][X]%10] : '#');} puts("");}
    }
}
int main(int c, char**v) {
    int m = atoi(v[1]), sojusz = c>2, naj = 99999, par = 0, krz = 0, dz = 0, blisko = 0, og = 0;
    std::vector<V>F;
    auto nowy = [&] {
        int f[8] = {0, 1, 0, 1, 0, 1, 0, 1};
        w.tryb = 0, w.MOCE = 0;
        w.init(m, f, 0, 9);
        for (auto&u : w.U) u.on = 0;
        for (int i = 0; i<w.np; i++) w.pl[i].human = 1;
        for (auto&b : w.B) if (b.on && b.type == GNI) b.on = 0, w.mark(b.cx, b.cz, BD[GNI].size, 0);
    };
    nowy();
    int n = (int)w.B.size();
    for (int a = 0; a<n; a++) for (int b = 0; b<n; b++) {
        nowy();
        auto tw = [&](int i) {return w.B[i].on && ((w.B[i].type == HQ && w.B[i].own<2) || (w.B[i].type == FLA && !w.B[i].var));};
        if (a == b || !tw(a) || w.B[b].type != FLA || w.B[b].var || !w.B[b].on || dist(w.B[a].p, w.B[b].p)>9500) continue;
        int o = w.B[a].type == HQ ? w.B[a].own : 0;
        auto rob = [&](int i, int kto) {
            if (w.B[i].type == HQ) return i;
            V p = w.B[i].p;
            int s = BD[HQ].size;
            w.B[i].on = 0, w.mark(w.B[i].cx, w.B[i].cz, BD[FLA].size, 0);
            int h = w.addB(kto, HQ, int(p.x/CELL)-s/2, int(p.z/CELL)-s/2);
            w.B[h].hp = w.B[h].maxhp;
            return h;
        };
        int h1 = rob(a, o);
        w.budujMury(h1);
        int r1 = w.bref(h1);
        V c1 = w.B[h1].p;
        bool d0 = zalej(blisko4(c1), c1, c1);
        int h2 = rob(b, sojusz ? o : 1-o), r2 = w.bref(h2);
        w.budujMury(h2);
        V c2 = w.B[h2].p;
        par++;
        naj = std::min(naj, (int)dist(c1, c2));
        float mn = 1e9f;
        for (auto&p : w.murP) for (auto&q : w.murP) if (p.hq == r1 && q.hq == r2) mn = std::min(mn, dist(p.p, q.p));
        bool d1 = zalej(blisko4(c1), c1, c2), d2 = zalej(blisko4(c2), c1, c2), z1 = zal[int(c1.z/CELL+7)*w.G+int(c1.x/CELL)];
        if (d2) slad(r2); else if (d1) zalej(blisko4(c1), c1, c2), slad(r1);
        krz += mn<450, blisko += mn<900, dz += d1 || d2, og += d0;
        if ((!sojusz && mn<900) || d1 || d2) printf("  %d(%d)-%d odl %.0f przerwa %.0f wyciek %d %d sam %d w pierscieniu %d\n", a, w.B[h1].own, b, dist(c1, c2), mn, d1, d2, d0, w.wPierscieniu(r1, c2));
    }
    printf("mapa %d: par %d, krzyzuje sie %d, przerwa ponizej 900: %d, wyciek %d (w tym sam pierwszy mur %d)\n", m, par, krz, blisko, dz, og);
    printf("najblizej %d\n", naj);
    return sojusz ? dz : krz+dz+blisko;
}
