// pomiar szybkosci zasad: pomiar mapa ziarno minuty ; ile mikrosekund trwa krok przy duzej liczbie jednostek i odcisk stanu
#include "sim.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
int main(int c, char**v) {
    static sim::World w;
    int f[8] = {0, 1, 2, 3, 0, 1, 2, 3};
    w.init(atoi(v[1]), f, -1, atoi(v[2]));
    int n = int(atof(v[3])*60/.025f);
    double naj = 0, suma = 0, okno = 0;
    int mj = 0, mo = 0;
    for (int i = 0; i<n && !w.over; i++) {
        auto a = std::chrono::steady_clock::now();
        w.tick(.025f);
        w.E.clear();
        double d = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now()-a).count();
        suma += d, okno += d;
        if (i%400 == 399) {
            int j = 0;
            for (auto&u : w.U) j += u.on;
            if (okno/400>naj) naj = okno/400, mj = j;
            okno = 0;
            mo = std::max(mo, j);
        }
    }
    printf("mapa %s: %.0f s gry, srednio %.0f us/krok, najgorsze 10 s %.0f us/krok (jednostek %d, najwiecej %d), odcisk %08x\n", v[1], w.time, suma/(w.time/.025), naj, mj, mo, (unsigned)w.odcisk());
}
