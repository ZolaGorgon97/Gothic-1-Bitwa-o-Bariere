// ==========================================================================
// Szybsze ładowanie świata
// Zamienniki trzech wolnych funkcji silnika.
// ==========================================================================

// Szybsze ladowanie swiata. Silnik porownywal kazdy wierzcholek ze wszystkimi poprzednimi (AddVertexSmart) i liczyl
// drzewo bryl calego swiata.
static int __cdecl szukajW(void*m, const float*p) {
    static void*M = 0;
    static int n = 0;
    static float*ost = 0;
    static std::unordered_map<unsigned long long, std::vector<int>>H;
    auto kl = [](long long x, long long y,
        long long z) {return (unsigned long long)(x*73856093LL^y*19349663LL^z*83492791LL);};
    int c = F(m, 0x38, int);
    float**V = F(m, 0x40, float**);
    if (m != M || c<n || (n && V[n-1] != ost)) {
        H.clear();
        M = m;
        n = 0;
    }
    for (; n<c; n++)
        ost = V[n], H[kl((long long)floor(V[n][0]), (long long)floor(V[n][1]), (long long)floor(V[n][2]))].push_back(
            n);
    int best = -1;
    long long a[3], b[3];
    const double E = G(float, 0x7D0E0C);
    for (int j = 0; j<3; j++) a[j] = (long long)floor(p[j]-E), b[j] = (long long)floor(p[j]+E);
    auto ok = [&](float*q) {
        return fabs((double)q[0]-p[0])<E && fabs((double)q[1]-p[1])<E && fabs((double)q[2]-p[2])<E;
    };
    for (long long x = a[0]; x <= b[0]; x++)
        for (long long y = a[1]; y <= b[1]; y++)
            for (long long z = a[2]; z <= b[2]; z++) {
                auto it = H.find(kl(x, y, z));
                if (it != H.end())
                    for (int i : it->second)
                        if ((best<0 || i<best) && ok(V[i])) best = i;
            }
    if (wolnoTest) {
        int w = -1;
        for (int i = 0; i<c; i++)
            if (ok(V[i])) {
                w = i;
                break;
            }
        wolnoIle++;
        if (w != best) wolnoZle++;
    }
    return best;
}

// MergeMesh 0x5532A8: ta sama petla wpisana w srodek funkcji; ebp siatka, esp+18 punkt
static void*__fastcall hkVert(void*m, void*, float*p) {
    if (!F(m, 0x38, int) || F(m, 0x4C, void*) || F(m, 0x50, void*) || F(m, 0x54, void*))
        return T_<void*>(0x5511C0, m, p);
    int i = szukajW(m, p);
    return i >= 0 ? F(m, 0x40, void**)[i] : T_<void*>(0x551060, m, p);
}

static int(__cdecl*szukajWsk)(void*, const float*) = szukajW;
// MergeMesh 0x553450: numer wierzcholka w siatce zrodlowej po wskazniku; esi siatka, edi wierzcholek
__attribute__((naked))static void hkMerge() {
    __asm__ volatile(
        "leal 0x18(%%esp),%%eax\n pushl %%eax\n pushl %%ebp\n call *%0\n addl $8,%%esp\n testl %%eax,%%eax\n js 1f\n movl %%eax,%%ecx\n movl 0x40(%%ebp),%%ebx\n leal (%%ebx,%%ecx,4),%%ebx\n movl (%%ebx),%%edi\n movl 0x38(%%ebp),%%edx\n movl $0x55346E,%%eax\n jmp *%%eax\n1: movl $0x553303,%%eax\n jmp *%%eax\n"::"m"(szukajWsk));
}

static int __cdecl ktoryW(void*m, void*v) {
    static std::unordered_map<void*, int>H;
    static void*M = 0;
    int c = F(m, 0x38, int);
    void**V = F(m, 0x40, void**);
    auto li = [&] {
        for (int i = 0; i<c; i++)
            if (V[i] == v) return i;
        return -1;
    };
    for (int k = 0; k<2; k++) {
        auto it = M == m ? H.find(v) : H.end();
        if (it != H.end() && it->second<c && V[it->second] == v) {
            if (wolnoTest) {
                wolnoIle++;
                if (li() != it->second) wolnoZle++;
            }
            return it->second;
        }
        if (k) break;
        if (M == m && (int)H.size() == c) break;
        H.clear();
        M = m;
        for (int i = c-1; i >= 0; i--) H[V[i]] = i;
    }
    return li();
}

