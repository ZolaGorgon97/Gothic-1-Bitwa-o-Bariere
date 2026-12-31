#pragma once
// Zycie w obozach: kowal przy kowadle i szlifierce, straznicy na lawach, nowicjusze przy fajce wodnej, rzemieslnik
// z mlotkiem przy uszkodzonym budynku. To tylko widok: zasady gry o nich nie wiedza, wiec siec i zapis ich nie znaja.
enum{MI_KOWAL, MI_LAWA, MI_FAJKA, MI_SKRET, MI_MLOT, MI_BEBEN, MI_SIAD};
struct Miesz {
    void*n = 0, *rek = 0;  // postac i sprzet, przy ktorym siedzi
    int typ = 0, b = 0, gen = 0, nr = 0, faza = 0;
    V p{}, rp{};
    float dir = 0, rd = 0, t = 0, dz = 0, poza = 0, y = -1000;
    bool wid = 0;
};
static std::vector<Miesz>MI;
static float LAWZ = -4, LAWD = 3.1416f;  // lawa: siedzacy przysuwa sie do niej w animacji Gothica o 77, wiec stoi od razu na niej
static const int MIMAX = 26, MIMLOT = 10;

static void mieszZdejmij(Miesz&m) {
    rmVob(m.n);
    rmVob(m.rek);
    m.n = m.rek = 0;
}
static void mieszCzysc() {
    for (auto&m : MI) mieszZdejmij(m);
    MI.clear();
}
static V przyBud(const Bld&b, float x, float z) {  // punkt w ukladzie budynku -> mapa
    float c = cosf(b.kat), s = sinf(b.kat);
    return {b.p.x+x*c+z*s, b.p.z-x*s+z*c};
}
static bool wolneTlo(V p) {  // sam grunt: bez budynkow, wody, drzew i zloz
    for (int k = 0; k<5; k++) {
        int x = int((p.x+(k == 1 ? 90 : k == 2 ? -90 : 0))/CELL), z = int((p.z+(k == 3 ? 90 : k == 4 ? -90 : 0))/CELL);
        if (!W.fr(x, z)) return 0;
    }
    return 1;
}
static bool wrogObok(V p, int o, float r) {
    for (auto&u : W.U)
        if (u.on && u.sen <= 0 && W.wr(u.own, o) && dist(u.p, p)<r) return 1;
    return 0;
}
static void doReki(void*n, const char*co) {
    if (!n || inst(co)<0) return;
    ZS s(co), r("ZS_RIGHTHAND");
    void*it = T_<void*>(0x6A5230, n, &s, 1);
    if (!it) return;
    if (!T_<int>(0x6A5870, n, &r)) T_<>(0x6A5480, n, &r);
    T_<>(0x6A5940, n, &r, it, 1);
}
static bool jestMiesz(int typ, int b, int gen, int nr) {
    for (auto&m : MI)
        if (m.typ == typ && m.b == b && m.gen == gen && m.nr == nr) return 1;
    return 0;
}
// wolne miejsce na lawe albo fajke tuz przy scianie budynku, zawsze to samo dla tego samego budynku
static bool miejsce(const Bld&b, int od, V&p, float&dir) {
    float r = BD[b.type].size*CELL*.5f+130;
    for (int k = 0; k<12; k++) {
        static const int KOL[4] = {2, 1, 3, 0};  // najpierw od strony kamery
        int s = KOL[(k+(k/4 ? od : 0))%4];
        float w = (k/4-1)*280.f, a = s*1.5708f;
        V q{b.p.x+sinf(a)*r+cosf(a)*w, b.p.z+cosf(a)*r-sinf(a)*w};
        if (!wolneTlo(q)) continue;
        bool z = 0;
        for (auto&m : MI) z |= m.rek && dist(m.rp, q)<260;
        if (z) continue;
        p = q, dir = a;
        return 1;
    }
    return 0;
}

