// ==========================================================================
// Kampania
// Wyprawa przez Kolonię w stylu roguelike: mapa z gry, wybór drogi, bonusy przed walką i ulepszenia za rudę.
// ==========================================================================

// miejsca na oryginalnej mapie swiata (punkty tekstury 512x512): mapa, tryb, frakcje wrogow, czy razem, trudnosc 0-8
struct Miejsce_{const char*n, *o; float x, y; int mapa, tryb, wr, f[3]; bool razem; int tr;};
static const Miejsce_ KM_[] = {
    {"Plac wymiany", "Tu zaczyna każdy skazaniec", 142, 142, 0, 0, 1, {0}, 0, 0},
    {"Opuszczona kopalnia", "Najemnicy pilnują starych sztolni", 178, 146, 1, 0, 1, {1}, 0, 1},
    {"Most na rzece", "Strażnicy blokują przejście", 168, 207, 0, 0, 1, {0}, 0, 1},
    {"Leśna droga", "W lesie czają się szkodnicy", 204, 193, 1, 0, 1, {1}, 0, 2},
    {"Brama Starego Obozu", "Za mostem czeka Stary Obóz", 228, 224, 1, 0, 1, {0}, 0, 2},
    {"Stary Obóz", "Dwa oddziały magnatów bronią zamku", 255, 262, 2, 0, 2, {0, 0}, 1, 4},
    {"Stara Kopalnia", "Najbogatsze złoże rudy w Kolonii", 275, 113, 0, 0, 1, {0}, 0, 3},
    {"Kanion Trolli", "Orkowie zeszli z gór", 318, 148, 1, 0, 1, {3}, 0, 4},
    {"Ruiny klasztoru", "O ruiny walczą dwie strony", 343, 203, 2, 0, 2, {2, 3}, 0, 5},
    {"Obóz na Bagnie", "Bractwo Śniącego broni świątyni", 405, 295, 2, 0, 2, {2, 2}, 1, 5},
    {"Nowy Obóz", "Lee i magowie wody trzymają tamę", 110, 208, 2, 0, 2, {1, 1}, 1, 3},
    {"Wolna Kopalnia", "Najemnicy nie oddadzą swojej rudy", 125, 322, 1, 0, 1, {1}, 0, 4},
    {"Kamienny Krąg", "Kto utrzyma wieżę, wygra", 200, 288, 3, 1, 3, {1, 2, 0}, 0, 5},
    {"Górska Forteca", "Orkowie zajęli stare mury", 338, 328, 1, 0, 1, {3}, 0, 6},
    {"Cmentarzysko Orków", "Przetrwaj wszystkie fale", 318, 392, 5, 2, 0, {3}, 0, 6},
    {"Zatopiona Wieża", "Kto utrzyma wieżę, wygra", 274, 378, 3, 1, 3, {3, 2, 0}, 0, 7},
    {"Wieża Mgieł", "Dwie armie na jednym szlaku", 265, 340, 2, 0, 2, {2, 0}, 0, 6},
    {"Wieża Xardasa", "Orkowie oblegają wieżę nekromanty", 178, 350, 3, 1, 3, {3, 3, 1}, 0, 7},
    {"Miasto Orków", "Ostatnia bitwa o Barierę", 225, 390, 2, 0, 2, {3, 3}, 1, 8}};
static const int NKM = sizeof KM_/sizeof*KM_, KMEL = NKM-1;

