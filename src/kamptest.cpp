// kampania: jak radzi sobie komputer na miejscu gracza z przecietnymi bonusami; kamptest mapa tryb trudnosc razem f0 f1 f2 f3 ziarno
#include "sim.h"
#include "siec.h"
#include <cstdio>
using namespace net;
int main(int c, char**v) {
    static World W;
    net::Przebieg p;
    int a[10] = {};
    for (int i = 1; i<c && i<11; i++) a[i-1] = atoi(v[i]);
    int t = a[2], rz = a[8]*7919+1;
    p.mapa = net::mapaH(a[0]), p.tryb = a[1], p.diff = t<2 ? 0 : t<6 ? 1 : 2, p.seed = rz, p.ludzie = 0;
    for (int i = 0; i<GRM; i++) p.fac[i] = i ? a[4+(i-1)%3+1] : a[4], p.team[i] = i && a[3] ? 2 : 0;
    p.mo[0][M_SILA] = p.mo[0][M_ZDROW] = 5*t, p.mo[0][M_RUDA] = 7*t, p.mo[0][M_DREW] = 5*t, p.mo[0][M_SZK] = 5*t;
    p.mo[0][M_STARTR] = 120*t, p.mo[0][M_BUD] = 4*t, p.mo[0][M_POZ] = t/3;
    p.mo[1][M_SILA] = p.mo[1][M_ZDROW] = t*5-10, p.mo[1][M_RUDA] = p.mo[1][M_DREW] = t*5;
    net::swiatOd(W, p);
    while (!W.over && W.time<3600 && W.pl[0].alive) net::krokSwiata(W, p), W.E.clear();
    printf("mapa %d tryb %d tr %d gracz %d: %s po %d min\n", a[0], a[1], t, a[4], W.over && W.winner == 0 ? "WYGRANA" : W.pl[0].alive
        && !W.over ? "remis" : "porazka", int(W.time/60));
}