static void nowyMiesz(int i, int typ, int nr) {
    const Bld&b = W.B[i];
    const int f = W.pl[b.own].fac;
    if (jestMiesz(typ, i, b.gen, nr)) return;
    Miesz m;
    m.typ = typ, m.b = i, m.gen = b.gen, m.nr = nr;
    const char*kto = 0, *rek = 0;
    float rs = 1.4f;
    static const char*KOW[4] = {"VLK_538_HUNO", "BAU_901_HORATIO", "NOV_1312_DARRION", "ORCSLAVE"},
        *RZE[4] = {"STT_336_CAVALORN", "BAU_902_POCK", "NOV_1306_NOVIZE", "ORCSLAVE"};
    if (typ == MI_KOWAL) {
        m.p = przyBud(b, -138, -382), m.dir = .5236f+b.kat;
        kto = KOW[f];
    } else if (typ == MI_MLOT) {
        float r = BD[b.type].size*CELL*.5f-(b.type == KOP ? 200 : b.type == DOM || b.type == LES ? 90 : 0);
        bool ok = 0;
        if (murow(b.type)) {  // od strony dziedzinca
            m.p = przyBud(b, 0, -210), m.dir = b.kat, ok = W.fr(int(m.p.x/CELL), int(m.p.z/CELL));
            if (!ok) m.p = przyBud(b, 0, 210), m.dir = b.kat+3.1416f, ok = W.fr(int(m.p.x/CELL), int(m.p.z/CELL));
        } else
            for (int k = 0; k<4 && !ok; k++) {
                float a = ((k+i+nr*2)%4)*1.5708f;
                m.p = {b.p.x+sinf(a)*(r+20), b.p.z+cosf(a)*(r+20)};
                const float s = BD[b.type].size*CELL*.5f+90;
                V q{b.p.x+sinf(a)*s, b.p.z+cosf(a)*s};
                m.dir = a+3.1416f;
                ok = W.fr(int(q.x/CELL), int(q.z/CELL));
            }
        if (!ok) return;
        kto = RZE[f];
    } else {
        if (nr == 0) {
            if (!miejsce(b, i+typ, m.rp, m.rd)) return;
            rek = typ == MI_BEBEN ? "RTS_BEB0.3DS" : typ == MI_FAJKA ? "RTS_FAJ0.3DS" : f == 1 ? "RTS_LAW1.3DS" : "RTS_LAW0.3DS";
        } else {  // drugi siada na tej samej lawie, a palacz staje przy fajce
            const Miesz*g = 0;
            for (auto&x : MI)
                if (x.b == i && x.gen == b.gen && x.rek && x.typ == (typ == MI_SKRET ? MI_FAJKA : typ == MI_SIAD ? MI_BEBEN : MI_LAWA)) g = &x;
            if (!g) return;
            m.rp = g->rp, m.rd = g->rd;
        }
        float x, z, o;
        if (typ == MI_LAWA) x = nr ? -36*rs : 43*rs, z = LAWZ, o = LAWD;
        else if (typ == MI_BEBEN) x = 0, z = 96, o = 3.1416f;
        else if (typ == MI_SIAD) x = nr == 1 ? 190.f : -190.f, z = 40, o = nr == 1 ? -1.8f : 1.8f;
        else if (typ == MI_FAJKA) x = 0, z = 72*rs, o = 3.1416f;
        else x = nr == 1 ? 120.f : -120.f, z = 40, o = nr == 1 ? -1.9f : 1.9f;
        float c = cosf(m.rd), s = sinf(m.rd);
        m.p = {m.rp.x+x*c+z*s, m.rp.z-x*s+z*c};
        m.dir = m.rd+o;
        int g = typ == MI_LAWA ? GUARD : INF, c2 = 0;
        while (c2<16 && OM[f][g][c2]) c2++;
        kto = c2 ? OM[f][g][(i*7+nr*3)%c2] : NI[f][g].n;
        if (inst(kto)<0) kto = NI[f][g].n;
    }
    int wm;
    mieszN = kto;
    m.n = mkNpc(f, INF, OX()+m.p.x, m.p.z, m.dir, &wm, -10);
    mieszN = 0;
    if (!m.n) return;
    if (rek) m.rek = vob(rek, OX()+m.rp.x, 0, m.rp.z, m.rd, rs);
    if (typ == MI_KOWAL || typ == MI_MLOT) doReki(m.n, "ITMIHAMMER");
    m.t = .1f;
    MI.push_back(m);
}