// drogi: skad, dokad i punkty posrednie wzdluz sciezek narysowanych na mapie
struct Droga_{int a, b; std::vector<V2>p;};
static const std::vector<Droga_>&drogiK() {
    static const std::vector<Droga_>D = {
        {0, 1, {{157, 157}, {170, 163}, {179, 160}}},
        {0, 2, {{157, 158}, {162, 172}, {172, 181}, {171, 195}}},
        {1, 3, {{183, 160}, {181, 177}, {190, 188}}},
        {2, 10, {{166, 222}, {162, 238}, {146, 235}, {138, 225}, {136, 210}, {126, 202}, {120, 212}}},
        {2, 4, {{185, 211}, {203, 224}}},
        {3, 4, {{221, 197}, {227, 208}}},
        {3, 6, {{221, 197}, {229, 206}, {252, 202}, {265, 188}, {262, 166}, {267, 148}, {267, 130}}},
        {4, 5, {{235, 232}, {240, 246}}},
        {5, 9, {{270, 283}, {284, 268}, {300, 255}, {312, 246}, {317, 262}, {324, 290}, {336, 296}, {366, 282},
            {390, 288}}},
        {5, 16, {{270, 284}, {276, 311}, {252, 321}}},
        {6, 7, {{290, 105}, {307, 118}}},
        {7, 8, {{314, 172}, {311, 197}, {325, 206}}},
        {8, 9, {{326, 226}, {317, 258}, {324, 290}, {336, 296}, {366, 282}, {390, 288}}},
        {9, 13, {{375, 300}, {345, 304}, {331, 314}}},
        {10, 11, {{99, 221}, {88, 229}, {89, 248}, {98, 268}, {107, 292}, {118, 299}}},
        {10, 12, {{120, 212}, {126, 202}, {136, 210}, {138, 225}, {146, 235}, {135, 243}, {135, 278}, {146, 290},
            {150, 308}, {163, 306}, {172, 289}, {186, 288}}},
        {11, 12, {{140, 318}, {156, 317}, {165, 304}, {172, 289}, {186, 288}}},
        {12, 16, {{217, 300}, {221, 328}, {242, 331}}},
        {12, 17, {{217, 300}, {221, 328}, {208, 343}, {194, 341}}},
        {13, 14, {{336, 350}, {327, 374}}},
        {14, 15, {{300, 391}, {284, 387}}},
        {14, 16, {{310, 374}, {297, 364}, {283, 353}}},
        {15, 18, {{258, 392}, {251, 398}, {238, 405}}},
        {16, 17, {{243, 331}, {221, 328}, {208, 343}, {194, 341}}},
        {16, 18, {{247, 340}, {238, 358}, {244, 384}, {240, 402}}},
        {17, 18, {{194, 341}, {210, 354}, {224, 368}}}};
    return D;
}

// bonusy na cala wyprawe; k >= 0: premia M_*, -1 zapasowe zycie, -2 slabsi wrogowie, -3 wieksza nagroda
struct Bon{const char*n, *a, *b; int ik, k, v, k2, v2;};
static const Bon BON[] = {
    {"Ostre miecze", "Całe wojsko i bohaterowie", "zadają +12% obrażeń", 98, M_SILA, 12, -9, 0},
    {"Ciężkie zbroje", "Całe wojsko i bohaterowie", "mają +12% zdrowia", 100, M_ZDROW, 12, -9, 0},
    {"Bogate złoża", "Kopacze przynoszą", "+25% rudy", 163, M_RUDA, 25, -9, 0},
    {"Dobry las", "Leśnicy przynoszą", "+25% drewna", -1, M_DREW, 25, -9, 0},
    {"Szybkie szkolenie", "Oddziały i bohaterowie", "szkolą się 20% szybciej", -2, M_SZK, 20, -9, 0},
    {"Sprawni cieśle", "Budynki powstają", "25% szybciej", -3, M_BUD, 25, -9, 0},
    {"Grube mury", "Twoje budynki mają", "+35% wytrzymałości", -4, M_MUR, 35, -9, 0},
    {"Legenda Kolonii", "Bohaterowie: +25%", "obrażeń i zdrowia", 52, M_BOH, 25, -9, 0},
    {"Weterani szlaku", "Każdy bohater zaczyna", "o 2 poziomy wyżej", 57, M_POZ, 2, -9, 0},
    {"Nauki mistrzów", "Oddziały i bohaterowie", "zdobywają +50% doświadczenia", 60, M_NAUKA, 50, -9, 0},
    {"Moc run", "Moce z paska wracają", "20% szybciej", 89, M_MOC, 20, -9, 0},
    {"Skupienie", "Zdolności bohaterów wracają", "25% szybciej", 97, M_ZDOL, 25, -9, 0},
    {"Łupy wojenne", "Za pokonanych wrogów dostajesz", "15% ich ceny w rudzie", 92, M_LUPY, 15, -9, 0},
    {"Zioła lecznicze", "Całe wojsko powoli", "wraca do zdrowia", 95, M_REG, 5, -9, 0},
    {"Wielka osada", "Limit populacji", "większy o 20", -5, M_POP, 20, -9, 0},
    {"Wozy z zapasami", "Zaczynasz z zapasem:", "+600 rudy i +400 drewna", 163, M_STARTR, 600, M_STARTD, 400},
    {"Straż przednia", "Zaczynasz z dodatkowym", "oddziałem piechoty", -6, M_PIECH, 1, -9, 0},
    {"Celne oko", "Zaczynasz z dodatkowym", "oddziałem łuczników", -7, M_LUCZ, 1, -9, 0},
    {"Kamienni strażnicy", "Zaczynasz z oddziałem", "golemów", -8, M_GOL, 1, -9, 0},
    {"Druga szansa", "Możesz przegrać", "o jeden mecz więcej", 95, -1, 1, -9, 0},
    {"Strach w szeregach", "Wojska wrogów mają", "10% mniej zdrowia i siły", 99, -2, 10, -9, 0},
    {"Królewska zapłata", "Nagrody w rudzie", "większe o 40%", 92, -3, 40, -9, 0}};
