// proba wersji 4.9: kuznia, ulepszenia i moce frakcji
#include "sim.h"
#include <cstdio>
#include <cstdlib>
using namespace sim;
static World w;
static int zle = 0;
#define T(c,...) do{bool k_=(c);zle+=!k_;printf("%s ",k_?"ok ":"ZLE");printf(__VA_ARGS__);puts("");}while(0)
static void start(int a, int b, int tryb = 0, int m = 0) {
    w.tryb = tryb;
    w.MOCE = 0;
    int f[8] = {a, b};
    w.init(m, f, 0, 77);
    for (auto&u : w.U)
        if (u.own == NEU && !tryb) u.on = 0;
    for (auto&o : w.OZ)
        if (o.t >= World::OZ_CHATA)
            for (int z = -2; z <= 2; z++)
                for (int x = -2; x <= 2; x++) w.blk[int(o.p.z/CELL)+z][int(o.p.x/CELL)+x] = 0;
    for (auto&b : w.B)
        if (b.on && b.type == GNI) b.on = 0, w.mark(b.cx, b.cz, BD[GNI].size, 0);
    for (int i = 0; i<2; i++) {
        w.pl[i].human = 1;
        w.pl[i].ore = w.pl[i].wood = 50000;
        w.pl[i].capB = 250;
        w.recount(i);
    }
}

static void idz(float s) {
    for (float t = 0; t<s && !w.over; t += .05f) {
        w.tick(.05f);
        w.E.clear();
    }
}

static int bud(int o, int t) {
    V s = w.pl[o].start;
    int cx = int(s.x/CELL), cz = int(s.z/CELL);
    for (int r = 7; r<24; r++)
        for (int a = -r; a <= r; a++)
            for (int q = 0; q<4; q++) {
                int x = cx+(q<2 ? a : q == 2 ? r : -r), z = cz+(q<2 ? (q ? r : -r) : a);
                if (w.canPlace(o, t, x, z)) {
                    int k = w.addB(o, t, x, z);
                    w.recount(o);
                    return k;
                }
            }
    return -1;
}

static V srodek() {return w.freeNear({w.S*.4f, w.S*.4f}, w.pl[0].start);}  // ile zdrowia zabierze 1 cios a w b
static int cios(int a, int fa, int c) {
    start(fa, fa == 0 ? 1 : 0);
    V p = srodek();
    int i = w.addU(0, a, p), j = w.addU(1, c, {p.x+100, p.z});
    w.U[j].maxhp = w.U[j].hp = 1000000;
    w.U[j].sen = 99;
    w.U[j].stan = 1;
    w.order(i, ATTACK, p, w.uref(j));
    int s = 0;
    for (int k = 0; k<600; k++) {
        w.tick(.05f);
        w.U[j].sen = 99;
        w.E.clear();
    }
    s = 1000000-w.U[j].hp;
    return s;
}


