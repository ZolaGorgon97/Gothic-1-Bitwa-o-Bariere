// proba gry sieciowej bez Gothica: siectest h|j|x nazwa mapa tryb gracze ziarno [opoznienia ms]
#include "sim.h"
#include "siec.h"
#include "wygrtest.h"
#include <cstdio>
using namespace net;
static World W;
static Sesja S;
static int nieu = 0, wyd = 0;
static int zapN = 0, wiN = 0, wiS = 0;
static std::string plikN(int slot) {
    return std::string("build/")+(getenv("ZAPIS") ? getenv("ZAPIS") : "zs")+std::to_string(slot)+".boz";
}
static bool bierz(const std::string&n, Plik&f) {
    FILE*h = fopen(n.c_str(), "rb");
    if (!h) return 0;
    std::string t;
    char b[65536];
    for (size_t k; (k = fread(b, 1, sizeof b, h))>0;) t.append(b, k);
    fclose(h);
    return plikO(t, f) == PL_OK;
}

static int ktory = 0, rund = 0;
// KAMP=n: kampania we dwoch, miejsce n-1; po meczu obie strony wracaja do wspolnej mapy i graja jeszcze raz
static void kampH(int gr) {
    if (!getenv("KAMP")) {
        S.uloz(1, 0);
        return;
    }
    S.kampM = atoi(getenv("KAMP"));
    S.kampS = 77;
    S.mo[0][0] = 15;
    S.mo[1][0] = 20;
    S.kfac[2] = 3;
    S.uloz(1, 1);
}
static std::string calyPlik(const char*n) {
    std::string t;
    if (FILE*h = fopen(n, "rb")) {
        char b[4096];
        for (size_t k; (k = fread(b, 1, sizeof b, h))>0;) t.append(b, k);
        fclose(h);
    }
    return t;
}
int main(int c, char**v) {
    char ro = v[1][0];
    int mapa = atoi(v[2]), tryb = atoi(v[3]), gr = atoi(v[4]), z = atoi(v[5]), op = c>6 ? atoi(v[6]) : 0,
        port = getenv("PORT") ? atoi(getenv("PORT")) : 27700+z, odejdz = c>7 ? atoi(v[7]) : 0;
    srand(z*31+(ro == 'h' ? 0 : GetCurrentProcessId()));
    setvbuf(stdout, 0, _IONBF, 0);
    if (getenv("NIK")) S.nik = net::nikO(getenv("NIK"));
    static struct Kon{char r; ~Kon() {printf("%c nicki: [%s] [%s] [%s]\n", r, S.nikG[0].c_str(), S.nikG[1].c_str(), S.nikG[2].c_str());}}kon{ro};
    if (ro == 'x') {
        Sesja::wsa();
        for (int k = 0; k<6; k++) {
            SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
            sockaddr_in a{};
            a.sin_family = AF_INET;
            a.sin_port = htons(port);
            inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
            connect(s, (sockaddr*)&a, sizeof a);
            char b[5000];
            for (char&x : b) x = (char)rand();
            if (k%2) {
                u32 n = 30;
                memcpy(b, &n, 4);
                b[4] = k;
            }
            send(s, b, sizeof b, 0);
            Sleep(300);
            closesocket(s);
        }
        puts("intruz koniec");
        return 0;
    }
    S.blad = [](int) {nieu++; return 0;};
    if (getenv("ZAPIS"))
        S.zapisuj = [](bool sam) {
            if (sam || zapN) return;
            std::string t = plikZ(S.prz, &W, "");
            if (FILE*h = fopen(plikN(S.slot).c_str(), "wb")) fwrite(t.data(), 1, t.size(), h), fclose(h), zapN++;
        };
    ktory = getenv("KTORY") ? atoi(getenv("KTORY")) : 0;
    S.znajdz = [](u32, u32, Plik&f) {return bierz(plikN(ktory), f);};
    if (ro == 'h') {
        if (!S.zaloz(port)) {
            printf("port zajety\n");
            return 1;
        }
        S.lb.mapa = mapaH(mapa);
        S.lb.tryb = tryb;
        if (getenv("BEZ")) S.lb.bez = atoi(getenv("BEZ"));
        S.uloz(1, gr>2 ? 1 : 0);
        if (getenv("MAPAT")) S.lb.mapa = 0x51234567, S.mapaTekst = [](u32) {return calyPlik(getenv("MAPAT"));};  // mapa, ktorej nikt inny nie ma
    } else {
        Sleep(300);
        S.dolacz("127.0.0.1:"+std::to_string(port));
    }  // inny stan pamieci u kazdego: smieci w swiecie i wczesniejszy mecz
    memset((void*)&W, ro == 'h' ? 0 : 0x5A, sizeof W);
    new((void*)&W)World;
    {
        int f[8] = {0, 1, 2, 3};
        W.init(ro == 'h' ? 0 : 1, f, -1, z*7+(ro == 'h'));
        for (int i = 0; i<(ro == 'h' ? 300 : 900); i++) W.tick(.03f), W.E.clear();
    }
    DWORD t0 = GetTickCount();
    bool st = 0;
    int ost = 0;
    while (GetTickCount()-t0<(getenv("CZAS") ? atoi(getenv("CZAS")) : 55000)) {
        if (ro == 'h' && !S.mecz && S.ludzi() == gr && getenv("WCZYTAJ")) {
            static Plik f;
            if (!S.zZap && bierz(plikN(ktory), f)) S.zapisLobby(&f);
            if (S.zapisGotowy()) S.start(1);
        } else if (getenv("MAPAT")) {
            static DWORD r = 0;
            if (ro == 'h' && GetTickCount()-r>1000) r = GetTickCount(), S.rozeslij();
            if (ro == 'j' && S.mapaOd.size()) {
                printf("mapa odebrana: %d bajtow, zgodna %d, znacznik %08x\n", (int)S.mapaOd.size(), S.mapaOd == calyPlik(getenv("MAPAT")), S.mapaOdH);
                return 0;
            }
        } else if (ro == 'h' && !S.mecz && S.ludzi() == gr) {
            kampH(gr);
            if (getenv("KAMP") && GetTickCount()-t0<6000) S.rozeslij();
            else S.start(z*7919+1+rund);
        }
        if (S.nowyStart) {
            S.nowyStart = 0;
            S.swiat(W);
            if (getenv("WCZYTAJ"))
                printf("%c wczytany slot %d czas %.1f odcisk %08x\n", ro, S.slot, W.time, W.odcisk());
            wygrTest(W);
            if (getenv("MAGW"))
                for (int o = 0; o<2; o++) {
                    V s = W.pl[1-o].start;
                    int k = W.addB(o, WIE, int(s.x/CELL)+9, int(s.z/CELL)+9);
                    W.B[k].lvl = 1;
                    W.B[k].age = 9;
                    W.B[k].hp = W.B[k].maxhp = 90000;
                }
            st = 1;
        }
        if (st && S.rola != NIC && !S.dogania && !W.over && W.pl[S.slot].alive && !getenv("WYGR") && rand()%(getenv("PORT") ? 60 : 6) == 0) {
            static int kodN = 0;
            if (++kodN%40 == 5) {  // oszust wysyla kod z pominieciem konsoli: nikt nie moze go wykonac
                Roz k;
                k.typ = R_KOD, k.a = kodN%80 == 5 ? 4 : 1, k.b = 90000;
                S.rozkaz(k);
            }
            Roz r;
            int o = S.slot;
            std::vector<int>u, b;
            for (size_t i = 0; i<W.U.size(); i++)
                if (W.U[i].on && (W.U[i].own == o || rand()%200 == 0) && W.U[i].type != WORK)
                    u.push_back(W.uref((int)i));
            for (size_t i = 0; i<W.B.size(); i++)
                if (W.B[i].on && W.B[i].own == o) b.push_back((int)i);
            auto L = []{return V{(float)(rand()%W.S), (float)(rand()%W.S)};};
            switch (rand()%12) {
            case 0:
                r.typ = R_ROZKAZ;
                r.a = AMOVE;
                r.p = L();
                r.u = u;
                break;
            case 1:
                r.typ = R_SZYK;
                r.a = MOVE;
                r.p = L();
                r.q = {r.p.x+1500, r.p.z+300};
                r.u = u;
                break;
            case 2:
                r.typ = R_ROZKAZ;
                r.a = ATTACK;
                r.b = W.uref(rand()%W.U.size());
                r.u = u;
                break;
            case 3:
            case 4:
                r.typ = R_SZKOL;
                r.a = rand()%NT;
                r.b = -1;
                break;
            case 5:
            case 6:
                r.typ = R_BUDUJ;
                r.a = rand()%NB;
                r.b = -1;
                break;
            case 7:
            case 8:
                {
                    int g = W.gotowa(o);
                    if (g >= 0 && !b.empty()) {
                        r.typ = R_STAW;
                        r.c = W.B[g].bJob;
                        auto&q = W.B[b[rand()%b.size()]];
                        for (int k = 0; k<200; k++) {
                            r.a = q.cx-14+rand()%30;
                            r.b = q.cz-14+rand()%30;
                            if (W.canPlace(o, r.c, r.a, r.b)) break;
                        }
                    }
                    break;
                }
            case 9:
                r.typ = R_MOC;
                r.a = rand()%NPW;
                r.p = L();
                break;
            case 10:
                r.typ = 1+rand()%16;
                r.a = rand()%60-5;
                r.b = rand()%300-5;
                r.c = rand()%20-3;
                r.p = L();
                r.q = L();
                r.u = u;
                break;
            case 11:
                if (!b.empty()) r.typ = R_ULEPSZ, r.a = rand()%2 ? rand()%300 : b[rand()%b.size()], r.b = rand()%5;
            }
            if (r.typ) {
                S.rozkaz(r);
                wyd++;
            }
        }
        if (odejdz && st && W.time>odejdz) {
            printf("%c odchodzi w %.0f s\n", ro, W.time);
            S.koniec();
            return 0;
        }
        if (getenv("PSUJ") && ro == (char)106 && st && W.time>40 && W.time<41) W.pl[0].ore++;
        // WROC=1 powrot z wlasnym zapisem, 2 bez zapisu, 3 zla przepustka
        static int wr = 0;
        static DWORD wrT = 0;
        static Plik wrF;
        if (getenv("WROC") && ro == 'j' && atoi(getenv("WROCS") ? getenv("WROCS") : "1") == S.slot) {
            int w = atoi(getenv("WROC"));
            if (!wr && st && W.time>60) {
                wr = 1;
                wrT = GetTickCount();
                if (w != 2) plikO(plikZ(S.prz, &W, ""), wrF);
                printf("j zrywa w %.1f, krok %u\n", W.time, S.prz.krok);
                S.koniec();
            }
            if (wr == 1 && GetTickCount()-wrT>2500) {
                wr = 2;
                if (w == 3) S.moja.z2 ^= 1;
                Przepustka p = S.moja;
                printf("j wraca: %d\n", S.wroc(p, w == 2 ? 0 : &wrF));
            }
        }
        if (S.dogania) {
            DWORD a = GetTickCount();
            u32 k = S.prz.krok;
            while (!S.nadrabiaj(W, 20)) S.krok(W, 0, 1);
            printf("j nadrobil %u krokow w %u ms, czas %.1f\n", S.prz.krok-k, (unsigned)(GetTickCount()-a), W.time);
        }
        for (int i : S.wrocili) printf("%c: wrocil gracz %d, czas %.1f\n", ro, i, W.time);
        S.wrocili.clear();
        {
            static DWORD kl = GetTickCount();
            DWORD n = GetTickCount();
            S.krok(W, getenv("PORT") ? std::min(.2f, (n-kl)*.001f) : .05f+(op ? rand()%40*.002f : 0), 1);
            kl = n;
        }
        ;
        W.E.clear();
        if (getenv("ZAPIS") && !getenv("WCZYTAJ") && ro == 'h' && st && W.time>60 && !zapN) {
            static bool b = 0;
            Roz r;
            r.typ = R_ZAPIS;
            if (!b) S.rozkaz(r);
            b = 1;
        }
        if (st && rand()%150 == 0) S.powiedz(rand()%4, "", V{5, 5}), S.powiedz(rand()%2, "Zażółć gęślą jaźń %s %d");
        for (auto&w : S.wi) wiN++, wiS += w.kto != S.slot && w.typ && !S.sojusz(w.kto, S.slot);
        S.wi.clear();
        if (S.powod) {
            printf("%c przerwane: powod %d t=%.1f tura %d\n", ro, S.powod, W.time, S.tura);
            if (ro == 'h' || S.rola == NIC) break;
            S.powod = 0;
        }
        if (W.over) {
            if (!ost) ost = GetTickCount();
            S.poMeczu = 1;
            if (GetTickCount()-ost>(getenv("KAMP") ? ro == 'h' ? 4000u : 2000u : 1500u)) {
                if (!getenv("KAMP") || ++rund >= 2) break;
                printf("%c runda %d: wygral %d, premie %d i %d, odcisk %08x\n", ro, rund, W.winner, W.pl[1].mo[0], W.pl[2].mo[0], W.odcisk());
                S.powrot();
                W.over = 0;
                st = 0;
                ost = 0;
                t0 = GetTickCount();
            }
        }
        Sleep(op ? rand()%8 == 0 ? rand()%op : 1 : 1);
    }
    {
        int be = 0, ru = 0;
        for (auto&u : W.U) be += u.on && u.ogn == 2;
        for (int i = 0; i<W.np; i++) ru = std::max(ru, W.pl[i].ore);
        printf("%c kody w sieci: bestii %d, najwiecej rudy %d %s\n", ro, be, ru, be || ru>80000 ? "ZLE" : "zablokowane");
    }
    printf("%c wiadomosci %d, podsluchane %d\n", ro, wiN, wiS);
    printf("%c m%d t%d s%d slot %d: czas %.1f tura %d odcisk %08x koniec %d wygral %d rozkazy %d nieudane %d jednostek %zu bez %d%d odeszli %zu rozjazd %d\n", ro, mapa, tryb, z, S.slot, W.time, S.tura, W.odcisk(), W.over, W.winner, wyd, nieu, W.U.size(), (int)W.BEZM, (int)W.BEZZ, S.odeszli.size(), S.powod == P_ROZJAZD);
    S.koniec();
    return 0;
}
