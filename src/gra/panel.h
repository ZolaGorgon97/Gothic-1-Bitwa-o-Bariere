// ==========================================================================
// Panel gry i statystyki
// Minimapa, budynki, wykres po meczu i pasek odtwarzacza.
// ==========================================================================
struct Prob{float t; int v[4][GRM];};
static std::vector<Prob>ST;
static float stCo = 3;
static int stZ = 0;  // stZ: wybrany wykres
static bool plO = 0;  // lista zapisow otwarta w pauzie
static void zapiszMecz(bool sam);
static void samouczek();
static void pasekPowtorki();
static void czatRys();
// pasek odtwarzacza muzyki z linku: pauza, moment utworu, glosnosc, wylaczenie
static void statProbka(bool koniec) {
    if (stNowy) stNowy = 0, ST.clear();
    if (ST.empty()) stCo = 3;
    else if (ST.back().t>W.time) ST.clear(), stCo = 3;
    else if (!koniec && W.time-ST.back().t<stCo) return;
    Prob q{};
    q.t = W.time;
    for (auto&u : W.U)
        if (u.on && u.own >= 0 && u.own<W.np && u.type != WORK && u.zycie <= 0) q.v[0][u.own]++;
    for (int i = 0; i<W.np; i++) q.v[1][i] = W.pl[i].zeb, q.v[2][i] = W.pl[i].kills;
    for (auto&b : W.B)
        if (b.on && b.own >= 0 && b.own<W.np && !flaga(b.type)) q.v[3][b.own]++;
    ST.push_back(q);
    if (ST.size()>240) {
        std::vector<Prob>n;
        for (size_t i = 0; i<ST.size(); i += 2) n.push_back(ST[i]);
        ST = n;
        stCo *= 2;
    }
}

static void wykres(float x, float y, float w, float h) {
    static const char*N[4] = {"Armia", "Surowce", "Zabici", "Budynki"},
        *O[4] = {"Liczba wojowników", "Zebrana ruda i drewno razem", "Zabici wrogowie i zniszczone budynki",
        "Liczba budynków"};
    float bw = (w-18*K)/4, leg = W.np>4 ? 24*K : 0;
    for (int i = 0; i<4; i++)
        if (button(x+i*(bw+6*K), y, bw, 42*K, N[i], stZ == i)) stZ = i;
    y += 50*K;
    h -= 50*K+leg;
    float gx = x+62*K, gy = y+30*K, gw = w-76*K, gh = h-94*K;
    rect(x, y, w, h-34*K, 0xC0080706);
    frame(x, y, w, h-34*K, 0xFF4A443A, 1.2f*K);
    text(gx, y+6*K, O[stZ], 17*K, 0xFFB8A888);
    if (ST.size()<2) {
        text(x+w/2, y+h*.4f, "Mecz był za krótki na wykres", 20*K, 0xFFB8A888, 1);
        return;
    }
    int mx_ = 1;
    for (auto&q : ST)
        for (int i = 0; i<W.np; i++) mx_ = std::max(mx_, q.v[stZ][i]);
    int kr = 1;
    for (int m = 1; ; m *= 10) {
        bool ok = 0;
        for (int f : {1, 2, 5})
            if (m*f*5 >= mx_) {
                kr = m*f;
                ok = 1;
                break;
            }
        if (ok) break;
    }
    int kn = std::max(2, (mx_+kr-1)/kr), gora = kr*kn;
    float T = std::max(1.f, ST.back().t);
    for (int i = 0; i <= kn; i++) {
        float Y = gy+gh-gh*i/kn;
        rect(gx, Y, gw, 1.f, i ? 0x50A09478 : 0xFF8C8068);
        textf(gx-8*K, Y-10*K, 16*K, 0xFFB8A888, 2, "%d", kr*i);
    }
    int mk = 60;
    for (int k : {60, 120, 300, 600, 1200, 3600}) {
        mk = k;
        if (T/k <= 8) break;
    }
    if (T<60) mk = T<20 ? 5 : 15;
    for (int t = 0; t <= T; t += mk) {
        float X = gx+gw*t/T;
        rect(X, gy+gh, 1.f, 5*K, 0xFF8C8068);
        textf(X, gy+gh+7*K, 15*K, 0xFFB8A888, 1, "%d:%02d", t/60, t%60);
    }
    for (int p = W.np-1; p >= 0; p--)
        for (int c = 0; c<2; c++) {
            float px = 0, py = 0;
            for (size_t i = 0; i<ST.size(); i++) {
                float X = gx+gw*ST[i].t/T, Y = gy+gh-gh*ST[i].v[stZ][p]/gora;
                if (i) {
                    float d = std::max(fabsf(X-px), fabsf(Y-py));
                    int n = std::min(400, int(d/(1.4f*K))+1);
                    float g = (c ? 2.6f : 5.f)*K;
                    for (int k = 0; k<n; k++)
                        rect(px+(X-px)*k/n-g/2, py+(Y-py)*k/n-g/2, g, g, c ? PC[p] : 0xB0080604);
                }
                px = X;
                py = Y;
            }
        }
    int nad = (int)ST.size()-1;
    bool o = over(gx, gy, gw, gh);
    if (o) {
        float t = (mx-gx)/gw*T;
        for (size_t i = 0; i<ST.size(); i++)
            if (fabsf(ST[i].t-t)<fabsf(ST[nad].t-t)) nad = (int)i;
        float X = gx+gw*ST[nad].t/T;
        rect(X-.5f*K, gy, 1.2f*K, gh, 0x90FFF0C8);
        for (int p = 0; p<W.np; p++) {
            float Y = gy+gh-gh*ST[nad].v[stZ][p]/gora;
            rect(X-4*K, Y-4*K, 8*K, 8*K, 0xFF080604);
            rect(X-3*K, Y-3*K, 6*K, 6*K, PC[p]);
        }
        textf(gx+gw, y+6*K, 17*K, 0xFFFFE8B0, 2, "Minuta %d:%02d", int(ST[nad].t)/60, int(ST[nad].t)%60);
    } else text(gx+gw, y+6*K, "Koniec meczu", 17*K, 0xFFB8A888, 2);
    int kol = W.np>4 ? (W.np+1)/2 : W.np;
    float lw = w/kol;
    for (int p = 0; p<W.np; p++) {
        float X = x+p%kol*lw, Y = y+h-28*K+p/kol*leg;
        rect(X+4*K, Y+7*K, 18*K, 6*K, PC[p]);
        char b[80];
        sprintf(b, TL(p == me ? "Ty, %s: %d" : "%s: %d"), p == me ? TL(FN[W.pl[p].fac]) : stronaN(p).c_str(), ST[nad].v[stZ][p]);
        float t = 18*K;
        while (tw(b, t)>lw-32*K && t>10*K) t *= .96f;
        text(X+28*K, Y+(18*K-t)*.5f, b, t, p == me ? 0xFFFFF0C0 : 0xFFD0C0A0);
    }
}

