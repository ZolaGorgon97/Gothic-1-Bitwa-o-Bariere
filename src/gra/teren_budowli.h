// ==========================================================================
// Mgła, ziemia frakcji i teren pod budynkami
// Podesty, wyrównanie terenu i ustawienia przed meczem.
// ==========================================================================

static float FV[MAXG][MAXG], FC[MAXG][MAXG];
// budynek na pochylosci stoi na ziemnym podescie rownym najwyzszemu miejscu pod nim
static void fogKrok(float dt) {
    static float t = 0;
    t -= dt;
    if (t <= 0 || dt>1) {
        t = .15f;
        W.vision(me);
        for (int z = 0; z<W.G; z++)
            for (int x = 0; x<W.G; x++) {
                float a = 0;
                int n = 0;
                for (int j = -1; j<2; j++)
                    for (int i = -1; i<2; i++)
                        if (W.in(x+i, z+j)) {
                            int f = W.fog[z+j][x+i];
                            a += f == 2 ? 0 : f ? .5f : .97f;
                            n++;
                        }
                FC[z][x] = a/n;
            }
    }
    float k = dt>1 ? 1 : std::min(1.f, dt*7);
    for (int z = 0; z<W.G; z++)
        for (int x = 0; x<W.G; x++) FV[z][x] += (FC[z][x]-FV[z][x])*k;
}

// ziemia frakcji to plaska plansza: na nierownym gruncie mniejsza i podniesiona ponad najwyzszy punkt, razem z
// twierdza
static float grunt(V p, float R) {
    float m = 0;
    for (float z = -R; z <= R; z += 100)
        for (float x = -R; x <= R; x += 100)
            if (x*x+z*z<R*R*1.2f) m = std::max(m, W.wys({p.x+x, p.z+z})-W.wys(p));
    return m;
}

// Wyrownanie terenu pod budynkiem: wezly siatki swiata (co 400) schodza sie plynnie do jednej wysokosci, trawa zostaje
static float gndSc(V p) {
    for (float q : {1.f, .8f, .65f})
        if (grunt(p, 2730.f*q) <= 30) return q;
    return .52f;
}

static unsigned char wzL[MAXG/2+2][MAXG/2+2];
struct Wz{void*v; V p; float y;};
static std::vector<Wz>wzV;
static std::vector<void*>wzP;
static int wzM = -1;  /* silnik tnie trojkaty terenu, wiec ruszamy wszystkie punkty, nie tylko wezly */
static void wzPlany(float x0, float x1, float z0, float z1) {
    float ox = (float)OX();
    for (auto&w : wzV)
        if (w.p.x >= x0 && w.p.x <= x1 && w.p.z >= z0 && w.p.z <= z1) F(w.v, 4, float) = w.y+W.dhP(w.p);
    for (void*p : wzP) {
        V3&a = *F(F(p, 0, void*), 0, V3*);
        float x = a.x-ox;
        if (x >= x0-400 && x <= x1+400 && a.z >= z0-400 && a.z <= z1+400) T_<int>(0x596540, p);
    }
}

static void terenStart() {
    void*m = F(world(), 0x198+0xC, void*);
    if (!m) return;
    for (auto&w : wzV) F(w.v, 4, float) = w.y;
    for (void*p : wzP) T_<int>(0x596540, p);
    memset(wzL, 0, sizeof wzL);
    if (wzM == W.map) return;
    wzM = W.map;
    wzV.clear();
    wzP.clear();
    float ox = (float)OX();
    int n = F(m, 0x38, int), np = F(m, 0x34, int);
    void**vl = F(m, 0x40, void**), **pl = F(m, 0x44, void**);
    for (int q = 0; q<n; q++) {
        V3&v = *(V3*)vl[q];
        float x = v.x-ox;
        if (x >= 0 && x <= W.S && v.z >= 0 && v.z <= W.S) wzV.push_back({vl[q], {x, v.z}, v.y});
    }
    for (int q = 0; q<np; q++) {
        void**vv = F(pl[q], 0, void**);
        bool ok = 1;
        for (int e = 0; e<3; e++) {
            V3&v = *(V3*)vv[e];
            ok &= v.x >= ox-1 && v.x <= ox+W.S+1 && v.z >= -1 && v.z <= W.S+1;
        }
        if (ok) wzP.push_back(pl[q]);
    }
    if (wolnoTest) lg("wierzcholki: porownano %d, roznic %d", wolnoIle, wolnoZle);
    lg("teren: %zu punktow, %zu trojkatow", wzV.size(), wzP.size());
}

