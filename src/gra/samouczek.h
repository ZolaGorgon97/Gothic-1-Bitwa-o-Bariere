// ==========================================================================
// Samouczek
// Krótki mecz krok po kroku; komputer w nim nie buduje i nie atakuje.
// ==========================================================================
static int samK = 0;  // numer kroku
static size_t samR = 0;  // ile rozkazow bylo na poczatku kroku
static V samKam{};
static float samZ = 0;
static bool samZm = 0;
struct KrokS{const char*n, *a, *b;};
static const KrokS SAM[] = {{"Kamera", "Przesuń widok klawiszami %s, %s, %s, %s albo strzałkami",
    "i przybliż obraz kółkiem myszy"}, {"Pierwszy dom", "W zakładce Budynki kliknij Dom, a gdy będzie gotowy,",
    "kliknij go jeszcze raz i postaw obok twierdzy"}, {"Drewno", "Postaw chatę leśniczego blisko drzew:",
    "leśnicy sami zaczną zwozić drewno"}, {"Koszary", "Postaw koszary. Rudę zbierają w tym czasie",
    "kopacze z kopalni, więc postaw też kopalnię przy rudzie"},
    {"Pierwszy oddział", "Kliknij koszary i zamów oddział w zakładce Wojsko.",
    "Prawym przyciskiem ustawisz punkt zbiórki"}, {"Rozkazy", "Zaznacz oddział ramką albo kliknięciem",
    "i wyślij go gdzieś prawym przyciskiem myszy"}, {"Szyk", "Zaznacz oddział, przytrzymaj prawy przycisk",
    "i przeciągnij, aby ustawić szereg"}, {"Grupy", "Zaznacz oddział i wciśnij Ctrl+1.",
    "Potem klawisz 1 wybierze go z każdego miejsca"},
    {"Posterunek", "Wyślij wojsko pod najbliższą flagę i przejmij ją.",
    "Wokół własnego posterunku też można budować"}, {"Bohater", "W zakładce Bohaterowie wezwij bohatera.",
    "Za pokonanych wrogów dostaje doświadczenie, do 10. poziomu"},
    {"Zdolność bohatera", "Bohater ma już 5. poziom. Zaznacz go", "i użyj jego zdolności klawiszem %s albo %s"},
    {"Moce", "Postaw wieżę magów, a potem wybierz moc", "z paska po lewej albo klawiszem %s"},
    {"Zwycięstwo", "Klawisz %s zaznacza całe wojsko.", "Zniszcz twierdzę wroga, aby skończyć samouczek"}};

static const int SAMN = sizeof SAM/sizeof*SAM;
static void samPocz() {
    samR = PRZ.w.size();
    samKam = {SCX, SCZ};
    samZ = zoom;
    samZm = 0;
}

static void startSamouczka() {
    int m = mapSel, f = facSel, t = trybSel, d = diffSel;
    mapSel = facSel = trybSel = 0;
    diffSel = 0;
    startGame(0, 1);
    mapSel = m;
    facSel = f;
    trybSel = t;
    diffSel = d;
    samK = 0;
    samPocz();
}

static bool samRozkaz(int typ) {
    for (size_t i = samR; i<PRZ.w.size(); i++)
        if (PRZ.w[i].kto == me && PRZ.w[i].r.typ == typ) return 1;
    return 0;
}

static bool samGotowe() {
    auto ma = [](int t) {return W.count(me, t, 1)>0;};
    int bo = 0, od = 0;
    for (auto&u : W.U)
        if (u.on && u.own == me && !u.dom) bo += u.type >= HERO0, od += u.type >= INF && u.type <= MAGE && u.dow;
    switch (samK) {
    case 0:
        samZm |= fabsf(zoom-samZ)>50;
        return samZm && dist({SCX, SCZ}, samKam)>900;
    case 1:
        return ma(DOM);
    case 2:
        return ma(LES);
    case 3:
        return ma(KOS);
    case 4:
        return od>0;
    case 5:
        return samRozkaz(net::R_ROZKAZ);
    case 6:
        return samRozkaz(net::R_SZYK);
    case 7:
        return !grp[1].empty();
    case 8:
        for (auto&b : W.B)
            if (b.on && b.type == FLA && b.own == me) return 1;
        return 0;
    case 9:
        return bo>0;
    case 10:
        return samRozkaz(net::R_ZDOL);
    case 11:
        return samRozkaz(net::R_MOC);
    }
    return 0;
}

static void samNast() {
    if (samK+1 >= SAMN) return;
    samK++;
    lg("samouczek: krok %d, czas %.0f", samK, W.time);
    snd("LEVELUP", {0, 0}, .5f, 1);
    zlecA(net::R_KOD, 1, 500);
    if (samK == 10) zlecA(net::R_KOD, 3, 2000);
    samPocz();
}

static void samouczek() {
    if (!W.nauka || mode != 1) return;
    if (samGotowe()) samNast();
    const KrokS&s = SAM[samK];
    float w = 700*K, h = 132*K, x = (VW-PW()-w)/2, y = 8*K;
    board(x, y, w, h);
    textf(x+26*K, y+16*K, 17*K, 0xFFA89878, 0, "Krok %d z %d", samK+1, SAMN);
    text(x+w/2, y+12*K, s.n, 25*K, 0xFFFFE8A8, 1);
    std::string ta = samK ? skTekst(s.a, {SK_WOJSKO}) : skTekst(s.a, {SK_GORA, SK_DOL, SK_LEWO, SK_PRAWO});
    std::string tb = samK == 10 ? skTekst(s.b, {SK_ZD1, SK_ZD2}) : skTekst(s.b, {SK_M1});
    text(x+w/2, y+48*K, ta.c_str(), mies(ta.c_str(), 21*K, w-50*K), 0xFFE8DCC0, 1);
    text(x+w/2, y+76*K, tb.c_str(), mies(tb.c_str(), 21*K, w-50*K), 0xFFE8DCC0, 1);
    if (samK+1<SAMN && button(x+w-150*K, y+10*K, 128*K, 30*K, "Pomiń krok")) samNast();
}

