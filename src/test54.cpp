// proba murow dwoch twierdz obok siebie: nic sie nie naklada, bramy sa drozne, luke po upadku sasiada mozna domurowac
#include "sim.h"
#include <cstdio>
#include <cstdlib>
#include <set>
#include <vector>
using namespace sim;
static World w;
static int zle = 0;
#define T(c,...) do{bool k_=(c);zle+=!k_;printf("%s ",k_?"ok ":"ZLE");printf(__VA_ARGS__);puts("");}while(0)
[[maybe_unused]] static void idz(float s) {for (float t = 0; t<s; t += .05f) w.tick(.05f), w.E.clear();}
static int czesci(int r, int t = -1) {int n = 0; for (auto&b : w.B) n += b.on && murow(b.type) && b.hq == r && (t<0 || b.type == t); return n;}
// zalewanie od punktu: bram = 0 brama tez zatrzymuje; zwraca liczbe pol i czy woda dotarla do brzegu wolnego terenu z dala od twierdz
static std::vector<char>zal;
static std::vector<int>skad;
static void zalej(V od, bool bram) {
    zal.assign(w.G*w.G, 0);
    skad.assign(w.G*w.G, -1);
    std::vector<int>q;
    auto wolne = [&](int x, int z) {int b = w.in(x, z) ? w.blk[z][x] : 2; return b != 2 && b != 3 && b != 9 && b != 4 && (bram || b != 5);};
    int x0 = int(od.x/CELL), z0 = int(od.z/CELL);
    q.push_back(z0*w.G+x0);
    zal[q[0]] = 1;
    for (size_t i = 0; i<q.size(); i++) {
        int x = q[i]%w.G, z = q[i]/w.G;
        for (int d = 0; d<4; d++) {
            int a = x+(d == 0)-(d == 1), b = z+(d == 2)-(d == 3);
            if (wolne(a, b) && !zal[b*w.G+a]) zal[b*w.G+a] = 1, skad[b*w.G+a] = q[i], q.push_back(b*w.G+a);
        }
    }
}
static bool mokre(V p) {
    int x = int(p.x/CELL), z = int(p.z/CELL);
    return w.in(x, z) && zal[z*w.G+x];
}
// ktoredy: idzie sladem zalewania z dalekiego pola do srodka i podaje miejsce przejscia przez pierscien
static void ktoredy(int r1, int r2, V c, V c2) {
    for (int i = 0; i<w.G*w.G; i++) {
        V p{(i%w.G+.5f)*CELL, (i/w.G+.5f)*CELL};
        if (!zal[i] || dist(p, c)<7600 || dist(p, c2)<7600) continue;
        for (int q = i; q >= 0; q = skad[q]) {
            V e{(q%w.G+.5f)*CELL, (q/w.G+.5f)*CELL};
            if (!w.wPierscieniu(r1, e) && !w.wPierscieniu(r2, e)) continue;
            printf("    przejscie w %.0f %.0f (od twierdz %.0f %.0f)\n", e.x, e.z, dist(e, c), dist(e, c2));
            for (auto&m : w.murP) if (dist(m.p, e)<750) printf("      hq%d typ %d d %.0f kat %.2f stoi %d pom %d rog %d\n", m.hq == r1 ? 1 : 2, m.t, dist(m.p, e), m.a, w.gb(m.b) != 0, m.pom, m.z != 0);
            for (int z = -3; z<4; z++) {printf("      "); for (int x = -3; x<4; x++) printf("%d ", w.blk[q/w.G+z][q%w.G+x]); puts("");}
            return;
        }
    }
}
int main(int ac, char**av) {
    int m0 = ac>1 ? atoi(av[1]) : 0, wt = ac>2, wdz = 0, wpr = 0, wbr = 0, prob = 0, wspolne = 0, wsrodku = 0, dziury = 0, razem = 0, bezbr = 0, drozne = 0, luka = 0, nakl = 0, wrog = 0;
    for (int k = 0; k<12; k++) {
        float d = (wt ? 4450 : 3600)+k*560;
        int f[8] = {k%4, (k+1)%4};
        w.tryb = 0;
        w.MOCE = 0;
        w.init(m0, f, 0, 77+k);
        for (auto&u : w.U) u.on = 0;
        for (int i = 0; i<2; i++) w.pl[i].human = 1, w.pl[i].ore = w.pl[i].wood = 90000;
        int h = -1, h2 = -1, s = BD[HQ].size;
        for (size_t i = 0; i<w.B.size(); i++) if (w.B[i].on && w.B[i].own == 0 && w.B[i].type == HQ) h = (int)i;
        V c = w.B[h].p;
        for (int q = 0; q<144 && h2<0; q++) {
            float a = q*.1309f+k;
            int x = int((c.x+sinD(a)*d)/CELL), z = int((c.z+cosD(a)*d)/CELL);
            bool ok = 1;
            for (int i = -s/2-1; i <= s/2+1; i++) for (int j = -s/2-1; j <= s/2+1; j++) ok = ok && w.in(x+i, z+j) && w.blk[z+j][x+i] <= 1;
            if (ok) h2 = w.addB(wt || k%4 == 3 ? 1 : 0, HQ, x-s/2, z-s/2);
        }
        if (h2<0) continue;
        prob++;
        w.B[h2].hp = w.B[h2].maxhp;
        const int o2 = w.B[h2].own, r1 = w.bref(h), r2 = w.bref(h2);
        w.budujMury(h);
        zalej(w.freeNear({c.x+700, c.z+700}, c), 0);  // jeden pierscien sam: czy w ogole szczelny
        auto daleko = [&] {
            int n = 0;
            for (int z = 0; z<w.G; z++)
                for (int x = 0; x<w.G; x++) {
                    V p{(x+.5f)*CELL, (z+.5f)*CELL};
                    n += zal[z*w.G+x] && dist(p, c)>7600 && dist(p, w.B[h2].p)>7600;
                }
            return n;
        };
        bool szcz1 = !daleko();
        w.budujMury(h2);
        V c2 = w.B[h2].p;
        if (o2) {  // wrog: mury sie nie lacza, ale nie wchodza na siebie
            std::set<int>A, B;
            for (auto&p : w.murP) if (w.gb(p.b)) w.polaMuru(p.t, p.p, p.a, [&](int x, int z) {(p.hq == r1 ? A : B).insert(z*4096+x);});
            for (int q : A) wspolne += (int)B.count(q);
            wrog++;
            // oba pierscienie cale, a przerwa miedzy nimi drozna
            float mn = 1e9f;
            for (auto&p : w.murP) for (auto&q : w.murP) if (p.hq == r1 && q.hq == r2 && w.gb(p.b) && w.gb(q.b)) mn = std::min(mn, dist(p.p, q.p));
            zalej(w.freeNear({c2.x+1300, c2.z}, c2), 0);
            bool d2 = daleko()>0 || mokre(w.freeNear({c.x+1300, c.z}, c));
            zalej(w.freeNear({c.x+1300, c.z}, c), 0);
            bool d1 = daleko()>0;
            wdz += d1+d2, wpr += mn<900, wbr += !czesci(r1, BRA) || !czesci(r2, BRA);
            int bez = 0;
            for (auto&p : w.murP) bez += !w.gb(p.b);
            printf("  wrog k %d odl %.0f: przerwa %.0f, dziura %d %d (sam %d), niepostawionych %d\n", k, dist(c, c2), mn, d1, d2, !szcz1, bez);
            continue;
        }
        for (auto&p : w.murP) {
            if (!w.gb(p.b)) {nakl++; continue;}
            int y = p.hq == r1 ? r2 : r1;
            V t{cosD(p.a), -sinD(p.a)};
            if (w.wPierscieniu(y, p.p) || (w.wPierscieniu(y, {p.p.x+t.x*240, p.p.z+t.z*240}) || w.wPierscieniu(y, {p.p.x-t.x*240, p.p.z-t.z*240}))) wsrodku++, printf("  k %d: czesc typ %d w kole sasiada z %d\n", k, p.t, p.z != 0);
        }
        bezbr += !czesci(r1, BRA) && !czesci(r2, BRA);
        zalej(w.freeNear({c.x+700, c.z+700}, c), 0);
        V p2 = w.freeNear({c2.x+700, c2.z+700}, c2);
        int n = daleko();
        bool lacz = mokre(p2);
        razem += lacz;
        if (!lacz) printf("  mapa %d k %d odl %.0f: twierdze rozdzielone\n", m0, k, dist(c, c2));
        if (!lacz) zalej(p2, 0), n += daleko();
        if (n && szcz1) dziury++, printf("  mapa %d k %d odl %.0f: dziura na zewnatrz (%d pol)\n", m0, k, dist(c, c2), n), ktoredy(r1, r2, c, c2);
        zalej(w.freeNear({c.x+700, c.z+700}, c), 1);
        drozne += daleko()>0;
        int r, dd;
        w.murKoszt(h2, r, dd);
        if (r) zle++, printf("  k %d naprawa bez wylomu %d\n", k, r);
        w.hurt(r1, 9999999, 0, 0);
        w.tick(.05f);
        w.murKoszt(h2, r, dd);
        w.budujMury(h2);
        zalej(w.freeNear({c2.x+700, c2.z+700}, c2), 0);
        int c0 = 0;
        for (int z = 0; z<w.G; z++) for (int x = 0; x<w.G; x++) c0 += zal[z*w.G+x] && dist({(x+.5f)*CELL, (z+.5f)*CELL}, c2)>7600;
        if (c0) luka++, printf("  k %d po upadku sasiada i naprawie za %d zostala dziura %d pol\n", k, r, c0), ktoredy(r1, r2, c, c2);
    }
    T(prob>3, "ustawien: %d, w tym z wrogiem %d", prob, wrog);
    T(!wdz && !wpr && !wbr, "mury wrogow: dziur %d, za malych przerw %d, bez bramy %d", wdz, wpr, wbr);
    T(!wspolne, "wspolnych pol z murem wroga: %d", wspolne);
    T(!wsrodku && (wt || nakl>0), "czesci muru w kole sasiada: %d, usunietych %d", wsrodku, nakl);
    T(razem >= prob-wrog-1, "z twierdzy do twierdzy bez bramy: %d z %d", razem, prob-wrog);
    T(!dziury, "dziur we wspolnym obrysie: %d", dziury);
    T(!bezbr, "par twierdz bez zadnej bramy: %d", bezbr);
    T(drozne == prob-wrog, "wyjscie przez bramy: %d", drozne);
    T(!luka, "po upadku sasiada naprawa domyka pierscien: %d dziur", luka);
    printf("bledow %d\n", zle);
    return zle;
}
