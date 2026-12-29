// Zapis meczu i powtorki. Przebieg = ustawienia meczu + wszystkie rozkazy z numerem kroku; z niego da sie policzyc
// caly
// mecz od nowa. Plik zapisu ma oprocz tego gotowy stan swiata, wiec wczytuje sie od razu.
// Dolaczany z siec.h, wewnatrz przestrzeni net.
// Pliki czytamy tylko z dysku gracza; przez siec idzie jedynie numer zapisu, nigdy jego tresc.
#pragma once
static const float DT = .025f;  // krok zasad gry; tura sieciowa = TIK krokow
struct Wpis{u32 krok = 0; int kto = 0; Roz r;};  // jednakowe zaokraglanie na kazdym komputerze
// swiat od zera: zadnych resztek po poprzednim meczu
struct Przebieg {
    u32 mapa = 0, seed = 0;
    int tryb = 0, diff = 1, tempo = 1, ludzie = 1, ja = 0;
    bool siec = 0, nauka = 0;
    int bez = 0;  // wylaczone przed meczem: 1 mury, 2 zadania dodatkowe
    int fac[GRM] = {}, team[GRM] = {}, kol[GRM] = {};
    int mo[2][NMO] = {};  // kampania: premie gracza i wrogow
    int kampS = 0, kampM = 0;  // kampania: numer wyprawy i miejsce na mapie+1
    u32 krok = 0;  // ile krokow policzono
    std::vector<Wpis>w;
    std::vector<std::pair<u32, u32>>kon;  // co 400 krokow odcisk stanu, do sprawdzenia powtorki
    void zapisz(int kto, const Roz&r) {w.push_back({krok, kto, r});}
    void pisz(Zap&z) const {
        z.i(mapa);
        z.i(seed);
        for (int v : {tryb, diff, tempo, ludzie, ja, (int)siec, (int)nauka, bez}) z.i(v);
        for (int i = 0; i<GRM; i++) z.b(fac[i]), z.b(team[i]), z.b(kol[i]);
        for (auto&a : mo)
            for (int v : a) z.i(v);
        z.i(kampS);
        z.i(kampM);
        z.i(krok);
        z.i((int)w.size());
        for (auto&x : w) z.i(x.krok), z.b(x.kto), net::pisz(z, x.r);
        z.i((int)kon.size());
        for (auto&x : kon) z.i(x.first), z.i(x.second);
    }  // sam poczatek: wystarcza do listy plikow
    bool ustaw(Odc&o) {
        *this = Przebieg();
        mapa = o.i();
        seed = o.i();
        tryb = o.i();
        diff = o.i();
        tempo = o.i();
        ludzie = o.i()&255;
        ja = o.i();
        siec = o.i() != 0;
        nauka = o.i() != 0;
        bez = o.i()&3;
        for (int i = 0; i<GRM; i++) fac[i] = o.b()&3, team[i] = o.b()&7, kol[i] = o.b();
        for (auto&a : mo)
            for (int&v : a)
                if ((v = o.i())<-90 || v>5000) o.zle = 1;
        kampS = o.i();
        kampM = o.i();
        krok = o.i();
        if (tryb<0 || tryb>2 || diff<0 || diff>2 || tempo<0 || tempo>2 || ja<0 || ja >= GRM) o.zle = 1;
        return !o.zle;
    }
    bool czytaj(Odc&o) {
        if (!ustaw(o)) return 0;
        int n = o.i();
        for (int i = 0; i<n && !o.zle; i++) {
            Wpis x;
            x.krok = o.i();
            x.kto = o.b();
            if (!net::czytaj(o, x.r)) return 0;
            w.push_back(x);
        }
        n = o.i();
        for (int i = 0; i<n && !o.zle; i++) {
            u32 a = o.i(), b = o.i();
            kon.push_back({a, b});
        }
        return !o.zle;
    }
};

