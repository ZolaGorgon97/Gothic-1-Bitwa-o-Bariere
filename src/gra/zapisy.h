// ==========================================================================
// Zapisy, powtórki, czat i sygnały
// Pliki meczów na dysku, okno z listą, sterowanie powtórką i wiadomości w multi.
// ==========================================================================
static std::string folderZ() {return SYS+(TST ? "..\\Zapisy RTS test\\" : "..\\Zapisy RTS\\");}
// najpierw plik obok, potem zamiana: przerwany zapis nie psuje poprzedniego
static bool plikC(const std::string&n, std::string&t, size_t ile = 1u<<26) {
    FILE*f = fopen((folderZ()+n).c_str(), "rb");
    if (!f) return 0;
    char b[65536];
    t.clear();
    for (size_t k; t.size()<ile && (k = fread(b, 1, std::min(sizeof b, ile-t.size()), f))>0;) t.append(b, k);
    fclose(f);
    return !t.empty();
}

static bool plikW(const std::string&n, const std::string&t) {
    CreateDirectoryA(folderZ().c_str(), 0);
    std::string a = folderZ()+n, b = a+".tmp";
    FILE*f = fopen(b.c_str(), "wb");
    if (!f) return 0;
    bool ok = fwrite(t.data(), 1, t.size(), f) == t.size();
    ok &= !fclose(f);
    ok = ok && MoveFileExA(b.c_str(), a.c_str(), MOVEFILE_REPLACE_EXISTING);
    if (!ok) DeleteFileA(b.c_str());
    return ok;
}

// widok gracza: kamera, grupy, odkryte budynki i wykres
static std::string terazT() {
    SYSTEMTIME s;
    GetLocalTime(&s);
    char b[40];
    sprintf(b, "%04d-%02d-%02d %02d.%02d.%02d", s.wYear, s.wMonth, s.wDay, s.wHour, s.wMinute, s.wSecond);
    return b;
}

static std::string widokZ() {
    net::Zap z;
    z.f(SCX);
    z.f(SCZ);
    z.f(zoom);
    z.i(tab);
    for (auto&g : grp) net::vecZ(z, g);
    for (auto&b : bv) z.b(b.seen), z.i(b.gen), z.b(b.wl+1);
    net::vecZ(z, ST);
    z.f(stCo);
    return z.s;
}

static void widokO(const std::string&s) {
    net::Odc o(s);
    SCX = o.f();
    SCZ = o.f();
    zoom = std::max(1300.f, std::min(4400.f, o.f()));
    tab = o.i()&3;
    for (auto&g : grp)
        if (!net::vecO(o, g)) return;
    for (auto&b : bv) b.seen = o.b() != 0, b.gen = o.i(), b.wl = o.b()-1;
    if (net::vecO(o, ST)) stCo = std::max(3.f, o.f()), stNowy = 0;
}

static bool zapisUdany = 0;
// powtorka zapisuje sie sama po meczu i przy wyjsciu z niego; dalsza gra nadpisuje ten sam plik
static void zapiszMecz(bool sam) {
    if (powt || W.over || W.nauka) return;
    net::Przebieg&p = prz();
    std::string n = sam ? std::string(p.siec ? "Autozapis multi " : "Autozapis ")
        +char('1'+p.krok/net::Sesja::AUTOZ%2) : (p.siec ? "Multi " : "Zapis ")+terazT();
    zapisUdany = plikW(n+".boz", net::plikZ(p, &W, widokZ()));
    lg("zapis %s: %d, krok %u", n.c_str(), zapisUdany, p.krok);
    if (!zapisUdany) say("Nie udało się zapisać meczu na dysku", 0xFFFF8070);
    else say(sam ? "Zapisano mecz automatycznie" : "Mecz zapisany", 0xFF90FF90);
}

static void zapiszPowtorke() {
    net::Przebieg&p = prz();
    if (powt || !mode || W.nauka || p.krok<(TST ? 400u : 2400u)) return;
    if (przN.empty()) przN = "Powtorka "+terazT()+".bop";
    bool ok = plikW(przN, net::plikZ(p, 0, ""));
    lg("powtorka %s: %d, krokow %u, rozkazow %zu", przN.c_str(), ok, p.krok, p.w.size());
}

