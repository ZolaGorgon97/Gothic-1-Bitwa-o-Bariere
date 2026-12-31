// ==========================================================================
// Efekty i dźwięki z gry
// Wybuchy, superbroń i dźwięki zależne od miejsca na mapie.
// ==========================================================================
struct PV{void*v; float t; bool zaw = 0;};
static std::vector<PV>pfxs;
struct LV{void*v; int u; float t;};
static std::vector<LV>lecV;  /* poswiata leczenia idaca za jednostka */
static bool belt(const Proj&p) {
    int f = W.pl[p.own].fac;
    Unit*u = W.gu(p.src);
    if (u) {
        size_t i = u-&W.U[0];
        if (i<4100 && uv[i].npc) return uv[i].pre == 6 || uv[i].pre == 8;
    }
    return f == 3 || f == 0;
}

struct PJ{int id; void*v; bool seen; void*sl = 0; bool z = 0; float dx = 0, dy = 0, dz = 0;};
static std::vector<PJ>pjs;
static float SMX, SMZ;
static std::vector<LV>ogV;  // ogien na plonacych jednostkach
/* zaw: rysuj, chocby srodek efektu byl poza kadrem */
static void*pfxVob(const char*n, float x, float y, float z) {
    char b[64];
    sprintf(b, "%s.PFX", n);
    return vob(b, x, y, z, 0);
}

static void pfx(const char*n, V p, float y, float life, bool zaw = 0) {
    if (!widac(p) || pfxs.size()>(zaw ? 120u : 90u) || dist(p, {SCX, SCZ})>zoom*1.6f+(zaw ? 3400 : 600)) return;
    pfxs.push_back({pfxVob(n, OX()+p.x, y, p.z), life, zaw});
}

struct Zb{void*v; int r;};
static std::vector<Zb>zbV;
struct Met{void*v; V p; float t;};
static std::vector<Met>met;  // superbron: odlamki rudy lecace lukiem i seria wybuchow rozchodzaca sie od srodka
struct Odl{void*v; V p, k; float t, T, h, o;};
static std::vector<Odl>odl;
struct Wyb{V p; float t; int n;};
static std::vector<Wyb>wyb;
static const float MET = .55f;
struct Poz{void*v; float t;};
static std::vector<Poz>pozV;  // plomienie na ziemi
static void pozar(V p, bool duzy) {
    if (!widac(p) || dist(p, {SCX, SCZ})>zoom*1.8f+2600) return;
    pfx("MFX_FIREBALL_INVEST_BLAST", p, 90, 1.5f);
    if (duzy) pfx("MFX_FIREBALL_COLLIDE4", p, 60, 1.5f);
    for (int k = 0; k<(duzy ? 4 : 2) && pozV.size()<48; k++) {
        float a = rand()%628*.01f, r = (duzy ? 170 : 110)*(k>0);
        pozV.push_back({pfxVob(k ? "FIRE" : "FIREGOLEM_FIRE", OX()+p.x+cosf(a)*r, 15, p.z+sinf(a)*r),
            1.8f+rand()%100*.012f});
    }
}

static void gruzUsun();
static void clearFx() {
    gruzUsun();
    for (auto&q : pozV) rmVob(q.v);
    pozV.clear();
    for (auto&o : odl) rmVob(o.v);
    odl.clear();
    wyb.clear();
    for (auto&l : lecV) rmVob(l.v);
    lecV.clear();
    for (auto&l : ogV) rmVob(l.v);
    ogV.clear();
    for (auto&z : zbV) rmVob(z.v);
    zbV.clear();
    for (auto&m : met) rmVob(m.v);
    met.clear();
    for (auto&p : pfxs) rmVob(p.v);
    pfxs.clear();
    for (auto&p : pjs) sladUsun(p.sl), rmVob(p.v);
    pjs.clear();
}