static bool odtJest() {return !linG.empty() && !linP && resT <= 0 && mode != 3;}
static void odtRozm(float&x, float&y, float&w, float&h) {
    RECT c;
    GetClientRect(hwnd(), &c);
    float sx = c.right ? VW/(float)c.right : 1, sy = c.bottom ? VH/(float)c.bottom : 1;
    w = std::max(330*K, 240*sx);
    h = 84*K;
    x = odtX()-w;
    y = 8*K+(linF ? 200*sy+4*K : 0);
}

static bool nadOdt() {
    if (!odtJest()) return 0;
    float x, y, w, h, k0 = K;
    K = KB;
    odtRozm(x, y, w, h);
    K = k0;
    if (over(x, y, w, h)) return 1;
    if (!linF) return 0;
    POINT p;
    GetCursorPos(&p);
    return p.x >= yt::rx && p.x<yt::rx+yt::rw && p.y >= yt::ry && p.y<yt::ry+yt::rh;
}

static bool suwM(int id, float x, float y, float w, float&v) {
    float h = 16*K;
    if (click(x-6*K, y-6*K, w+12*K, h+12*K)) suwB = id;
    bool k = 0;
    if (suwB == id) {
        v = std::max(0.f, std::min(1.f, (mx-x)/w));
        if (!lb) suwB = -1, k = 1;
    }
    bool o = suwB == id || over(x-6*K, y-6*K, w+12*K, h+12*K);
    pasek(x, y, w, h, v, tBarH);
    float g = (o ? 24 : 20)*K, a = x+h*.83f+(w-h*1.66f)*v;
    tile(tPos, a-g/2, y+h/2-g/2, g, g, 0, 0, 1, 1, o ? 0xFFFFFFFF : 0xFFD8D0C0);
    return k;
}

static bool maly(float x, float y, float a, const char*t) {
    bool o = over(x, y, a, a);
    rect(x, y, a, a, o ? 0xF0382C1C : 0xF01C1610);
    frame(x, y, a, a, o ? 0xFFFFE0A0 : 0xFFA08858);
    if (t) text(x+a/2, y+a*.5f-11*K, t, 20*K, 0xFFFFF0C0, 1);
    else {
        rect(x+a*.32f, y+a*.28f, a*.12f, a*.44f, 0xFFFFF0C0);
        rect(x+a*.56f, y+a*.28f, a*.12f, a*.44f, 0xFFFFF0C0);
    }
    return click(x, y, a, a);
}

