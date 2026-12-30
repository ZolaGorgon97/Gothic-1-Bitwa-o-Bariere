// ile budynkow miesci sie w strefie jednej twierdzy przy rozsadnym ukladaniu (rzedami, od twierdzy)
#include "sim.h"
#include <cstdio>
#include <algorithm>
using namespace sim;
static World w;
int main() {
    int suma = 0, naj = 99, n = 0;
    for (int m = 0; m<4; m++)
        for (int sd = 1; sd <= 4; sd++) {
            int f[8] = {0, 1, 2, 3, 0, 1, 2, 3};
            w = World(); w.init(m, f, 0, sd*31);
            int h = 0; while (!(w.B[h].on && w.B[h].own == 0 && w.B[h].type == HQ)) h++;
            V c = w.B[h].p; int ile = 0;
            static const int BU[] = {KOP, LES, KOS, MAG, KUZ, KOS, KOP, LES, WIE, WIE, MAG, KOP};
            for (int k = 0; k<60; k++) {  // najpierw typowa baza, potem same domy
                int t = k<11 ? BU[k] : DOM; float bd = 1e9f; int bx = -1, bz = 0;
                for (int z = 1; z<w.G-10; z++) for (int x = 1; x<w.G-10; x++) {
                    V q{(x+2)*200.f, (z+2)*200.f}; float d = dist(q, c);
                    if (d<bd && d<5200 && w.canPlace(0, t, x, z)) bd = d, bx = x, bz = z;
                }
                if (bx<0) continue;
                w.wytnij(bx, bz, BD[t].size); w.addB(0, t, bx, bz); ile++;
            }
            suma += ile; naj = std::min(naj, ile); n++;
        }
    printf("w strefie: srednio %d, najmniej %d\n", suma/n, naj);
}