static void mieszAni(Miesz&m, float dt) {
    const bool ork = W.pl[W.B[m.b].own].fac == 3;
    static const char*S[6] = {"BSANVIL", "BENCH", "SMOKE", "JOINT", "REPAIR", "ORCDRUM"};
    char a[40];
    if (ork && (m.typ == MI_KOWAL || m.typ == MI_MLOT)) {  // orkowie nie maja ludzkich animacji rzemiosla: wala mlotem jak przy drzewie
        if ((m.t -= dt) <= 0) m.t = 1.7f+.2f*(rand()%3), ani(m.n, rand()&1 ? "T_2HATTACKL" : "T_2HATTACKR"), m.dz = .55f;
    } else if (m.typ == MI_SIAD) {
        if ((m.t -= dt) <= 0) {
            const char*q = isAni(m.n, "S_GUARDSLEEP") ? "S_GUARDSLEEP" : "S_GUARDSIT";
            if (!m.faza) ani(m.n, "T_STAND_2_GUARDSIT"), m.faza = 1, m.t = 2.4f;
            else if (!isAni(m.n, q)) ani(m.n, "S_GUARDSIT"), m.t = .5f;
            else m.t = .5f;
        }
    } else if ((m.t -= dt) <= 0) {
        m.t = .35f;
        sprintf(a, "S_%s_S%d", S[m.typ], m.typ == MI_SKRET ? 0 : 1);
        if (m.faza == 0) {
            sprintf(a, "T_%s_STAND_2_S0", S[m.typ]);
            ani(m.n, a);
            m.faza = 1, m.t = m.typ == MI_SKRET ? 1.8f : .4f;
        } else if (m.faza == 1) {
            if (m.typ != MI_SKRET) sprintf(a, "T_%s_S0_2_S1", S[m.typ]), ani(m.n, a);
            m.faza = 2, m.t = m.typ == MI_LAWA ? 1.6f : m.typ == MI_FAJKA ? 4.2f : .5f;
        } else if (!isAni(m.n, a)) {
            ani(m.n, a);
        } else if (m.typ == MI_BEBEN && (m.dz -= .35f) <= 0) {
            static const char*R[3] = {"T_ORCDRUM_RANDOM_1", "T_ORCDRUM_RANDOM_2", "T_ORCDRUM_RANDOM_3"};
            ani(m.n, R[rand()%3]);
            m.dz = 5;
            if (dist(m.p, V{SCX, SCZ})<zoom) snd("INST_CONGA01", m.p, .25f);
        } else if (m.typ == MI_SKRET && rand()%22 == 0) {
            ani(m.n, "T_JOINT_RANDOM_1");
        }
        if (m.faza == 2 && (m.typ == MI_KOWAL || m.typ == MI_MLOT) && m.dz <= 0) m.dz = .6f;
    }
    if (m.typ != MI_BEBEN && m.dz>0 && (m.dz -= dt) <= 0) {
        static DWORD ost[2];
        int k = m.typ == MI_MLOT;
        if (dist(m.p, {SCX, SCZ})<zoom && GetTickCount()-ost[k]>450) {
            ost[k] = GetTickCount();
            snd(k ? (rand()%2 ? "HAMMER_A1" : "HAMMER_A2") : rand()%2 ? "FORGE_ANVIL" : "FORGE_ANVIL_A1", m.p, k ? .3f : .22f);
        }
        if (!ork) m.dz = k ? 1.2f : 1.5f;
    }
    if (m.typ == MI_FAJKA && (m.poza -= dt) <= 0) {
        m.poza = 9+rand()%9;
        if (dist(m.p, {SCX, SCZ})<zoom*.8f) snd("PIPE_BUBBLES", m.p, .3f);
    }
}