static int(__cdecl*ktoryWsk)(void*, void*) = ktoryW;
// DeletePoly 0x551A0E: usuwane sa prawie zawsze najnowsze wielokaty, wiec szukanie od konca; esi siatka, ebx/[esp+10] wielokat
__attribute__((naked))static void hkKtory() {
    __asm__ volatile(
        "pushl %%edx\n pushl %%edi\n pushl %%esi\n call *%0\n addl $8,%%esp\n popl %%edx\n testl %%eax,%%eax\n js 1f\n movl $0x553490,%%ecx\n jmp *%%ecx\n1: movl $0x55349C,%%ecx\n jmp *%%ecx\n"::"m"(ktoryWsk));
}

static int __cdecl ktoryP(void*m, void*p) {
    int c = F(m, 0x34, int);
    void**V = F(m, 0x44, void**);
    int w = -1;
    for (int i = c-1; i >= 0; i--)
        if (V[i] == p) {
            w = i;
            break;
        }
    if (wolnoTest) {
        int q = -1;
        for (int i = 0; i<c; i++)
            if (V[i] == p) {
                q = i;
                break;
            }
        wolnoIle++;
        if (q != w) wolnoZle++;
    }
    return w;
}

static int(__cdecl*ktoryPwsk)(void*, void*) = ktoryP;
/* silnik zle liczy kadr powiekszonych modeli i smugi (puste pudelko): pociski rysuj zawsze */
__attribute__((naked))static void hkUsun() {
    __asm__ volatile(
        "pushl 0x10(%%esp)\n pushl %%esi\n call *%0\n addl $8,%%esp\n movl %%eax,%%edi\n testl %%eax,%%eax\n js 1f\n movl 0x44(%%esi),%%edx\n movl $0x551A32,%%ecx\n jmp *%%ecx\n1: movl $0x551A6B,%%ecx\n jmp *%%ecx\n"::"m"(ktoryPwsk));
}

static int __fastcall hkKadT(void*c, void*, float*bb, int*ctx) {
    int st = ctx[0], r = T_<int>(0x536EF0, c, bb, ctx);
    void*v = ((void**)ctx)[1];
    if (r)
        for (auto&j : pjs)
            if (j.v == v || (j.sl && F(j.sl, 0x44, void*) == v)) {
                ctx[0] = st;
                r = 0;
                break;
            }
    if (r)
        for (auto&q : pfxs)
            if (q.zaw && q.v == v) {
                ctx[0] = st;
                r = 0;
                break;
            }
    if (r)
        for (auto&q : met)
            if (q.v == v) {
                ctx[0] = st;
                r = 0;
                break;
            }
    return r;
}

/*T*/
static void __fastcall hkAlfT(void*v, void*, float d, float*al, float*x) {
    T_<>(0x5D5F60, v, d, al, x);
    static int l = 0;
    for (auto&j : pjs)
        if ((j.v == v || (j.sl && F(j.sl, 0x44, void*) == v)) && l++<14)
            lg("lista %s odl %.0f alfa %.3f x %.3f", j.v == v ? "pocisk" : "SMUGA", d, *al, *x);
}

static void __fastcall hkOBB(void*o, void*, void*m, int gl) {
    int n = F(m, 0x34, int);
    if (n <= 20000) {
        T_<>(0x5346F0, o, m, gl);
        return;
    }  // caly swiat: jedna bryla rownolegla do osi
    int c = F(m, 0x38, int);
    T_<>(0x558C10, m);
    float**V = F(m, 0x40, float**);
    float a[3] = {1e30f, 1e30f, 1e30f}, b[3] = {-1e30f, -1e30f, -1e30f};
    for (int i = 0; i<c; i++)
        for (int j = 0; j<3; j++) a[j] = std::min(a[j], V[i][j]), b[j] = std::max(b[j], V[i][j]);
    for (int j = 0; j<3; j++) {
        F(o, j*4, float) = (a[j]+b[j])/2;
        for (int k = 0; k<3; k++) F(o, 12+12*j+4*k, float) = j == k;
        F(o, 0x30+4*j, float) = (b[j]-a[j])/2;
    }
}