static const int NBON = sizeof BON/sizeof*BON;

// ulepszenia za rude: zostaja na zawsze, takze po przegranej wyprawie
struct Ulk{const char*n, *o; int ik, k, v, k2, v2, mx, cena;};
static const Ulk ULK[] = {
    {"Kuźnia", "+4%% obrażeń wojska", 98, M_SILA, 4, -9, 0, 5, 100},
    {"Płatnerz", "+4%% zdrowia wojska", 100, M_ZDROW, 4, -9, 0, 5, 100},
    {"Kopacze", "+8%% rudy", 163, M_RUDA, 8, -9, 0, 5, 80},
    {"Leśnicy", "+8%% drewna", -1, M_DREW, 8, -9, 0, 5, 60},
    {"Skład", "+150 rudy i +100 drewna na start", -5, M_STARTR, 150, M_STARTD, 100, 5, 70},
    {"Cieśle", "Budynki 8%% szybciej", -3, M_BUD, 8, -9, 0, 5, 60},
    {"Instruktorzy", "Szkolenie 8%% szybciej", -2, M_SZK, 8, -9, 0, 5, 80},
    {"Nauczyciele", "Bohaterowie zaczynają o poziom wyżej", 57, M_POZ, 1, -9, 0, 3, 250},
    {"Medycy", "Jedna przegrana więcej na wyprawę", 95, -1, 1, -9, 0, 2, 400},
    {"Kupcy", "+10%% rudy z nagród", 92, -3, 10, -9, 0, 5, 90}};
static const int NULK = sizeof ULK/sizeof*ULK;

struct Kamp {
    int jest = 0, frac = 0, seed = 0, gdzie = -1, byl = 0, zycia = 0, walk = 0, cel = -1, wybrane = -1;
    int bon[32] = {};
    int ruda = 0, ulep[16] = {}, wypraw = 0, ukon = 0, zost = 0;
};
static Kamp KA;
static bool kaW = 0, kaSklep = 0;
static int kaZ = -1, kaKarty = 0, kaNagr = 0;  // zaznaczone miejsce, wybor bonusu, wynik i nagroda meczu
static const unsigned KAZN = 0x314D414B;
static void kampZapis() {
    net::Zap z;
    const int*p = (const int*)&KA;
    for (size_t i = 0; i<sizeof KA/4; i++) z.i(p[i]);
    net::Zap t;
    t.i(KAZN);
    t.i((int)(sizeof KA/4));
    t.i(net::suma(z.s.data(), z.s.size()));
    if (!plikW("Kampania.bok", t.s+z.s)) lg("kampania: brak zapisu");
}

static void kampWczyt() {
    if (kaW) return;
    kaW = 1;
    std::string t;
    if (!plikC("Kampania.bok", t)) return;
    net::Odc o(t);
    if ((unsigned)o.i() != KAZN || o.i() != (int)(sizeof KA/4)) return;
    unsigned s = o.i();
    if (o.zle || net::suma(o.p, o.k-o.p) != s) return;
    Kamp k;
    for (size_t i = 0; i<sizeof k/4; i++) ((int*)&k)[i] = o.i();
    bool ok = !o.zle && k.frac >= 0 && k.frac<4 && k.gdzie >= -1 && k.gdzie<NKM && k.cel >= -1 && k.cel<NKM && k.ruda >= 0;
    for (int i = 0; i<NULK; i++) ok &= k.ulep[i] >= 0 && k.ulep[i] <= ULK[i].mx;
    for (int i = 0; i<NBON; i++) ok &= k.bon[i] >= 0 && k.bon[i]<40;
    if (ok) KA = k;
    lg("kampania: wczytana %d, ruda %d, miejsce %d", ok, KA.ruda, KA.gdzie);
}

