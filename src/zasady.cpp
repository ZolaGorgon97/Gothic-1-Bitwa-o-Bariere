// szybki test zasad 3.8: kolejki, szyk, kontry, Sniacy, ulepszenia, wieza Xardasa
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

int main() {
    {
        int m[2];
        for (int q = 0; q<2; q++) {
            start(0, 1);
            int k = bud(0, WIE);
            w.B[k].age = 9;
            if (q) {
                int o0 = w.pl[0].ore;
                T(w.ulepsz(0, k) && !w.ulepsz(0, k) && w.pl[0].ore == o0-WMR, "mag na wiezy kosztuje %d rudy", WMR);
                idz(WMT+.5f);
                T(w.B[k].lvl == 1 && !w.ulepsz(0, k), "mag stoi na wiezy");
            }
            V c = w.B[k].p;
            auto id = w.sklad(w.oddzial(1, GUARD, w.freeNear({c.x+900, c.z+900}, c)));
            for (int i : id) w.U[i].hp = w.U[i].maxhp = 100000, w.U[i].sen = 99;
            int s0 = 0, s1 = 0;
            for (int k2 = 0; k2<400; k2++) {
                for (int i : id) w.U[i].sen = 99;
                w.tick(.05f);
                w.E.clear();
            }
            for (int i : id) s1 += 100000-w.U[i].hp;
            m[q] = s1-s0;
        }
        T(m[1]>m[0]*3/2, "wieza z magiem: obrazenia %d zamiast %d w 20 s", m[1], m[0]);
    }
    {  // osady: do srodka kazdej da sie wejsc, a palisada zatrzymuje
        int os = 0, zle = 0, dziur = 0;
        for (int m = 0; m<GOT; m++) {
            int f[8] = {0, 1, 2, 3, 0, 1, 2, 3};
            w.init(m, f, 0, 7);
            std::vector<char>d(w.G*w.G, 0);
            std::vector<int>q{int(w.pl[0].start.z/CELL+6)*w.G+int(w.pl[0].start.x/CELL+6)};
            for (int r = 3; w.blk[q[0]/w.G][q[0]%w.G] && r<12; r++) q[0] = int(w.pl[0].start.z/CELL+r)*w.G+int(w.pl[0].start.x/CELL+r);
            d[q[0]] = 1;
            for (size_t i = 0; i<q.size(); i++)
                for (int k = 0; k<4; k++) {
                    int a = q[i]%w.G+(k == 0)-(k == 1), b = q[i]/w.G+(k == 2)-(k == 3);
                    if (w.in(a, b) && !d[b*w.G+a] && w.blk[b][a] != 9 && w.blk[b][a] != 2) d[b*w.G+a] = 1, q.push_back(b*w.G+a);
                }
            for (int i = 0; i<NB_[m]; i++) {
                const float*b = KBI[m]+i*5;
                if (b[4]<-9) continue;
                os++;
                zle += !d[int(b[1]/CELL)*w.G+int(b[0]/CELL)];
                for (int k = 0; k<100; k++) {  // obwod poza bramami jest szczelny
                    float a = k*.0628318f, g = fabsf(remainderf(a-b[4], 3.14159265f));
                    if (g<.46f) continue;
                    bool m9 = 0;
                    for (float r = 1080; r<1330; r += 25)
                        m9 |= w.blk[int((b[1]+cosf(a)*r)/CELL)][int((b[0]+sinf(a)*r)/CELL)] == 9;
                    dziur += !m9;
                }
            }
        }
        T(os>10 && !zle && !dziur, "osady: %d, odcietych %d, dziur w palisadach %d", os, zle, dziur);
    }
    {  // pojedyncze starcie jest losowe, wiec liczy sie srednia z 36: 18 miejsc w obie strony
        float sa = 0, sb = 0, sm = 1e9f;
        int sn = 0;
        for (int st : {1, -1})
        for (int pr = 0; pr<18; pr++) {
        start(0, 1);
        for (auto&u : w.U) u.on = 0;
        static const float MX[6][2] = {{.4f, .4f}, {.33f, .5f}, {.6f, .6f}, {.67f, .5f}, {.5f, .3f}, {.5f, .7f}};
        V p = w.freeNear({w.S*MX[pr%6][0], w.S*MX[pr%6][1]+(pr/6-1)*700.f}, w.pl[0].start);
        w.T.clear();  // czysty plac: na srodku mapy moga rosnac drzewa biomu
        for (int z = 0; z<w.G; z++)
            for (int x = 0; x<w.G; x++)
                if (dist({x*CELL*1.f, z*CELL*1.f}, p)<2600) w.blk[z][x] = 0;
        auto a = w.sklad(w.oddzial(0, GUARD, {p.x-450.f*st, p.z})),
            b = w.sklad(w.oddzial(1, INF, {p.x+450.f*st, p.z}));
        for (int i : a) w.U[i].hp = w.U[i].maxhp = 60000, w.order(i, AMOVE, {p.x+2000.f*st, p.z});
        for (int i : b) w.U[i].hp = w.U[i].maxhp = 30000, w.order(i, AMOVE, {p.x-2000.f*st, p.z});
        auto sr = [&](std::vector<int>&x) {
            float c = 0;
            for (int i : x) c += w.U[i].p.x;
            return c/x.size();
        };
        idz(5);
        float a0 = sr(a), b0 = sr(b);
        float mn = 1e9f;
        idz(8);
        float a1 = sr(a), b1 = sr(b);
        for (int i : a)
            for (int j : b) mn = std::min(mn, dist(w.U[i].p, w.U[j].p));
        int naj = 0;
        for (int j : b) naj = std::max(naj, w.zaj[j]);
        sa += (a1-a0)*st/36, sb += (b1-b0)*st/36, sm = std::min(sm, mn), sn = std::max(sn, naj);
        }
        // szyk moze sie w walce rozsypac (5.0), ale linia ma sie przesuwac w strone slabszych
        T(sa>15 && sa+sb>5 && sm<130 && sn <= 3,
            "napor: straznicy przeszli %.0f, zepchnieci zwiadowcy %.0f, najblizej %.0f, na jednego %d", sa, sb, sm, sn);
    }
    start(0, 1);
    int a = bud(0, KOS), b = bud(0, KOS);
    for (int i = 0; i<4; i++) w.train(0, INF);
    T(w.B[a].q.size() == 2 && w.B[b].q.size() == 2, "dwie koszary dziela kolejke %zu/%zu", w.B[a].q.size(),
        w.B[b].q.size());
    w.train(0, ARCH, b);
    T(w.B[b].q.size() == 3, "zaznaczone koszary szkola same");
    int n = w.count(0, INF, 0);
    idz(czasS(INF)+.5f);
    T(w.count(0, INF, 0)-n >= 28, "oba budynki szkola naraz: +%d", w.count(0, INF, 0)-n);
    T(w.startB(0, DOM) && !w.startB(0, DOM), "jedna twierdza: jedna budowa");
    int h = -1;
    for (size_t i = 0; i<w.B.size(); i++)
        if (w.B[i].on && w.B[i].type == FLA) {
            h = (int)i;
            break;
        }
    w.przejmij(w.B[h], 0);
    w.twierdza(h);
    T(w.startB(0, DOM) && !w.startB(0, KOP), "druga twierdza: druga budowa naraz");
    idz(BD[DOM].time+.5f);
    T(w.wBud(0, DOM) == 2 && w.gotowa(0, DOM) >= 0, "obie budowy gotowe");
    {
        V p = srodek();
        std::vector<int>id;
        for (int t : {INF, GUARD, ARCH})
            for (int i : w.sklad(w.oddzial(0, t, p))) id.push_back(i);
        V d;
        V A{p.x-1500, p.z}, B1{p.x+1500, p.z};
        auto l = w.linia(id, A, B1, d);
        float zi = 0, za = 0;
        int ni = 0, na = 0;
        for (auto&q : l)
            for (size_t k = 0; k<q.u.size(); k++) {
                V e = w.wLinii(q, (int)k, d);
                if (q.t == ARCH) za += e.z, na++;
                else zi += e.z, ni++;
            }
        T(d.z>.9f && zi/ni>za/na+200, "szyk: przod z=%.0f, strzelcy z=%.0f, kierunek %.1f", zi/ni, za/na, d.z);
        int m1 = 0;
        for (auto&q : l)
            if (q.t == INF) m1 = q.w;
        auto l2 = w.linia(id, A, {p.x-1500+500, p.z}, d);
        int m2 = 0;
        for (auto&q : l2)
            if (q.t == INF) m2 = q.w;
        T(m1>m2, "dluga linia plytsza: %d w szeregu, krotka %d", m1, m2);
        w.formacja(id, MOVE, A, B1);
        idz(14);
        int bl = 0;
        for (auto&q : w.linia(id, A, B1, d)) (void)q;
        for (int i : id) bl += w.U[i].on && dist(w.U[i].p, w.U[i].goal)<260;
        T(bl >= (int)id.size()*85/100, "na miejscach %d z %zu", bl, id.size());
    }
    struct {
        int a, f, c, d;
        float m;
        const char*n;
    }K[] = {{INF, 0, BEAST, GUARD, 1.6f, "zwiadowca: wilk/straznik"},
        {BEAST, 0, ARCH, INF, 1.6f, "wilk: lucznik/zwiadowca"},
        {ARCH, 0, GUARD, INF, 1.6f, "lucznik: wojownik/zwiadowca"},
        {GUARD, 0, INF, ARCH, 1.6f, "wojownik: zwiadowca/lucznik"},
        {LORD, 0, MAGE, HERO0, 1.8f, "elita: mag/bohater"},
        {LORD, 0, GUARD, INF, 1.3f, "elita: wojownik/zwiadowca"}, {BEAST, 0, MAGE, INF, 1.6f, "wilk: mag/zwiadowca"}, {ARCH, 0, LORD, INF, 1.6f, "lucznik: magnat/zwiadowca"}, {LORD, 0, GUARD, HERO0, 1.3f, "elita: wojownik/bohater"},
        {ELITA, 2, BEAST, HERO0, 1.3f, "elitarna straz: wilk/bohater"}, {GOMEZ, 0, HERO0, INF, 2.4f, "Gomez: bohater/zwiadowca"},
        {HERO0, 1, GOMEZ, INF, 2.f, "Bezimienny: bohater/zwiadowca"}};
    for (auto&k : K) {
        int x = cios(k.a, k.f, k.c), y = cios(k.a, k.f, k.d);
        T(x>y*k.m, "%s %d/%d", k.n, x, y);
    }
    {
        start(3, 1);
        int a = w.oddzial(0, BEAST, srodek()), n = 0, nk = 0;
        T(a >= 0 && w.U[a].dow && !w.U[a].kto && !w.U[a].tren, "stado prowadzi wilk, nie czlowiek");
        w.hurt(w.uref(a), 99999, 1, 0);
        for (auto&u : w.U)
            if (u.on && u.own == 0 && u.type == BEAST) n += u.dow, nk += u.kto != 0;
        T(n == 1 && !nk, "po smierci przewodnika prowadzi nastepny: %d", n);
    }
    {
        int m[2];
        for (int q = 0; q<2; q++) {
            start(0, 1);
            if (q) w.pl[0].upM[UP_AMUN] = 1;
            V p = srodek();
            int i = w.addU(0, KATA, p), j = w.addU(1, GUARD, {p.x+2200, p.z});
            w.U[j].maxhp = w.U[j].hp = 1000000;
            w.order(i, ATTACK, p, w.uref(j));
            for (int k = 0; k<900; k++) {
                w.U[j].sen = 9;
                w.tick(.05f);
            }
            m[q] = 1000000-w.U[j].hp;
        }
        T(m[1]>m[0]*3, "katapulta w wojsko: zwykla %d, z magiczna ruda %d", m[0], m[1]);
    }
    {
        int m[3], n = 0;
        for (int t : {KATA, GUARD, TROLL}) {
            start(t == TROLL ? 3 : 0, 1);
            V s = w.pl[1].start;
            int hq = 0;
            for (size_t i = 0; i<w.B.size(); i++)
                if (w.B[i].type == HQ && w.B[i].own == 1) hq = (int)i;
            int i = w.addU(0, t, {s.x-1400, s.z-1400});
            for (auto&u : w.U)
                if (u.own == 1) u.on = 0;
            w.order(i, ATTACK, s, w.bref(hq));
            idz(30);
            m[n++] = w.B[hq].maxhp-w.B[hq].hp;
        }
        T(m[0]>600 && m[2]>m[0]*.9f, "30 s w twierdze: katapulta %d, jeden straznik %d, troll %d", m[0], m[1], m[2]);
    }
    {
        start(3, 1);
        V p = srodek();
        int s = w.addU(0, SNI, p), q = w.oddzial(1, GUARD, {p.x+700, p.z}), x = w.addU(1, HERO0+2, {p.x-700, p.z});
        (void)q;
        w.U[x].hp = w.U[x].maxhp = 99999;
        w.U[s].hp = w.U[s].maxhp = 99999;
        int moi = 0;
        std::vector<char>pz(9999, 0);
        for (int i = 0; i<100; i++) {
            idz(.25f);
            for (size_t k = 0; k<w.U.size() && k<9999; k++)
                if (w.U[k].on && w.U[k].type == GUARD && !w.U[k].own && !pz[k]) pz[k] = 1, moi++;
        }
        T(moi >= 3 && w.U[x].on && w.U[x].own == 1, "Sniacy przejal %d wojownikow, Gorn odporny", moi);
    }
    {
        start(3, 1);
        V p = srodek();
        int s = w.addU(0, TROLL, p);
        int q = w.oddzial(1, INF, {p.x+350, p.z});
        auto id = w.sklad(q);
        for (int i : id) w.U[i].hp = w.U[i].maxhp = 99999, w.U[i].sen = 0;
        w.order(s, ATTACK, p, w.uref(q));
        bool od = 0;
        int ra = 0;
        for (int k = 0; k<100; k++) {
            w.tick(.05f);
            for (int i : id) od |= w.U[i].knT>0;
        }
        for (int i : id) ra += w.U[i].hp<99999;
        T(od && ra >= 4, "troll odrzuca, rani naraz %d", ra);
    }
    {
        start(2, 1);
        int y = w.addU(0, YBER, srodek());
        (void)y;
        bud(0, MAG);
        T(w.moc(0, PW_GWARD, {0, 0}) && w.count(0, ELITA, 0) == 4, "Y'Berion wzywa 4 straznikow");
        for (int i = 0; i<4; i++) w.pl[0].pcd[PW_GWARD] = 0, w.moc(0, PW_GWARD, {0, 0});
        idz(70);
        T(w.count(0, ELITA, 0) == 12, "na stale, najwyzej 12: %d", w.count(0, ELITA, 0));
    }
    {
        start(1, 0);
        T(!w.train(0, SATUR), "bez kopca nie ma przywodcow");
        int k = bud(0, SUP);
        T(!w.train(0, SATUR), "zwykly kopiec nie wystarcza");
        T(w.ulepsz(0, k), "ulepszanie kopca");
        idz(KOPT+.5f);
        T(w.train(0, SATUR) && !w.train(0, SATUR), "Saturas i Lee w kolejce raz");
        idz(75);
        T(w.count(0, SATUR, 0) == 1 && w.count(0, LEE, 0) == 1 && !w.train(0, SATUR), "przyszli obaj");
        T(!w.badaj(0, UP_URI), "Uriziel wymaga Bezimiennego");
        w.addU(0, HERO0, srodek());
        T(w.badaj(0, UP_URI) && w.badaj(0, UP_RUNY) && !w.badaj(0, UP_MAGN), "ulepszenia Bezimiennego");
        idz(41);
        T(w.pl[0].upM[UP_URI] && w.pl[0].upM[UP_RUNY], "gotowe");
        T(!w.train(0, TROLL) && !w.train(0, LEE), "troll tylko dla orkow, Lee tylko z Saturasem");
    }
    for (int m = 0; m<NMAP; m++) {
        start(0, 1, 1, m);
        V p = w.xar >= 0 ? w.B[w.xar].p : V{};
        float a = 1e9f, c = 0;
        for (int i = 0; i<w.np; i++) {
            float e = dist(p, w.pl[i].start);
            a = std::min(a, e);
            c = std::max(c, e);
        }
        T(w.xar >= 0 && w.straz() == 5 && c<a*1.35f,
            "mapa %d: wieza %.0f,%.0f od graczy %.0f-%.0f, straz %d, flagi %d", m, p.x, p.z, a, c, w.straz(),
            w.count(NEU, FLA, 1));
    }
    {
        start(0, 1, 1);
        Bld&x = w.B[w.xar];
        int g = w.addU(0, GOMEZ, {x.p.x-900, x.p.z-900});
        w.U[g].hp = w.U[g].maxhp = 999999;
        idz(5);
        T(w.B[w.xar].own == NEU, "straz broni wiezy");
        for (auto&u : w.U)
            if (u.own == NEU) u.on = 0;
        idz(20);
        T(w.B[w.xar].own == 0, "wieza przejeta");
        idz(470);
        T(!w.over, "jeszcze nie koniec, %.0f s", w.xarT);
        idz(20);
        T(w.over && w.winner == 0, "po 8 minutach wygrana");
    }
    {
        start(0, 1, 1, 4);
        printf("mapa4 S=%d\n", w.S);
        for (int i = 0; i<w.np; i++)
            printf(" start %.0f,%.0f do srodka %.0f\n", w.pl[i].start.x, w.pl[i].start.z,
                dist(w.pl[i].start, {w.S*.5f, w.S*.5f}));
        for (int z = w.G/2-14; z<w.G/2+14; z++) {
            for (int x = w.G/2-24; x<w.G/2+24; x++) putchar(".~W^="[w.ter(x, z)]);
            puts("");
        }
    }
    for (int m = 0; m<NMAP; m++) {
        start(0, 1, 2, m);
        T(w.np == 1 && w.has(0, HQ) && w.count(1, HQ, 1) == 0, "obrona, mapa %d: jeden gracz", m);
        w.U.reserve(9000);
        idz(155);
        int k = 0;
        for (auto&u : w.U) k += u.on && u.fala && u.type == KRETO;
        T(w.falaN == 1 && k == 12, "fala 1: %d kretoszczurow", k);
        int ord[8] = {KRETO, SCIER, GOBL, ZEB, PELZ, PELW, BRZY, ORKN};
        bool ok = 1;
        for (int f = 0; f<World::FALE; f++) ok &= World::fal(f).t == ord[f/2];
        T(ok, "kolejnosc fal");
        for (auto&b : w.B)
            if (b.on && !b.own) b.hp = b.maxhp = 9999999;
        for (int f = 1; f<World::FALE && !w.over; f++) {
            for (auto&u : w.U)
                if (u.fala) u.on = 0;
            idz(22);
        }
        int s = 0;
        for (auto&u : w.U) s += u.on && u.type == SNI && u.own == NEU;
        T(w.falaN == World::FALE && s == 1 && !w.over, "ostatnia fala %d ze Sniacym", w.falaN);
        for (auto&u : w.U)
            if (u.fala) u.on = 0;
        idz(1);
        T(w.over && w.winner == 0, "wygrana po ostatniej fali");
    }
    {
        start(0, 1, 2);
        for (int k = 0; k<14400 && !w.over; k++) w.tick(.05f);
        T(w.over && w.winner != 0, "bez obrony twierdza pada w %.0f s, fala %d", w.time, w.falaN);
    }
    {
        w.tm[0] = w.tm[1] = 1;
        w.tm[2] = w.tm[3] = 2;
        start(0, 1, 0, 3);
        V p = srodek();
        int a = w.addU(0, GUARD, p), b = w.addU(1, GUARD, {p.x+150, p.z});
        w.order(a, ATTACK, p, w.uref(b));
        idz(4);
        T(w.U[a].hp == w.U[a].maxhp && w.U[b].hp == w.U[b].maxhp && !w.U[a].tgt, "sojusznicy sie nie bija");
        w.razPole(p, 900, 30, 30, 0);
        T(w.U[b].hp == w.U[b].maxhp, "czar nie rani sojusznika");
        int c = w.addU(2, GUARD, {p.x+300, p.z});
        idz(4);
        T(w.U[c].hp<w.U[c].maxhp || !w.U[c].on, "wrog dostaje");
        w.vision(0);
        V q = w.pl[1].start, r = w.pl[2].start;
        T(w.fog[int(q.z/CELL)][int(q.x/CELL)] == 2 && w.fog[int(r.z/CELL)][int(r.x/CELL)] != 2, "wspolny widok");
        int fl = -1;
        for (size_t i = 0; i<w.B.size(); i++)
            if (w.B[i].type == FLA && w.B[i].own == NEU) {
                fl = (int)i;
                break;
            }
        w.przejmij(w.B[fl], 0);
        for (auto&u : w.U)
            if (u.type != WORK && dist(u.p, w.B[fl].p)<2500) u.on = 0;
        for (int i = 0; i<5; i++) w.addU(1, GUARD, {w.B[fl].p.x+300, w.B[fl].p.z+i*100-200.f});
        idz(13);
        T(w.B[fl].own == 0, "sojusznik nie odbiera flagi");
        w.elim(2);
        T(!w.over, "jeszcze jeden wrog");
        w.elim(0);
        T(!w.over, "sojusznik gra dalej");
        w.elim(3);
        T(w.over && w.winner == 1, "druzyna wygrywa razem");
        for (int&t : w.tm) t = 0;
    }  // strzelcy rozdzielaja cele
    for (int q = 0; q<4; q++) {
        start(0, 1);
        for (auto&u : w.U) u.on = 0;
        V p = srodek();
        auto a = w.sklad(w.oddzial(0, q == 3 ? MAGE : ARCH, p));
        std::vector<int>b;
        int n = q == 0 ? 30 : q == 1 ? 1 : q == 2 ? 4 : 12;
        for (int i = 0; i<n; i++) {
            int k = w.addU(1, GUARD, {p.x+700+(i%3)*110.f, p.z+(i/3-n/6)*110.f});
            w.U[k].hp = w.U[k].maxhp = 1000000;
            w.U[k].sen = 999;
            b.push_back(k);
        }
        for (int i : a) w.order(i, ATTACK, p, w.uref(b[0]));
        int naj = 0, roz = 0, strz = 0;
        std::vector<int>ile(w.U.size()+99, 0);
        size_t lp = 0;
        (void)lp;
        std::vector<int>tr(99999, 0);
        for (int k = 0; k<200; k++) {
            for (int j : b) w.U[j].sen = 9;
            w.tick(.05f);
            w.E.clear();
        }
        std::vector<int>c(w.U.size(), 0);
        for (int i : a)
            if (w.U[i].on)
                if (Unit*g = w.gu(w.U[i].cel)) {
                    strz++;
                    int&x = c[g-&w.U[0]];
                    roz += !x++;
                    naj = std::max(naj, x);
                }
        int cel = std::min(n, strz), mx = (strz+cel-1)/std::max(1, cel);
        T(strz == (int)a.size() && roz == cel && naj <= mx,
            "strzelcy %s: %d strzelcow, %d wrogow, roznych celow %d, najwiecej na jednego %d", q == 3 ? "magowie"
            : "lucznicy", strz, n, roz, naj);
    }
    {
        start(0, 1);
        for (auto&u : w.U) u.on = 0;
        V p = srodek();
        int i = w.addU(0, ARCH, p), x = w.addU(1, GUARD, {p.x+500, p.z}), y = w.addU(1, GUARD, {p.x+900, p.z});
        for (int j : {x, y}) w.U[j].hp = w.U[j].maxhp = 1000000;
        w.order(i, ATTACK, p, w.uref(y));
        for (int k = 0; k<200; k++) {
            w.U[x].sen = w.U[y].sen = 9;
            w.tick(.05f);
            w.E.clear();
        }
        T(w.U[i].cel == w.uref(y) && w.U[y].hp<1000000 && w.U[x].hp == 1000000,
            "pojedynczy strzelec strzela do wskazanego celu");
    }  // doswiadczenie: poziomy, premie i ataki obszarowe bohatera
    {
        start(0, 1);
        for (auto&u : w.U) u.on = 0;
        V p = srodek();
        int h = w.addU(0, HERO0, p), hp = w.U[h].maxhp;
        w.dosw(w.uref(h), 1);
        T(w.U[h].poz == 0, "jeden punkt nie daje poziomu");
        w.dosw(w.uref(h), 999999);
        T(w.U[h].poz == 9 && abs(w.U[h].maxhp-hp*163/100)<9, "bohater: 10 poziomow, zdrowie %d -> %d", hp,
            w.U[h].maxhp);
        auto o = w.sklad(w.oddzial(0, INF, {p.x+2500, p.z}));
        int m = w.U[o[1]].maxhp;
        w.dosw(w.uref(o[3]), 999999);
        bool wsz = 1;
        for (int i : o) wsz &= w.U[i].poz == 4;
        T(wsz && abs(w.U[o[1]].maxhp-m*132/100)<5, "oddzial: 5 poziomow razem, zdrowie %d -> %d", m, w.U[o[1]].maxhp);
        for (int poz : {3, 4}) {
            w.U[h].poz = poz;
            int a = w.addU(1, GUARD, {p.x+150, p.z}), b = w.addU(1, GUARD, {p.x+290, p.z+60});
            w.cios(w.uref(a), w.U[a].p, 50, HERO0, 0, w.uref(h), p);
            T((w.U[b].hp<w.U[b].maxhp) == (poz == 4), "poziom %d: cios %s sasiada", poz+1, poz == 4 ? "rani"
                : "nie rani");
            w.U[a].on = w.U[b].on = 0;
        }
    }
    // premie kampanii: tylko gracz 0 dostaje swoje, wrogowie swoje
    {
        int f0[8] = {0, 1};
        auto od = [&]{w.init(0, f0, -1, 5, 1);};
        auto tw = [&]{for (auto&b : w.B)if (b.on && b.type == HQ && !b.own)return b.maxhp; return 0;};
        start(0, 1);
        od();
        int hp = w.U[w.addU(0, INF, srodek())].maxhp, ore = w.pl[0].ore, n = w.count(0, INF, 0);
        int mh = tw(), hw = w.U[w.addU(1, INF, srodek())].maxhp;
        w.moG[0][M_ZDROW] = 50, w.moG[0][M_STARTR] = 700, w.moG[0][M_PIECH] = 1, w.moG[0][M_GOL] = 1;
        w.moG[0][M_POZ] = 3, w.moG[0][M_MUR] = 35, w.moG[1][M_ZDROW] = -20;
        od();
        int a = w.U[w.addU(0, INF, srodek())].maxhp, b = w.U[w.addU(1, INF, srodek())].maxhp;
        T(abs(a-hp*3/2)<3 && abs(b-hw*8/10)<3, "premia zdrowia: %d, gracz %d, wrog %d", hp, a, b);
        T(w.pl[0].ore == ore+700 && w.pl[1].ore == ore, "premia zapasu: %d i %d", w.pl[0].ore, w.pl[1].ore);
        T(w.count(0, INF, 0)>n+8 && w.count(0, GOLEM, 0)>0, "premia: dodatkowe oddzialy na start");
        T(tw()>mh, "premia murow: %d -> %d", mh, tw());
        T(w.U[w.addU(0, HERO0, srodek())].poz == 3 && w.U[w.addU(1, HERO0+4, srodek())].poz == 0, "premia: bohater od 4. poziomu");
        memset(w.moG, 0, sizeof w.moG);
    }
    // wszystkie zdolnosci: cos robia, odnawiaja sie i wymagaja poziomu
    for (int k = 0; k<NHE*2; k++) {
        start(0, 1);
        for (auto&u : w.U) u.on = 0;
        V p = srodek();
        int h = w.addU(0, HERO0+k/2, p), n0 = 0, n1 = 0;
        for (int i = 0; i<12; i++) {
            int a = w.addU(0, GUARD, {p.x-300-(i%4)*110.f, p.z+(i/4-1)*110.f});
            w.U[a].hp /= 3;
            w.addU(1, GUARD, {p.x+300+(i%4)*60.f, p.z+(i/4-1)*110.f});
        }
        auto stan = [&] {
            double q = 0;
            for (auto&u : w.U)
                if (u.on && u.type<HERO0) q += u.hp+u.sen*7+u.szal*11+u.trans*13+u.zim*17+u.own*1000+u.type*5;
            return q;
        };
        bool za = w.zdolnosc(h, k%2, {p.x+420, p.z});
        w.U[h].poz = k%2 ? 4 : 1;
        double a = stan();
        bool ok = w.zdolnosc(h, k%2, {p.x+420, p.z}), dr = w.zdolnosc(h, k%2, {p.x+420, p.z});
        for (int i = 0; i<20; i++) w.tick(.025f);
        w.E.clear();
        for (auto&u : w.U) n0 += u.on && !u.own, n1 += u.on && u.own == 1;
        T(!za && ok && !dr && stan() != a, "zdolnosc %s: swoich %d, wrogow %d", (k%2 ? ZD2 : ZD)[k/2].n, n0, n1);
    }
    // wspolna obrona: dwoje ludzi, fale z wolnych miejsc albo z rogow; mecz trwa, dopoki zyje ktorys
    for (int m : {0, 2, 3, 8}) {
        int f[8] = {0, 3, 1, 2};
        w.tryb = 2;
        w.ludzie = 3;
        for (int&t : w.tm) t = 0;
        w.tm[0] = w.tm[1] = 1;
        w.init(m, f, -1, 5);
        float d = 1e9f;
        for (auto&q : w.faP) d = std::min(d, std::min(dist(q, w.pl[0].start), dist(q, w.pl[1].start)));
        T(w.np == 2 && w.pl[0].alive && w.pl[1].alive && !w.pl[2].alive && !w.faP.empty() && d>3000,
            "obrona we dwoch, mapa %d: fal z %d miejsc, najblizej %.0f", m, (int)w.faP.size(), d);
        w.falaT = .1f;
        for (int i = 0; i<60; i++) w.tick(1/30.f);
        T(w.falaZ == int(12*1.8f+.5f), "obrona we dwoch: pierwsza fala %d", w.falaZ);
        for (auto&b : w.B)
            if (b.on && b.own == 0 && b.type == HQ) w.hurt(w.bref(int(&b-&w.B[0])), 999999, NEU, 0);
        T(!w.pl[0].alive && !w.over, "obrona we dwoch: po stracie jednego mecz trwa");
        w.falaN = World::FALE;
        for (auto&u : w.U)
            if (u.fala) u.on = 0;
        for (int i = 0; i<30; i++) w.tick(1/30.f);
        T(w.over && w.winner == 1, "obrona we dwoch: wygrywa ten, kto przetrwal (%d)", w.winner);
    }
    w.tryb = w.ludzie = 0;
    for (int&t : w.tm) t = 0;
    // zadania na mapie
    for (int m : {0, 1, 2, 3, 4, 5, 6, 7, 8}) {
        for (int typ : {1, 2, 3, 4}) {
            int f[8] = {0, 1, 2, 3, 0, 1, 2, 3};
            w.init(m, f, -1, 11);
            w.zadF = 0;
            w.zadK = typ-1;
            bool st = w.zadStart();
            float d = 1e9f;
            for (int i = 0; i<w.np; i++) d = std::min(d, dist(w.zadP, w.pl[i].start));
            T(st && d >= 3000, "zadanie %d na mapie %d: rodzaj %d, najblizej %.0f", typ, m, w.zadT, d);
            int ru = w.pl[0].ore, src = w.uref(w.addU(0, INF, w.zadP)), z = w.zadT, sz = 0;
            for (size_t i = 0; i<w.U.size(); i++)
                if (w.U[i].on && (w.U[i].zad == 1 || w.U[i].zad >= 3)) {
                    sz += w.podatny(w.U[i]);
                    w.hurt(w.uref((int)i), 999999, 0, src);
                }
            T(!w.zadT && !sz && w.pl[0].ore == ru+(z == 1 ? 4*World::KONR : w.zadR(z+1)),
                "zadanie %d na mapie %d: nagroda %d", typ, m, w.pl[0].ore-ru);
        }
    }
    {
        int f[8] = {0, 1};
        w.init(0, f, 0, 11);
        for (auto&u : w.U)
            if (u.type != WORK) u.on = 0;
        w.nauka = 0;
        w.zadF = w.zadK = 0;
        w.zadStart();
        V a = w.zadP;
        float t = 0;
        for (auto&u : w.U)
            if (u.own != NEU) u.on = 0;
        while (w.zadT && t<300) w.zadania(.025f), w.time += .025f, t += .025f, w.tick(.025f), [&]{for (auto&u : w.U)if (u.on && u.own != NEU && u.type != WORK)u.on = 0;}();
        T(!w.zadT && dist(a, w.zadP)>5000, "konwoj przechodzi cala mape: %.0f po %.0f s", dist(a, w.zadP), t);
    }
    {  // legowiska: stwory wracaja, dopoki stoi; zniszczenie daje rude i konczy odradzanie
        int f[8] = {0, 1};
        w.tryb = 0;
        w.init(0, f, 0, 77);
        int g = -1, ile = 0;
        for (size_t i = 0; i<w.B.size(); i++)
            if (w.B[i].on && w.B[i].type == GNI) ile++, g = g<0 && !w.L[w.B[i].var].jas ? (int)i : g;
        T(ile >= 6 && g >= 0, "legowisk na mapie: %d", ile);
        int l = w.B[g].var;
        auto zyje = [&] {int n = 0; for (auto&u : w.U) n += u.on && u.own == NEU && u.mine == l; return n;};
        for (int i = 0; i<2; i++) w.pl[i].human = 1;
        for (auto&u : w.U) if (u.own == NEU && u.mine == l) u.on = 0;
        idz(150);
        T(zyje() == 1, "stwor wrocil do legowiska: %d", zyje());
        int r = w.pl[0].ore;
        w.hurt(w.bref(g), w.B[g].maxhp*6/10, 0, 0);
        idz(.2f);
        T(zyje() == 4, "obroncy wypadaja z gniazda: %d", zyje());
        r = w.pl[0].ore;
        w.hurt(w.bref(g), 99999, 0, 0);
        T(!w.B[g].on && w.pl[0].ore-r == GNO[w.L[l].typ-WILK], "nagroda za legowisko: %d", w.pl[0].ore-r);
        for (auto&u : w.U) if (u.own == NEU && u.mine == l) u.on = 0;
        idz(320);
        T(!zyje(), "po zniszczeniu nikt nie wraca: %d", zyje());
    }
    {  // budowanie na drzewach i przy sojuszniku, leczenie tylko poza walka
        start(0, 0);
        int s = BD[DOM].size, bx = -1, bz = 0, ile = 0;
        for (auto&t : w.T) {
            int x = int(t.p.x/CELL), z = int(t.p.z/CELL);
            if (bx<0 && t.wood>0 && w.canPlace(0, DOM, x, z)) bx = x, bz = z;
        }
        T(bx >= 0, "dom miesci sie na drzewie");
        auto pod = [&] {
            int n = 0;
            for (auto&t : w.T) {
                int x = int(t.p.x/CELL), z = int(t.p.z/CELL);
                n += (t.wood>0 || t.grow<1) && x >= bx && x<bx+s && z >= bz && z<bz+s;
            }
            return n;
        };
        ile = pod();
        w.pl[0].bJob = DOM;
        w.pl[0].bReady = 1;
        bool ok = w.place(0, bx, bz);
        T(ok && ile>0 && !pod() && !w.fr(bx, bz), "budynek zniszczyl drzewa: %d", ile);
        V q{};
        bool sad = 0;
        for (int k = 0; k<200 && !sad; k++) sad = w.spot(w.pl[0].start, q) && w.plant(q);
        T(sad && w.drz(int(q.x/CELL), int(q.z/CELL)) && w.cellOk(0, DOM, int(q.x/CELL), int(q.z/CELL)),
            "sadzonka nie blokuje budowy");
        V h = w.pl[1].start;
        int ax = -1, az = 0;
        auto szukaj = [&](int t) {
            ax = -1;
            for (int r = 7; r<26 && ax<0; r++)
                for (int a = -r; a <= r && ax<0; a++)
                    {if (w.canPlace(0, t, int(h.x/CELL)+a, int(h.z/CELL)-r)) ax = int(h.x/CELL)+a, az = int(h.z/CELL)-r;
                    else if (w.canPlace(0, t, int(h.x/CELL)-r, int(h.z/CELL)+a)) ax = int(h.x/CELL)-r, az = int(h.z/CELL)+a;}
            return ax >= 0;
        };
        T(!szukaj(DOM), "przy bazie wroga nie mozna budowac");
        w.tm[0] = w.tm[1] = 1;
        T(szukaj(DOM), "przy bazie sojusznika mozna budowac");
        T(szukaj(HQ), "twierdza przy sojuszniku");
        w.tm[0] = w.tm[1] = 0;
        V m = srodek();
        int mg = w.addU(0, MAGE, m), ra = w.addU(0, INF, {m.x+200, m.z}), wr = w.addU(1, INF, {m.x+5000, m.z});
        w.U[wr].sen = 999;
        w.U[ra].hp = w.U[ra].maxhp/4;
        int p0 = w.U[ra].hp;
        w.U[mg].walT = WALT;
        idz(4);
        T(w.U[ra].hp == p0, "mag w walce nie leczy");
        w.U[ra].walT = 9;
        idz(4);
        T(w.U[ra].hp == p0, "ranny w walce nie jest leczony");
        idz(12);
        T(w.U[ra].hp>p0, "po walce mag leczy: %d -> %d", p0, w.U[ra].hp);
        w.hurt(w.uref(ra), 5, 1, w.uref(mg));
        T(w.U[ra].walT == WALT && w.U[mg].walT == WALT, "cios zaczyna walke obu stron");
    }
    printf("bledow: %d\n", zle);
    return zle;
}