static void doMenu() {
    zapiszPowtorke();
    S.koniec();
    clearScene();
    powt = 0;
    powM = 0;
    mode = 0;
    menuT = 0;
    zapS = 0;
}

// po walce kampanii: we dwoch polaczenie zostaje i obaj widza znowu wspolna wyprawe
static void wrocKampania() {
    if (!S.mecz || !S.kampM) {
        doMenu();
        menuT = 9;
        return;
    }
    zapiszPowtorke();
    clearScene();
    powt = powM = 0;
    mode = 0;
    zapS = 0;
    menuT = S.rola == net::GOSC ? 5 : 9;
    S.powrot();
}

static const char*bladP(int k) {
    return k == net::PL_WERSJA ? "Ten plik pochodzi z innej wersji moda" : k == net::PL_MAPA
        ? "Brakuje mapy, na której grano ten mecz" : "Plik jest uszkodzony";
}

static net::Plik zPl;
static std::string plK;  // komunikat w oknie plikow
static bool wczytajMecz(const std::string&n) {
    std::string t;
    net::Plik f;
    int k = plikC(n, t) ? net::plikO(t, f) : net::PL_ZLY;
    if (k || !f.swiat) {
        plK = bladP(k ? k : net::PL_ZLY);
        return 0;
    }
    zapiszPowtorke();
    S.koniec();
    clearScene();
    powt = 0;
    powM = 0;
    zapS = 0;
    if (!net::wczytajSwiat(W, f)) {
        plK = bladP(net::PL_ZLY);
        net::swiatOd(W, f.p);
        mode = menuT = 0;
        return 0;
    }
    PRZ = f.p;
    me = PRZ.ja;
    if (PRZ.siec) samDalej();
    scenaStart(0);
    widokO(f.widok);
    say("Mecz wczytany", 0xFF90FF90);
    lg("wczytano %s: krok %u czas %.1f odcisk %08x", n.c_str(), PRZ.krok, W.time, f.odcisk);
    return 1;
}

// --- powtorka: ten sam mecz liczony od nowa z zapisanych rozkazow
static bool szukajZapisu(net::u32 seed, net::u32 krok, net::Plik&f) {
    WIN32_FIND_DATAA d;
    HANDLE h = FindFirstFileA((folderZ()+"*.boz").c_str(), &d);
    if (h == INVALID_HANDLE_VALUE) return 0;
    bool jest = 0;
    do {
        std::string t;
        net::Przebieg p;
        if (!plikC(d.cFileName, t, 4096) || net::opisO(t, p) || p.seed != seed || p.krok != krok || !p.siec) continue;
        jest = plikC(d.cFileName, t) && !net::plikO(t, f) && f.swiat;
    }
    while (!jest && FindNextFileA(h, &d));
    FindClose(h);
    return jest;
}

// --- powrot do meczu sieciowego po zerwanym polaczeniu
static net::Przepustka pwP;
static net::Plik pwF;    // stan z chwili zerwania
static bool pwStan = 0, pwProba = 0;
static int pwJest = -1;  // -1 trzeba sprawdzic plik
static void pwZapisz(bool jest) {
    pwJest = jest;
    if (!jest) {
        pwP = net::Przepustka();
        pwF = net::Plik();
        pwStan = 0;
        DeleteFileA((folderZ()+"powrot.txt").c_str());
        return;
    }
    char b[160];
    snprintf(b, sizeof b, "%u %u %u %d %u ", pwP.seed, pwP.z1, pwP.z2, pwP.slot, (unsigned)time(0));
    plikW("powrot.txt", b+pwP.adr);
}