static int ikK(int ik) {
    int f = KA.frac;
    return ik >= 0 ? ik : ik == -1 ? bic(f, LES) : ik == -2 ? bic(f, KOS) : ik == -3 ? bic(f, DOM) : ik == -4
        ? bic(f, WIE) : ik == -5 ? bic(f, DOM, 1) : ik == -6 ? uic(f, INF) : ik == -7 ? uic(f, ARCH) : uic(f, GOLEM);
}
static bool dostepne(int m) {
    if (!KA.jest || KA.cel >= 0) return KA.jest && m == KA.cel;
    if (KA.gdzie<0) return m == 0;
    for (auto&d : drogiK())
        if (d.a == KA.gdzie && d.b == m) return 1;
    return 0;
}

static int premK(int k) {
    int s = 0;
    for (int i = 0; i<NBON; i++) s += KA.bon[i]*((BON[i].k == k ? BON[i].v : 0)+(BON[i].k2 == k ? BON[i].v2 : 0));
    for (int i = 0; i<NULK; i++) s += KA.ulep[i]*((ULK[i].k == k ? ULK[i].v : 0)+(ULK[i].k2 == k ? ULK[i].v2 : 0));
    return s;
}
static int nagroda(int m) {return (120+45*KM_[m].tr+(m == KMEL ? 400 : 0))*(100+premK(-3))/100;}

// trzy rozne bonusy, zawsze te same dla tej walki: wyjscie do menu ich nie losuje na nowo
static void kartyK(int*k) {
    Rng r;
    r.s = unsigned(KA.seed)*2654435761u+KA.walk*7919u+17;
    for (int i = 0; i<9; i++) r.f();
    for (int i = 0; i<3; i++)
        for (; ;) {
            k[i] = std::min(NBON-1, int(r.f()*NBON));
            bool zle = i>0 && k[i] == k[0] || i>1 && k[i] == k[1];
            if (BON[k[i]].k == M_MOC && premK(M_MOC) >= 60 || BON[k[i]].k == M_ZDOL && premK(M_ZDOL) >= 75) zle = 1;
            if (BON[k[i]].k == M_POZ && premK(M_POZ) >= 8) zle = 1;
            if (!zle) break;
        }
}

static void nowaWyprawa(int f) {
    KA.jest = 1;
    KA.frac = f;
    KA.seed = GetTickCount()|1;
    KA.gdzie = KA.cel = KA.wybrane = -1;
    KA.byl = KA.walk = 0;
    memset(KA.bon, 0, sizeof KA.bon);
    KA.zycia = 1+premK(-1);
    KA.wypraw++;
    kaZ = 0;
    kampZapis();
}

static void kampMecz(int m) {
    const Miejsce_&q = KM_[m];
    net::Przebieg p;
    p.mapa = net::mapaH(q.mapa);
    p.seed = GetTickCount()|1;
    p.tryb = q.tryb;
    p.diff = q.tr<2 ? 0 : q.tr<6 ? 1 : 2;
    p.tempo = tempoSel;
    p.kampS = KA.seed;
    p.kampM = m+1;
    for (int i = 0; i<GRM; i++) {
        p.fac[i] = i ? q.f[(i-1)%std::max(1, q.wr)] : KA.frac;
        p.team[i] = i && q.razem ? 2 : 0;
        p.kol[i] = kolSel[i];
    }
    for (int k = 0; k<NMO; k++) p.mo[0][k] = premK(k);
    int s = q.tr*5-10+KA.ukon*8-premK(-2);
    p.mo[1][M_SILA] = p.mo[1][M_ZDROW] = std::max(-60, s);
    p.mo[1][M_RUDA] = p.mo[1][M_DREW] = std::max(0, q.tr*5+KA.ukon*8);
    kaWyn = 0;
    lg("kampania: miejsce %d, walka %d, sila wroga %d", m, KA.walk, s);
    startGame(0, 0, &p);
}

