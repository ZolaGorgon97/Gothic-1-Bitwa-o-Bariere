// test56: mecz bez murow i bez zadan dodatkowych
#include "sim.h"
#include <cstdio>
#include <memory>
using namespace sim;
static int zle = 0;
#define T(c, ...) do {bool q_ = (c); printf(q_ ? "ok  " : "ZLE "), printf(__VA_ARGS__), puts(""), zle += !q_;} while (0)
struct Wy{int mury = 0, zad = 0, reczne = 0; float t = 0;};
static Wy graj(int bez, int m, unsigned z) {
    auto w = std::make_unique<World>();
    w->BEZM = bez&1, w->BEZZ = bez>>1&1;
    int f[8] = {0, 1, 2, 3};
    w->init(m, f, -1, z);
    Wy r;
    for (int k = 0; k<30*1500 && !w->over; k++) {
        w->tick(1/30.f);
        for (auto&e : w->E) r.zad += e.k == EV_ZAD;
        w->E.clear();
        if (k%30 == 0) for (auto&b : w->B) r.mury += b.on && murow(b.type);
        if (k == 30*60) {
            for (size_t i = 0; i<w->B.size(); i++) if (w->B[i].on && w->B[i].own == 0 && w->B[i].type == HQ) {
                int a = w->pl[0].ore, d = w->pl[0].wood;
                w->pl[0].ore = w->pl[0].wood = 9000;
                r.reczne += w->stawMury(0, (int)i);
                if (!r.reczne && w->pl[0].ore != 9000) r.reczne = -1;
                w->B[i].murT = -1, w->pl[0].ore = a, w->pl[0].wood = d;
                break;
            }
        }
    }
    r.t = w->time;
    return r;
}
int main() {
    Wy a = graj(0, 3, 5), b = graj(1, 3, 5), c = graj(2, 3, 5), d = graj(3, 3, 5);
    for (unsigned z = 6; z<9 && (!a.mury || !c.mury); z++) {  // nie w kazdym meczu komputer zdazy z murami
        if (!a.mury) a.mury += graj(0, 3, z).mury;
        if (!c.mury) c.mury += graj(2, 3, z).mury;
    }
    T(a.mury>0 && a.zad>0 && a.reczne == 1, "wszystko wlaczone: mury %d, zdarzenia zadan %d", a.mury, a.zad);
    T(!b.mury && b.zad>0 && !b.reczne, "bez murow: mury %d, zadania %d, przycisk %d", b.mury, b.zad, b.reczne);
    T(c.mury>0 && !c.zad && c.reczne == 1, "bez zadan: mury %d, zadania %d", c.mury, c.zad);
    T(!d.mury && !d.zad, "bez obu: mury %d, zadania %d", d.mury, d.zad);
    printf("bledow %d\n", zle);
    return zle;
}