static bool powrotJest() {
    if (pwJest<0) {
        std::string t;
        char a[80] = "";
        unsigned cz = 0;
        net::Przepustka p;
        pwJest = plikC("powrot.txt", t, 400) && sscanf(t.c_str(), "%u %u %u %d %u %79s", &p.seed, &p.z1, &p.z2, &p.slot, &cz, a) == 6
            && (unsigned)time(0)-cz<3*3600;
        p.adr = a;
        if (pwJest) pwP = p;
    }
    return pwJest>0;
}

// najpozniejszy samoczynny zapis tego meczu: po ponownym uruchomieniu gry nie trzeba liczyc od poczatku
static bool ostatniZapis(net::u32 seed, net::Plik&f) {
    WIN32_FIND_DATAA d;
    HANDLE h = FindFirstFileA((folderZ()+"*.boz").c_str(), &d);
    if (h == INVALID_HANDLE_VALUE) return 0;
    std::string naj;
    net::u32 k = 0;
    do {
        std::string t;
        net::Przebieg p;
        if (!plikC(d.cFileName, t, 4096) || net::opisO(t, p) || p.seed != seed || !p.siec || p.krok <= k) continue;
        naj = d.cFileName;
        k = p.krok;
    }
    while (FindNextFileA(h, &d));
    FindClose(h);
    std::string t;
    return k && plikC(naj, t) && !net::plikO(t, f) && f.swiat;
}

static void powrotDoMeczu() {
    if (!powrotJest() || S.rola != net::NIC) return;
    if (!pwStan) pwStan = ostatniZapis(pwP.seed, pwF);
    pwProba = 1;
    lg("powrot: probuje, stan %d krok %u", pwStan, pwStan ? pwF.p.krok : 0);
    if (!S.wroc(pwP, pwStan ? &pwF : 0)) pwProba = 0;
}

static bool pwOkno() {return pwJest>0 && mode == 1 && !powt && (S.rola == net::NIC || S.wraca) && !W.over;}
static bool nadPw() {return pwOkno() && over((VW-PW())/2-220*K, 54*K, 440*K, 96*K);}
static void powrotOkno() {
    if (!pwOkno()) return;
    float cx = (VW-PW())/2, y = 54*K, w = 440*K;
    board(cx-w/2, y, w, 96*K);
    if (S.dogania) {
        text(cx, y+16*K, "Nadrabiam przebieg meczu...", 22*K, 0xFFFFE0A0, 1);
        pasek(cx-w/2+30*K, y+54*K, w-60*K, 18*K, S.ileNad(), tBarM);
    } else if (S.rola != net::NIC) text(cx, y+34*K, "Łączę...", 26*K, 0xFFFFE0A0, 1);
    else {
        text(cx, y+12*K, "Połączenie zerwane, grasz z komputerem", mies("Połączenie zerwane, grasz z komputerem", 19*K, w-70*K), 0xFFFFB090, 1);
        if (button(cx-150*K, y+42*K, 300*K, 40*K, "Wróć do przerwanego meczu")) powrotDoMeczu();
        if (button(cx+w/2-40*K, y+8*K, 28*K, 26*K, "x")) pwZapisz(0);
    }
}

static net::Przebieg PWZ;  // co odtwarzamy
static size_t powI = 0;
static int powS = 1;
static bool powZle = 0;
static bool startPowtorki(const std::string&n) {
    std::string t;
    net::Plik f;
    int k = plikC(n, t) ? net::plikO(t, f) : net::PL_ZLY;
    if (k) {
        plK = bladP(k);
        return 0;
    }
    S.koniec();
    clearScene();
    PWZ = f.p;
    PRZ = f.p;
    PRZ.w.clear();
    PRZ.kon.clear();
    PRZ.krok = 0;
    powI = 0;
    powS = 1;
    powZle = 0;
    zapS = 0;
    me = PRZ.ja;
    net::swiatOd(W, PRZ);
    powt = 1;
    powM = 1;
    scenaStart(0);
    lg("powtorka %s: krokow %u rozkazow %zu", n.c_str(), PWZ.krok, PWZ.w.size());
    return 1;
}