static void zycie(float dt) {
    static float sk = 0;
    if (cfgWalka == 135) {  // proba: kamera na wybrany budynek, polowa budynkow uszkodzona
        static const int co = getenv("ZY") ? atoi(getenv("ZY")) : KUZ;
        for (size_t i = 0; i<W.B.size(); i++) {
            Bld&b = W.B[i];
            if (!b.on || b.own) continue;
            if (b.type == co) SCX = b.p.x, SCZ = b.p.z;
            if (b.type == DOM || b.type == KOP || b.type == HQ) b.hp = std::min(b.hp, b.maxhp*6/10);
        }
    }
    const V ka{SCX, SCZ};
    const float da = zoom*1.5f+900;
    auto dobry = [&](const Bld&b) {
        return b.on && b.own >= 0 && b.own<W.np && widac(b.p) && dist(b.p, ka)<da && b.hurt <= 0;
    };
    auto napr = [&](const Bld&b) {return b.type != FLA && b.type != GNI && b.type != XAR && b.hp<b.maxhp*.97f;};
    if ((sk -= dt) <= 0) {
        sk = .25f;
        for (size_t k = 0; k<MI.size();) {
            Miesz&m = MI[k];
            const Bld*b = m.b<(int)W.B.size() ? &W.B[m.b] : 0;
            bool zle = !b || b->gen != m.gen || !dobry(*b);
            if (!zle && m.typ == MI_MLOT) zle = b->hp >= b->maxhp;
            if (!zle) zle = wrogObok(m.p, b->own, 1500);
            if (zle) mieszZdejmij(m), MI.erase(MI.begin()+k);
            else k++;
        }
        int nm = 0;
        for (auto&m : MI) nm += m.typ == MI_MLOT;
        size_t bylo = MI.size();
        for (size_t i = 0; i<W.B.size() && MI.size() == bylo && MI.size()<MIMAX; i++) {  // najwyzej jeden nowy naraz, zeby obraz nie szarpal
            const Bld&b = W.B[i];
            if (!dobry(b)) continue;
            const int f = W.pl[b.own].fac;
            const bool nap = napr(b) && nm<MIMLOT, ma = b.type == KUZ || b.type == KOS || b.type == HQ;
            if ((!nap && !ma) || wrogObok(b.p, b.own, 1700)) continue;
            if (nap) nowyMiesz((int)i, MI_MLOT, 0);
            if (nap && MI.size() == bylo && b.type == HQ) nowyMiesz((int)i, MI_MLOT, 1);
            if (MI.size() == bylo && b.type == KUZ) nowyMiesz((int)i, MI_KOWAL, 0);
            if (b.type != KOS && b.type != HQ) continue;
            if (f == 3) {  // orkowie: beben i dwoch siedzacych na ziemi
                for (int k = 0; k<3 && MI.size() == bylo; k++) nowyMiesz((int)i, k ? MI_SIAD : MI_BEBEN, k);
                continue;
            }
            if (f == 2)
                for (int k = 0; k<3 && MI.size() == bylo; k++) nowyMiesz((int)i, k ? MI_SKRET : MI_FAJKA, k);
            for (int k = 0; k<2 && MI.size() == bylo && (f != 2 || b.type == KOS); k++) nowyMiesz((int)i, MI_LAWA, k);
        }
    }
    if (TST) {
        static const char*mk = getenv("MIK");  // proba: kamera przy mieszkancu tego rodzaju
        for (auto&m : MI)
            if (mk && m.typ == atoi(mk)) SCX = m.p.x, SCZ = m.p.z, zoom = 700;
        static int lt = 0;
        if (int(W.time/4) != lt) {
            lt = int(W.time/4);
            for (auto&m : MI) lg("mieszkaniec typ %d nr %d bud %d n %p rek %p faza %d p %.0f %.0f sprzet %.0f %.0f y %.0f", m.typ, m.nr, W.B[m.b].type, m.n, m.rek, m.faza, m.p.x, m.p.z, m.rp.x, m.rp.z, m.y);
        }
    }
    for (auto&m : MI) {
        mieszAni(m, dt);
        float w = m.typ == MI_KOWAL ? bv[m.b].h : 0, k = kosc(m.n);  // najnizsza kosc stoi na ziemi, takze gdy ktos siedzi
        k = k>-400 && k<30 ? -k+5 : 136;
        m.y = m.y>-900 ? m.y+(k-m.y)*std::min(1.f, dt*7) : k;
        if (void*mo = model(m.n))  // silnik nie zamraza postaci z dala od kamery
            for (int c = 0, ile = std::min(6, F(mo, 0x34, int)); c<ile; c++)
                if (void*a = F(mo, 0x38+4*c, void*))
                    if (void*pr = F(a, 0, void*)) F(pr, 0xE0, u8) &= ~0x10;
        setPos(m.n, OX()+m.p.x, w+m.y, m.p.z, m.dir);
    }
}