struct Rowno{unsigned s = _mm_getcsr(); Rowno() {_mm_setcsr(0x1F80);}~Rowno() {_mm_setcsr(s);}};
// --- stan swiata: surowa kopia pol, a osobno zawartosc wszystkich wektorow
static void swiatOd(World&W, const Przebieg&p) {
    W.~World();
    memset((void*)&W, 0, sizeof W);
    new((void*)&W)World;
    int m = std::max(0, mapaZ(p.mapa));
    for (int i = 0; i<GRM; i++) W.tm[i] = p.tryb == 2 ? p.ludzie>>i&1 : MP[m]>2 && i<MP[m] ? p.team[i] : 0;
    W.tryb = p.tryb;
    W.nauka = p.nauka;
    W.BEZM = p.bez&1;
    W.BEZZ = p.bez>>1&1;
    memcpy(W.moG, p.mo, sizeof W.moG);
    W.ludzie = p.ludzie;
    Rowno r;
    W.init(m, p.fac, -1, p.seed, p.diff);
}

static void krokSwiata(World&W, Przebieg&p) {
    if (p.krok%400 == 0 && p.krok && (p.kon.empty() || p.kon.back().first<p.krok))
        p.kon.push_back({p.krok, W.odcisk()});
    W.tick(DT);
    p.krok++;
}

template<class X, class A>void wektory(X&w, A a) {
    a(w.T);
    a(w.O);
    a(w.P);
    a(w.E);
    a(w.L);
    a(w.Z);
    a(w.GR_);
    a(w.odS);
    a(w.odI);
    a(w.zaj);
    a(w.podO);
    a(w.murP);
    a(w.szkL);
    a(w.strazy);
    a(w.faP);
    a(w.OZ);
    a(w.KO_);
    a(w.OS);
}

template<class V_>void vecZ(Zap&z, const V_&v) {
    z.i((int)v.size());
    if (!v.empty()) z.s.append((const char*)v.data(), v.size()*sizeof v[0]);
}

// surowe pola bez naruszania wektora lezacego w srodku
template<class V_>bool vecO(Odc&o, V_&v) {
    int n = o.i();
    if (o.zle || n<0 || size_t(o.k-o.p)/sizeof v[0]<(size_t)n) return 0;
    v.resize(n);
    if (n) memcpy((void*)v.data(), o.p, n*sizeof v[0]);
    o.p += n*sizeof v[0];
    return 1;
}

static void swiatZ(Zap&z, const World&W) {
    std::string s((const char*)&W, sizeof W);
    auto zer = [&](const void*p, size_t n) {memset(&s[(const char*)p-(const char*)&W], 0, n);};
    wektory(W, [&](auto&v) {zer(&v, sizeof v);});
    zer(&W.U, sizeof W.U);
    zer(&W.B, sizeof W.B);
    zer(&W.R, sizeof W.R);
    z.i((int)sizeof W);
    z.s += s;
    wektory(W, [&](auto&v) {vecZ(z, v);});
    z.i((int)W.U.size());
    for (auto&u : W.U) {
        std::string k((const char*)&u, sizeof u);
        memset(&k[(const char*)&u.path-(const char*)&u], 0, sizeof u.path);
        z.s += k;
        vecZ(z, u.path);
    }
    z.i((int)W.B.size());
    for (auto&b : W.B) {
        std::string k((const char*)&b, sizeof b);
        memset(&k[(const char*)&b.q-(const char*)&b], 0, sizeof b.q);
        z.s += k;
        vecZ(z, b.q);
    }
    z.i((int)W.R.size());
    for (auto&r : W.R) vecZ(z, r);
}

// --- plik: naglowek, przebieg, a w zapisie takze stan swiata i widok gracza
template<class X, class V_>bool surowe(Odc&o, X&x, V_&v) {
    if (size_t(o.k-o.p)<sizeof x) return 0;
    std::string k(o.p, sizeof x);
    o.p += sizeof x;
    memcpy(&k[(char*)&v-(char*)&x], (void*)&v, sizeof v);
    memcpy((void*)&x, k.data(), sizeof x);
    return vecO(o, v);
}