static bool krokPowtorki() {
    if (PRZ.krok >= PWZ.krok || W.over && (powI >= PWZ.w.size())) return 0;
    for (; powI<PWZ.w.size() && PWZ.w[powI].krok <= PRZ.krok; powI++) net::wykonaj(W, PWZ.w[powI].kto, PWZ.w[powI].r);
    net::krokSwiata(W, PRZ);
    size_t k = PRZ.kon.size();
    if (!powZle && k && k <= PWZ.kon.size() && PRZ.kon[k-1] != PWZ.kon[k-1]) {
        powZle = 1;
        lg("powtorka: inny stan w kroku %u", PRZ.krok);
        say("Ta powtórka nie zgadza się z meczem", 0xFFFF8070);
    }
    return 1;
}

static void czasT(char*b, net::u32 krok) {
    int s = int(krok*net::DT);
    sprintf(b, "%d:%02d", s/60, s%60);
}

static bool nadPowt() {return powt && my>VH-74*KB && mx<VW-PW();}
// --- okno z lista plikow: 0 zapisy, 1 powtorki, 2 zapisy multi dla zakladajacego gre
static void pasekPowtorki() {
    if (!powt || mode != 1) return;
    float w = std::min(860*K, VW-PW()-20*K), h = 62*K, x = (VW-PW()-w)/2, y = VH-h-6*K;
    float k = w/860;
    board(x, y, w, h);
    if (button(x+12*k, y+10*K, 104*k, 42*K, stopP ? "Wznów" : "Pauza", stopP)) stopP = !stopP;
    static const int SP[4] = {1, 2, 4, 8};
    for (int i = 0; i<4; i++) {
        char b[8];
        sprintf(b, "%dx", SP[i]);
        if (button(x+(122+i*73)*k, y+15*K, 70*k, 32*K, b, powS == SP[i])) powS = SP[i];
    }
    if (button(x+418*k, y+10*K, 86*k, 42*K, "Mgła", !powM)) powM = !powM;
    char g[60], c[16], d[16];
    sprintf(g, TL("Gracz %d"), me+1);
    if (button(x+508*k, y+10*K, 116*k, 42*K, g)) {
        me = (me+1)%W.np;
        sel.clear();
        memset(W.fog, 0, sizeof W.fog);
        fogKrok(9);
        SCX = W.pl[me].start.x;
        SCZ = W.pl[me].start.z;
    }
    czasT(c, PRZ.krok);
    czasT(d, PWZ.krok);
    float X = x+634*k, L = 212*k;
    rect(X, y+38*K, L, 8*K, 0xFF1A140C);
    rect(X, y+38*K, L*std::min(1.f, PRZ.krok/(float)std::max(1u, PWZ.krok)), 8*K, 0xFFD8A040);
    textf(X+L/2, y+12*K, 19*K, 0xFFF0E0B0, 1, "%s / %s", c, d);
}

struct PlikI{std::string n; net::Przebieg p; int stan; FILETIME t;};
static std::vector<PlikI>PL;
static int plT = -1, plS = 0, plW = -1;
static DWORD plU = 0;
static void listaPlikow(int t) {
    PL.clear();
    plT = t;
    plW = -1;
    plU = 0;
    WIN32_FIND_DATAA d;
    HANDLE h = FindFirstFileA((folderZ()+(t == 1 ? "*.bop" : "*.boz")).c_str(), &d);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        PlikI q;
        std::string s;
        if (!plikC(d.cFileName, s, 4096)) continue;
        q.n = d.cFileName;
        q.stan = net::opisO(s, q.p);
        q.t = d.ftLastWriteTime;
        if (t == 2 && (q.stan || !q.p.siec)) continue;
        PL.push_back(q);
    }
    while (FindNextFileA(h, &d));
    FindClose(h);
    std::sort(PL.begin(), PL.end(), [](const PlikI&a, const PlikI&b) {return CompareFileTime(&a.t, &b.t)>0;});
    plS = std::min(plS, std::max(0, ((int)PL.size()-1)/8));
}

// zwraca 1, gdy okno ma zniknac
static void otworzPliki(int t) {
    plS = 0;
    plK = "";
    listaPlikow(t);
}