static void odtwarzacz() {
    if (!odtJest() || linO) {
        suwB = -1;
        return;
    }
    float x, y, w, h;
    odtRozm(x, y, w, h);
    rect(x, y, w, h, 0xE8100C09);
    frame(x, y, w, h, 0xFFA08858);
    int dl = linF ? yt::dl : str::dl, po = linF ? yt::poz : str::poz;
    bool pz = linF ? yt::pauza : str::pauza;
    float r1 = y+8*K, r2 = y+46*K, sx = x+52*K, sw = w-52*K-112*K;
    if (maly(x+8*K, r1-1*K, 30*K, pz ? ">" : 0)) {
        if (linF) yt::pauza = !pz;
        else str::pauza = !pz;
    }
    static float cel = 0;
    if (dl>0) {
        float v = std::min(1.f, po/(float)dl);
        bool k = suwM(1, sx, r1+6*K, sw, v);
        if (suwB == 1 || k) cel = v, po = int(v*dl);
        if (k) {
            int s = std::min(int(cel*dl), std::max(0, dl-2));
            if (linF) yt::przewin(s);
            else str::poz = s, str::skok = s;
        }
        textf(x+w-8*K, r1+4*K, 17*K, 0xFFFFF0C8, 2, "%d:%02d / %d:%02d", po/60, po%60, dl/60, dl%60);
    } else text(sx, r1+4*K, skroc(linG, w-64*K, 17*K).c_str(), 17*K, 0xFFD8C8A0);
    etyk(x+8*K, r2+4*K, "Głośność", 16*K, 0xFFFFE8B0, 78*K);
    float g = gMus*.01f;
    suwM(2, x+96*K, r2+6*K, w-96*K-104*K, g);
    if (suwB == 2) gMus = int(g*100+.5f), musOn = 1;
    textf(x+w-54*K, r2+4*K, 17*K, 0xFFFFF0C8, 2, "%d", gMus);
    if (maly(x+w-38*K, r2-1*K, 30*K, "X")) {
        linStop();
        musOn = 1;
    }
}

static void falaHud() {
    if (W.tryb != 2 || W.wolna) return;
    float w = 360*K, x = (VW-PW()-w)/2, y = (stopP ? 136 : 8)*K, h = 66*K;
    board(x, y, w, h);
    int k = std::max(0, W.falaZ || W.falaN >= World::FALE ? W.falaN-1 : W.falaN);
    const auto&f = World::fal(k);
    icon(k == World::FALE-1 ? 198 : uic(3, f.t), x+10*K, y+9*K, 48*K);
    char t[160], q[32];
    float X = x+66*K, m = w-82*K;
    sprintf(t, TL("Fala %d z %d: %s"), k+1, (int)World::FALE, TL(uname(0, f.t)));
    etyk(X, y+9*K, t, 18*K, 0xFFFFE8B0, m);
    if (W.falaZ) sprintf(t, TL("Pozostało stworów: %d"), W.falaZ);
    else t[0] = 0;
    etyk(X, y+36*K, t[0] ? t : TL("Przygotuj obronę"), 16*K, W.falaZ ? 0xFFFFB070 : 0xFFC8E0B0, m-60*K);
    if (W.falaN<World::FALE) {
        int s = std::max(0, (int)ceilf(W.falaT));
        sprintf(q, "%d:%02d", s/60, s%60);
        text(x+w-14*K, y+34*K, q, 20*K, 0xFFFFE070, 2);
    }
}

static void zadOkno();
static void powrotOkno();
// zdobyta osada: wybor nagrody, 45 sekund na decyzje
static int osadaK() {
    if (cfgSpec || powt || mode != 1) return -1;
    for (size_t i = 0; i<W.OS.size(); i++)
        if (W.OS[i].stan == 1 && W.OS[i].kto == me) return (int)i;
    return -1;
}

