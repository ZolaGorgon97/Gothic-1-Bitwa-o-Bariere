// ==========================================================================
// Animacje i komunikaty
// Strzelanie i czary z animacji Gothica, komunikaty na ekranie.
// ==========================================================================
// strzal z animacji Gothica: przymierzenie, wypuszczenie strzaly, siegniecie po nastepna i naciagniecie, celowanie
struct Strz{int f = 0, gen = -1; float t = 0;};
static Strz stz[4100];
// czar z animacji Gothica: skupianie mocy w dloniach, wyrzut, opuszczenie rak; leczenie osobnym gestem
static void celuj(void*n, const char*p, float y) {
    char b[32];
    sprintf(b, "S_%sAIM", p);
    if (!isAni(n, b)) ani(n, b);
    ZS s(b);
    int id = T_<int>(0x47EC50, model(n), &s);
    if (id >= 0) T_<>(0x565330, model(n), id, .5f, y);
}

static void strzal(void*n, int pre, Strz&s, bool nowy, float dt, float y = .5f) {
    if (!model(n)) return;
    const char*p = PRE[pre];
    char b[32];
    s.t -= dt;
    if (nowy) {
        s.f = 2;
        s.t = .12f;
        sprintf(b, "S_%sSHOOT", p);
        ani(n, b);
    } else if (!s.f) {
        s.f = 1;
        s.t = .42f;
        sprintf(b, "T_%sRUN_2_%sAIM", p, p);
        ani(n, b);
    } else if (s.f == 2 && s.t <= 0) {
        s.f = 3;
        s.t = pre == 8 ? .82f : pre == 6 ? 1.3f : 1.14f;
        sprintf(b, "T_%sRELOAD", p);
        ani(n, b);
        if (TST) {
            static int li = 0;
            if (li++%40 == 0) lg("naciaganie %s gra=%d", b, isAni(n, b));
        }
    } else if (s.f != 2 && s.t <= 0) {
        s.f = 4;
        s.t = 1;
        celuj(n, p, y);
        if (TST) {
            static int li = 0;
            if (li++%40 == 0) {
                sprintf(b, "S_%sAIM", p);
                lg("celowanie %s gra=%d", b, isAni(n, b));
            }
        }
    }
}

static bool leczL[4100];
static float sniC[4100];
static void czaruj(void*n, bool ork, Strz&s, bool nowy, bool lecz, float dt) {
    if (!model(n)) return;
    s.t -= dt;
    const char*a = 0;
    if (lecz && !ork && s.f != 2) {
        s.f = 5;
        s.t = 1.35f;
        a = "T_MAGRUN_2_HEASHOOT";
    } else if (nowy || (lecz && s.f != 2)) {
        s.f = 2;
        s.t = ork ? .3f : .45f;
        a = "T_FIBCAST_2_FIBSHOOT";
    } else if (s.f == 2 && s.t <= 0) {
        s.f = 3;
        s.t = .32f;
        a = "T_FIBSHOOT_2_STAND";
    } else if (s.f == 5 && s.t <= 0) {
        s.f = 3;
        s.t = .55f;
        a = "T_HEASHOOT_2_STAND";
    } else if (s.f == 0 || (s.f == 3 && s.t <= 0)) {
        s.f = 4;
        s.t = ork ? .35f : .2f;
        a = "T_MAGRUN_2_FIBCAST";
    } else if (s.f == 4 && s.t <= 0) {
        s.t = 1;
        if (!isAni(n, "S_FIBCAST")) a = "S_FIBCAST";
    }
    if (a) {
        ani(n, a);
        if (TST) {
            static int li = 0;
            if (li++%23 == 0) lg("czar %s gra=%d", a, isAni(n, a));
        }
    }
}