// lobby meczu z zapisu: miejsca sa juz ustalone, kazdy wraca na swoje
static bool oknoPlikow(float cx, float cy) {
    float w = 900*K, h = 760*K, x = cx-w/2, y = cy-h/2+16*K;
    board(x, y, w, h);
    maska(cx, y-58*K, 150*K);
    naglowek(cx, y+30*K, w-120*K, plT == 1 ? "Powtórki" : "Zapisane mecze", 38*K, 0xFFFFE0A0);
    int n = (int)PL.size(), st = std::max(1, (n+7)/8);
    if (!n)
        text(cx, y+300*K, plT == 1 ? "Powtórka zapisze się sama po każdym meczu" : plT == 2
            ? "Nie masz jeszcze zapisu meczu multiplayer" : "Nie masz jeszcze zapisanego meczu", 24*K, 0xFFB8A888, 1);
    static const char*TG[3] = {"Zniszcz wroga", "Władca Wieży", "Obrona"};
    bool dwa2 = 0;
    for (int i = plS*8; i<n && i<plS*8+8; i++) {
        PlikI&q = PL[i];
        float X = x+36*K, L = w-72*K, H = 62*K, Y = y+96*K+(i%8)*(H+5*K);
        bool o = over(X, Y, L, H);
        rect(X, Y, L, H, plW == i ? 0xE0502410 : o ? 0xD0241A12 : 0xC0100C09);
        frame(X, Y, L, H, plW == i ? 0xFFD8A040 : 0xFF40382C, plW == i ? 2*K : 1.2f*K);
        SYSTEMTIME s;
        FILETIME lo;
        FileTimeToLocalFileTime(&q.t, &lo);
        FileTimeToSystemTime(&lo, &s);
        char b[80], c[16];
        if (q.stan) {
            text(X+20*K, Y+18*K, bladP(q.stan), 21*K, 0xFFFF9070);
        } else {
            int m = net::mapaZ(q.p.mapa);
            icon(IM_(m), X+7*K, Y+6*K, 50*K);
            icon(IKFL+q.p.fac[q.p.ja], X+64*K, Y+12*K, 38*K);
            text(X+112*K, Y+7*K, MN[m], 23*K, 0xFFFFE8B0);
            std::string op = std::string(TL(q.p.siec ? "Multiplayer" : "Potyczka"))+", "+TL(TG[q.p.tryb]);
            if (q.n.rfind("Autozapis", 0) == 0) op += std::string(", ")+TL("zapis automatyczny");
            text(X+112*K, Y+35*K, op.c_str(), 17*K, 0xFFB8A888);
            czasT(c, q.p.krok);
            textf(X+L-250*K, Y+18*K, 22*K, 0xFFA8D0FF, 0, "%s", c);
        }
        sprintf(b, "%02d.%02d.%04d  %02d:%02d", s.wDay, s.wMonth, s.wYear, s.wHour, s.wMinute);
        text(X+L-16*K, Y+20*K, b, 18*K, 0xFFC8B890, 2);
        if (click(X, Y, L, H)) {
            static DWORD ost = 0;
            DWORD t = GetTickCount();
            dwa2 = plW == i && t-ost<400;
            ost = t;
            plW = i;
            plU = 0;
            plK = "";
        }
    }
    float Y = y+h-126*K;
    if (st>1) {
        if (button(cx-150*K, Y, 60*K, 38*K, "<") && plS) plS--;
        textf(cx, Y+7*K, 21*K, 0xFFD8C8A0, 1, "%d / %d", plS+1, st);
        if (button(cx+90*K, Y, 60*K, 38*K, ">") && plS+1<st) plS++;
    }
    if (!plK.empty()) text(cx, Y-26*K, plK.c_str(), 20*K, 0xFFFF8070, 1);
    Y = y+h-76*K;
    if (pozycja(cx-300*K, Y, "Wróć", 30*K, 41) || hit(VK_ESCAPE)) return 1;
    if (plW<0 || plW >= n) return 0;
    PlikI q = PL[plW];
    bool pew = plU && GetTickCount()-plU<4000;
    if (pozycja(cx, Y, pew ? "Na pewno?" : "Usuń", 30*K, 42)) {
        if (pew) DeleteFileA((folderZ()+q.n).c_str()), listaPlikow(plT);
        else plU = GetTickCount();
        return 0;
    }
    if (!q.stan && (pozycja(cx+300*K, Y-3*K, plT == 1 ? "Odtwórz" : "Wczytaj", 34*K, 43) || dwa2 || hit(VK_RETURN))) {
        if (plT == 0) return wczytajMecz(q.n);
        if (plT == 1) return startPowtorki(q.n);
        std::string t;
        if (!plikC(q.n, t) || net::plikO(t, zPl) || !zPl.swiat) {
            plK = bladP(net::PL_ZLY);
            return 0;
        }
        S.zapisLobby(&zPl);
        return 1;
    }
    return 0;
}