static const float OSAW = 560, OSAH = 176;
static float osaY() {return VH-(OSAH+60)*K;}
static bool nadOsa() {return osadaK() >= 0 && over((VW-PW()-OSAW*K)/2, osaY(), OSAW*K, OSAH*K);}
static void osadaOkno() {
    int i = osadaK();
    if (i<0) return;
    Osa&o = W.OS[i];
    float w = OSAW*K, x = (VW-PW()-w)/2, y = osaY(), b = (w-76*K)/2;
    board(x, y, w, OSAH*K);
    naglowek(x+w/2, y+24*K, w-60*K, "Osada zdobyta: wybierz nagrodę", 24*K);
    char t[100];
    for (int k = 0; k<2; k++) {
        float X = x+32*K+k*(b+12*K), Y = y+62*K;
        bool n = over(X, Y, b, 72*K);
        rect(X, Y, b, 72*K, n ? 0xE0502410 : 0xC0100C09);
        frame(X, Y, b, 72*K, n ? 0xFFFFD070 : 0xFF6A5A40, 1.4f*K);
        icon(k ? uic(o.typ ? 3 : 1, GUARD) : 60, X+8*K, Y+10*K, 52*K);
        etyk(X+68*K, Y+13*K, k ? "Najemnicy" : "Skrzynia rudy", 20*K, 0xFFFFE8B0, b-76*K);
        if (k) strcpy(t, TL("Oddział dołącza do Ciebie"));
        else sprintf(t, TL("+%d rudy, +%d drewna"), World::OSR_, World::OSD_);
        etyk(X+68*K, Y+40*K, t, 16*K, 0xFFD8D0C0, b-76*K);
        if (click(X, Y, b, 72*K)) zlecA(net::R_OSADA, i, k);
    }
    pasek(x+32*K, y+144*K, w-64*K, 12*K, o.t/45, tBarM);
}

static void wiezaHud() {
    powrotOkno();
    falaHud();
    zadOkno();
    osadaOkno();
    if (W.tryb != 1 || W.xar<0 || W.wolna) return;
    Bld&b = W.B[W.xar];
    int st = W.straz();
    float w = 360*K, x = (VW-PW()-w)/2, y = (stopP ? 136 : 8)*K, h = 66*K;
    board(x, y, w, h);
    icon(206, x+10*K, y+9*K, 48*K);
    char t[120];
    unsigned c = 0xFFFFE8B0;
    float X = x+66*K, m = w-82*K;
    if (b.own == NEU) {
        if (st) sprintf(t, TL("Straż wieży: %d"), st), c = 0xFFFFB070;
        else strcpy(t, TL("Wieża Xardasa jest niczyja"));
    } else {
        sprintf(t, TL("Wieżę trzyma: %s"), b.own == me && !cfgSpec ? TL("Ty") : stronaN(b.own).c_str());
        c = PC[b.own];
    }
    etyk(X, y+10*K, t, 19*K, c, m-66*K*(b.own != NEU));
    int s = (int)ceilf(World::XHOLD-W.xarT);
    if (b.own != NEU) {
        bool mig = s <= 60 && (GetTickCount()/400)&1;
        textf(x+w-16*K, y+8*K, 22*K, b.sporny ? 0xFFA0A0A0 : mig ? 0xFFFF5040 : 0xFFFFF0C8, 2, "%d:%02d", s/60, s%60);
    }
    pasek(X, y+37*K, m, 16*K, b.own == NEU ? b.zaj : W.xarT/World::XHOLD, tBarM, b.own == NEU ? 0 : PC[b.own]);
}

// okno zadan pod klawiszem Tab: cel meczu i zadania opcjonalne; gra toczy sie dalej
static float zadX() {return cfgSpec || powt ? 14*K : 108*K;}
static const float ZADW = 494, ZADH = 404, ZADY = 150;
static bool nadZad() {return zadO && mode == 1 && over(zadX(), ZADY*K, ZADW*K, ZADH*K);}

// jedno zadanie: obrazek, nazwa, opis i pasek postepu; zwraca 1 po kliknieciu
static bool zadPoz(float x, float y, float w, int ik, const char*n, const char*o, float pr, bool klik) {
    bool nad = klik && over(x, y, w, 74*K);
    rect(x, y, w, 74*K, nad ? 0xD0301A0E : 0xB0100C09);
    frame(x, y, w, 74*K, nad ? 0xFFC08838 : 0xFF40382C, 1.2f*K);
    icon(ik, x+8*K, y+9*K, 56*K);
    float X = x+74*K, m = w-88*K;
    etyk(X, y+9*K, n, 20*K, 0xFFFFE8B0, m);
    etyk(X, y+(pr >= 0 ? 34 : 40)*K, o, 16*K, 0xFFD8D0C0, m);
    if (pr >= 0) pasek(X, y+56*K, m, 11*K, std::min(1.f, pr), tBarH, 0);
    return nad && lb && !plb;
}