// Wilki i orkowe psy: cale ugryzienie z Gothica (19 klatek), jedno po drugim, z wypadem w przod jak w oryginale.
// Zasady walki licza ciosy szybciej, dlatego kolejne ugryzienia czekaja w kolejce zamiast urywac poprzednie.
static const float GRYZ_T = .76f;
struct Gryz{int gen = -1, ile = 0; float t = 0, walka = 0;};
static Gryz gryz[4100];
static bool wilczy(const Unit&u) {return u.type == BEAST || u.type == WILK;}
static float wypad(float zostalo) {
    // droga korzenia z WOLF-S_FISTATTACK.MAN, potem powrot na miejsce
    static const float D[20] = {0, -.09f, -.06f, .01f, .11f, .24f, .42f, .63f, .82f, .95f, 1, .95f, .85f, .72f, .58f,
        .44f, .3f, .18f, .08f, 0};
    if (zostalo <= 0) return 0;
    float f = std::min(18.99f, (GRYZ_T-zostalo)*25);
    int k = (int)f;
    return D[k]+(D[k+1]-D[k])*(f-k);
}

// Wyszkolenie w broni jak w Gothicu: ludzie dostaja nakladki 1HST1/2 i 2HST1/2 (inna postawa, szybsze i dluzsze serie).
static void szkolenie(UV&v, int s, bool ork) {
    if (s == v.st) return;
    if (!ork && (v.pre == 3 || v.pre == 4))
        for (int k = v.st+1; k <= s; k++) {
            char b[32];
            sprintf(b, "HUMANS_%dHST%d.MDS", v.pre-2, k);
            nakladka(v.npc, b);
        }
    v.st = s;
}

// Cios numer c w serii. Wyszkoleni i orkowie graja jedna plynna serie: kolejny cios wchodzi od klatki DEF_HIT_END,
// dokladnie tak, jak silnik Gothica przechodzi do nastepnego ciosu po nacisnieciu klawisza w pore.
static void cios(UV&v, int c, bool ork) {
    static const float LUD[2][2][4] = {{{0, 33, 68, 103}, {0, 30, 62, 94}}, {{0, 38, 78, -1}, {0, 38, 78, 123}}};
    static const float ORK[4] = {0, 38, -1, -2};
    c = std::max(0, std::min(3, c));
    const char*p = PRE[v.pre];
    float f = ork ? ORK[c] : v.st ? LUD[v.pre-3][v.st-1][c] : -float(c);
    char b[32];
    if (f<0) sprintf(b, "T_%sATTACK%c", p, int(f)&1 ? 'L' : 'R');
    else sprintf(b, "S_%sATTACK", p);
    void*a = f>0 ? gra(v.npc, b) : 0;
    if (!a) ani(v.npc, b), a = gra(v.npc, b);
    if (a && f>0) F(a, 0xC, float) = f;
    if (TST) {
        static int li[3][4] = {};
        if (++li[v.st][c]%40 == 1) lg("cios st%d nr%d %s klatka %.0f gra=%d", v.st, c, b, f, a != 0);
    }
}

// przelozenie przedmiotu miedzy dlonia a plecami albo pasem; model jest ten sam, zmienia sie tylko miejsce
static bool przeloz(void*n, const char*z, const char*na) {
    ZS a(z), b(na);
    void*it = T_<void*>(0x68F450, n, &a);
    if (!it) return 0;
    T_<void*>(0x6A5E80, n, &a, 0);
    if (!T_<int>(0x6A5870, n, &b)) T_<>(0x6A5480, n, &b);
    T_<>(0x6A5940, n, &b, it, 1);
    return T_<void*>(0x68F450, n, &b) != 0;
}
static int preW(const UV&v) {return v.scho ? 0 : v.pre;}