// --- czat i sygnaly
static void lobbyZapisu() {
    const net::Przebieg&p = S.zp.p;
    bool gosc = S.rola == net::GOSC;
    int m = std::max(0, net::mapaZ(S.lb.mapa)), np = MP[m];
    float cx = VW*.5f, w = 860*K, h = 720*K, x = cx-w/2, y = VH*.5f-h/2+16*K;
    board(x, y, w, h);
    maska(cx, y-52*K, 150*K);
    naglowek(cx, y+30*K, w-120*K, "Mecz z zapisu", 38*K, 0xFFFFE0A0);
    icon(IM_(m), x+50*K, y+100*K, 150*K);
    text(x+220*K, y+108*K, MN[m], 30*K, 0xFFFFE8A8);
    char c[16];
    czasT(c, p.krok);
    textf(x+220*K, y+150*K, 21*K, 0xFFD0C0A0, 0, "Czas meczu: %s", c);
    float H = 46*K;
    for (int i = 0; i<np; i++) {
        float Y = y+270*K+(i%4)*(H+6*K), X = x+(np>4 ? 40+(i/4)*395 : 140)*K, L = (np>4 ? 385 : 580)*K;
        const net::Miejsce&q = S.lb.s[i];
        bool byl = p.ludzie>>i&1, ja = i == S.slot;
        rect(X, Y, L, H, ja ? 0xD0301A0E : 0xC0100C09);
        rect(X+4*K, Y+5*K, 18*K, H-10*K, PAL[q.kol]);
        icon(IKFL+q.fac, X+30*K, Y+4*K, 38*K);
        std::string nk = q.czlowiek && !nikS(i).empty() ? nikS(i) : std::string(TL(FN[q.fac]));
        text(X+78*K, Y+11*K, nk.c_str(), mies(nk.c_str(), 21*K, L-230*K), 0xFFE0CCA0);
        const char*t = ja ? "Ty" : q.czlowiek ? "gotowy" : byl && !gosc ? "czekam na gracza" : "Komputer";
        text(X+L-14*K, Y+13*K, t, 18*K, ja ? 0xFFFFE8A8 : q.czlowiek ? 0xFF90FF90 : 0xFFA89878, 2);
    }
    int bez = 0;
    for (auto*k : S.kl) bez += k->witaj && k->slot<0;
    bool brak = gosc && S.zp.stan.empty();
    const char*t = brak ? "Nie masz zapisu tego meczu" : bez ? "Jeden z graczy nie ma tego zapisu" : gosc
        ? "Połączono. Mecz zacznie zakładający grę." : "Za nieobecnych zagra komputer";
    text(cx, y+h-196*K, t, 21*K, brak || bez ? 0xFFFF8070 : 0xFF90D0FF, 1);
    if (!gosc) {
        static std::vector<std::string>ad;
        static DWORD at = 0;
        if (GetTickCount()-at>5000) at = GetTickCount(), ad = net::adresy();
        std::string a = std::string(TL("Twój adres:"))+" ";
        for (size_t i = 0; i<ad.size() && i<3; i++) a += (i ? ",  " : "")+ad[i];
        text(cx, y+h-162*K, a.c_str(), mies(a.c_str(), 21*K, w-80*K), 0xFFC8B890, 1);
    }
    float dy = y+h-84*K;
    if (pozycja(cx-250*K, dy, gosc ? "Rozłącz" : "Zamknij grę", 30*K, 5) || hit(VK_ESCAPE)) {
        S.koniec();
        menuT = 4;
        return;
    }
    if (!gosc && S.ludzi()>1 && S.zapisGotowy() && pozycja(cx+250*K, dy-4*K, "Rozpocznij", 36*K, 6))
        S.start(GetTickCount()|1);
}