static bool swiatO(Odc&o, World&W) {
    if (o.i() != (int)sizeof W || size_t(o.k-o.p)<sizeof W) return 0;
    W.~World();
    memset((void*)&W, 0, sizeof W);
    new((void*)&W)World;
    std::string s(o.p, sizeof W);
    o.p += sizeof W;
    auto zost = [&](void*p, size_t n) {memcpy(&s[(char*)p-(char*)&W], p, n);};
    wektory(W, [&](auto&v) {zost(&v, sizeof v);});
    zost(&W.U, sizeof W.U);
    zost(&W.B, sizeof W.B);
    zost(&W.R, sizeof W.R);
    memcpy((void*)&W, s.data(), sizeof W);
    bool ok = 1;
    wektory(W, [&](auto&v) {ok = ok && vecO(o, v);});
    int n = ok ? o.i() : -1;
    if (n<0 || n>4100) return 0;
    W.U.resize(n);
    for (auto&u : W.U)
        if (!surowe(o, u, u.path)) return 0;
    n = o.i();
    if (o.zle || n<0 || n>4100) return 0;
    W.B.resize(n);
    for (auto&b : W.B)
        if (!surowe(o, b, b.q)) return 0;
    n = o.i();
    if (o.zle || n<0 || n>10000) return 0;
    W.R.resize(n);
    for (auto&r : W.R)
        if (!vecO(o, r)) return 0;
    return !o.zle;
}

static const u32 ZNAK = 0x315A4F42;  // BOZ1
static u32 suma(const char*p, size_t n) {
    u32 h = 2166136261u;
    for (size_t k = 0; k<n; k++) h = (h^(u8)p[k])*16777619u;
    return h;
}

struct Plik{Przebieg p; u32 odcisk = 0; bool swiat = 0; std::string stan, widok;};
static std::string plikZ(const Przebieg&p, const World*W, const std::string&widok) {
    Zap z, d;
    p.pisz(d);
    d.i(W ? W->odcisk() : 0);
    d.i(W != 0);
    if (W) {
        Zap s;
        swiatZ(s, *W);
        d.i((int)s.s.size());
        d.s += s.s;
        d.i((int)widok.size());
        d.s += widok;
    }
    z.i(ZNAK);
    z.i(SIMH);
    z.i(suma(d.s.data(), d.s.size()));
    return z.s+d.s;
}

enum{PL_OK, PL_ZLY, PL_WERSJA, PL_MAPA};
static int plikO(const std::string&t, Plik&f) {
    Odc o(t);
    if ((u32)o.i() != ZNAK) return PL_ZLY;
    u32 h = o.i(), s = o.i();
    if (o.zle || suma(o.p, o.k-o.p) != s) return PL_ZLY;
    if (h != SIMH) return PL_WERSJA;
    if (!f.p.czytaj(o)) return PL_ZLY;
    if (mapaZ(f.p.mapa)<0) return PL_MAPA;
    f.odcisk = o.i();
    f.swiat = o.i() != 0;
    if (f.swiat)
        for (auto*q : {&f.stan, &f.widok}) {
            int n = o.i();
            if (o.zle || n<0 || o.k-o.p<n) return PL_ZLY;
            q->assign(o.p, n);
            o.p += n;
        }
    return o.zle ? PL_ZLY : PL_OK;
}

// opis do listy: czyta tylko poczatek pliku, bez sprawdzania calosci
static bool wczytajSwiat(World&W, const Plik&f) {
    Odc o(f.stan);
    if (!swiatO(o, W) || W.odcisk() != f.odcisk) return 0;
    W.E.clear();
    for (auto&p : W.P) p.id = 0;  // widok nada pociskom nowe numery
    return 1;
}

static int opisO(const std::string&t, Przebieg&p) {
    Odc o(t);
    if ((u32)o.i() != ZNAK) return PL_ZLY;
    u32 h = o.i();
    o.i();
    if (o.zle) return PL_ZLY;
    if (h != SIMH) return PL_WERSJA;
    if (!p.ustaw(o)) return PL_ZLY;
    return mapaZ(p.mapa)<0 ? PL_MAPA : PL_OK;
}