static void animate(UV&v, int want, int type, bool force) {
    // 0 stoi 1 biegnie 2 atak 3 praca 4 idzie 5 paruje 6-7 krazy 8 krok w tyl 9 odskok
    if (v.an == want && !force) return;
    char b[64];
    const char*p = PRE[v.pre];
    if (v.nies && (want == 0 || want == 1 || want == 4)) strcpy(b, "S_WALKWL");  // nakladka z nosz.py
    else if (want == 0) anSt(b, preW(v));
    else if (want == 1) anBg(b, preW(v));
    else if (want == 4) {
        if (v.pre>1 && !v.scho) sprintf(b, "S_%sWALKL", v.pre == 8 ? "2H" : p);
        else strcpy(b, World::piechur(type) ? "S_WALKL" : "S_FISTWALKL");  // zwykly spokojny chod z Gothica; zwierzeta maja tylko ten drugi
    } else if (want == 5) sprintf(b, "T_%sPARADE_O", p);
    else if (want == 8) sprintf(b, "S_%sWALKBL", p);
    else if (want == 9) sprintf(b, "T_%sJUMPB", p);
    else if (want>5) sprintf(b, "T_%sRUNSTRAFE%c", p, want == 6 ? 'L' : 'R');
    else if (want == 2) {
        if (v.pre == 5 || v.pre == 6 || v.pre == 8) sprintf(b, "S_%sSHOOT", p);
        else if (v.pre == 7) strcpy(b, "S_FIBSHOOT");
        else if (v.pre == 4 || v.pre == 3) sprintf(b, "T_%sATTACK%c", p, v.cs == 1 ? 'R' : 'L');
        else sprintf(b, "S_%sATTACK", v.pre ? p : "FIST");
    } else strcpy(b, "S_FISTATTACK");
    v.an = want;
    v.run = 0;
    v.lf = -1;
    ani(v.npc, b);
    if (want == 2 && !isAni(v.npc, b)) {
        sprintf(b, "S_%sATTACK", v.pre ? p : "FIST");
        ani(v.npc, b);
    }
    if (want>4) {
        static int li[5][2] = {};
        bool j = isAni(v.npc, b);
        if (TST && ++li[want-5][j]%25 == 1) lg("ruch %s: gra %d, brak %d", b, li[want-5][1], li[want-5][0]);
        if (!j) anSt(b, v.pre), ani(v.npc, b);
    }
}

// Trafienie jak w Gothicu: pelne zachwianie (T_STUMBLEB po ciosie z przodu, T_STUMBLE z tylu) przerywa cios,
// a slabsze trafienie to tylko drgniecie nakladane na biezacy ruch (T_GOTHIT, maja je ludzie i szkielety).
static bool szkieletowy(int t) {return World::szermierz(t);}
static bool zachwiany(UV&v, const Unit&u, float dt) {
    v.trafT -= dt;
    if (u.chw>0) {
        if (u.chw>v.chw+.01f) {
            const char*a = u.chwT ? "T_STUMBLE" : "T_STUMBLEB";
            ani(v.npc, a);
            if (!isAni(v.npc, a)) ani(v.npc, "T_STUMBLE");  // np. waz blotny ma tylko jedna
            if (TST) {
                static int li = 0;
                if (li++%15 == 0) lg("zachwianie %s typ %d gra=%d", a, u.type, isAni(v.npc, a) || isAni(v.npc, "T_STUMBLE"));
            }
        }
        if (TST) {  // czy zachwianie naprawde widac: ile klatek gra z tych, w ktorych powinno
            static int gr[NT][2] = {};
            int*g = gr[u.type];
            g[isAni(v.npc, "T_STUMBLEB") || isAni(v.npc, "T_STUMBLE")]++;
            if ((g[0]+g[1])%60 == 0) lg("widac zachwianie typ %d: %d%% z %d klatek", u.type, 100*g[1]/(g[0]+g[1]), g[0]+g[1]);
        }
        v.chw = u.chw;
        v.traf = u.hurt;
        v.an = 10;
        v.run = 0;
        v.lf = -1;
        return 1;
    }
    v.chw = 0;
    if (TST && u.type >= GOLEM && u.type<HERO0 && !szkieletowy(u.type) && u.atk>.05f && !u.moving) {
        static int gr[NT][2] = {};
        int*g = gr[u.type];
        g[isAni(v.npc, "S_FISTATTACK")]++;
        if ((g[0]+g[1])%200 == 0) lg("widac atak typ %d: %d%% z %d klatek", u.type, 100*g[1]/(g[0]+g[1]), g[0]+g[1]);
    }
    if (u.hurt>v.traf+.01f && v.trafT <= 0 && u.type != WORK && u.type != BEAST && !dziki(u.type) && !duzy(u.type) && ufac(u) != 3) {
        ani(v.npc, "T_GOTHIT");
        v.trafT = .5f;
    }
    v.traf = u.hurt;
    return 0;
}

