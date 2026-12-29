// ==========================================================================
// Obiekty silnika Gothica
// Tworzenie i ustawianie modeli, efektów cząsteczkowych i postaci przez funkcje gry.
// ==========================================================================
// wysokosc terenu; wszystkie y w kodzie sa liczone od ziemi
static float wys(float x, float z) {
    V p{x-OX(), z};
    return p.x<0 || p.z<0 || p.x>W.S || p.z>W.S ? 0 : W.wys(p);
}

// jak setPos, ale z przechylem o kat a w strone fd (upadek drzewa wokol podstawy)
static void setPos(void*v, float x, float y, float z, float dir, float sc = 1) {
    y += wys(x, z);
    M4 m{};
    float c = cosf(dir)*sc, s = sinf(dir)*sc;
    m.m[0][0] = c;
    m.m[0][2] = s;
    m.m[1][1] = sc;
    m.m[2][0] = -s;
    m.m[2][2] = c;
    m.m[0][3] = x;
    m.m[1][3] = y;
    m.m[2][3] = z;
    m.m[3][3] = 1;
    T_<>(0x5EE760, v, &m);
}

static void colOff(void*v) {
    ((void(__fastcall*)(void*, int))0x5EF8D0)(v, 0);
    ((void(__fastcall*)(void*, int))0x5EF9C0)(v, 0);
}

// prawdziwe mieszanie przezroczystosci (domyslnie silnik wycina piksele z modeli statycznych)
static void tilt(void*v, float x, float y, float z, float dir, float sc, float a, float fd) {
    float c = cosf(dir)*sc, s = sinf(dir)*sc, R[3][3] = {{c, 0, s}, {0, sc, 0}, {-s, 0, c}}, hy = y+wys(x, z),
        k[3] = {cosf(fd), 0, -sinf(fd)}, C0 = cosf(a), S0 = sinf(a), K0[3][3] = {{0, -k[2], k[1]}, {k[2], 0, -k[0]},
        {-k[1], k[0], 0}};
    M4 m{};
    for (int i = 0; i<3; i++)
        for (int j = 0; j<3; j++)
            for (int q = 0; q<3; q++) m.m[i][j] += ((i == q ? C0 : 0)+S0*K0[i][q]+(1-C0)*k[i]*k[q])*R[q][j];
    m.m[0][3] = x;
    m.m[1][3] = hy;
    m.m[2][3] = z;
    m.m[3][3] = 1;
    T_<>(0x5EE760, v, &m);
}

static void*vob(const char*vis, float x, float y, float z, float dir, float sc = 1) {
    void*v = C_<void*>(0x5D2760);
    {
        ZS s(vis);
        T_<>(0x5D6FA0, v, &s);
    }
    colOff(v);
    setPos(v, x, y, z, dir, sc);
    T_<void*>(0x5F6340, world(), v);
    if (!F(v, 0xB8, void*)) lg("BRAK MODELU %s", vis);
    else if (!strncmp(vis, "ITAM_", 5)) {
        void*w = F(v, 0xB8, void*);
        F(w, 0x2C, float) = 60000;
        F(w, 0x30, float) = 55000;
        F(w, 0xB8, float) = 0;
        if (void*sm = F(w, 0xA4, void*)) F(w, 0xC4, int) = F(sm, 0x50, int)-1;
    }
    return v;
}

static void*szklo(void*v) {
    if (void*m = F(v, 0xB8, void*)) {
        char*sm = F(m, 0xA4, char*);
        int n = F(m, 0xA8, int);
        for (int i = 0; i<n && i<8; i++)
            if (void*t = F(sm, i*0x58, void*)) F(t, 0x70, BYTE) = 2;
        F(m, 0xB8, float) = 0;
        T_<>(0x005A4F20, m);
    }
    return v;
}

// efekt czasteczkowy trzeba zniszczyc: samo zdjecie z mapy nie oddaje czasteczek do wspolnej puli silnika i po chwili znikaja wszystkie efekty
static void*sladNowy(void*v) {
    void*a = C_<void*>(0x61A680);
    if (a) {
        T_<>(0x618830, a, v);
        if (void*q = F(a, 0x48, void*)) F(q, 0x50, float) = 14;
    }
    return a;
}

static void sladUsun(void*&a) {
    if (!a) return;
    if (--F(a, 4, int) <= 0) T_<>(F(F(a, 0, void*), 0xC, unsigned), a, 1);
    a = 0;
}

