// zadania na mapie w meczach komputera z komputerem: ile razy, kto wygral, straty; zadtest mapa seed
#include <cstdio>
#include <cstdlib>
#include "sim.h"
using namespace sim;
int main(int c, char**v) {
    int m = atoi(v[1]), s = atoi(v[2]);
    static World W;
    int f[8] = {0, 1, 2, 3, 0, 1, 2, 3}, n = 0, k[4] = {}, r = 0;
    W.init(m, f, -1, s);
    float t0 = 0;
    V a{};
    while (W.time<2400 && !W.over) {
        W.tick(1/30.f);
        for (auto&e : W.E)
            if (e.k == EV_ZAD) {
                if (e.a<10) t0 = W.time, a = e.p, n++, printf("m%d %4.0f %s", m, W.time, e.a == 1 ? "konwoj" : e.a == 2 ? "troll " : e.a == 3 ? "krolowa" : "cieniostwor");
                else if (e.a == 21) r++;
                else printf(" -> gracz %d po %.0f s, przeszedl %.0f\n", e.b, W.time-t0, dist(a, e.p));
            }
        W.E.clear();
    }
    printf("\nm%d KONIEC %.0f wygral %d, zadan %d, tragarzy %d\n", m, W.time, W.winner, n, r);
}
