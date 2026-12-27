// gra sieciowa po adresie IP (TCP). Kazdy komputer liczy ten sam mecz; siecia ida tylko rozkazy.
// Zakladajacy co ture (0,1 s) zamyka paczke rozkazow wszystkich graczy i rozsyla ja; tury licza sie wszedzie
// jednakowo.
#pragma once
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
typedef unsigned u32;
enum{R_ROZKAZ = 1, R_SZYK, R_STOP, R_ZBIORKA, R_SZKOL, R_ODSZKOL, R_BADAJ, R_ODBADAJ, R_ULEPSZ, R_BUDUJ, R_COFNIJ,
    R_COFNIJH, R_STAW, R_MOC, R_ODSZEDL};
struct Roz{int typ = 0, a = 0, b = 0, c = 0; V p{}, q{}; std::vector<int>u;};
static const int PORT = 27610, TIK = 4;
// --- zapis i odczyt; odczyt pilnuje dlugosci, bo dane przychodza z zewnatrz
static const float DT = .025f;  // tura = TIK krokow po DT
struct Zap {
    std::string s;
    void b(int v) {s += (char)v;}
    void i(int v) {s.append((char*)&v, 4);}
    void f(float v) {s.append((char*)&v, 4);}
};

struct Odc {
    const char*p, *k;
    bool zle = 0;
    Odc(const std::string&s):p(s.data()), k(s.data()+s.size()) {}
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

// --- wykonanie rozkazu gracza o; wszystko sprawdzane, bo rozkaz moze dotyczyc czegos, co w miedzyczasie zginelo albo nie nalezy do gracza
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

// odcisk mapy: gracze moga miec wlasne mapy z edytora, wiec porownujemy zawartosc, nie numer
static bool wykonaj(World&W, int o, const Roz&r) {
    if (o<0 || o >= W.np || !W.pl[o].on) return 0;
    if (r.typ == R_ODSZEDL) {
        W.pl[o].human = 0;
        W.recount(o);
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
            W.rozkaz(v, r.a, p, t);
            return 1;
        }
    case R_SZYK:
        if (v.empty() || (r.a != MOVE && r.a != AMOVE) || dist(r.p, r.q)<1) return 0;
        W.formacja(v, r.a, pkt(r.p), pkt(r.q));
        return 1;
    case R_STOP:
        for (int i : v) W.order(i, IDLE, W.U[i].p);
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
        return bud(r.a) && W.ulepsz(o, r.a);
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

// --- gniazdo z buforami; ramka: 4 bajty dlugosci, typ, dane
static int mapaZ(u32 h) {
    for (int i = 0; i<NMAP; i++)
        if (mapaH(i) == h) return i;
    return -1;
}

enum{M_WITAJ = 1, M_ODMOWA, M_LOBBY, M_WYBOR, M_START, M_GOTOW, M_ROZ, M_TURA, M_STAN, M_ZYJE, M_ROZJAZD};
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
struct Miejsce{u8 czlowiek = 0, fac = 0, team = 0, kol = 0;};
struct Lobby{u32 mapa = 0; int tryb = 0, diff = 1, tempo = 1; Miejsce s[GRM];};
struct Klient {
    Gniazdo g;
    bool witaj = 0, gotow = 0, rozjazd = 0;
    std::vector<u32>mapy;
    int slot = -1, fac = 0, team = 0, kol = 0, tura = 0;
    std::string adr;
    DWORD ur = GetTickCount();
};

enum{NIC, GOSPODARZ, GOSC};  // powody odmowy i rozlaczenia
enum{P_BRAK, P_WERSJA, P_PELNO, P_TRWA, P_POLACZENIE, P_KONIEC, P_ROZJAZD, P_ADRES, P_PORT};
// adresy tego komputera; Radmin VPN daje adresy 26.*
struct Sesja {
    int rola = NIC;
    bool laczy = 0, mecz = 0, wczytany = 0;
    int powod = 0;
    Gniazdo g;
    SOCKET ls = INVALID_SOCKET;
    std::vector<Klient*>kl;
    Lobby lb;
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
        laczy = mecz = wczytany = nowyStart = czeka = 0;
        powod = p;
        kol.clear();
        moje.clear();
        zeb.clear();
        odc.clear();
        odeszli.clear();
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
    int ludzi() const {
        int n = 1;
        for (auto*k : kl) n += k->witaj;
        return n;
    }  // lobby u zakladajacego: ludzie zajmuja pierwsze miejsca, reszte komputery
    void uloz(int fac, int team, int kol = 0) {
        int np = MP[mapaZ(lb.mapa)<0 ? 0 : mapaZ(lb.mapa)];
        lb.s[0] = {1, (u8)fac, (u8)team, (u8)kol};
        int n = 1;
        for (auto*k : kl)
            if (k->witaj) {
                k->slot = n;
                if (n<GRM) lb.s[n] = {1, (u8)k->fac, (u8)k->team, (u8)k->kol};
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
            if (lb.s[i].team >= druzyn(np)) lb.s[i].team = 0;
    }
    std::string lobbyD(int sl) {
        Zap z;
        z.b(sl);
        z.i(lb.mapa);
        z.b(lb.tryb);
        z.b(lb.diff);
        z.b(lb.tempo);
        for (auto&m : lb.s) z.b(m.czlowiek), z.b(m.fac), z.b(m.team), z.b(m.kol);
        return z.s;
    }
    bool lobbyC(Odc&o) {
        slot = o.b()&7;
        lb.mapa = o.i();
        lb.tryb = std::min(o.b(), 1);
        lb.diff = std::min(o.b(), 2);
        lb.tempo = std::min(o.b(), 2);
        for (auto&m : lb.s) m.czlowiek = o.b()&1, m.fac = o.b()&3, m.team = o.b()&7, m.kol = std::min(o.b(), NKOL-1);
        return !o.zle;
    }
    // czy kazdy ma te mape; zwraca miejsce gracza bez mapy albo -1
    void rozeslij() {for (auto*k : kl)if (k->witaj)k->g.wyslij(M_LOBBY, lobbyD(k->slot));}
    int bezMapy() {
        for (auto*k : kl)
            if (k->witaj && std::find(k->mapy.begin(), k->mapy.end(), lb.mapa) == k->mapy.end()) return k->slot;
        return -1;
    }
    void start(u32 sd) {
        seed = sd;
        Zap z;
        z.i(sd);
        for (auto*k : kl)
            if (k->witaj) k->g.wyslij(M_START, z.s+lobbyD(k->slot));
        mecz = 1;
        nowyStart = 1;
        zero();
    }
    void zero() {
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
    void swiat(World&W) {
        W.~World();
        memset((void*)&W, 0, sizeof W);
        new((void*)&W)World;
        int m = mapaZ(lb.mapa);
        if (m<0) m = 0;
        int f[GRM], lu = 0;
        for (int i = 0; i<GRM; i++)
            f[i] = lb.s[i].fac, lu |= lb.s[i].czlowiek<<i, W.tm[i] = MP[m]>2 && i<MP[m] ? lb.s[i].team : 0;
        W.tryb = lb.tryb;
        W.ludzie = lu;
        unsigned cs = _mm_getcsr();
        _mm_setcsr(0x1F80);
        W.init(m, f, -1, seed, lb.diff);
        _mm_setcsr(cs);
        wczytany = 1;
        if (rola == GOSC) g.wyslij(M_GOTOW, "");
    }
    void rozkaz(const Roz&r) {
        if (rola == GOSC) {
            Zap z;
            pisz(z, r);
            g.wyslij(M_ROZ, z.s);
        } else zeb.push_back({0, r});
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
                        if (mecz) {
                            Roz r;
                            r.typ = R_ODSZEDL;
                            zeb.push_back({(u8)k.slot, r});
                        }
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
                z.b(NMAP);
                for (int i = 0; i<NMAP; i++) z.i(mapaH(i));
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
            int p = mg != 0x31424F42 || o.zle || h != (int)SIMH ? P_WERSJA : mecz ? P_TRWA
                : ludzi() >= MP[std::max(0, mapaZ(lb.mapa))] ? P_PELNO : 0;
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
        if (!k.witaj) return 0;
        if (t == M_WYBOR && !mecz) {
            k.fac = o.b()&3;
            k.team = o.b()&7;
            k.kol = std::min(o.b(), NKOL-1);
            return 1;
        }
        if (t == M_GOTOW) k.gotow = 1;
        if (t == M_ROZ && mecz) {
            Roz r;
            if (czytaj(o, r) && r.typ != R_ODSZEDL && zeb.size()<2000) zeb.push_back({(u8)k.slot, r});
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
        if (t == M_START && !mecz) {
            seed = o.i();
            if (!lobbyC(o) || mapaZ(lb.mapa)<0) {
                koniec(P_WERSJA);
                return;
            }
            mecz = 1;
            nowyStart = 1;
            zero();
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
            if (k->witaj && !k->gotow) return 0;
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
            for (auto&x : q.r) {
                bool ok = wykonaj(W, x.first, x.second);
                if (x.second.typ == R_ODSZEDL) odeszli.push_back(x.first);
                else if (!ok && x.first == slot && blad) blad(x.second.typ);
            }
        }
        W.tick(DT);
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