// koniec meczu: raz na walke; zapis wczytany po fakcie juz nic nie zmienia
static void kampKoniec(bool win) {
    const net::Przebieg&p = PRZ;
    kaWyn = 0;
    if (powt || S.mecz || !p.kampM || !KA.jest || p.kampS != KA.seed || KA.cel != p.kampM-1) return;
    int m = KA.cel;
    KA.cel = -1;
    KA.walk++;
    kaNagr = win ? nagroda(m) : 30;
    KA.ruda = std::min(999999, KA.ruda+kaNagr);
    if (win) {
        KA.gdzie = m;
        KA.byl |= 1<<m;
        KA.zost = 0;
        kaWyn = m == KMEL ? 3 : 1;
        if (m == KMEL) KA.jest = 0, KA.ukon++;
    } else {
        kaWyn = --KA.zycia<0 ? 4 : 2;
        if (KA.zycia<0) KA.jest = 0;
    }
    kaZ = -1;
    kampZapis();
    lg("kampania: wynik %d, ruda %d, zycia %d", kaWyn, KA.ruda, KA.zycia);
}

static const char*wynikK() {
    static char b[200];
    static const char*T[5] = {"", "Szlak otwarty: +%d rudy", "Porażka: +%d rudy, możesz spróbować jeszcze raz",
        "Bariera pada! Wyprawa ukończona: +%d rudy", "Koniec wyprawy: +%d rudy, ulepszenia zostają"};
    sprintf(b, TL(T[kaWyn]), kaNagr);
    return b;
}

static void liniaK(V2 a, V2 b, float gr, float od, float&faza, unsigned c) {
    float dx = b.x-a.x, dy = b.y-a.y, l = std::max(.01f, sqrtf(dx*dx+dy*dy));
    for (; faza<l; faza += od) {
        float x = a.x+dx*faza/l, y = a.y+dy*faza/l;
        rect(x-gr/2-1.5f*K, y-gr/2-1.5f*K, gr+3*K, gr+3*K, 0xD0100804);
        rect(x-gr/2, y-gr/2, gr, gr, c);
    }
    faza -= l;
}

static void sklepK(float cx, float cy) {
    float w = 940*K, h = 800*K, x = cx-w/2, y = cy-h/2+10*K;
    board(x, y, w, h);
    maska(cx, y-52*K, 150*K);
    naglowek(cx, y+28*K, w-120*K, "Ulepszenia", 38*K, 0xFFFFE0A0);
    icon(163, cx-80*K, y+78*K, 34*K);
    textf(cx-38*K, y+82*K, 24*K, 0xFFA8B8FF, 0, "%d", KA.ruda);
    for (int i = 0; i<NULK; i++) {
        const Ulk&u = ULK[i];
        float X = x+36*K+i%2*438*K, Y = y+128*K+i/2*112*K, W0 = 428*K, H = 104*K;
        int lv = KA.ulep[i], c = u.cena*(lv+1);
        bool mx_ = lv >= u.mx, st = !mx_ && KA.ruda >= c, o = over(X, Y, W0, H);
        rect(X, Y, W0, H, o && st ? 0xE03A2010 : 0xC0100C09);
        frame(X, Y, W0, H, o && st ? 0xFFD8A040 : 0xFF40382C, 1.4f*K);
        icon(ikK(u.ik), X+8*K, Y+14*K, 76*K, mx_ || st ? 0xFFFFFFFF : 0xFF908880);
        text(X+94*K, Y+10*K, u.n, 24*K, 0xFFFFE8B0);
        char b[120];
        sprintf(b, TL(u.o), 0);
        text(X+94*K, Y+40*K, b, mies(b, 17*K, W0-104*K), 0xFFC8B890);
        for (int k = 0; k<u.mx; k++) {
            rect(X+94*K+k*24*K, Y+72*K, 20*K, 12*K, 0xFF40382C);
            if (k<lv) rect(X+95*K+k*24*K, Y+73*K, 18*K, 10*K, 0xFFFFC040);
        }
        if (mx_) text(X+W0-14*K, Y+66*K, "Najwyższy poziom", 17*K, 0xFF90FF90, 2);
        else textf(X+W0-14*K, Y+63*K, 23*K, st ? 0xFFA8B8FF : 0xFFFF7060, 2, "%d", c);
        if (st && click(X, Y, W0, H)) {
            KA.ruda -= c;
            KA.ulep[i]++;
            if (u.k == -1 && KA.jest) KA.zycia++;
            kampZapis();
            snd("LEVELUP", {0, 0}, .5f, 1);
        }
    }
    if (pozycja(cx, y+h-76*K, "Wróć", 32*K, 51) || hit(VK_ESCAPE)) kaSklep = 0;
}