static void zadOkno() {
    if (!zadO || mode != 1) return;
    float x = zadX(), y = ZADY*K, w = ZADW*K, X = x+34*K, m = w-68*K;
    board(x, y, w, ZADH*K);
    naglowek(x+w/2, y+28*K, m, "Zadania", 30*K);
    if (button(x+w-66*K, y+26*K, 34*K, 32*K, "x")) zadO = 0;
    char t[200];
    float Y = y+76*K;
    text(X, Y, "Główne", 20*K, 0xFFFFC860);
    Y += 28*K;
    if (W.tryb == 2) {
        sprintf(t, TL("Odparte fale: %d z %d"), std::max(0, W.falaN-(W.falaZ>0)), (int)World::FALE);
        zadPoz(X, Y, m, 198, "Odeprzyj szesnaście fal stworów", t, std::max(0, W.falaN-(W.falaZ>0))/(float)World::FALE, 0);
    } else if (W.tryb == 1 && W.xar >= 0) {
        Bld&b = W.B[W.xar];
        sprintf(t, TL("Wieżę trzyma: %s"), b.own == NEU ? TL("Niczyja") : b.own == me ? TL("Ty") : stronaN(b.own).c_str());
        if (zadPoz(X, Y, m, 206, "Zajmij Wieżę Xardasa i utrzymaj ją 8 minut", t, b.own == NEU ? 0 : W.xarT/World::XHOLD,
            1)) SCX = b.p.x, SCZ = b.p.z;
    } else {
        int n = 0, f = -1;
        V c{-1, 0};  // wrog bez twierdzy: pokazujemy jego baze, zeby nie szukac jej po calej mapie
        for (auto&b : W.B)
            if (W.baza(b) && W.wr(b.own, me)) {
                n++, f = f<0 ? W.pl[b.own].fac : f;
                if (W.pl[b.own].bezTw && c.x<0) c = b.p;
            }
        sprintf(t, TL("Pozostało baz: %d"), n);
        if (zadPoz(X, Y, m, bic(f<0 ? 3 : f, HQ), "Zniszcz wszystkie bazy wrogów", t, -1, c.x >= 0)) SCX = c.x, SCZ = c.z;
    }
    Y += 94*K;
    text(X, Y, "Opcjonalne", 20*K, 0xFFFFC860);
    Y += 28*K;
    if (W.zadT == 1) {
        sprintf(t, TL("Pokonaj tragarzy: %d x %d rudy"), W.zadN, World::KONR);
        if (zadPoz(X, Y, m, uic(0, WORK), "Konwój z rudą", t, -1, 1)) SCX = W.zadP.x, SCZ = W.zadP.z;
    } else if (W.zadT >= 2) {
        float h = 0;
        for (auto&u : W.U)
            if (u.on && u.zad >= 3) h = u.hp/(float)u.maxhp;
        sprintf(t, TL("Nagroda: %d rudy i %d drewna"), W.zadR(W.zadT+1), W.zadD(W.zadT+1));
        if (zadPoz(X, Y, m, uiZad(), W.zadT == 4 ? "Wielki cieniostwór" : W.zadT == 3 ? "Królowa pełzaczy" : "Wielki troll", t, h, 1)) SCX = W.zadP.x, SCZ = W.zadP.z;
    } else {
        bool br = W.tryb == 2 || W.nauka || W.wolna || !W.zadOn || W.BEZZ;
        int s = std::max(0, (int)ceilf(W.zadC/TV[tempoSel]));
        if (br) strcpy(t, TL("W tym meczu nie ma zadań opcjonalnych"));
        else sprintf(t, TL("Następne zadanie za %d:%02d"), s/60, s%60);
        text(X+m/2, Y+24*K, t, mies(t, 18*K, m), 0xFFB8A888, 1);
    }
    Y += 90*K;
    if (W.zadT) text(X+m/2, Y, "Kliknij zadanie, aby zobaczyć miejsce", 16*K, 0xFFA89878, 1);
}

static void kursorRys();