static void wyrownaj(const Bld&b) {
    if (W.terP(b.p) == 4 || wzM != W.map) return;
    int N = W.S/400;
    bool hq = b.type == HQ;
    float R = hq ? 2730.f*gndSc(b.p) : BD[b.type].size*100.f, fal = hq ? 1300.f : b.type == XAR ? 1700.f : 1000.f;
    auto odl = [&](float x, float z) {
        float dx = fabsf(x-b.p.x), dz = fabsf(z-b.p.z);
        return hq ? std::max(0.f, len(dx, dz)-R-300) : len(std::max(0.f, dx-R-399), std::max(0.f, dz-R-399));
    };
    int i0 = std::max(0, (int)((b.p.x-R-fal-800)/400)), i1 = std::min(N, (int)((b.p.x+R+fal+800)/400)+1),
        j0 = std::max(0, (int)((b.p.z-R-fal-800)/400)), j1 = std::min(N, (int)((b.p.z+R+fal+800)/400)+1);
    auto wol = [&](int i, int j) {
        for (int z = -1; z<1; z++)
            for (int x = -1; x<1; x++)
                if (W.in(i*2+x, j*2+z) && W.ter(i*2+x, j*2+z)) return 0;
        for (auto&l : W.L)
            if (l.jas && dist(l.p, {i*400.f, j*400.f})<900) return 0;
        return 1;
    };
    float s = 0, sl = 0;
    int c = 0, cl = 0;
    for (int j = j0; j <= j1; j++)
        for (int i = i0; i <= i1; i++)
            if (odl(i*400.f, j*400.f) <= 0) {
                float h = W.wys0({i*400.f, j*400.f})+W.dh[j][i];
                if (wzL[j][i]&1) sl += h, cl++;
                else if (wol(i, j)) s += h, c++;
            }
    if (!c && !cl) return;
    float h0 = roundf(cl ? sl/cl : s/c);
    for (int j = j0; j <= j1; j++)
        for (int i = i0; i <= i1; i++) {
            if (wzL[j][i]&1) continue;
            float d = odl(i*400.f, j*400.f);
            if (d >= fal || !wol(i, j)) continue;
            float pl = hq ? 0 : b.type == XAR ? 600 : R*.55f, t = 1-std::max(0.f, d-pl)/(fal-pl), w = d <= pl ? 1
                : t*t*(3-2*t), h = W.wys0({i*400.f, j*400.f});
            W.dh[j][i] += (h0-h-W.dh[j][i])*w;
            wzL[j][i] |= d <= 0 ? 3 : 2;
        }
    wzPlany(i0*400.f-400, i1*400.f+400, j0*400.f-400, j1*400.f+400);
    float Z = R+fal+900;
    for (size_t i = 0; i<tv.size() && i<W.T.size(); i++)
        if (tv[i].v && dist(W.T[i].p, b.p)<Z*1.4f) tv[i].dirty = 1;
    for (size_t i = 0; i<ov.size() && i<W.O.size(); i++)
        if (ov[i] && dist(W.O[i].p, b.p)<Z*1.4f) setPos(ov[i], OX()+W.O[i].p.x, -5, W.O[i].p.z, W.O[i].p.x);
}

static float podest(const Bld&b) {
    if (b.type == HQ) {
        float m = grunt(b.p, 2730.f*gndSc(b.p));
        return m<8 ? 0 : m;
    }
    float R = BD[b.type].size*100.f, m = -9999;
    for (int i = -2; i<3; i++)
        for (int j = -2; j<3; j++) m = std::max(m, W.wys({b.p.x+i*R*.5f, b.p.z+j*R*.5f}));
    m -= W.wys(b.p);
    m += 4;
    if (b.type == FLA)
        for (auto&g : gndH)
            if (dist(g.p, b.p)<300) m = std::max(m, g.h+4);
    return m;
}

struct Prob;
static void statProbka(bool);
static bool stNowy = 0;
static int trybSel = 0, plB = -1;  /* tryb z menu; budynek trzymany w rece */
static int palS = -1;  /* ktoremu graczowi wybieramy kolor w lobby */
static int teamSel[GRM] = {};  // druzyna z ekranu nowej gry: 0 = sam
static bool jednaDruzyna() {
    int n = MP[mapSel];
    if (trybSel == 2 || !teamSel[0]) return 0;
    for (int i = 1; i<n; i++)
        if (teamSel[i] != teamSel[0]) return 0;
    return 1;
}