static bool nadSam() {
    float w = 700*K;
    return W.nauka && my<140*K && fabsf(mx-(VW-PW())/2)<w/2;
}

// proby okien: 80 bohater, zdolnosci, zapis i wczytanie; 81 powtorka i samouczek
static void probyOkien() {
    static DWORD t0 = GetTickCount();
    static int k = 0;
    if (!TST || cfgWalka<80 || cfgWalka>82) return;
    float t = (GetTickCount()-t0)*.001f;
    static const float C80[] = {2, 5, 8, 11, 15, 19, 23}, C81[] = {2, 20, 23, 27, 31, 38, 44, 50},
        C82[] = {1, 4, 7, 10, 13, 16, 24, 27, 30};
    const float*c = cfgWalka == 80 ? C80 : cfgWalka == 81 ? C81 : C82;
    int n = cfgWalka == 80 ? 7 : cfgWalka == 81 ? 8 : 9;
    if (k >= n || t<c[k]) return;
    int q = k++;
    lg("proba okien %d: %d, tryb %d", cfgWalka, q, mode);
    if (cfgWalka == 80) {
        static int h = 0;
        V s = W.pl[me].start, p{s.x*.6f+W.S*.2f, s.z*.6f+W.S*.2f};
        if (q == 0) {
            sel.clear();
            for (int i = 0; i<NHE; i++) {
                int u = W.addU(me, HERO0+i, {p.x+(i%6)*170.f, p.z+(i/6)*200.f});
                W.U[u].poz = i;
                if (i>1) W.dosw(W.uref(u), i*900);
                if (!i) h = W.uref(u), sel.push_back(h);
            }
            W.dosw(h, 2600);
            for (int i : W.sklad(W.oddzial(me, INF, {p.x-500, p.z}))) W.U[i].poz = 3;
            for (int i = 0; i<4; i++) W.oddzial(1, INF, {p.x+900, p.z-600+i*380.f});
            SCX = p.x+300;
            SCZ = p.z;
            zoom = 1700;
        }
        if (q == 1) zdolSel(1, p);
        if (q == 1) znV.push_back({{p.x+700, p.z+300}, net::W_ATAK, 0, 14}), znV.push_back({{p.x-700, p.z-300}, net::W_OBRONA, 0, 14});
        if (q == 2) {
            for (size_t i = 0; i<W.U.size(); i++)
                if (W.U[i].on && W.U[i].own == me && W.U[i].type >= HERO0)
                    zlecA(net::R_ZDOL, W.uref((int)i), i%2, 0, {p.x+900, p.z});
        }
        if (q == 3) zapiszMecz(0), lg("przed: %08x", W.odcisk()), mode = 2;
        if (q == 4) plO = 1, otworzPliki(0), plW = 0;
        if (q == 5) mode = 1, plO = 0, lg("wczytanie %d", wczytajMecz(PL[0].n));
        return;
    }
    if (cfgWalka == 82) {
        if (q == 0) kaW = 1, KA = Kamp(), KA.ruda = 640, doMenu(), menuT = 9;
        if (q == 1) nowaWyprawa(0);
        if (q == 2) kaSklep = 1, KA.ulep[0] = 2, KA.ulep[7] = 1;
        if (q == 3) kaSklep = 0, kaKarty = 1, kaZ = 0;
        if (q == 4) kaKarty = 0, KA.bon[0] = 2, KA.bon[16] = 1, KA.bon[18] = 1, KA.bon[15] = 1, KA.bon[8] = 1, KA.cel = 0, kampMecz(0);
        if (q == 5) W.elim(1);
        if (q == 6) doMenu(), menuT = 9;
        if (q == 7) KA.byl = 1|4|1<<10|1<<12|1<<16, KA.gdzie = 16, KA.walk = 5, kaZ = 18;
        if (q == 8) KA.cel = 18, KA.zycia = 0, kampMecz(18), W.elim(0);
        return;
    }
    if (q == 0) zlecA(net::R_KOD, 1, 9000), zlecA(net::R_KOD, 2, 100), cfgSpeed = 6;
    if (q == 1) cfgSpeed = 1, doMenu();
    if (q == 2) menuT = 7, otworzPliki(1), plW = 0;
    if (q == 3) menuT = 0, startPowtorki(PL[0].n);
    if (q == 4) powS = 8;
    if (q == 5) powS = 1, powM = 0;
    if (q == 6) doMenu(), startSamouczka();
    if (q == 7) samK = 8, samNast(), samNast();
}

static void probaZapisu() {
    std::string t;
    if (!getenv("WCZYT")) return;
    listaPlikow(2);
    bool ok = !PL.empty() && plikC(PL[0].n, t) && !net::plikO(t, zPl);
    if (ok) S.zapisLobby(&zPl);
    lg("proba zapisu sieci: %d", ok);
}