static void rmVob(void*&v) {
    if (!v) return;
    void*w = F(v, 0xB8, void*);
    bool cz = w && F(w, 0, unsigned) == 0x7D4214;
    if (cz) F(v, 4, int)++;
    T_<>(0x6D6EF0, world(), v);
    if (cz) {
        F(v, 4, int)--;
        T_<>(0x58DD10, w);
        if (F(v, 4, int) == 1) {
            F(v, 4, int) = 0;
            T_<>(F(F(v, 0, void*), 0xC, unsigned), v, 1);
        }
    }
    v = 0;
}

// instancja z gry uzytkownika, tryb broni (0 brak,1 piesci,3 1H,4 2H,5 luk,6 kusza,7 magia), bron zapasowa
static int inst(const char*n) {
    ZS s(n);
    return T_<int>(0x6EA0C0, (void*)0x8DCE08, &s);
}

struct ND{const char*n; int wm; const char*w;};
static const ND NI[4][HERO0] = {{{"VLK_501_BUDDLER", 0, 0}, {"STT_304_SCHATTEN", 3, "ITMW_1H_SWORD_01"},
    {"GRD_244_GARDIST", 6, "ITRW_CROSSBOW_01"}, {"WOLF", 1, 0}, {"GRD_245_GARDIST", 3, "ITMW_1H_SWORD_03"},
    {"EBR_102_ARTO", 4, "ITMW_2H_SWORD_01"}, {"KDF_401_DAMAROK", 7, 0}, {"FIREGOLEM", 1, 0}, {"DEMON", 1, 0}},
    {{"SFB_1001_SCHUERFER", 0, 0}, {"ORG_804_ORGANISATOR", 3, "ITMW_1H_MACE_01"},
    {"ORG_859_AIDAN", 5, "ITRW_BOW_LONG_01"}, {"WOLF", 1, 0}, {"SLD_723_SOELDNER", 3, "ITMW_1H_SWORD_03"},
    {"SLD_709_CORD", 4, "ITMW_2H_SWORD_01"}, {"KDW_601_MYXIR", 7, 0}, {"ICEGOLEM", 1, 0}, {"DEMON", 1, 0}},
    {{"NOV_1307_NOVIZE", 0, 0}, {"NOV_1319_NOVIZE", 3, "ITMW_1H_MACE_01"}, {"NOV_1320_NOVIZE", 5, "ITRW_BOW_LONG_01"},
    {"WOLF", 1, 0}, {"TPL_1438_TEMPLER", 4, "ITMW_2H_SWORD_LIGHT_01"}, {"GUR_1202_CORANGAR", 4, "ITMW_2H_SWORD_01"},
    {"GUR_1208_BAALCADAR", 7, 0}, {"STONEGOLEM", 1, 0}, {"DEMON", 1, 0}},
    {{"ORCSLAVE", 4, "ITMWPICKAXE"}, {"ORCSCOUT", 4, "ITMW2HORCSWORD01"}, {"ORCWARRIOR2", 6, "ITRW_CROSSBOW_01"},
    {"ORCDOG", 1, 0}, {"ORCWARRIOR1", 4, "ITMW2HORCAXE01"}, {"ORCWARRIOR4", 4, "ITMW2HORCAXE03"}, {"ORCSHAMAN", 7, 0},
    {"STONEGOLEM", 1, 0}, {"DEMON", 1, 0}}};

static const ND NX[8] = {{"TROLL", 1, 0}, {"TROLL", 1, 0}, {"TPL_1402_GORNATOTH", 4, "ITMW_2H_SWORD_LIGHT_01"},
    {"GREENGOBBOCLUB", 1, 0}, {"UNDEADORCWARRIOR", 4, "ITMW2HORCAXE01"}, {"MINECRAWLER", 1, 0},
    {"MINECRAWLERWARRIOR", 1, 0}, {"RAZOR", 1, 0}};