struct CzatL{std::string t; float z; unsigned c;};
static std::vector<CzatL>czL;
static int czO = 0;  // 1 pisze do wszystkich, 2 do sojusznikow
static std::string czT;
static bool maSoj() {
    for (int i = 0; i<W.np; i++)
        if (i != me && W.pl[i].on && W.pl[i].human && !W.wr(i, me)) return 1;
    return 0;
}

static void wiadomosci(float dt) {
    for (auto&w : S.wi) {
        std::string kt = nikS(w.kto).empty() ? TL(FN[mode ? W.pl[w.kto].fac : S.lb.s[w.kto].fac]) : nikS(w.kto);
        unsigned c = PAL[S.lb.s[w.kto].kol]|0xFF000000;
        if (w.typ<net::W_ATAK) {
            czL.push_back({kt+(w.typ == net::W_SOJ ? std::string(" (")+TL("sojusznicy")+")" : "")+": "+w.t, 14, c});
            if (w.kto != S.slot) snd("INV_CHANGE", {0, 0}, .5f, 1);
        } else if (mode) {
            bool a = w.typ == net::W_ATAK;
            znV.push_back({w.p, w.typ, w.kto, 14});
            pfx("MFX_TELEPORT_CAST", w.p, 60, 2);
            snd(a ? "ORC_HAPPY" : "LEVELUP", {0, 0}, .5f, 1);
            if (w.kto != me) {
                say((kt+": "+skTekst(a ? "Tu atakujemy! (%s - pokaż)" : "Brońcie tego miejsca! (%s - pokaż)", {SK_ATAK})).c_str(), c);
                atkP = w.p;
                atkB = 1;
            }
        }
    }
    S.wi.clear();
    while (czL.size()>7) czL.erase(czL.begin());
    for (size_t i = 0; i<czL.size();)
        if ((czL[i].z -= dt) <= 0) czL.erase(czL.begin()+i);
        else i++;
    for (size_t i = 0; i<znV.size();)
        if ((znV[i].t -= dt) <= 0) znV.erase(znV.begin()+i);
        else i++;
}

static void sygnal(V p, int typ) {
    static DWORD ost = 0;
    if (GetTickCount()-ost<600) return;
    ost = GetTickCount();
    if (!maSoj()) say("Sygnały widzą tylko sojusznicy, a gracz sojusznik nie jest w meczu", 0xFFFF8070);
    else S.powiedz(typ, "", p);
}

// klawiatura czatu; zwraca 1, gdy przejmuje klawisze
static void znakiMapy() {
    for (auto&z : znV) {
        float q = z.t-floorf(z.t);
        unsigned c = z.typ == net::W_ATAK ? 0xFF5038 : 0x60B8FF;
        krag(z.p, 220, 0xFF000000|c, 6);
        krag(z.p, 220+420*q, (unsigned)(220*q)<<24|c, 5);
        float a, b;
        if (proj(OX()+z.p.x, 330, z.p.z, a, b) && a<VW-PW()-60*K)
            text(a, b, z.typ == net::W_ATAK ? "Atak" : "Obrona", 24*K, 0xFF000000|c, 1);
    }
}