static void kartyRys(float cx, float cy) {
    int k[3];
    kartyK(k);
    naglowek(cx, cy-330*K, 900*K, "Wybierz bonus na tę wyprawę", 40*K, 0xFFFFE0A0);
    for (int i = 0; i<3; i++) {
        const Bon&b = BON[k[i]];
        float w = 330*K, h = 470*K, x = cx+(i-1)*360*K-w/2, y = cy-240*K;
        bool o = over(x, y, w, h);
        board(x, y, w, h);
        if (o) frame(x+6*K, y+6*K, w-12*K, h-12*K, 0xFFFFC850, 3*K);
        nine(tSlot, x+w/2-90*K, y+36*K, 180*K, 180*K, .3f, 34*K);
        icon(ikK(b.ik), x+w/2-74*K, y+52*K, 148*K);
        text(x+w/2, y+244*K, b.n, mies(b.n, 31*K, w-50*K), o ? 0xFFFFF0C0 : 0xFFFFD890, 1);
        text(x+w/2, y+306*K, b.a, mies(b.a, 21*K, w-44*K), 0xFFD8C8A8, 1);
        text(x+w/2, y+338*K, b.b, mies(b.b, 21*K, w-44*K), 0xFFD8C8A8, 1);
        if (KA.bon[k[i]]) textf(x+w/2, y+394*K, 18*K, 0xFF90D0FF, 1, "Masz już: %d", KA.bon[k[i]]);
        if (click(x, y, w, h)) {
            int m = kaZ;
            KA.bon[k[i]]++;
            if (b.k == -1) KA.zycia++;
            KA.cel = m;
            kaKarty = 0;
            kampZapis();
            kampMecz(m);
            return;
        }
    }
    if (pozycja(cx, cy+272*K, "Wróć", 32*K, 52) || hit(VK_ESCAPE)) kaKarty = 0;
}