static bool sndOk() {
    static int k = -1;
    if (k<0) {
        k = 0;
        void*s = G(void*, 0x8CEE4C);
        if (s)
            for (int i = 0; i<16; i++) k |= (*(unsigned**)s)[i] == 0x4E0B50;
        lg("dzwiek %d", k);
    }
    return k;
}

// uderzenia, bloki, czary i smierc: gdy walcza cale oddzialy, gra ich naraz wiele, wiec sa cichsze
static bool dzwWalki(const char*n) {
    static const char*const D[] = {"CS_IA", "CS_IH", "MFX_", "WHOOSH", "BOW", "CROSSBOW", "PILLAR", "GOL_STEPBOOM",
        "STEPBOOM", "PARAD", "DRAWSOUND", "FIRE_"};
    if (!strncmp(n, "CS_IAL_ME_WO", 12) || !strncmp(n, "CS_IHO_WO_EA", 12)) return 0;  // siekiera i drzewo
    for (auto*d : D)
        if (!strncmp(n, d, strlen(d))) return 1;
    return strstr(n, "_DIE") || strstr(n, "_DEAD") || strstr(n, "_AARGH") || strstr(n, "_ATTACK") || strstr(n, "_HURT");
}

static void snd(const char*n, V p, float vol = 1, bool ui = 0, int hz = -1);
// dzwieki menu Gothica i alarm: nagrania menu sa w grze bardzo ciche, wiec maja glosnosc podana wprost
static void sndUi(const char*n, float vol) {snd(n, {0, 0}, vol/ODZW, 1);}

static float alarmO = -1e9f;
// poczatek walki, najwyzej raz na 45 sekund: traba Starego Obozu, bebny Nowego, glos Sniacego na Bagnie, ryk orkow
static void alarm() {
    float t = GetTickCount()*.001f;
    if (t-alarmO<45) return;
    alarmO = t;
    static const struct {
        const char*n;
        float vol;
    }A[4] = {{"INST_ALARM", .14f}, {"INST_CONGA01", .062f}, {"SLE_AMBIENT", .1f}, {"ORC_WARN", .062f}};
    auto&a = A[W.pl[me].fac&3];
    sndUi(a.n, a.vol);
    if (TST) lg("alarm %s", a.n);
}

static void snd(const char*n, V p, float vol, bool ui, int hz) {
    if (!sndOk() || (!ui && !widac(p))) return;
    struct S{std::string n; void*f; DWORD l;};
    static std::vector<S>c;
    S*e = 0;
    for (auto&x : c)
        if (x.n == n) e = &x;
    void*sys = G(void*, 0x8CEE4C);
    if (!e) {
        ZS z(n);
        void*q = 0;
        if (!strncmp(n, "SVM_", 4) || !strncmp(n, "CS_IAL", 6)) {
            ZS w((std::string(n)+".WAV").c_str());
            q = T_<void*>(0x4E0370, sys, &w);
        } else q = T_<void*>(0x4E0B50, sys, &z);
        if (TST && !q) lg("BRAK DZWIEKU %s", n);
        c.push_back({n, q, 0});
        e = &c.back();
    }
    DWORD t = GetTickCount();
    if (!e->f || t-e->l<90) return;
    float pan = 0;
    if (!ui) {
        float d = dist(p, {SCX, SCZ}), R = zoom*1.5f;
        vol *= std::max(0.f, 1-d/(R*1.6f));
        pan = std::max(-.8f, std::min(.8f, ((p.x-SCX)*cr.x+(p.z-SCZ)*cr.z)/R));
    }
    if (vol<.05f) return;
    if (TST) {
        static std::map<std::string, int>gr;
        if (!gr[n+std::to_string(hz>30000 && hz<33000)]++) lg("gra dzwiek %s %.3f hz %d", n, vol, hz);
    }
    if (!gDzw) return;
    vol *= gDzw*.01f*ODZW*(!ui && dzwWalki(n) ? OWAL : 1);
    e->l = t;
    T_<int>(0x4E3220, sys, e->f, 0, hz, vol, pan);
}