static int bronCios(int a, int fa, int k0, int n) {  // obrazenia od a w INF po wykupieniu n ulepszen od k0
    start(fa, fa == 0 ? 1 : 0);
    for (int i = 0; i<n; i++) w.pl[0].upM[k0+i] = 1;
    V p = srodek();
    int i = w.addU(0, a, p), j = w.addU(1, LORD, {p.x+100, p.z}), h = w.U[j].hp = w.U[j].maxhp = 1000000;
    for (int k = 0; k<6; k++) w.pl[0].upM[k0] |= 0;
    w.order(i, ATTACK, p, w.uref(j));
    for (int k = 0; k<4000; k++) w.U[j].sen = 99, w.U[j].stan = 1, w.tick(.05f), w.E.clear();
    return h-w.U[j].hp;
}
static int pancCios(int n) {
    start(0, 1);
    for (int i = 0; i<n; i++) w.pl[1].upM[UP_PANC+i] = 1;
    V p = srodek();
    int i = w.addU(0, INF, p), j = w.addU(1, LORD, {p.x+100, p.z});
    w.U[j].hp = w.U[j].maxhp = 1000000;
    w.order(i, ATTACK, p, w.uref(j));
    for (int k = 0; k<4000; k++) w.U[j].sen = 99, w.U[j].stan = 1, w.tick(.05f), w.E.clear();
    return 1000000-w.U[j].hp;
}
static V tlum(int o, int n, int t = INF) {  // oddzialy wroga w jednym miejscu, bez wlasnego zdania
    V p = srodek();
    for (int i = 0; i<n; i++) w.oddzial(o, t, {p.x+i*300, p.z});
    return p;
}
static int hp(int o) {int s = 0; for (auto&u : w.U) if (u.on && u.own == o && u.type != WORK) s += u.hp; return s;}
int main() {
    start(0, 1);
    for (auto&b : w.B) if (b.own == 0 && b.type == KOS) b.on = 0;
    T(!w.startB(0, KUZ), "kuznia wymaga koszar");
    bud(0, KOS);
    T(w.startB(0, KUZ), "z koszarami mozna");
    T(!w.badaj(0, UP_BRON), "bez kuzni nie ma ulepszen");
    bud(0, KUZ);
    T(!w.badaj(0, UP_BRON+1), "drugi stopien wymaga pierwszego");
    T(w.badaj(0, UP_BRON) && w.badaj(0, UP_PANC) && w.badaj(0, UP_HARACZ), "bron, pancerze i haracz naraz");
    T(!w.badaj(0, UP_FURIA) && !w.badaj(0, UP_ZIELE) && !w.badaj(0, UP_RUNB), "cudze ulepszenia zamkniete");
    idz(46);
    T(w.upSt(0, UP_BRON) == 1 && w.upSt(0, UP_PANC) == 1 && w.upMa(0, UP_HARACZ) && w.upNast(0, UP_BRON) == UP_BRON+1, "gotowe po czasie");
    start(3, 1);
    T(w.startB(0, KUZ), "orkowie bez koszar");
    int a = bronCios(INF, 0, UP_BRON, 0), b = bronCios(INF, 0, UP_BRON, 3);
    T(b>a*1.24f && b<a*1.6f, "bron +30%%, przez pancerz wiecej: %d -> %d", a, b);
    a = pancCios(0), b = pancCios(3);
    T(b<a*.81f && b>a*.70f, "pancerze -24%%: %d -> %d", a, b);
    a = bronCios(INF, 1, UP_RUNB, 0), b = bronCios(INF, 1, UP_RUNB, 1);
    T(b>a*1.27f && b<a*1.75f, "runiczna bron +35%%, przez pancerz wiecej: %d -> %d", a, b);
    a = bronCios(INF, 3, UP_FURIA, 0), b = bronCios(INF, 3, UP_FURIA, 1);
    T(b>a && b<a*1.2f, "furia ok. +8%%: %d -> %d", a, b);
    start(2, 1);
    w.pl[0].upM[UP_ZIELE] = 1;
    int r = w.pl[0].zeb;
    idz(61);
    T(w.pl[0].zeb-r >= 2*(ZIELR+ZIELD), "ziele daje surowce: %d", w.pl[0].zeb-r);
    static const int M[8] = {PW_OSTRZ, PW_LASKA, PW_PIOR, PW_LODG, PW_PIRO, PW_WIATR, PW_PRZOD, PW_GROZA};
    for (int f = 0; f<4; f++) {
        start(f, f == 1 ? 0 : 1);
        if (f<3) bud(0, MAG);
        T(!w.mocOk(0, PW_OGIEN) && !w.mocOk(0, PW_NIEUM), "frakcja %d: bez deszczu ognia i szkieletow", f);
        int n = 0;
        for (int k : M) n += w.mocOk(0, k);
        T(n == 2 && w.mocOk(0, M[f*2]) && w.mocOk(0, M[f*2+1]), "frakcja %d: dwie wlasne moce", f);
    }
    for (int k : {PW_OSTRZ, PW_PIOR, PW_PIRO, PW_WIATR, PW_GROZA}) {
        start(PD[k].fac, PD[k].fac == 1 ? 0 : 1);
        if (PD[k].fac<3) bud(0, MAG);
        V p = tlum(1, 4);
        int h0 = hp(1);
        float d0 = 0, d1 = 0;
        std::vector<int>I;
        for (size_t i = 0; i<w.U.size(); i++) if (w.U[i].on && w.U[i].own == 1 && w.U[i].type == INF && dist(w.U[i].p, p)<1500) I.push_back((int)i);
        for (int i : I) d0 += dist(w.U[i].p, p);
        bool ok = w.moc(0, k, p);
        idz(3);
        for (int i : I) d1 += dist(w.U[i].p, p);
        int po3 = h0-hp(1);
        idz(9);
        T(ok && (k == PW_GROZA ? d1>d0+I.size()*350 : hp(1)<h0), "%s: ranny %d z %d (po 3 s %d), odleglosc %.0f -> %.0f", PD[k].n, h0-hp(1), h0, po3, d0/I.size(), d1/I.size());
    }
    start(0, 1);
    bud(0, MAG);
    int cel = bud(1, DOM), hb = w.B[cel].hp;
    w.moc(0, PW_OSTRZ, w.B[cel].p);
    idz(8);
    T(!w.B[cel].on || w.B[cel].hp<hb, "ostrzal kruszy budynki: %d -> %d", hb, w.B[cel].on ? w.B[cel].hp : 0);
    start(0, 1);
    bud(0, MAG);
    V p = tlum(0, 1);
    int i0 = -1;
    for (size_t i = 0; i<w.U.size(); i++) if (w.U[i].on && !w.U[i].own && w.U[i].type == INF && (i0<0 || dist(w.U[i].p, p)<dist(w.U[i0].p, p))) i0 = (int)i;
    w.moc(0, PW_LASKA, p);
    int h0 = w.U[i0].hp;
    w.hurt(w.uref(i0), 40, 1, 0);
    T(h0-w.U[i0].hp == 20, "Laska Innosa polowi rany: %d", h0-w.U[i0].hp);
    idz(16);
    h0 = w.U[i0].hp, w.hurt(w.uref(i0), 40, 1, 0);
    T(h0-w.U[i0].hp == 40, "i mija po 15 s: %d", h0-w.U[i0].hp);
    start(1, 0);
    bud(0, MAG);
    w.moc(0, PW_LODG, srodek());
    int lod = 0;
    for (auto&u : w.U) lod += u.on && !u.own && u.type == GOLEM && rodzG(u.wz) == 2;
    T(lod == 3, "trzy lodowe golemy: %d", lod);
    idz(62);
    T(!w.count(0, GOLEM, 0), "znikaja po minucie");
    start(3, 0);
    w.moc(0, PW_PRZOD, srodek());
    T(w.count(0, ORKN, 0) == 6, "szesciu przodkow: %d", w.count(0, ORKN, 0));
    start(2, 1);
    T(!w.mocOk(0, PW_GWARD), "straz wymaga Chaty Guru");
    bud(0, MAG);
    T(w.moc(0, PW_GWARD, w.pl[0].start) && w.count(0, ELITA, 0) == 4, "straz bez Y'Beriona: %d", w.count(0, ELITA, 0));
    int w0 = 0;
    for (auto&u : w.U) if (u.on && !u.own && u.type == ELITA) for (auto&q : w.B) w0 += q.on && u.p.x>q.cx*CELL && u.p.x<(q.cx+BD[q.type].size)*CELL && u.p.z>q.cz*CELL && u.p.z<(q.cz+BD[q.type].size)*CELL;
    T(!w0, "stoi obok swiatyni, nie w srodku (%d)", w0);
    start(0, 1);
    bud(0, MAG);
    p = tlum(1, 3);
    h0 = hp(1);
    w.moc(0, PW_DEMON, p);
    idz(12);
    T(hp(1)<h0*.75f, "demon w 12 s zabral %d z %d", h0-hp(1), h0);
    printf("bledow: %d\n", zle);
    return zle;
}