static void ui() {
    VW = F(rnd(), 0xC, int);
    VH = F(rnd(), 0x10, int);
    KB = VH/900.f;
    KH = KB*(.6f+.004f*gUi);
    K = mode ? KH : KB;
    int bl = 2, ze = 0;
    if (!texF) {
        ZS a("RTS_FONT.TGA"), b("RTS_ICON.TGA");
        texF = C_<void*>(0x5C8AF0, &a, 0);
        texI = C_<void*>(0x5C8AF0, &b, 0);
        {
            ZS c("RTS_RING.TGA");
            texR = C_<void*>(0x5C8AF0, &c, 0);
        }
        {
            struct {
                void**t;
                const char*n;
            }q[] = {{&texRu, "RTS_RUNY.TGA"}, {&texPi, "RTS_PIEC.TGA"}, {&texGw, "RTS_GWIA.TGA"},
                {&texSy, "RTS_SYMB.TGA"}, {&texG[0], "RTS_GND0.TGA"}, {&texG[1], "RTS_GND1.TGA"},
                {&texG[2], "RTS_GND2.TGA"}, {&texG[3], "RTS_GND3.TGA"}, {&texG[4], "RTS_GNM0.TGA"},
                {&texG[5], "RTS_GNM1.TGA"}, {&texG[6], "RTS_GNM2.TGA"}, {&texG[7], "RTS_GNM3.TGA"},
                {&texG[8], "RTS_GNM4.TGA"}};
            for (auto&e : q) {
                ZS c(e.n);
                *e.t = C_<void*>(0x5C8AF0, &c, 0);
            }
        }
        {
            ZS c("RTS_ICO2.TGA");
            texI2 = C_<void*>(0x5C8AF0, &c, 0);
        }
        {
            ZS c("RTS_ICO3.TGA");
            texI3 = C_<void*>(0x5C8AF0, &c, 0);
        }
        {
            ZS c("RTS_ICO4.TGA");
            texI4 = C_<void*>(0x5C8AF0, &c, 0);
        }
        {
            ZS c("RTS_CHOMI.TGA");
            texCh = C_<void*>(0x5C8AF0, &c, 0);
        }
        {
            struct {
                void**t;
                const char*n;
            }Q[] = {{&tSlot, "INV_SLOT.TGA"}, {&tSlotH, "INV_SLOT_HIGHLIGHTED.TGA"},
                {&tSlotE, "INV_SLOT_EQUIPPED.TGA"}, {&tBack, "STATUS_BACK.TGA"}, {&tBtn, "MENU_CHOICE_BACK.TGA"},
                {&tBar, "BAR_BACK.TGA"}, {&tBarH, "BAR_HEALTH.TGA"}, {&tBarM, "BAR_MISC.TGA"},
                {&tBarN, "BAR_MANA.TGA"}, {&tLogo, "MENU_GOTHIC.TGA"}, {&tGlow, "MENU_BUTTONBACK.TGA"},
                {&tStart, "RTS_TLO.TGA"}, {&tMask, "MENU_MASKE.TGA"}, {&tPos, "MENU_SLIDER_POS.TGA"},
                {&tMapa, "MAP_WORLD_ORC.TGA"}, {&tTyt[0], "RTS_TYT0.TGA"}, {&tTyt[1], "RTS_TYT1.TGA"}, {&tTyt[2], "RTS_TYT2.TGA"},
                {&tTyt[3], "RTS_TYT3.TGA"}, {&tTyt[4], "RTS_TYT4.TGA"}, {&texB[0], "RTS_ICB0.TGA"},
                {&texB[1], "RTS_ICB1.TGA"}, {&texB[2], "RTS_ICB2.TGA"}, {&texB[3], "RTS_ICW.TGA"},
                {&texKa, "RTS_KAMP.TGA"}, {&texPo, "RTS_POZ.TGA"}, {&texKu, "RTS_KUR.TGA"}};
            for (auto&q : Q) {
                if (q.t == &texB[3] && NMAP<=GOT) continue;
                ZS n(q.n);
                *q.t = C_<void*>(0x5C8AF0, &n, 0);
                if (!*q.t) *q.t = texF;
            }
            void*O[6] = {tBack, 0, tSlot, tSlotH, tSlotE, tBtn};
            for (int f = 0; f<4; f++)
                for (int i = 0; i<6; i++) {
                    if (f<3 && !i) {
                        char z[24];
                        sprintf(z, "RTS_ZNK%d.TGA", f);
                        ZS n(z);
                        tZnk[f] = C_<void*>(0x5C8AF0, &n, 0);
                    }
                    if (f == 3) {
                        uiT[f][i] = O[i];
                        continue;
                    }
                    char b[24];
                    sprintf(b, "RTS_U%d%c.TGA", f, "RPSHEB"[i]);
                    ZS n(b);
                    uiT[f][i] = C_<void*>(0x5C8AF0, &n, 0);
                }
        }
        lg("tekstury %p %p ekran %dx%d", texF, texI, VW, VH);
    }
    uiFrakcja(mode && me >= 0 && me<W.np ? W.pl[me].fac : 3);
    void*r = rnd();
    T_<>(0x719F40, r, &bl);
    T_<>(0x719E60, r, &ze);
    T_<>(0x719E30, r, 0);
    {
        int m2 = 6;
        T_<>(0x719F40, r, &m2);
        rect(0, 0, (float)VW, (float)VH, 0xFFD0CCC4);
        T_<>(0x719F40, r, &bl);
    }
    if (resT>0) {
        if (resZ<0) resPyt();
    } else if (mode == 0) menu();
    else {
        ziemia();
        mgla();
        for (auto&z : W.Z)
            if (z.typ == PW_SUPER && z.t>0 && (z.own == me || widac(z.p) || cfgSpec)) {
                float q = z.t/SUPT, pu = .5f+.5f*sinf(GetTickCount()*.02f);
                float R = PD[PW_SUPER].r, o = GetTickCount()%3600000*.001f;
                ring(z.p, R, 0xFFFF4028);
                pieczec(z.p, R*.93f, texGw, (unsigned)(90+110*(1-q))<<24|0x70B0FF, o*(1.2f+2*(1-q)));
                pieczec(z.p, R*.5f, texSy, (unsigned)(130+125*pu)<<24|0xFF3820, 0);
                if (q>.16f) ring(z.p, R*q, 0xFF80C0FF);
            }
        overlay();
        if (blysk>0) {
            float a = std::min(1.f, blysk*1.1f);
            rect(0, 0, VW-PW(), (float)VH, (unsigned)(a*a*a*225)<<24|0xD0E4FF);
        }
        if (S.mecz && S.czeka && !W.over && !S.dogania) {
            float cx = (VW-PW())/2, w = 420*K;
            board(cx-w/2, 54*K, w, 60*K);
            text(cx, 68*K, "Czekam na pozostałych graczy...", 24*K, 0xFFFFE0A0, 1);
        }
        if (stopP && mode == 1) {
            float cx = (VW-PW())/2, w = 250*K, y = 54*K;
            board(cx-w/2, y, w, 74*K);
            text(cx, y+9*K, "Pauza", 30*K, 0xFFFFE0A0, 1);
            text(cx, y+44*K, skTekst("%s wznawia grę", {SK_PAUZA}).c_str(), 16*K, 0xFFC8C0B0, 1);
        }
        if (mode == 1) {
            if (TST && cfgSpec && sel.empty())
                for (size_t i = 0; i<W.B.size(); i++)
                    if (W.B[i].on && W.B[i].own == me && W.B[i].type == (cfgWalka == 9 ? LES : KOP)) {
                        sel.push_back(W.bref((int)i));
                        break;
                    }
            for (int r : sel)
                if (auto*b = W.gb(r))
                    if (b->own == me) {
                        if (W.drop(*b)) mineZone(b->p, r);
                        else if (b->type == LES) lesZone(b->p, r);
                        else if (b->type == WIE) ring(b->p, W.TRANGE, 0xFFFF9060, 80);
                        else if (b->type == FLA) ring(b->p, World::OZONE, 0xFF60A0FF, 90);
                    } else if (b->type == FLA) ring(b->p, World::FLR, 0xFFFFC040, 40);
                    else if (b->type == XAR) ring(b->p, World::XR, 0xFFC080FF, 60);
            placeGhost();
        }
        if (drag) {
            float x = (float)std::min(mx, dx0), y = (float)std::min(my, dy0);
            rect(x, y, (float)abs(mx-dx0), (float)abs(my-dy0), 0x3060FF60);
            frame(x, y, (float)abs(mx-dx0), (float)abs(my-dy0), 0xFF80FF80);
        }
        panel();
        float y = 14*K;
        for (auto&m : msgs) {
            text(18*K, y, m.s.c_str(), 24*K, (m.c&0xFFFFFF)|(unsigned)(std::min(1.f, m.t)*255)<<24);
            y += 30*K;
        }
        if (zdS >= 0) {
            for (int r : sel)
                if (auto*u = W.gu(r))
                    if (maZd(u->type, zdS) && u->own == me)
                        ring(ground(mx, my), zdef(u->type, zdS).r, 0xFFFFC040);
            text((VW-PW())/2, VH-40*K, "Zdolność: wskaż miejsce, prawy przycisk anuluje", 24*K, 0xFFFFC080, 1);
        }
        if (amoveMode)
            text((VW-PW())/2, VH-40*K, amoveMode == 2 ? "Patrol: wskaż miejsce, Shift dodaje kolejne" : "Atak: wskaż cel lub miejsce",
                24*K, amoveMode == 2 ? 0xFF90D0FF : 0xFFFF9080, 1);
        if (!powt) moce();
        wiezaHud();
        samouczek();
        pasekPowtorki();
        if (conO) konsola();
        if (mode != 1) K = KB;
        float cx = (VW-PW())/2, cy = VH*.5f;
        auto WYJ = [&]{zapiszPowtorke(); F(G(void*, 0x85E9E4), 0x14, int) = 1;};
        if (mode == 3) {
            float w = std::min(900*K, VW-PW()-190*K), x = cx-w/2, y = cy-352*K;
            board(x-36*K, y-10*K, w+72*K, 740*K);
            maska(cx, y-64*K, 150*K);
            bool win = !powt && W.winner >= 0 && !W.wr(W.winner, me);
            naglowek(cx, y+18*K, w, powt ? "Koniec powtórki" : win && W.nauka ? "Samouczek ukończony" : win
                ? "Zwycięstwo" : "Porażka", 44*K, win || powt ? 0xFFFFE070 : 0xFFFF7060);
            textf(cx, y+72*K, 20*K, 0xFFD8C8A0, 1, "Czas %d:%02d   Zabici %d   Straty %d", int(W.time)/60,
                int(W.time)%60, W.pl[me].kills, W.pl[me].lost);
            bool ka = !powt && prz().kampM;
            S.poMeczu = S.mecz;
            wykres(x, y+106*K, w, (ka ? 480 : 520)*K);
            if (ka && kaWyn) text(cx, y+600*K, wynikK(), 25*K, kaWyn&1 ? 0xFF90FF90 : 0xFFFF9070, 1);
            y += 644*K;
            float q = w/(win ? 3 : 2);
            if (ka) {
                if (pozycja(cx-w/4, y, "Mapa kampanii", 30*K, 7) || hit(VK_RETURN)) wrocKampania();
                else if (pozycja(cx+w/4, y, "Wyjdź z gry", 28*K, 8)) WYJ();
            } else if (win && pozycja(cx, y, "Menu główne", 28*K, 7) || !win && pozycja(cx-q/2, y, "Menu główne", 28*K, 7)) {
                doMenu();
            } else if (pozycja(win ? cx+q : cx+q/2, y, "Wyjdź z gry", 28*K, 8)) WYJ();
            else if (win && pozycja(cx-q, y, "Graj dalej", 28*K, 13)) {
                if (S.mecz) S.koniec(), samDalej();
                zlecA(net::R_WOLNA);
                mode = 1;
                lb = plb = 0;
                lg("graj dalej: czas %.0f", W.time);
                say("Grasz dalej bez przeciwników");
            }
        } else if (mode == 2 && plO) {
            if (oknoPlikow(cx, cy)) plO = 0;
        } else if (mode == 2 && linO) linOkno(cx, cy);
        else if (mode == 2 && wybL) wybor(cx, cy);
        else if (mode == 2 && pauT && skrO) skEkran(cx, cy);
        else if (mode == 2 && pauT) {
            if (opcjeOkno(cx, cy)) pauT = 0;
        } else if (mode == 2) {
            bool zap = !powt && !W.nauka, wcz = zap && !S.mecz;
            float H = (400+(zap ? 64 : 0)+(wcz ? 64 : 0))*K, y = cy-H/2;
            board(cx-210*K, y, 420*K, H);
            maska(cx, y-62*K, 170*K);
            naglowek(cx, y+34*K, 340*K, S.mecz ? "Menu gry" : "Pauza", 38*K);
            y += 108*K;
            if (pozycja(cx, y, "Wróć do gry", 30*K, 9)) mode = 1;
            y += 64*K;
            if (zap) {
                if (pozycja(cx, y, "Zapisz mecz", 30*K, 14)) {
                    if (S.mecz) zlecA(net::R_ZAPIS);
                    else zapiszMecz(0);
                    mode = 1;
                }
                y += 64*K;
            }
            if (wcz) {
                if (pozycja(cx, y, "Wczytaj mecz", 30*K, 15)) plO = 1, otworzPliki(0);
                y += 64*K;
            }
            if (pozycja(cx, y, "Opcje", 30*K, 10)) pauT = 1;
            y += 64*K;
            if (pozycja(cx, y, "Menu główne", 30*K, 11)) {
                doMenu();
            }
            y += 64*K;
            if (pozycja(cx, y, "Wyjdź z gry", 30*K, 12)) WYJ();
        }
        if (mode != 2) pauT = plO = skrO = 0, skC = -1;
        if (mode != 2) suwA = -1;
    }
    K = KB;
    if (S.rola) czatRys();
    odtwarzacz();
    kursorRys();
    int d0 = 0, z1 = 1, lt = 2;
    T_<>(0x719F40, r, &d0);
    T_<>(0x719E60, r, &lt);
    T_<>(0x719E30, r, z1);
    K = mode ? KH : KB;
}