// dopisuje do t znaki z klawiatury (uklad gracza, takze polskie litery i cyrylica); ile = najwiecej bajtow
static void wpisuj(std::string&t, size_t ile) {
    if (hitR(VK_BACK) && !t.empty()) {
        while (!t.empty() && ((u8)t.back()&0xC0) == 0x80) t.pop_back();
        if (!t.empty()) t.pop_back();
    }
    BYTE st[256] = {};
    if (keyD[VK_SHIFT]) st[VK_SHIFT] = 0x80;
    if (keyD[VK_RMENU]) st[VK_CONTROL] = st[VK_MENU] = 0x80;
    if (GetKeyState(VK_CAPITAL)&1) st[VK_CAPITAL] = 1;
    for (int v = 0x20; v<0xE0; v++)
        if (hit(v)) {
            WCHAR u[4];
            HKL uk = GetKeyboardLayout(GetWindowThreadProcessId(hwnd(), 0));
            if (ToUnicodeEx(v, MapVirtualKeyA(v, 0), st, u, 4, 0, uk) != 1 || u[0]<32 || t.size()>ile) continue;
            if (u[0] != 32 && gl(u[0]) == &GL[0]) continue;  // tylko znaki, ktore umiemy narysowac
            char o[8] = {};
            WideCharToMultiByte(CP_UTF8, 0, u, 1, o, 7, 0, 0);
            t += o;
        }
}

// wpisywanie nicku w opcjach; zwraca 1, gdy przejmuje klawisze
static bool nikKlawisze() {
    if (!nikP) return 0;
    if (hit(VK_ESCAPE)) nikP = 0;
    else if (hit(VK_RETURN)) nikUstaw(nikT);
    else {
        std::string s = nikT;
        wpisuj(nikT, 60);
        int n = 0;
        for (char c : nikT) n += ((u8)c&0xC0) != 0x80;
        if (n>net::NIKZ || nikT.find('%') != std::string::npos) nikT = s;
    }
    return 1;
}

static bool czatKlawisze() {
    if (!S.wczytany && !(S.rola && !S.mecz && !S.laczy && menuT == 5)) {
        czO = 0;
        return 0;
    }
    if (!czO) {
        if (!hit(VK_RETURN) || conO) return 0;
        czO = mode && maSoj() ? 2 : 1;
        czT = "";
        return 1;
    }
    if (hit(VK_ESCAPE)) {
        czO = 0;
        return 1;
    }
    if (hit(VK_TAB) && mode && maSoj()) czO = 3-czO;
    if (hit(VK_RETURN)) {
        if (net::dobryTekst(czT)) S.powiedz(czO == 2 ? net::W_SOJ : net::W_CZAT, czT);
        czO = 0;
        return 1;
    }
    wpisuj(czT, 150);
    return 1;
}

static void czatRys() {
    float x = 16*K, y = VH-46*K;
    if (czO) {
        float w = std::min(760*K, (mode ? VW-PW() : (float)VW)-30*K);
        std::string p = std::string(TL(czO == 2 ? "Do sojuszników" : "Do wszystkich"))+": ";
        rect(x, y, w, 34*K, 0xE80C0A08);
        frame(x, y, w, 34*K, 0xFFA08858, 1.3f*K);
        text(x+10*K, y+6*K, p.c_str(), 20*K, czO == 2 ? 0xFF90FF90 : 0xFFFFE070);
        float q = tw(p.c_str(), 20*K);
        std::string t = czT+(GetTickCount()/450&1 ? "_" : " ");
        while (t.size()>2 && tw(t.c_str(), 20*K)>w-q-26*K) {
            do t.erase(0, 1);
            while (!t.empty() && ((u8)t[0]&0xC0) == 0x80);
        }
        text(x+10*K+q, y+6*K, t.c_str(), 20*K, 0xFFFFF0C0);
        if (mode && maSoj()) text(x+w-10*K, y-22*K, "Tab: zmień odbiorców", 15*K, 0xFFA89878, 2);
    }
    y -= 8*K;
    for (size_t i = czL.size(); i-->0;) {
        y -= 25*K;
        auto&l = czL[i];
        rect(x, y, std::min((float)VW, tw(l.t.c_str(), 20*K)+16*K), 25*K, 0x90000000);
        text(x+8*K, y+1*K, l.t.c_str(), 20*K, l.c);
    }
}
