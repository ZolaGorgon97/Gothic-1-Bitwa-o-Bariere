// ile surowcow zbiera sama kwatera i jedna kopalnia przez 5 minut
#include SIMH
#include <cstdio>
#include <cstdlib>
using namespace sim;
static World w;
int main(int c, char**v) {
    int f[4] = {3, 0, 1, 2};
    double su = 0, sd = 0;
    int n = 0;
    for (int m = 0; m<5; m++)
        for (int s = 1; s <= 3; s++) {
            w.init(m, f, 0, s*13+m);
            w.MOCE = 0;
#ifdef NOWY
            if (c>1) w.RUDT = atof(v[1]);
            if (c>2) w.RUDW = atoi(v[2]);
            if (c>3)
                for (auto&b : w.B)
                    if (b.own == 0) b.lvl = 1;
#endif
            int r = w.pl[0].ore, d = w.pl[0].wood;
            for (int t = 0; t<30*300; t++) {
                for (int i = 1; i<w.np; i++) w.pl[i].think = 99;
                w.tick(1/30.f);
                w.E.clear();
            }
            su += w.pl[0].ore-r;
            sd += w.pl[0].wood-d;
            n++;
        }
    printf("%s %s: ruda %.0f, drewno %.0f na minute\n", NAZWA, c>1 ? v[1] : "", su/n/5, sd/n/5);
}
