// gra sieciowa po adresie IP (TCP). Kazdy komputer liczy ten sam mecz; siecia ida tylko rozkazy.
// Zakladajacy co ture (0,1 s) zamyka paczke rozkazow wszystkich graczy i rozsyla ja; tury licza sie wszedzie
// jednakowo.
#pragma once
#include <random>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <deque>
#include <map>
#include <new>
#include <xmmintrin.h>
#include "simhash.h"
namespace net {
using namespace sim;
typedef unsigned char u8;
typedef unsigned u32;  /* od R_ODSZEDL: nigdy od gracza z sieci */
enum{R_ROZKAZ = 1, R_SZYK, R_STOP, R_ZBIORKA, R_SZKOL, R_ODSZKOL, R_BADAJ, R_ODBADAJ, R_ULEPSZ, R_BUDUJ, R_COFNIJ,
    R_COFNIJH, R_STAW, R_MOC, R_ZDOL, R_ZAPIS, R_OSADA, R_ODSZEDL, R_KOD, R_WOLNA, R_WROCIL};
struct Roz{int typ = 0, a = 0, b = 0, c = 0; V p{}, q{}; std::vector<int>u;};
// --- wykonanie rozkazu gracza o; wszystko sprawdzane, bo rozkaz moze dotyczyc czegos, co w miedzyczasie zginelo albo nie nalezy do gracza
static const int PORT = 27610, TIK = 4;  // --- zapis i odczyt; odczyt pilnuje dlugosci, bo dane przychodza z zewnatrz
// odcisk mapy: gracze moga miec wlasne mapy z edytora, wiec porownujemy zawartosc, nie numer
struct Zap {
    std::string s;
    void b(int v) {s += (char)v;}
    void i(int v) {s.append((char*)&v, 4);}
    void f(float v) {s.append((char*)&v, 4);}
    void t(const std::string&v) {b((int)std::min<size_t>(v.size(), 255)), s.append(v, 0, 255);}
};

struct Odc {
    const char*p, *k;
    bool zle = 0;
    Odc(const std::string&s):p(s.data()), k(s.data()+s.size()) {}
    std::string t() {
        int n = b();
        if (zle || k-p<n) {
            zle = 1;
            return "";
        }
        p += n;
        return std::string(p-n, n);
    }
    int b() {
        if (p >= k) {
            zle = 1;
            return 0;
        }
        return (u8)*p++;
    }
    int i() {
        int v = 0;
        if (k-p<4) {
            zle = 1;
            p = k;
            return 0;
        }
        memcpy(&v, p, 4);
        p += 4;
        return v;
    }
    float f() {
        int v = i();
        float x;
        memcpy(&x, &v, 4);
        return x == x && x>-1e6f && x<1e6f ? x : 0;
    }
};

// --- gniazdo z buforami; ramka: 4 bajty dlugosci, typ, dane
static void pisz(Zap&z, const Roz&r) {
    z.b(r.typ);
    z.i(r.a);
    z.i(r.b);
    z.i(r.c);
    z.f(r.p.x);
    z.f(r.p.z);
    z.f(r.q.x);
    z.f(r.q.z);
    int n = (int)std::min<size_t>(r.u.size(), 4096);
    z.i(n);
    for (int k = 0; k<n; k++) z.i(r.u[k]);
}

static bool czytaj(Odc&o, Roz&r) {
    r.typ = o.b();
    r.a = o.i();
    r.b = o.i();
    r.c = o.i();
    r.p.x = o.f();
    r.p.z = o.f();
    r.q.x = o.f();
    r.q.z = o.f();
    int n = o.i();
    if (o.zle || n<0 || n>4096 || (o.k-o.p)/4<n) return 0;
    r.u.resize(n);
    for (int&x : r.u) x = o.i();
    return !o.zle;
}

static bool wykonaj(World&W, int o, const Roz&r) {
    if (o<0 || o >= W.np || !W.pl[o].on) return 0;
    if (r.typ == R_ODSZEDL) {
        W.pl[o].human = 0;
        for (auto&u : W.U)
            if (u.own == o) u.kol = 0, u.trz = 0;
        W.recount(o);
        return 1;
    }
    if (r.typ == R_WROCIL) {
        W.pl[o].human = 1;
        W.recount(o);
        return 1;
    }
    if (r.typ == R_ZAPIS) return 1;
    if (r.typ == R_WOLNA) {
        W.over = 0;
        W.wolna = 1;
        W.winner = -1;
        return 1;
    }
    if (r.typ == R_KOD) {
        Player&p = W.pl[o];
        if (r.a == 1) p.ore = std::min(999999, p.ore+r.b), p.wood = std::min(999999, p.wood+r.b);
        if (r.a == 2) p.capB += std::max(0, std::min(r.b, 99999-p.capB)), W.recount(o);
        if (r.a == 4) return W.zola(o) >= 0;
        if (r.a == 3)
            for (size_t i = 0; i<W.U.size(); i++)
                if (W.U[i].on && W.U[i].own == o && W.U[i].type >= HERO0) W.dosw(W.uref((int)i), r.b);
        return 1;
    }
    if (!W.pl[o].alive) return 0;
    auto pkt = [&](V v) {return V{std::max(1.f, std::min(W.S-1.f, v.x)), std::max(1.f, std::min(W.S-1.f, v.z))};};
    auto bud = [&](int i) {return i >= 0 && i<(int)W.B.size() && W.B[i].on && W.B[i].own == o;};
    std::vector<int>v;
    if (r.typ <= R_STOP)
        for (int x : r.u) {
            Unit*u = W.gu(x);
            if (u && u->own == o && !u->dom) v.push_back(x&0xFFF);
        }
    switch (r.typ) {
    case R_ROZKAZ:
        {
            if (v.empty() || (r.a != MOVE && r.a != AMOVE && r.a != ATTACK)) return 0;
            V p = pkt(r.p), c;
            int t = 0, wl;
            float R;
            if (r.a == ATTACK) {
                if (!W.tinfo(r.b, c, wl, R) || (wl >= 0 && !W.wr(wl, o))) return 0;
                t = r.b;
                p = c;
            }
            if (r.c == 1 || r.c == 2) {  // 1 dopisz do kolejki, 2 patrol
                if (r.c == 2 && t) return 0;
                W.kolDodaj(W.bezM(v), o, {r.c == 2 ? (int)AMOVE : r.a, p, t}, r.c == 2);
                return 1;
            }
            for (int i : v) W.U[i].kol = 0;
            W.rozkaz(v, r.a, p, t);
            return 1;
        }
    case R_SZYK:
        if (v.empty() || (r.a != MOVE && r.a != AMOVE) || dist(r.p, r.q)<1) return 0;
        for (int i : v) W.U[i].kol = 0;
        W.formacja(v, r.a, pkt(r.p), pkt(r.q));
        return 1;
    case R_STOP:
        // a: 0 stop, 1 trzymaj pozycje, 2 walcz swobodnie
        for (int i : v) {
            if (r.a != 2) W.order(i, IDLE, W.U[i].p), W.U[i].home = W.U[i].p, W.U[i].kol = 0;
            if (r.a) W.U[i].trz = r.a == 1;
        }
        return 1;
    case R_ZBIORKA:
        for (int x : r.u)
            if (Bld*b = W.gb(x))
                if (b->own == o && !flaga(b->type)) {
                    b->rally = pkt(r.p);
                    b->hasRally = 1;
                }
        return 1;
    case R_SZKOL:
        return r.a >= 0 && r.a<NT && W.train(o, r.a, r.b);
    case R_ODSZKOL:
        return r.a >= 0 && r.a<NT && W.untrain(o, r.a, r.b);
    case R_BADAJ:
        return r.a >= 0 && r.a<NUP && W.badaj(o, r.a);
    case R_ODBADAJ:
        return r.a >= 0 && r.a<NUP && W.odbadaj(o, r.a);
    case R_ULEPSZ:
        return bud(r.a) && (r.b == 1 ? W.stawMury(o, r.a) : r.b == 4 ? W.wBrame(o, r.a) : r.b == 2 || r.b == 3 ? W.ulepszDod(o, r.a, r.b-1) : W.ulepsz(o, r.a));
    case R_BUDUJ:
        return r.a >= 0 && r.a<NB && W.startB(o, r.a, r.b);
    case R_COFNIJ:
        W.cancelB(o, r.a);
        return 1;
    case R_COFNIJH:
        if (!bud(r.a)) return 0;
        W.cancelH(r.a);
        return 1;
    case R_STAW:
        return W.place(o, r.a, r.b, r.c);
    case R_MOC:
        return W.moc(o, r.a, pkt(r.p));
    case R_OSADA:
        return W.osadaNagroda(o, r.a, r.b != 0);
    case R_ZDOL:
        {
            Unit*u = W.gu(r.a);
            return u && u->own == o && W.zdolnosc(r.a&0xFFF, r.b, pkt(r.p));
        }
    }
    return 0;
}

static u32 mapaH(int m) {
    static u32 pam[16];
    if (m<0 || m >= NMAP || m >= 16) return 0;
    if (pam[m]) return pam[m];
    u32 h = 2166136261u;
    auto B = [&](const void*d, size_t n) {
        for (size_t k = 0; k<n; k++) h = (h^((const u8*)d)[k])*16777619u;
    };
    int G = MS[m]/int(CELL);
    B(&MS[m], sizeof MS[m]);
    B(&MP[m], sizeof MP[m]);
    B(TK[m], G*G);
    B(HT[m], (G+1)*(G+1)*sizeof HT[m][0]);
    B(KS[m], MP[m]*2*sizeof KS[m][0]);
    B(KO[m], NO[m]*2*sizeof KO[m][0]);
    B(KG[m], NG_[m]*3*sizeof KG[m][0]);
    if (m == 4) h ^= 4;
    return pam[m] = h ? h : 1;
}

static int mapaZ(u32 h) {
    for (int i = 0; i<NMAP; i++)
        if (mapaH(i) == h) return i;
    return -1;
}

#include "zapis.h"
enum{M_WITAJ = 1, M_ODMOWA, M_LOBBY, M_WYBOR, M_START, M_GOTOW, M_ROZ, M_TURA, M_STAN, M_ZYJE, M_ROZJAZD, M_CZAT,
    M_ZAPIS, M_MAPA, M_POWROT, M_WPISY, M_WROC};
struct Gniazdo {
    SOCKET s = INVALID_SOCKET;
    std::string we, wy;
    DWORD ost = 0, nad = 0;
    bool zle = 0;
    void bierz(SOCKET x) {
        s = x;
        zle = 0;
        we.clear();
        wy.clear();
        ost = nad = GetTickCount();
        u_long t = 1;
        ioctlsocket(s, FIONBIO, &t);
        int j = 1;
        setsockopt(s, IPPROTO_TCP, TCP_NODELAY, (char*)&j, 4);
    }
    void zamknij() {
        if (s != INVALID_SOCKET) {
            pchaj();
            shutdown(s, SD_SEND);
            closesocket(s);
        }
        s = INVALID_SOCKET;
        zle = 1;
    }
    void wyslij(int typ, const std::string&d) {
        if (zle) return;
        u32 n = (u32)d.size()+1;
        wy.append((char*)&n, 4);
        wy += (char)typ;
        wy += d;
        nad = GetTickCount();
        if (wy.size()>8000000) zle = 1;
    }
    void pchaj() {
        while (!zle && !wy.empty()) {
            int n = send(s, wy.data(), (int)std::min<size_t>(wy.size(), 65536), 0);
            if (n>0) wy.erase(0, n);
            else {
                if (WSAGetLastError() != WSAEWOULDBLOCK) zle = 1;
                break;
            }
        }
    }
    void krok() {
        if (s == INVALID_SOCKET || zle) return;
        char b[16384];
        for (int k = 0; k<64; k++) {
            int n = recv(s, b, sizeof b, 0);
            if (n>0) {
                we.append(b, n);
                ost = GetTickCount();
                continue;
            }
            if (n == 0 || WSAGetLastError() != WSAEWOULDBLOCK) zle = 1;
            break;
        }
        if (GetTickCount()-nad>1000) wyslij(M_ZYJE, "");
        pchaj();
        if (GetTickCount()-ost>25000) zle = 1;
    }
    bool ramka(int&typ, std::string&d) {
        if (we.size()<5) return 0;
        u32 n;
        memcpy(&n, we.data(), 4);
        if (n<1 || n>400000) {
            zle = 1;
            we.clear();
            return 0;
        }
        if (we.size()<4+n) return 0;
        typ = (u8)we[4];
        d.assign(we, 5, n-1);
        we.erase(0, 4+n);
        return 1;
    }
};

static const int NKOL = 14;  /* kolory graczy do wyboru, wieksza liczba niz miejsc */
// wiadomosc albo sygnal na mapie; nie wplywa na zasady gry
struct Miejsce{u8 czlowiek = 0, fac = 0, team = 0, kol = 0;};
struct Lobby{u32 mapa = 0; int tryb = 0, diff = 1, tempo = 1, bez = 0; Miejsce s[GRM];};
// przepustka goscia: pozwala wrocic do meczu po zerwanym polaczeniu
struct Przepustka{std::string adr; u32 seed = 0, z1 = 0, z2 = 0; int slot = 0;};
struct Klient {
    bool wraca = 0;  // nadrabia przebieg meczu, nikt na niego nie czeka
    Gniazdo g;
    bool witaj = 0, gotow = 0, rozjazd = 0;
    std::string nik;
    std::vector<u32>mapy, dane;  // dane: mapy, ktore juz do niego wyslalismy
    int slot = -1, fac = 0, team = 0, kol = 0, tura = 0;
    int zs = -1;  // zapis meczu: -1 nie wiadomo, 0 nie ma, 1+miejsce
    int wiN = 0;
    DWORD wiT = 0;
    std::string adr;
    DWORD ur = GetTickCount();
};

struct Wiad{int kto = 0, typ = 0; std::string t; V p{};};
enum{W_CZAT, W_SOJ, W_ATAK, W_OBRONA};  // adresy tego komputera; Radmin VPN daje adresy 26.*
static bool dobryTekst(const std::string&t) {
    if (t.empty() || t.size()>240) return 0;
    for (char c : t)
        if ((u8)c<32) return 0;
    return MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, t.data(), (int)t.size(), 0, 0)>0;
}

