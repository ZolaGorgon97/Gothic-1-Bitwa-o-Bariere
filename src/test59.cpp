// komputer dobiera jednostki pod wojsko, ktore widzial
#include "sim.h"
#include <cstdio>
using namespace sim;
static World w;
static int zle = 0;
#define T(c,...) do{bool k_=(c);zle+=!k_;printf("%s ",k_?"ok ":"ZLE");printf(__VA_ARGS__);puts("");}while(0)
static void ile(int*n) {
    for (int i = 0; i<9; i++) n[i] = 0;
    for (int i = 0; i<4000; i++) n[w.dobierz(0, {{INF, .2f}, {ARCH, .25f}, {BEAST, .15f}, {GUARD, .28f}, {LORD, .12f}})]++;
}
int main() {
    int f[8] = {0, 1}, a[9], b[9];
    w.MOCE = 0;
    for (int d = 0; d<3; d++) {
        w.init(0, f, -1, 5, d);
        ile(a);
        T(a[INF]>680 && a[INF]<920 && a[LORD]>400 && a[LORD]<560, "trudnosc %d, nic nie widzial: zwykle szanse (%d %d %d %d %d)", d, a[INF], a[ARCH], a[BEAST], a[GUARD], a[LORD]);
        int kontra[4][2] = {{LORD, ARCH}, {MAGE, BEAST}, {INF, GUARD}, {ARCH, BEAST}};
        for (auto&k : kontra) {
            for (float&x : w.pl[0].widz) x = 0;
            w.pl[0].widz[k[0]] = 20;
            ile(b);
            T(d ? b[k[1]]>a[k[1]]*(d == 1 ? 1.3f : 1.6f) : abs(b[k[1]]-a[k[1]])<130, "  trudnosc %d, wrog %d: kontra %d z %d na %d", d, k[0], k[1], a[k[1]], b[k[1]]);
        }
    }
    // widzi tylko to, co podeszlo
    w.init(0, f, -1, 5, 2);
    for (auto&u : w.U) if (u.own == 1) u.on = 0;
    V s = w.pl[0].start, e = w.pl[1].start;
    w.oddzial(1, LORD, e);
    w.zwiad(0);
    T(!w.pl[0].widz[LORD], "dalekiego wojska nie zna");
    w.oddzial(1, LORD, w.freeNear({s.x+1500, s.z+1500}, s));
    w.zwiad(0);
    float x = w.pl[0].widz[LORD];
    T(x>1, "bliskie zobaczyl (%.1f)", x);
    for (auto&u : w.U) if (u.own == 1) u.on = 0;
    for (int i = 0; i<120; i++) w.zwiad(0);
    T(w.pl[0].widz[LORD]<x*.3f && w.pl[0].widz[LORD]>0, "po 2 minutach pamiec blaknie (%.2f)", w.pl[0].widz[LORD]);
    printf("bledow %d\n", zle);
    return zle;
}