static const int HARP = 90;
static const ND HARPN = {"HARPIE", 1, 0};
static const char*EL[3] = {"TPL_1402_GORNATOTH", "TPL_1439_GORNADRAK", "TPL_1402_GORNATOTH"};
static const ND NH[NHE] = {{"PC_HERO", 3, "ITMW_1H_SWORD_03"}, {"PC_MAGE", 7, 0},
    {"PC_FIGHTER", 4, "ITMW_2H_AXE_LIGHT_01"}, {"ORC_2200_SHAMAN", 7, 0}, {"PC_PSIONIC", 7, 0},
    {"EBR_100_GOMEZ", 3, "ITMW_1H_SWORD_03"}, {"EBR_101_SCAR", 3, "ITMW_1H_SWORD_03"},
    {"EBR_105_RAVEN", 3, "ITMW_1H_SWORD_03"}, {"GUR_1200_YBERION", 7, 0}, {"SLEEPER", 1, 0},
    {"KDW_600_SATURAS", 7, 0}, {"SLD_700_LEE", 4, "ITMW_2H_SWORD_01"}};

static int upW = 0;  /* ulepszenia Bezimiennego: 1 pancerz, 2 Uriziel */
static void*model(void*n) {return F(n, 0xB8, void*);}
// najnizsza kosc modelu wzgledem jego srodka (stopy); pudelko modelu siega nizej i postac wisiala nad ziemia
static bool isAni(void*n, const char*a) {
    ZS s(a);
    return model(n) && T_<int>(0x55CEF0, model(n), &s);
}

// odtwarzana wlasnie animacja o tej nazwie (z najwyzszego nalozonego zestawu) albo 0
static void*gra(void*n, const char*a) {
    void*m = model(n);
    if (!m) return 0;
    ZS s(a);
    int id = T_<int>(0x47EC50, m, &s);
    if (id<0) return 0;
    void**pr = F(m, 0x58, void**), *p = 0;
    for (int i = F(m, 0x60, int); i-->0 && !p;) p = F(pr[i], 0x48, void**)[id];
    for (int c = 0, ile = std::min(6, F(m, 0x34, int)); p && c<ile; c++)
        if (void*x = F(m, 0x38+4*c, void*))
            if (F(x, 0, void*) == p) return x;
    return 0;
}

// zestaw animacji wyszkolonego wojownika, ten sam, ktory Gothic naklada po nauce u nauczyciela
static void nakladka(void*n, const char*mds) {
    ZS s(mds);
    DWORD t = GetTickCount();
    T_<>(0x68AD40, n, &s);
    if (TST && GetTickCount()-t>4) lg("nakladka %s: %d ms", mds, (int)(GetTickCount()-t));
}

static void ani(void*n, const char*a) {
    if (!model(n)) return;
    ZS s(a);
    T_<>(0x5611A0, model(n), &s, 0);
}

static float kosc(void*n, const char**kto = 0) {
    void*m = model(n);
    float w = 1e9f;
    if (!m) return w;
    int c = F(m, 0x6C, int);
    void**L = F(m, 0x64, void**);
    for (int i = 0; i<c; i++) {
        void*pn = F(L[i], 4, void*);
        const char*nn = F(pn, 4+8, const char*);
        if (!nn || strncmp(nn, "BIP01", 5) || (!strstr(nn, "TOE") && !strstr(nn, "FOOT"))) continue;
        M4 t{};
        T_<>(0x560BF0, m, &t, L[i]);
        if (t.m[1][3]<w) {
            w = t.m[1][3];
            if (kto) *kto = nn;
        }
    }
    return w;
}

static float usc(int t) {
    return t == HARP ? 1.5f : t == GOBL ? 1.5f : t == TROLL ? .95f : t == SNI ? .85f : t == CIEN ? 1.5f : t == DEMON ? 1.75f : t == GOLEM
        || t == WAZ ? 1.15f : 1.4f;
}

static const ND NL[4] = {{"STT_336_CAVALORN", 0, 0}, {"ORG_855_WOLF", 0, 0}, {"NOV_1330_BAALPARVEZ", 0, 0},
    {"ORCSLAVE", 0, 0}};
static const ND NU[2] = {{"SKELETON", 3, "ITMW_1H_SWORD_OLD_01"}, {"ZOMBIE", 1, 0}};
static const ND NW[9] = {{"WOLF", 1, 0}, {"SCAVENGER", 1, 0}, {"MOLERAT", 1, 0}, {"WARAN", 1, 0}, {"SNAPPER", 1, 0},
    {"LURKER", 1, 0}, {"SHADOWBEAST", 1, 0}, {"SWAMPSHARK", 1, 0}, {"BLOODFLY", 1, 0}};
