// proba zapisu i powtorki: zapistest mapa tryb ziarno minuty. Zapis w polowie, wczytanie, gra dalej i powtorka od
// zera
#include "sim.h"
#include "siec.h"
#include <cstdio>
using namespace net;
static World A, B;
int main(int c, char**v) {
    setvbuf(stdout, 0, _IONBF, 0);
    Rowno rr;
    Przebieg p;
    int m = atoi(v[1]);
    p.mapa = mapaH(m);
    p.tryb = atoi(v[2]);
    p.seed = atoi(v[3]);
    int ile = atoi(v[4])*2400, zle = 0;
    p.ludzie = 1;
    if (getenv("BEZ")) p.bez = atoi(getenv("BEZ"));
    for (int i = 0; i<GRM; i++) p.fac[i] = (i+p.seed)&3;
    swiatOd(A, p);
    srand(p.seed);  // gracz 0 jest czlowiekiem: wydaje proste rozkazy, zeby powtorka miala co odtwarzac
    auto gracz = [&](World&W, Przebieg&q) {
        if (q.krok%44) return;
        Roz r;
        int e = q.krok/44;
        static const int BU[6] = {KOP, DOM, LES, KOS, DOM, MAG};
        int g = W.gotowa(0);
        if (g >= 0) {
            int b = W.B[g].bJob;
            for (int k = 0; k<300; k++) {
                int x = int(W.pl[0].start.x/CELL)-16+rand()%32, z = int(W.pl[0].start.z/CELL)-16+rand()%32;
                if (!W.canPlace(0, b, x, z)) continue;
                r.typ = R_STAW, r.a = x, r.b = z, r.c = b;
                break;
            }
            if (r.typ != R_STAW) return;
        } else if (e%3 == 0) r.typ = R_BUDUJ, r.a = BU[e/3%6], r.b = -1;
        else if (e%3 == 1) r.typ = R_SZKOL, r.a = INF, r.b = -1;
        else {
            r.typ = R_ROZKAZ;
            r.a = AMOVE;
            r.p = {W.S*.5f, W.S*.5f};
            for (size_t i = 0; i<W.U.size() && r.u.size()<60; i++)
                if (W.U[i].on && !W.U[i].own && W.U[i].type != WORK && !W.U[i].dom) r.u.push_back(W.uref((int)i));
        }
        q.zapisz(0, r);
        wykonaj(W, 0, r);
    };
    if (getenv("ZOLA")) {
        Roz r;
        r.typ = R_KOD, r.a = 4;
        const int po = A.pl[0].pop;
        p.zapisz(0, r);
        bool ok = wykonaj(A, 0, r);
        int j = -1;
        for (size_t i = 0; i<A.U.size(); i++) if (A.U[i].on && A.U[i].ogn == 2) j = (int)i;
        A.recount(0);
        printf("ZOLA ok=%d zdrowie %d wlasciciel %d populacja %d -> %d\n", ok, j<0 ? 0 : (int)A.U[j].hp, j<0 ? -1 : A.U[j].own, po, A.pl[0].pop);
        if (!ok || j<0 || A.pl[0].pop != po) zle++, puts("ZLE bestia");
    }
    for (int k = 0; k<ile/2; k++) gracz(A, p), krokSwiata(A, p);
    std::string t = plikZ(p, &A, "widok");
    Plik f;
    int w = plikO(t, f);
    if (w || !wczytajSwiat(B, f) || f.widok != "widok") printf("ZLE wczytanie %d\n", w), zle++;
    // uszkodzony plik nie moze przejsc
    printf("zapis %zu KB, jednostek %zu, rozkazow %zu\n", t.size()/1024, A.U.size(), p.w.size());
    for (int k = 0; k<30; k++) {
        std::string u = t;
        if (k<10) u.resize(rand()%u.size());
        else u[rand()%u.size()] ^= 1+rand()%255;
        Plik g;
        if (!plikO(u, g)) printf("ZLE uszkodzony przeszedl %d\n", k), zle++;
    }
    Przebieg q = f.p;
    for (int k = ile/2; k<ile; k++) {
        int s = rand();
        srand(s), gracz(A, p), krokSwiata(A, p);
        srand(s), gracz(B, q), krokSwiata(B, q);
        if (A.odcisk() != B.odcisk()) {
            printf("ZLE rozjazd po wczytaniu, krok %d\n", k);
            zle++;
            break;
        }
        A.E.clear();
        B.E.clear();
    }  // powtorka od zera z samych rozkazow
    Zap z;
    p.pisz(z);
    Odc o(z.s);
    Przebieg r, x;
    if (!r.czytaj(o)) puts("ZLE przebieg"), zle++;
    x = r;
    x.w.clear();
    x.kon.clear();
    x.krok = 0;
    swiatOd(B, x);
    size_t n = 0;
    while (x.krok<r.krok) {
        for (; n<r.w.size() && r.w[n].krok == x.krok; n++) wykonaj(B, r.w[n].kto, r.w[n].r);
        krokSwiata(B, x);
        B.E.clear();
    }
    if (B.odcisk() != A.odcisk() || x.kon != r.kon) puts("ZLE powtorka inna"), zle++;
    printf("mapa %d tryb %d czas %.0f s koniec %d powtorka %zu KB: bledow %d\n", m, p.tryb, A.time, (int)A.over,
        z.s.size()/1024, zle);
    return zle;
}