static void kampania() {
    kampWczyt();
    float cx = VW*.5f, cy = VH*.5f;
    if (kaSklep) {
        sklepK(cx, cy);
        return;
    }
    if (kaKarty) {
        kartyRys(cx, cy);
        return;
    }
    if (hit(VK_ESCAPE)) {
        menuT = 0;
        return;
    }
    if (!KA.jest) {
        float w = 1000*K, h = 700*K, x = cx-w/2, y = cy-h/2+16*K;
        board(x, y, w, h);
        maska(cx, y-58*K, 160*K);
        naglowek(cx, y+30*K, w-120*K, "Kampania", 42*K, 0xFFFFE0A0);
        const char*t = "Przejdź przez Kolonię od placu wymiany aż do Miasta Orków.";
        text(cx, y+92*K, t, mies(t, 23*K, w-80*K), 0xFFE0D0B0, 1);
        t = "Przed każdą walką wybierasz bonus, a za rudę z wygranych kupujesz ulepszenia.";
        text(cx, y+124*K, t, mies(t, 21*K, w-80*K), 0xFFC0B090, 1);
        static int f = 0;
        for (int i = 0; i<4; i++)
            if (karta(x+50*K+i*228*K, y+180*K, 214*K, 250*K, bic(i, HQ), FN[i], f == i, IKFL+i)) f = i;
        if (kaWyn >= 3) text(cx, y+452*K, wynikK(), 25*K, kaWyn == 3 ? 0xFF90FF90 : 0xFFFF9070, 1);
        textf(cx, y+492*K, 20*K, 0xFFC8B890, 1, "Ruda: %d   Wyprawy: %d   Ukończone: %d", KA.ruda, KA.wypraw, KA.ukon);
        float Y = y+h-92*K;
        if (pozycja(cx-310*K, Y, "Wróć", 32*K, 53)) menuT = 0;
        if (pozycja(cx, Y, "Ulepszenia", 32*K, 54)) kaSklep = 1;
        if (pozycja(cx+310*K, Y-3*K, "Nowa wyprawa", 36*K, 55)) kaWyn = 0, nowaWyprawa(f);
        return;
    }
    // mapa swiata z gry
    float mh = std::min(VH-60*K, (VW-560*K)*420/404), mw = mh*404/420, X0 = (VW-mw-530*K)/2, Y0 = cy-mh/2;
    tile(tMapa, X0, Y0, mw, mh, 56/512.f, 52/512.f, 460/512.f, 472/512.f, 0xFFFFFFFF);
    auto P_ = [&](float x, float y) {return V2{X0+(x-56)*mw/404, Y0+(y-52)*mh/420};};
    float t = GetTickCount()%2000/2000.f, pul = .5f+.5f*sinf(t*6.283f);
    for (int prz_ = 0; prz_<2; prz_++)
        for (auto&d : drogiK()) {
            bool by = KA.byl>>d.a&1 && KA.byl>>d.b&1, dos = d.a == KA.gdzie && dostepne(d.b);
            if ((by || dos) != prz_) continue;
            unsigned c = by ? 0xFFFFD060 : dos ? 0xFFFFF0C0 : 0xFFE8B870;
            float gr = (by || dos ? 6.5f : 3.5f)*K, fz = dos ? t*14*K : 0;
            V2 a = P_(KM_[d.a].x, KM_[d.a].y);
            for (auto&q : d.p) {
                V2 b = P_(q.x, q.y);
                liniaK(a, b, gr, 14*K, fz, c);
                a = b;
            }
            liniaK(a, P_(KM_[d.b].x, KM_[d.b].y), gr, 14*K, fz, c);
        }
    int nad = -1;
    for (int i = 0; i<NKM; i++) {
        V2 p = P_(KM_[i].x, KM_[i].y);
        bool by = KA.byl>>i&1, dos = dostepne(i);
        float s = (i == KMEL ? 62 : 46)*K;
        if (dos) s += 6*K*pul;
        if (over(p.x-s/2, p.y-s/2, s, s)) nad = i;
        if (dos || i == kaZ) tile(tGlow, p.x-s*1.5f, p.y-s, s*3, s*2, 0, 0, 1, 1, 0xFFFFFFFF);
        rect(p.x-s/2+2*K, p.y-s/2+2*K, s-4*K, s-4*K, by ? 0xF03A2A10 : dos ? 0xF0501C10 : 0xD0100C08);
        icon(IKFL+(by ? KA.frac : KM_[i].f[0]), p.x-s*.4f, p.y-s*.4f, s*.8f, by || dos ? 0xFFFFFFFF : 0xFF8C8478);
        frame(p.x-s/2, p.y-s/2, s, s, i == kaZ ? 0xFFFFF0C0 : dos ? 0xFFFFB040 : by ? 0xFFC09030 : 0xFF504030, 2*K);
        if (i == KA.gdzie) text(p.x, p.y-s/2-22*K, "Tu jesteś", 17*K, 0xFFFFFFFF, 1);
    }
    if (nad >= 0 && click(0, 0, (float)VW, (float)VH)) kaZ = nad;
    if (nad >= 0) {
        V2 p = P_(KM_[nad].x, KM_[nad].y);
        float w = tw(KM_[nad].n, 20*K)+20*K, x = std::max(4*K, std::min(p.x-w/2, X0+mw-w));
        rect(x, p.y+34*K, w, 28*K, 0xF00C0A09);
        text(x+w/2, p.y+37*K, KM_[nad].n, 20*K, 0xFFFFE8A8, 1);
    }
    if (kaZ<0)
        for (int i = 0; i<NKM && kaZ<0; i++)
            if (dostepne(i)) kaZ = i;
    // prawa strona: wybrane miejsce, bonusy i ruda
    float x = X0+mw+16*K, w = 510*K, y = Y0, h = mh;
    board(x, y, w, h);
    float mx0 = x+w/2;
    naglowek(mx0, y+26*K, w-60*K, "Kampania", 34*K, 0xFFFFE0A0);
    icon(163, x+34*K, y+74*K, 32*K);
    textf(x+72*K, y+78*K, 23*K, 0xFFA8B8FF, 0, "%d", KA.ruda);
    textf(x+w-32*K, y+78*K, 20*K, KA.zycia ? 0xFFFFE8A8 : 0xFFFF9070, 2, "Możesz przegrać: %d", KA.zycia);
    if (kaZ >= 0) {
        const Miejsce_&q = KM_[kaZ];
        float Y = y+124*K;
        text(mx0, Y, q.n, mies(q.n, 32*K, w-60*K), 0xFFFFF0C0, 1);
        text(mx0, Y+40*K, q.o, mies(q.o, 20*K, w-50*K), 0xFFC8B890, 1);
        icon(IMAP+q.mapa, x+32*K, Y+78*K, 116*K);
        static const char*TG[3] = {"Zniszcz wroga", "Władca Wieży", "Obrona"};
        text(x+166*K, Y+82*K, MN[q.mapa], 22*K, 0xFFE8D8B0);
        text(x+166*K, Y+110*K, TG[q.tryb], 20*K, 0xFFC8B890);
        for (int i = 0; i<std::max(1, q.wr); i++) icon(IKFL+q.f[i], x+166*K+i*42*K, Y+138*K, 38*K);
        if (q.razem) text(x+172*K+q.wr*42*K, Y+148*K, "w sojuszu", 18*K, 0xFFFF9070);
        int s = q.tr*5-10+KA.ukon*8-premK(-2);
        textf(x+32*K, Y+206*K, 20*K, 0xFFD8C8A0, 0, "Siła wrogów: %+d%%", std::max(-60, s));
        textf(x+w-32*K, Y+206*K, 20*K, 0xFFA8B8FF, 2, "Nagroda: %d rudy", nagroda(kaZ));
        bool by = KA.byl>>kaZ&1, dos = dostepne(kaZ);
        if (dos) {
            if (pozycja(mx0, Y+246*K, "Walcz", 38*K, 56) || hit(VK_RETURN)) {
                if (KA.cel == kaZ) kampMecz(kaZ);
                else kaKarty = 1;
                return;
            }
        } else text(mx0, Y+258*K, by ? "Szlak otwarty" : "Nie prowadzi tu jeszcze droga", 21*K, 0xFFA09080, 1);
        if (KA.cel >= 0 && dos) text(mx0, Y+302*K, "Walka już trwa: bonus wybrany", 17*K, 0xFF90D0FF, 1);
    }
    float Y = y+462*K, s = 52*K;
    text(x+32*K, Y-28*K, "Bonusy wyprawy", 20*K, 0xFFFFE0A0);
    int n = 0;
    for (int i = 0; i<NBON; i++) {
        if (!KA.bon[i]) continue;
        float bx = x+32*K+n%8*(s+4*K), by = Y+n/8*(s+4*K);
        n++;
        rect(bx, by, s, s, 0xC0100C09);
        icon(ikK(BON[i].ik), bx+3*K, by+3*K, s-6*K);
        frame(bx, by, s, s, 0xFF604828);
        if (KA.bon[i]>1) textf(bx+s-4*K, by+s-22*K, 19*K, 0xFFFFFFFF, 2, "%d", KA.bon[i]);
        if (over(bx, by, s, s)) {
            std::string a = std::string(TL(BON[i].n))+": "+TL(BON[i].a)+" "+TL(BON[i].b);
            float z = mies(a.c_str(), 19*K, w-40*K);
            rect(x+10*K, Y+3*(s+4*K), w-20*K, 30*K, 0xF00C0A09);
            text(mx0, Y+3*(s+4*K)+4*K, a.c_str(), z, 0xFFFFE8A8, 1);
        }
    }
    if (!n) text(x+32*K, Y+6*K, "Pierwszy wybierzesz przed walką", 18*K, 0xFFA09080);
    if (kaWyn) text(mx0, y+h-236*K, wynikK(), mies(wynikK(), 21*K, w-50*K), kaWyn == 1 ? 0xFF90FF90 : 0xFFFF9070, 1);
    Y = y+h-196*K;
    if (pozycja(mx0, Y, "Ulepszenia", 30*K, 57)) kaSklep = 1;
    static DWORD pew = 0;
    bool pe = pew && GetTickCount()-pew<4000;
    if (pozycja(mx0, Y+54*K, pe ? "Na pewno?" : "Porzuć wyprawę", 26*K, 58)) {
        if (pe) KA.jest = 0, KA.cel = -1, kaWyn = 0, pew = 0, kampZapis();
        else pew = GetTickCount();
    }
    if (pozycja(mx0, Y+106*K, "Wróć", 30*K, 59)) menuT = 0;
}
