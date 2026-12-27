#include "sim.h"
#include <cstdio>
int main() {
    static sim::World w;
    int f[4] = {0, 1, 2, 3};
    for (int m = 0; m<4; m++) {
        w.init(m, f, -1, 1);
        for (auto&r : w.R) {
            printf("%d", m);
            for (auto&p : r) printf(" %.0f %.0f", p.x, p.z);
            puts("");
        }
    }
}