static const int NIKZ = 16;  // najwiecej znakow w nicku
// nick: najwyzej NIKZ znakow, bez znakow sterujacych i odstepow na brzegach; z sieci moze przyjsc cokolwiek
static std::string nikO(std::string t) {
    while (!t.empty() && t.back() == ' ') t.pop_back();
    while (!t.empty() && t[0] == ' ') t.erase(0, 1);
    size_t n = 0, i = 0;
    for (; i<t.size(); i++)
        if (((u8)t[i]&0xC0) != 0x80 && ++n>NIKZ) break;
    t.resize(i);
    while (!t.empty() && t.back() == ' ') t.pop_back();
    return dobryTekst(t) && t.find('%') == std::string::npos ? t : "";
}

enum{NIC, GOSPODARZ, GOSC};  // powody odmowy i rozlaczenia
enum{P_BRAK, P_WERSJA, P_PELNO, P_TRWA, P_POLACZENIE, P_KONIEC, P_ROZJAZD, P_ADRES, P_PORT, P_POWROT};
struct Sesja {
    int rola = NIC;
    bool laczy = 0, mecz = 0, wczytany = 0;
    int powod = 0;
    Gniazdo g;
    SOCKET ls = INVALID_SOCKET;
    std::vector<Klient*>kl;
    Lobby lb;
    std::string nik, nikG[GRM];  // moj nick i nicki wszystkich miejsc; puste = "Gracz 1"
    int slot = 0;
    DWORD t0 = 0;
    bool nowyStart = 0;
    u32 seed = 0;
    struct Tura{int nr; std::vector<std::pair<u8, Roz>>r;};
    std::deque<Tura>kol;
    std::vector<Roz>moje;
    std::vector<std::pair<u8, Roz>>zeb;
    int tura = 0, tik = 0, wyslana = 0;
    float zapas = 0;
    bool bufor = 1;
    std::map<int, u32>odc;
    std::vector<int>odeszli;
    bool czeka = 0;
    Przebieg prz;  // mecz od poczatku: ustawienia i rozkazy
    static const u32 AUTOZ = 12000;  // samoczynny zapis co 5 minut gry
    void(*zapisuj)(bool sam) = 0;
    // kampania we dwoch: miejsce na mapie+1 (0 to zwykla gra), numer wyprawy i premie; ustala zakladajacy
    int kampM = 0, kampS = 0, mo[2][NMO] = {};
    bool poMeczu = 0;  // mecz sie skonczyl, a gracz oglada wynik
    std::string ostLb;  // lobby przyslane, zanim gosc zamknal wynik
    bool zZap = 0;  // mecz z zapisu: kazdy komputer ma swoj plik tego samego meczu
    Plik zp;
    bool(*znajdz)(u32 seed, u32 krok, Plik&f) = 0;
    // powrot do meczu: gosc wczytuje wlasny stan sprzed zerwania i liczy dalej z rozkazow zakladajacego
    Przepustka moja;
    std::string adrD;
    u32 zet[GRM][2] = {}, krok0 = 0;
    bool wraca = 0, wrStan = 0, dogania = 0;
    Plik wrP;
    std::vector<Wpis>nad;
    size_t nadI = 0;
    u32 nadK = 0, nadOd = 0;
    std::vector<int>wrocili;
    const World*swT = 0;
    std::vector<Wiad>wi;
    int kfac[GRM] = {3, 3, 1, 2, 0, 3, 1, 2}, kteam[GRM] = {}, kkol[GRM] = {0, 1, 2, 3, 4, 5, 6, 7};
    int(*blad)(int typ) = 0;  // rozkaz gracza przy tym komputerze nie doszedl do skutku
    static bool wsa() {
        static bool ok = 0;
        if (!ok) {
            WSADATA d;
            ok = !WSAStartup(0x202, &d);
        }
        return ok;
    }
    void koniec(int p = 0) {
        for (auto*k : kl) {
            k->g.zamknij();
            delete k;
        }
        kl.clear();
        g.zamknij();
        if (ls != INVALID_SOCKET) closesocket(ls);
        ls = INVALID_SOCKET;
        rola = NIC;
        kampM = kampS = 0;
        poMeczu = 0;
        ostLb.clear();
        zZap = 0;
        zp = Plik();
        wi.clear();
        laczy = mecz = wczytany = nowyStart = czeka = 0;
        powod = p;
        kol.clear();
        moje.clear();
        zeb.clear();
        odc.clear();
        odeszli.clear();
        wrocili.clear();
        wraca = dogania = wrStan = 0;
        wrP = Plik();
        nad.clear();
    }
    bool zaloz(int port = PORT) {
        koniec();
        if (!wsa()) return 0;
        ls = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = htons((u_short)port);
        a.sin_addr.s_addr = INADDR_ANY;
        int j = 1;
        setsockopt(ls, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (char*)&j, 4);
        if (bind(ls, (sockaddr*)&a, sizeof a) || listen(ls, 12)) {
            koniec(P_PORT);
            return 0;
        }
        u_long t = 1;
        ioctlsocket(ls, FIONBIO, &t);
        rola = GOSPODARZ;
        slot = 0;
        return 1;
    }  // adres: IP albo nazwa komputera, opcjonalnie :port
    bool dolacz(std::string ad) {
        koniec();
        adrD = ad;
        if (!wsa()) return 0;
        int port = PORT;
        size_t k = ad.find(':');
        if (k != std::string::npos) {
            port = atoi(ad.c_str()+k+1);
            ad = ad.substr(0, k);
        }
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = htons((u_short)port);
        if (ad.empty() || port<1 || port>65535 || inet_pton(AF_INET, ad.c_str(), &a.sin_addr) != 1) {
            powod = P_ADRES;
            return 0;
        }
        SOCKET x = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        g.bierz(x);
        connect(x, (sockaddr*)&a, sizeof a);
        rola = GOSC;
        laczy = 1;
        t0 = GetTickCount();
        return 1;
    }
    // stan: wlasny zapis tego meczu; bez niego mecz liczy sie od poczatku
    bool wroc(const Przepustka&p, const Plik*stan) {
        if (!p.seed || !dolacz(p.adr)) return 0;
        moja = p;
        wraca = 1;
        wrStan = stan != 0;
        if (stan) wrP = *stan;
        return 1;
    }
    float ileNad() const {return nadK>nadOd ? (prz.krok-nadOd)/float(nadK-nadOd) : 1;}
    // policz zaleglosci przez najwyzej ms milisekund; prawda, gdy koniec
    bool nadrabiaj(World&W, int ms) {
        unsigned cs = _mm_getcsr();
        _mm_setcsr(0x1F80);
        DWORD t = GetTickCount();
        while (prz.krok<nadK && int(GetTickCount()-t)<ms)
            for (int k = 0; k<20 && prz.krok<nadK; k++) {
                for (; nadI<nad.size() && nad[nadI].krok <= prz.krok; nadI++) {
                    prz.zapisz(nad[nadI].kto, nad[nadI].r);
                    if (nad[nadI].r.typ != R_KOD) wykonaj(W, nad[nadI].kto, nad[nadI].r);  // kody nie dzialaja w grze sieciowej
                }
                krokSwiata(W, prz);
            }
        // rozkazy tury, ktora wlasnie sie zaczela, przyjda juz zwyczajnie
        W.E.clear();
        _mm_setcsr(cs);
        if (prz.krok<nadK) return 0;
        dogania = wraca = 0;
        nad.clear();
        gotowe();
        return 1;
    }
    int ludzi() const {
        int n = 1;
        for (auto*k : kl) n += k->witaj;
        return n;
    }  // lobby u zakladajacego: ludzie zajmuja pierwsze miejsca, reszte komputery
    void uloz(int fac, int team, int kol = 0) {
        for (auto&x : nikG) x.clear();
        if (zZap) {
            const Przebieg&p = zp.p;
            lb.mapa = p.mapa;
            lb.tryb = p.tryb;
            lb.diff = p.diff;
            lb.tempo = p.tempo;
            lb.bez = p.bez;
            slot = p.ja;
            nikG[slot&7] = nik;
            for (int i = 0; i<GRM; i++) lb.s[i] = {(u8)(i == slot), (u8)p.fac[i], (u8)p.team[i], (u8)p.kol[i]};
            for (auto*k : kl) {
                k->slot = -1;
                if (!k->witaj || k->zs<1 || k->zs>GRM || lb.s[k->zs-1].czlowiek) continue;
                k->slot = k->zs-1;
                lb.s[k->slot].czlowiek = 1;
                nikG[k->slot] = k->nik;
            }
            return;
        }
        int np = MP[mapaZ(lb.mapa)<0 ? 0 : mapaZ(lb.mapa)];
        lb.s[0] = {1, (u8)fac, (u8)team, (u8)kol};
        nikG[0] = nik;
        int n = 1;
        for (auto*k : kl)
            if (k->witaj) {
                k->slot = n;
                if (n<GRM) lb.s[n] = {1, (u8)k->fac, (u8)k->team, (u8)k->kol}, nikG[n] = k->nik;
                n++;
            }
        for (; n<GRM; n++) lb.s[n] = {0, (u8)kfac[n], (u8)kteam[n], (u8)kkol[n]};
        int uz = 0;
        for (auto&m : lb.s) {
            while (uz>>m.kol&1) m.kol = (m.kol+1)%NKOL;
            uz |= 1<<m.kol;
        }
        for (auto*k : kl)
            if (k->witaj && k->slot<GRM) k->kol = lb.s[k->slot].kol;  /* kazdy ma inny kolor */
        for (int i = 0; i<GRM; i++)
            if (kampM && lb.s[i].czlowiek) lb.s[i].team = 1;
            else if (lb.s[i].team >= druzyn(np)) lb.s[i].team = 0;
    }
    std::string lobbyD(int sl) {
        Zap z;
        z.b(sl);
        z.i(lb.mapa);
        z.b(lb.tryb);
        z.b(lb.diff);
        z.b(lb.tempo);
        z.i(lb.bez);
        for (auto&m : lb.s) z.b(m.czlowiek), z.b(m.fac), z.b(m.team), z.b(m.kol);
        z.b(zZap);
        z.i(zZap ? zp.p.seed : 0);
        z.i(zZap ? zp.p.krok : 0);
        z.b(kampM);
        z.i(kampS);
        if (kampM)
            for (auto&a : mo)
                for (int v : a) z.i(v);
        for (auto&x : nikG) z.t(x);
        return z.s;
    }
    bool lobbyC(Odc&o) {
        slot = o.b()&7;
        lb.mapa = o.i();
        lb.tryb = std::min(o.b(), 2);
        lb.diff = std::min(o.b(), 2);
        lb.tempo = std::min(o.b(), 2);
        lb.bez = opcZ(opcO(o.i()));
        for (auto&m : lb.s) m.czlowiek = o.b()&1, m.fac = o.b()&3, m.team = o.b()&7, m.kol = std::min(o.b(), NKOL-1);
        bool z = o.b() != 0;
        u32 sd = o.i(), kr = o.i();
        kampM = o.b();
        kampS = o.i();
        memset(mo, 0, sizeof mo);
        if (kampM)
            for (auto&a : mo)
                for (int&v : a)
                    if ((v = o.i())<-90 || v>5000) o.zle = 1;
        for (auto&x : nikG) x = nikO(o.t());
        if (o.zle) return 0;
        if (z && (!zZap || zp.p.seed != sd || zp.p.krok != kr)) {
            zp = Plik();
            bool jest = znajdz && znajdz(sd, kr, zp) && zp.p.siec && zp.p.seed == sd && zp.p.krok == kr;
            if (!jest) zp = Plik(), zp.p.seed = sd, zp.p.krok = kr;
            Zap a;
            a.b(jest ? 1+zp.p.ja : 0);
            g.wyslij(M_ZAPIS, a.s);
        }
        zZap = z;
        return 1;
    }  // czy kazdy ma te mape; zwraca miejsce gracza bez mapy albo -1
    std::string(*mapaTekst)(u32 h) = 0;  // zapis wlasnej mapy zakladajacego
    std::string mapaOd;  // mapa przyslana przez zakladajacego
    u32 mapaOdH = 0;
    void rozeslij() {
        for (auto*k : kl) {
            if (!k->witaj) continue;
            k->g.wyslij(M_LOBBY, lobbyD(k->slot));
            auto ma = [&](std::vector<u32>&v) {return std::find(v.begin(), v.end(), lb.mapa) != v.end();};
            if (!mapaTekst || ma(k->mapy) || ma(k->dane)) continue;
            k->dane.push_back(lb.mapa);
            std::string t = mapaTekst(lb.mapa);
            if (t.empty() || t.size()>120000) continue;
            Zap z;
            z.i(lb.mapa);
            k->g.wyslij(M_MAPA, z.s+t);
        }
    }
    int bezMapy() {
        for (auto*k : kl)
            if (k->witaj && std::find(k->mapy.begin(), k->mapy.end(), lb.mapa) == k->mapy.end()) return k->slot;
        return -1;
    }
    void zapisLobby(const Plik*f) {
        zZap = f != 0;
        zp = f ? *f : Plik();
        slot = 0;
        for (auto*k : kl) k->zs = -1;
        if (zZap) uloz(0, 0);
        rozeslij();
    }  // czy kazdy z polaczonych ma ten zapis i wlasne miejsce
    bool zapisGotowy() const {
        for (auto*k : kl)
            if (k->witaj && k->slot<0) return 0;
        return zZap;
    }  // gospodarz rozdaje wiadomosc: do wszystkich albo tylko do sojusznikow nadawcy
    bool sojusz(int a, int b) const {return a == b || lb.tryb == 2 || (lb.s[a&7].team && lb.s[a&7].team == lb.s[b&7].team);}
    void rozdaj(const Wiad&w, const Klient*od) {
        bool wsz = w.typ == W_CZAT;
        if (wsz || sojusz(w.kto, slot)) wi.push_back(w);
        Zap z;
        z.b(w.kto);
        z.b(w.typ);
        z.f(w.p.x);
        z.f(w.p.z);
        z.s += w.t;
        for (auto*k : kl)
            if (k != od && k->witaj && k->slot >= 0 && (wsz || sojusz(w.kto, k->slot))) k->g.wyslij(M_CZAT, z.s);
    }
    static bool wiadO(const std::string&d, Wiad&w) {
        Odc o(d);
        w.kto = o.b()&7;
        w.typ = o.b();
        w.p.x = o.f();
        w.p.z = o.f();
        if (o.zle || w.typ>W_OBRONA) return 0;
        w.t.assign(o.p, o.k-o.p);
        return w.typ>W_SOJ ? w.t.empty() : dobryTekst(w.t);
    }
    void powiedz(int typ, const std::string&t, V p = V{}) {
        Wiad w;
        w.kto = slot;
        w.typ = typ;
        w.t = t;
        w.p = p;
        if (rola == GOSPODARZ) rozdaj(w, 0);
        if (rola != GOSC) return;
        Zap z;
        z.b(slot);
        z.b(typ);
        z.f(p.x);
        z.f(p.z);
        z.s += t;
        g.wyslij(M_CZAT, z.s);
        wi.push_back(w);
    }
    void start(u32 sd) {
        seed = sd;
        Zap z;
        z.i(sd);
        memset(zet, 0, sizeof zet);
        std::random_device los;
        for (auto*k : kl)
            if (k->witaj) {
                Zap y = z;
                u32 a = los()|1, b = los();
                if (k->slot >= 0 && k->slot<GRM) zet[k->slot][0] = a, zet[k->slot][1] = b;
                y.i(a);
                y.i(b);
                k->g.wyslij(M_START, y.s+lobbyD(k->slot));
            }
        mecz = 1;
        nowyStart = 1;
        zero();
    }
    // po walce kampanii obaj wracaja do wspolnej mapy bez laczenia sie od nowa
    void powrot() {
        zero();
        mecz = nowyStart = czeka = poMeczu = 0;
        powod = 0;
        if (rola == GOSPODARZ) rozeslij();
        else if (!ostLb.empty()) {
            Odc o(ostLb);
            lobbyC(o);
        }
        ostLb.clear();
    }
    void zero() {
        poMeczu = 0;
        tura = tik = wyslana = 0;
        zapas = 0;
        bufor = 1;
        wczytany = 0;
        czeka = 1;
        kol.clear();
        moje.clear();
        zeb.clear();
        odc.clear();
        odeszli.clear();
        for (auto*k : kl) k->gotow = 0, k->tura = 0;
    }  // swiat od zera: zadnych resztek po poprzednim meczu
    bool swiat(World&W) {
        krok0 = zZap ? zp.p.krok : 0;
        if (wraca) {
            nadI = 0;
            if (wrStan) {
                prz = wrP.p;
                if (!wczytajSwiat(W, wrP)) {
                    koniec(P_POWROT);
                    return 0;
                }
            } else {
                prz = zLobby();
                swiatOd(W, prz);
            }
            slot = prz.ja;
            nadOd = prz.krok;
            dogania = 1;
            return 1;
        }
        if (zZap) {
            prz = zp.p;
            slot = prz.ja;
            if (!wczytajSwiat(W, zp)) {
                koniec(P_ROZJAZD);
                return 0;
            }
            if (rola == GOSPODARZ)
                for (int i = 0; i<W.np; i++)
                    if (W.pl[i].human && !lb.s[i].czlowiek) {
                        Roz r;
                        r.typ = R_ODSZEDL;
                        zeb.push_back({(u8)i, r});
                    }
            gotowe();
            return 1;
        }
        prz = zLobby();
        swiatOd(W, prz);
        gotowe();
        return 1;
    }
    Przebieg zLobby() const {
        Przebieg p;
        p.mapa = lb.mapa;
        p.seed = seed;
        p.tryb = lb.tryb;
        p.diff = lb.diff;
        p.tempo = lb.tempo;
        p.bez = lb.bez;
        p.siec = 1;
        p.ja = slot;
        p.ludzie = 0;
        p.kampM = kampM;
        p.kampS = kampS;
        if (kampM) memcpy(p.mo, mo, sizeof mo);
        for (int i = 0; i<GRM; i++)
            p.fac[i] = lb.s[i].fac, p.team[i] = lb.s[i].team, p.kol[i] = lb.s[i].kol, p.ludzie |= lb.s[i].czlowiek<<i;
        return p;
    }
    void gotowe() {
        wczytany = 1;
        if (rola == GOSC) g.wyslij(M_GOTOW, "");
    }
    void rozkaz(const Roz&r) {
        if (rola == GOSC) {
            Zap z;
            pisz(z, r);
            g.wyslij(M_ROZ, z.s);
        } else zeb.push_back({(u8)slot, r});
    }
    void odejscie(int s) {
        Roz r;
        r.typ = R_ODSZEDL;
        zeb.push_back({(u8)s, r});
    }
    // gosc z przepustka wraca: dostaje rozkazy, ktorych nie zna, a zanim je policzy, gra za niego komputer
    int przyjmij(Klient&k, Odc&o) {
        int mg = o.i(), h = o.i();
        u32 sd = o.i(), a = o.i(), b = o.i(), n = o.i();
        int s = o.b();
        if (mg != 0x31424F42 || h != (int)SIMH) return P_WERSJA;
        if (o.zle || !mecz || !wczytany || poMeczu || sd != seed || s<1 && !zZap || s >= GRM || s == slot || !zet[s][0] || zet[s][0] != a
            || zet[s][1] != b || n>prz.w.size() || !swT || swT->over || !swT->pl[s].alive) return P_POWROT;
        if (zZap && !n) return P_POWROT;
        for (auto*q : kl)
            if (q != &k && q->witaj && q->slot == s) {
                if (!q->wraca) odejscie(s);
                q->witaj = 0;
                q->g.zle = 1;
            }
        k.witaj = k.wraca = 1;
        k.gotow = 0;
        k.slot = s;
        k.fac = lb.s[s].fac;
        k.team = lb.s[s].team;
        k.kol = lb.s[s].kol;
        int ile = 0;
        for (size_t i = n; i<prz.w.size();) {
            Zap z;
            for (; i<prz.w.size() && z.s.size()<200000; i++, ile++)
                z.i(prz.w[i].krok), z.b(prz.w[i].kto), pisz(z, prz.w[i].r);
            k.g.wyslij(M_WPISY, z.s);
        }
        Zap z;
        z.i(wyslana);
        z.i(krok0+wyslana*TIK);
        z.i(ile);
        k.g.wyslij(M_WROC, z.s+lobbyD(s));
        return 0;
    }
    void lacznosc() {
        if (rola == GOSPODARZ) {
            for (; ;) {
                sockaddr_in a{};
                int l = sizeof a;
                SOCKET x = accept(ls, (sockaddr*)&a, &l);
                if (x == INVALID_SOCKET) break;
                if (kl.size() >= 12) {
                    closesocket(x);
                    continue;
                }
                auto*k = new Klient;
                k->g.bierz(x);
                char b[32] = "";
                inet_ntop(AF_INET, &a.sin_addr, b, 32);
                k->adr = b;
                kl.push_back(k);
            }
            bool zm = 0;
            for (size_t i = 0; i<kl.size();) {
                Klient&k = *kl[i];
                k.g.krok();
                int t;
                std::string d;
                while (!k.g.zle && k.g.ramka(t, d)) zm |= odKlienta(k, t, d);
                if (!k.witaj && !k.g.zle && GetTickCount()-k.ur>9000) k.g.zle = 1;
                if (k.g.zle) {
                    if (k.witaj) {
                        zm = 1;
                        if (mecz && !k.wraca) odejscie(k.slot);
                    }
                    k.g.zamknij();
                    delete kl[i];
                    kl.erase(kl.begin()+i);
                } else i++;
            }
            if (zm && !mecz) uloz(lb.s[0].fac, lb.s[0].team, lb.s[0].kol), rozeslij();
        } else if (rola == GOSC) {
            if (laczy) {
                fd_set w, e;
                FD_ZERO(&w);
                FD_ZERO(&e);
                FD_SET(g.s, &w);
                FD_SET(g.s, &e);
                timeval tv{0, 0};
                select(0, 0, &w, &e, &tv);
                if (FD_ISSET(g.s, &e) || GetTickCount()-t0>12000) {
                    koniec(P_POLACZENIE);
                    return;
                }
                if (!FD_ISSET(g.s, &w)) return;
                laczy = 0;
                g.ost = GetTickCount();
                Zap z;
                z.i(0x31424F42);
                z.i(SIMH);
                if (wraca) {
                    z.i(moja.seed);
                    z.i(moja.z1);
                    z.i(moja.z2);
                    z.i(wrStan ? (int)wrP.p.w.size() : 0);
                    z.b(moja.slot);
                    g.wyslij(M_POWROT, z.s);
                    g.pchaj();
                    return;
                }
                z.b(NMAP);
                for (int i = 0; i<NMAP; i++) z.i(mapaH(i));
                z.t(nik);
                g.wyslij(M_WITAJ, z.s);
            }
            g.krok();
            int t;
            std::string d;
            while (rola == GOSC && g.ramka(t, d)) odGospodarza(t, d);
            if (rola == GOSC && g.zle) koniec(mecz ? P_KONIEC : P_POLACZENIE);
        }
    }
    bool odKlienta(Klient&k, int t, const std::string&d) {
        Odc o(d);
        if (t == M_WITAJ && !k.witaj) {
            int mg = o.i(), h = o.i(), n = o.b();
            for (int i = 0; i<n && !o.zle; i++) k.mapy.push_back(o.i());
            k.nik = nikO(o.t());
            int p = mg != 0x31424F42 || o.zle || h != (int)SIMH ? P_WERSJA : mecz ? P_TRWA
                : ludzi() >= (kampM ? 2 : MP[std::max(0, mapaZ(lb.mapa))]) ? P_PELNO : 0;
            if (p) {
                Zap z;
                z.b(p);
                k.g.wyslij(M_ODMOWA, z.s);
                k.g.pchaj();
                k.ur = GetTickCount()-6000;
                return 0;
            }
            k.witaj = 1;
            k.fac = ludzi()&3;
            k.kol = ludzi()&7;
            return 1;
        }
        if (t == M_POWROT && !k.witaj) {
            if (int p = przyjmij(k, o)) {
                Zap z;
                z.b(p);
                k.g.wyslij(M_ODMOWA, z.s);
                k.g.pchaj();
                k.ur = GetTickCount()-6000;
            }
            return 0;
        }
        if (!k.witaj) return 0;
        if (t == M_WYBOR && !mecz) {
            k.fac = o.b()&3;
            k.team = o.b()&7;
            k.kol = std::min(o.b(), NKOL-1);
            return 1;
        }
        if (t == M_ZAPIS && zZap && !mecz) {
            k.zs = o.b();
            return 1;
        }
        if (t == M_CZAT && k.slot >= 0) {
            Wiad w;
            if (GetTickCount()-k.wiT>5000) k.wiT = GetTickCount(), k.wiN = 0;
            if (k.wiN++<10 && wiadO(d, w)) w.kto = k.slot, rozdaj(w, &k);
        }
        if (t == M_GOTOW) {
            k.gotow = 1;
            if (k.wraca) {
                k.wraca = 0;
                k.tura = wyslana;
                Roz r;
                r.typ = R_WROCIL;
                zeb.push_back({(u8)k.slot, r});
            }
        }
        if (t == M_ROZ && mecz && !k.wraca) {
            Roz r;
            if (czytaj(o, r) && r.typ<R_ODSZEDL && zeb.size()<2000) zeb.push_back({(u8)k.slot, r});
        }
        if (t == M_STAN && mecz) {
            int n = o.i();
            u32 h = o.i();
            k.tura = std::max(k.tura, n);
            auto it = odc.find(n);
            if (!o.zle && it != odc.end() && it->second != h && !k.rozjazd) {
                k.rozjazd = 1;
                powod = P_ROZJAZD;
                for (auto*q : kl) q->g.wyslij(M_ROZJAZD, "");
            }
        }
        return 0;
    }
    void odGospodarza(int t, const std::string&d) {
        Odc o(d);
        if (t == M_ODMOWA) {
            koniec(o.b());
            return;
        }
        if (t == M_LOBBY && !mecz) lobbyC(o);
        else if (t == M_LOBBY) ostLb = d;
        if (t == M_MAPA && !mecz && d.size()>4 && d.size()<130000) mapaOdH = o.i(), mapaOd = d.substr(4);
        if (t == M_START && (!mecz || kampM)) {
            seed = o.i();
            u32 a = o.i(), b = o.i();
            if (!lobbyC(o) || mapaZ(lb.mapa)<0) {
                koniec(P_WERSJA);
                return;
            }
            moja = {adrD, seed, a, b, slot};
            mecz = 1;
            nowyStart = 1;
            zero();
        }
        if (t == M_WPISY && wraca && !mecz)
            while (o.p<o.k && !o.zle) {
                Wpis x;
                x.krok = o.i();
                x.kto = o.b();
                if (!czytaj(o, x.r) || nad.size()>400000) {
                    koniec(P_POWROT);
                    return;
                }
                nad.push_back(x);
            }
        if (t == M_WROC && wraca && !mecz) {
            int w = o.i();
            u32 kr = o.i(), n = o.i();
            seed = moja.seed;
            bool zl = !lobbyC(o) || mapaZ(lb.mapa)<0 || n != nad.size() || w<0 || kr>4000000
                || kr<(wrStan ? wrP.p.krok : 0) || (zZap && !wrStan);
            zZap = 0;
            if (zl) {
                koniec(P_POWROT);
                return;
            }
            mecz = 1;
            nowyStart = 1;
            zero();
            nadK = kr;
        }
        if (t == M_TURA && mecz) {
            Tura q;
            q.nr = o.i();
            int n = o.i();
            for (int i = 0; i<n && !o.zle; i++) {
                Roz r;
                int kto = o.b();
                if (!czytaj(o, r)) {
                    koniec(P_POLACZENIE);
                    return;
                }
                q.r.push_back({(u8)kto, r});
            }
            kol.push_back(q);
        }
        if (t == M_ROZJAZD) powod = P_ROZJAZD;
        if (t == M_CZAT) {
            Wiad w;
            if (wiadO(d, w) && wi.size()<100) wi.push_back(w);
        }
    }
    void zamknijTure() {
        Tura q;
        q.nr = wyslana++;
        q.r.swap(zeb);
        Zap z;
        z.i(q.nr);
        z.i((int)q.r.size());
        for (auto&x : q.r) z.b(x.first), pisz(z, x.second);
        for (auto*k : kl)
            if (k->witaj) k->g.wyslij(M_TURA, z.s);
        kol.push_back(q);
    }
    bool gotowi() {
        if (!wczytany) return 0;
        for (auto*k : kl)
            if (k->witaj && !k->gotow && !k->wraca) return 0;
        return 1;
    }  // jeden krok gry; tura zaczyna sie od odcisku stanu i rozkazow
    bool krokGry(World&W) {
        if (!tik) {
            if (kol.empty()) return 0;
            Tura q = std::move(kol.front());
            kol.pop_front();
            tura = q.nr;
            if (tura%10 == 0) {
                u32 h = W.odcisk();
                if (rola == GOSC) {
                    Zap z;
                    z.i(tura);
                    z.i(h);
                    g.wyslij(M_STAN, z.s);
                } else {
                    odc[tura] = h;
                    while (odc.size()>400) odc.erase(odc.begin());
                }
            }
            bool zap = prz.krok && prz.krok%AUTOZ == 0;
            for (auto&x : q.r) {
                zap |= x.second.typ == R_ZAPIS;
                prz.zapisz(x.first, x.second);
                bool ok = x.second.typ != R_KOD && wykonaj(W, x.first, x.second);  // kody nie dzialaja w grze sieciowej
                if (x.second.typ == R_ODSZEDL) odeszli.push_back(x.first);
                else if (x.second.typ == R_WROCIL) wrocili.push_back(x.first);
                else if (!ok && x.first == slot && blad) blad(x.second.typ);
            }
            if (zap && zapisuj) zapisuj(prz.krok%AUTOZ == 0);  // wszyscy w tej samej turze, wiec maja ten sam zapis
        }
        krokSwiata(W, prz);
        tik = (tik+1)%TIK;
        return 1;
    }  // czas gry: gosc trzyma maly zapas tur na nierowne lacze i nadrabia, gdy zostal w tyle
    void graj(World&W, float dt) {
        if (!mecz || !wczytany || powod == P_ROZJAZD) return;
        unsigned cs = _mm_getcsr();
        _mm_setcsr(0x1F80);
        if (rola == GOSPODARZ) {
            czeka = !gotowi();
            for (auto*k : kl)
                if (k->witaj && k->gotow && wyslana-k->tura>150) czeka = 1;
            if (!czeka) {
                zapas = std::min(zapas+dt, .5f);
                while (zapas >= DT && !W.over) {
                    if (!tik && kol.empty()) zamknijTure();
                    if (!krokGry(W)) break;
                    zapas -= DT;
                }
            }
        } else {
            int n = (int)kol.size();
            if (bufor && n >= 2) bufor = 0;
            czeka = bufor;
            if (!bufor) {
                float s = n>40 ? 8.f : n>8 ? 1.6f : n>3 ? 1.08f : 1.f;
                zapas = std::min(zapas+dt*s, 1.f);
                while (zapas >= DT && !W.over) {
                    if (!krokGry(W)) {
                        bufor = 1;
                        zapas = 0;
                        break;
                    }
                    zapas -= DT;
                }
            }
        }
        _mm_setcsr(cs);
        if (rola == GOSC) g.pchaj();
        else
            for (auto*k : kl) k->g.pchaj();
    }
    void krok(World&W, float dt, float tempo) {
        if (rola == NIC) return;
        swT = &W;
        lacznosc();
        if (rola != NIC) graj(W, dt*tempo);
    }
};

static std::vector<std::string>adresy() {
    std::vector<std::string>v;
    if (!Sesja::wsa()) return v;
    char n[256];
    if (gethostname(n, 256)) return v;
    addrinfo h{}, *r = 0;
    h.ai_family = AF_INET;
    h.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(n, 0, &h, &r)) return v;
    for (auto*a = r; a; a = a->ai_next) {
        char b[32] = "";
        inet_ntop(AF_INET, &((sockaddr_in*)a->ai_addr)->sin_addr, b, 32);
        if (b[0] && strncmp(b, "169.254.", 8) && std::find(v.begin(), v.end(), b) == v.end()) v.push_back(b);
    }
    freeaddrinfo(r);
    std::stable_sort(v.begin(), v.end(),
        [](const std::string&a, const std::string&b) {return (a.rfind("26.", 0) == 0)>(b.rfind("26.", 0) == 0);});
    return v;
}

}
