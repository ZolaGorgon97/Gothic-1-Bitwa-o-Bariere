// ognisty jaszczur: gdzie stoi, czy jest po rowno, ile oddzialow go pokonuje, nagroda, wolne zloze
#include "sim.h"
#include <cstdio>
using namespace sim;
static World W;
int main() {
    setvbuf(stdout, 0, _IONBF, 0);
    int zle = 0, f[8] = {0, 1, 2, 3, 0, 1, 2, 3};
    for (int m = 0; m<9; m++) {
        W.init(m, f, 0, 5);
        int n = 0;
        printf("mapa %d graczy %d zloz %zu:", m, W.np, W.O.size());
        for (auto&u : W.U)
            if (u.on && u.ogn) {
                float d = 1e9f, o = 1e9f;
                for (int i = 0; i<W.np; i++) d = std::min(d, dist(u.p, W.pl[i].start));
                for (auto&q : W.O) o = std::min(o, dist(u.p, q.p));
                printf(" [od bazy %.0f, od zloza %.0f]", d, o);
                if (o>1100) zle++, printf(" ZLE daleko od zloza");
                n++;
            }
        printf(" jaszczurow %d\n", n);
        if (!n) zle++, puts("ZLE brak jaszczura");
    }
    for (int fr = 0; fr<4; fr++)
        for (int t : {INF, ARCH, GUARD, MAGE})
            for (int ile = 1; ile<5; ile++) {
                int g[8] = {fr, (fr+1)&3, 2, 3};
                W.init(0, g, 0, 5);
                W.wolna = 1;
                int j = -1;
                for (size_t i = 0; i<W.U.size(); i++) if (W.U[i].on && W.U[i].ogn) j = (int)i;
                if (j<0) return printf("ZLE\n"), 1;
                V c = W.U[j].p;
                for (auto&u : W.U) if (u.on && !u.ogn) u.on = 0;
                int a = 0, r0 = W.pl[0].ore;
                for (int k = 0; k<ile; k++)
                    for (int i : W.sklad(W.oddzial(0, t, {c.x+(k-1.5f)*600, c.z+1500}))) W.order(i, AMOVE, c), a++;
                float s = 0;
                while (s<120 && W.U[j].on) {
                    W.tick(1/30.f), s += 1/30.f, W.E.clear();
                    int z = 0;
                    for (auto&u : W.U) z += u.on && u.own == 0 && u.type == t;
                    if (!z) break;
                }
                int z = 0;
                for (auto&u : W.U) z += u.on && u.own == 0 && u.type == t;
                bool ok = !W.U[j].on;
                if (ok || ile == 4) {
                    printf("frakcja %d typ %d: %s przy %d oddz., zostalo %d z %d po %.0f s, ruda +%d, wolne %d\n", fr, t, ok ? "pokonany" : "NIEpokonany", ile, z, a, s, W.pl[0].ore-r0, !W.pilnowane(c));
                    if (ok && (W.pl[0].ore-r0<World::OGNN || W.pilnowane(c))) zle++, puts("ZLE nagroda");
                    break;
                }
            }
    printf("bledow %d\n", zle);
}