static float gy(float, float) {return 0;}
static void clearFx();
struct Gn{V p; float h;};
static std::vector<Gn>gndH;
struct Zi {
    V p;
    int f;
    bool hq;
    float r;
    int o;
};

static std::vector<Zi>ZI;  /* ziemia frakcji pod budynkami */
static std::vector<void*>gnd;
static void*wodV = 0, *barV[3] = {};
struct Harpia{void*n = 0; V p, cel; float dir = 0, y = 900, ob = 0, chk = 0, gl = 0;};
static std::vector<Harpia>HA;
struct OzV{void*v = 0; float y = 0; bool off = 0;};
static std::vector<OzV>ozV;  // zywe i martwe ozdoby mapy
static void mieszCzysc();
static void clearScene() {
    mieszCzysc();
    for (auto&h : HA) rmVob(h.n);
    HA.clear();
    for (auto&o : ozV) rmVob(o.v);
    ozV.clear();
    wodV = 0;
    gndH.clear();
    ZI.clear();
    for (auto&g : gnd) rmVob(g);
    gnd.clear();
    clearFx();
    for (auto&v : uv) {
        rmVob(v.kat);
        rmVob(v.ram);
        for (auto&l : v.lap) rmVob(l);
        rmVob(v.npc);
        rmVob(v.glaz);
        rmVob(v.ban);
        v = UV();
    }
    for (auto&b : bv) {
        rmVob(b.v);
        for (auto&c : b.cz) rmVob(c);
        rmVob(b.flag);
        for (auto&f : b.fire) rmVob(f);
        for (auto&f : b.str) rmVob(f);
        b = BV();
    }
    for (auto&t : tv) rmVob(t.v);
    for (auto&v : ov) rmVob(v);
    for (auto&c : corpses) rmVob(c.npc);
    corpses.clear();
    for (auto&c : chT)
        for (auto&x : c.c) rmVob(x);
    chT.clear();
    tv.clear();
    ov.clear();
    sel.clear();
    msgs.clear();
    fx.clear();
    for (auto&g : grp) g.clear();
}

// drzewa z Gothica: 0-3 z 4.6, 4-7 lisciaste, 8 nagie, 9-10 wysokie z ciemnego lasu, 11 stare omszale
static const int NTREE = 12;
static const char*drzewo(V p, int vis, int biom) {  // kazdy zagajnik ma swoje gatunki; to tylko wyglad, zasady ich nie znaja
    static char n[NTREE][16];
    if (!n[0][0])
        for (int i = 0; i<NTREE; i++) sprintf(n[i], "RTS_TREE%d.3DS", i);
    static const int G[6][4] = {{0, 5, 6, 2}, {1, 4, 3, 4}, {7, 2, 6, 5}, {9, 10, 9, 10}, {0, 7, 1, 3}, {11, 8, 6, 0}};
    auto los = [](int a, int b) {
        unsigned h = unsigned(a)*374761393u+unsigned(b)*668265263u;
        h = (h^(h>>13))*1274126177u;
        return h^(h>>16);
    };
    unsigned g = los(int(p.x/2400), int(p.z/2400)), q = los(int(p.x), int(p.z)+vis);
    static const int GB[6][4] = {{}, {8, 1, 8, 3}, {11, 0, 5, 11}, {9, 10, 9, 5}, {8, 8, 1, 8}, {0, 7, 1, 3}};
    if (biom) return n[GB[biom][(q>>8)&3]];
    return n[q%23 == 0 ? 8 : G[g%6][(q>>8)&3]];
}
static void say(const char*s, unsigned c = 0xFFFFE8B0) {
    for (auto&m : msgs)
        if (m.s == s) {
            m.t = 5;
            return;
        }
    msgs.push_back({s, 5, c});
    if (msgs.size()>6) msgs.erase(msgs.begin());
}
