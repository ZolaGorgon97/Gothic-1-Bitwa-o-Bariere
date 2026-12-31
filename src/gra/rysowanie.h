// ==========================================================================
// Rysowanie na ekranie
// Napisy, ikony, ramki, przyciski, kółka pod jednostkami i zasięgi.
// ==========================================================================
static float UZ = 0;
static void*texF, *texI;
struct V2{float x, y;};
static void tile(void*t, float x, float y, float w, float h, float u0, float v0, float u1, float v1, unsigned c) {
    V2 a{x, y}, b{x+w, y+h}, p{u0, v0}, q{u1, v1};
    T_<>(0x5AEA40, rnd(), t, &a, &b, UZ, &p, &q, c);
}

static void rect(float x, float y, float w, float h, unsigned c) {
    if (w <= 0 || h <= 0) return;
    tile(texF, x, y, w, h, 505/512.f, 505/512.f, 506/512.f, 506/512.f, c);
}

static void frame(float x, float y, float w, float h, unsigned c, float t = 1) {
    rect(x, y, w, t, c);
    rect(x, y+h-t, w, t, c);
    rect(x, y, t, h, c);
    rect(x+w-t, y, t, h, c);
}

static void*texI2, *texI3, *texI4, *texCh, *texB[4], *texKa, *texPo, *texKu;
// poziom jako znaki z Gothica: gwiazda = 5 poziomow, moneta = 1; oddaje szerokosc, x<0 tylko mierzy
static float znakiPoz(float x, float y, float s, int poziom) {
    float w = 0;
    for (int k = 0; k<poziom/5; k++, w += s*1.12f)
        if (x >= 0) tile(texPo, x+w, y-s*.1f, s*1.2f, s*1.2f, .502f, .01f, .998f, .99f, 0xFFFFFFFF);
    for (int k = 0; k<poziom%5; k++, w += s*.8f)
        if (x >= 0) tile(texPo, x+w, y, s, s, .002f, .01f, .498f, .99f, 0xFFFFFFFF);
    return w+s*.2f;
}

static void icon(int n, float x, float y, float s, unsigned c = 0xFFFFFFFF) {
    if (n == 950) {  // bestia ZOLA
        tile(texCh, x, y, s, s, .008f, .008f, .992f, .992f, c);
        return;
    }
    if (n >= 940) {  // worek, skrzynia, kilof, sadzonka
        n -= 940;
        tile(texI4, x, y, s, s, (n%4*128+1.f)/512, (n/4*128+1.f)/256, (n%4*128+127.f)/512, (n/4*128+127.f)/256, c);
        return;
    }
    if (n >= 900) {  // znaki kampanii: 900 + miejsce, 919 + frakcja
        n -= 900;
        tile(texKa, x, y, s, s, (n%8*128+1.f)/1024, (n/8*128+1.f)/512, (n%8*128+127.f)/1024, (n/8*128+127.f)/512, c);
        return;
    }
    if (n >= 192) {
        n -= 192;
        tile(texI3, x, y, s, s, (n%8*64+.5f)/512, (n/8*64+.5f)/512, (n%8*64+63.5f)/512, (n/8*64+63.5f)/512, c);
        return;
    }
    if (n >= 128) {
        n -= 128;
        int q = n%16;
        tile(texB[n/16], x, y, s, s, (q%4*256+1.f)/1024, (q/4*256+1.f)/1024, (q%4*256+255.f)/1024,
            (q/4*256+255.f)/1024, c);
        return;
    }
    void*tx = n >= 64 ? texI2 : texI;
    n &= 63;
    tile(tx, x, y, s, s, (n%8*64+.5f)/512, (n/8*64+.5f)/512, (n%8*64+63.5f)/512, (n/8*64+63.5f)/512, c);
}

// jezyk napisow: kod jest po polsku, a przy rysowaniu napis jest podmieniany z tabeli (jezyki.txt)
static int utf(const u8*&s) {
    int c = *s++;
    if (c >= 0xE0) {
        c = (c&15)<<12|(s[0]&63)<<6|(s[1]&63);
        s += 2;
    } else if (c >= 0xC0) {
        c = (c&31)<<6|(*s++&63);
    }
    return c;
}

static const Gl*gl(int c) {
    static short ix[0x2100];
    static bool g0 = 0;
    if (!g0) {
        g0 = 1;
        for (int i = 0; i<int(sizeof GL/sizeof*GL); i++)
            if (GL[i].c<0x2100) ix[GL[i].c] = short(i);
    }
    if (c<0x2100) return &GL[ix[c]];
    for (auto&g : GL)
        if (g.c == c) return &g;
    return &GL[0];
}

static const char*TL(const char*s) {
    static std::unordered_map<std::string, const char*>m;
    static int j = 0;
    if (!gJez || !s || !*s) return s;
    if (j != gJez) {
        j = gJez;
        m.clear();
        for (auto&w : JZ) m[w[0]] = w[j];
    }
    auto i = m.find(s);
    return i == m.end() ? s : i->second;
}

static std::wstring TLW(const char*s) {
    WCHAR b[300];
    MultiByteToWideChar(CP_UTF8, 0, TL(s), -1, b, 300);
    return b;
}

static float tw(const char*t, float sz) {
    t = TL(t);
    float w = 0;
    for (const u8*s = (const u8*)t; *s;) w += gl(utf(s))->w;
    return w*sz/32;
}

static void text(float x, float y, const char*t, float sz, unsigned c = 0xFFFFFFFF, int al = 0, bool sh = 1) {
    t = TL(t);
    if (al<2 && x<VW) {
        float m = al ? mode && x>VW-PW() ? 2*std::min(x-VW+PW(), VW-x)-22*K : 1e9f : VW-x-14*K, z = tw(t, sz);
        if (z>m && m>40*K) {
            y += sz*(1-m/z)*.5f;
            sz *= m/z;
        }
    }
    float k = sz/32;
    if (al) x -= tw(t, sz)*(al == 1 ? .5f : 1);
    x = floorf(x);
    y = floorf(y);
    for (int p = sh ? 0 : 1; p<2; p++) {
        float X = x;
        for (const u8*s = (const u8*)t; *s;) {
            const Gl*g = gl(utf(s));
            if (g->c != 32)
                tile(texF, X+(p ? 0 : 1.5f), y+(p ? 0 : 1.5f)-2*k, (g->w+2)*k, 36*k, (g->x-1)/512.f, g->y/512.f,
                    (g->x+g->w+1)/512.f, (g->y+36)/512.f, p ? c : ((c>>24)*3/4<<24));
            X += g->w*k;
        }
    }
}

// rozmiar, przy ktorym napis miesci sie w m
static void textf(float x, float y, float sz, unsigned c, int al, const char*f, ...) {
    char b[300];
    va_list v;
    va_start(v, f);
    vsnprintf(b, 300, TL(f), v);
    va_end(v);
    text(x, y, b, sz, c, al);
}

static float mies(const char*t, float z, float m) {
    float w = tw(t, z);
    return w>m ? z*m/w : z;
}

static void etyk(float x, float y, const char*t, float z, unsigned c, float m) {
    float q = mies(t, z, m);
    text(x, y+(z-q)*.5f, t, q, c);
}

static void line(float x0, float y0, float x1, float y1, unsigned c) {
    float d = std::max(fabsf(x1-x0), fabsf(y1-y0));
    int n = std::min(700, int(d/(1.8f*K))+1);
    for (int i = 0; i <= n; i++) rect(x0+(x1-x0)*i/n-1, y0+(y1-y0)*i/n-1, 2.5f*K, 2.5f*K, c);
}

static void*texR = 0;
static float PW();  // obrecz lezaca na ziemi: paski z wlasna glebia, wiec zolnierz ja zaslania
static const unsigned KOW = 0xFF90FF60;  // kolor Wielkiego Przyzwania
static void*texK = 0;  // dowolny wielokat na ekranie: funkcja silnika (DrawPolySimple), wczesniej przyciety do ekranu
static void krag(V p, float R, unsigned c, int M = 5) {
    void*cm = F(ogame(), 0xC, void*);
    float l = len(ca.x, ca.z), fx = ca.x/l, fz = ca.z/l, X = OX()+p.x, sx[13], sy[13], sz[13];
    M = std::min(M, 12);
    for (int i = 0; i <= M; i++) {
        float t = 1-2.f*i/M, wx = X+fx*R*t-cp.x, wy = 4+W.wys({p.x+fx*R*t, p.z+fz*R*t})-cp.y, wz = p.z+fz*R*t-cp.z;
        sz[i] = wx*ca.x+wy*ca.y+wz*ca.z;
        if (sz[i]<60) return;
        sx[i] = VW*.5f+(wx*cr.x+wy*cr.y+wz*cr.z)*F(cm, 0x8E8, float)/sz[i];
        sy[i] = VH*.5f-(wx*cu.x+wy*cu.y+wz*cu.z)*F(cm, 0x8EC, float)/sz[i];
    }
    float w = R*F(cm, 0x8E8, float)/sz[M/2];
    if (sx[0]+w<0 || sx[0]-w>VW-PW() || sy[M]<0 || sy[0]>VH) return;
    int z3 = 3, z0 = 0;
    float u0 = UZ, zn = F(cm, 0x8E4, float), zf = F(cm, 0x8E0, float);
    if (zn<.01f || zn>200) zn = 1;
    {
        static bool lo = 0;
        if (!lo) {
            lo = 1;
            lg("glebia: blisko %.2f daleko %.0f", F(cm, 0x8E4, float), zf);
        }
    }
    T_<>(0x719E60, rnd(), &z3);
    for (int i = 0; i<M; i++) {
        float q = (sx[i]+sx[i+1])*.5f;
        UZ = zf/(zf-zn)*(1-zn/std::max(zn, sz[i+1]-45));
        tile(texK ? texK : texR, q-w, sy[i], 2*w, sy[i+1]-sy[i], .002f, (float)i/M+.002f, .998f, (i+1.f)/M-.002f, c);
    }
    UZ = u0;
    T_<>(0x719E60, rnd(), &z0);
}

struct Wie{float x, y, z, u, v; unsigned c;};
static void*texRu = 0, *texPi = 0, *texGw = 0, *texSy = 0;
static void poly(void*t, const Wie*in, int n) {
    Wie a[12], b[12];
    memcpy(a, in, n*sizeof(Wie));
    float X1 = VW-PW(), Y1 = VH-1.f;
    for (int s = 0; s<4; s++) {
        int m = 0;
        for (int i = 0; i<n; i++) {
            const Wie&p = a[i], &q = a[(i+1)%n];
            auto d = [&](const Wie&w) {return s == 0 ? w.x : s == 1 ? X1-w.x : s == 2 ? w.y : Y1-w.y;};
            float e = d(p), f = d(q);
            if (e >= 0) b[m++] = p;
            if ((e >= 0) != (f >= 0)) {
                float k = e/(e-f);
                b[m] = p;
                b[m].x += (q.x-p.x)*k;
                b[m].y += (q.y-p.y)*k;
                b[m].z += (q.z-p.z)*k;
                b[m].u += (q.u-p.u)*k;
                b[m].v += (q.v-p.v)*k;
                m++;
            }
        }
        n = m;
        if (n<3) return;
        memcpy(a, b, n*sizeof(Wie));
    }
    void*r = rnd();
    ((void(TC*)(void*, void*, void*, int))(*(void***)r)[0x24/4])(r, t, a, n);
}

static bool texOk(void*t) {
    if (!t) return 0;
    if ((F(t, 0x4C, BYTE)&3) == 3) T_<>(0x5B5500, t);
    else T_<>(0x5B5CB0, G(void*, 0x8CE9D0), t, -1.f);
    return (F(t, 0x4C, BYTE)&3) == 3;
}

// zolnierze i budynki zaslaniaja krag
struct Rzut {
    void*cm;
    float zn, zf;
    Rzut() {
        cm = F(ogame(), 0xC, void*);
        zn = F(cm, 0x8E4, float);
        zf = F(cm, 0x8E0, float);
        if (zn<.01f || zn>200) zn = 1;
    }
    bool operator()(V p, Wie&o) {
        float dx = OX()+p.x-cp.x,
            dy = 6+W.wys({std::max(0.f, std::min(W.S-1.f, p.x)), std::max(0.f, std::min(W.S-1.f, p.z))})-cp.y,
            dz = p.z-cp.z, Z = dx*ca.x+dy*ca.y+dz*ca.z;
        if (Z<80) return 0;
        o.x = VW*.5f+(dx*cr.x+dy*cr.y+dz*cr.z)*F(cm, 0x8E8, float)/Z;
        o.y = VH*.5f-(dx*cu.x+dy*cu.y+dz*cu.z)*F(cm, 0x8EC, float)/Z;
        o.z = zf/(zf-zn)*(1-zn/std::max(zn, Z-45));
        return 1;
    }
};

// kolory przygaszone do barwy starej kosci
struct Gleb{Gleb() {int z = 3; T_<>(0x719E60, rnd(), &z);}~Gleb() {int z = 0; T_<>(0x719E60, rnd(), &z);}};
// pieczec na ziemi: tarcza z wycinkow ulozona na terenie, obrocona o kat o
static unsigned kosc(unsigned c) {
    auto m = [&](int s, int k) {int v = c>>s&255; return (unsigned)(v+(k-v)*22/100)<<s;};
    return (c&0xFF000000)|m(16, 0xE8)|m(8, 0xD0)|m(0, 0xA0);
}

// zasieg: pas z runami Gothica lezacy na ziemi, powoli sie obraca
static void pieczec(V p, float R, void*t, unsigned c, float o) {
    if (R<40 || !texOk(t)) return;
    Rzut Q;
    Gleb g;
    const int N = 36, M = 7;
    static Wie v[M+1][N+1];
    static bool k[M+1][N+1];
    float co = cosf(o), si = sinf(o);
    c = kosc(c);
    for (int j = 0; j <= M; j++)
        for (int i = 0; i <= N; i++) {
            float q = j/(float)M, a = q*cosf(i*6.28319f/N), b = q*sinf(i*6.28319f/N);
            Wie&w = v[j][i];
            k[j][i] = Q({p.x+a*R, p.z+b*R}, w);
            w.u = .5f+.499f*(a*co-b*si);
            w.v = .5f+.499f*(a*si+b*co);
            w.c = c;
        }
    for (int j = 0; j<M; j++)
        for (int i = 0; i<N; i++) {
            if (!k[j][i] || !k[j][i+1] || !k[j+1][i] || !k[j+1][i+1]) continue;
            Wie q[4] = {v[j+1][i], v[j+1][i+1], v[j][i+1], v[j][i]};
            poly(t, q, j ? 4 : 3);
        }
}

static void linRing(V p, float r, unsigned c);  // male kregi: ciagla linia
static void ring(V p, float r, unsigned c, int = 20) {
    if (r<150 || !texOk(texRu)) {
        linRing(p, r, c);
        return;
    }
    Rzut Q;
    Gleb g;
    c = kosc(c);
    float w = std::max(52.f, std::min(170.f, r*.085f))*std::max(1.f, zoom/3400), L = w*8;
    int n = std::max(1, int(6.28319f*r/L+.5f)), s = std::max(4, std::min(16, int(96/n)));
    int M = n*s;
    float o = GetTickCount()%3600000*.001f*std::min(.05f, 60/r);
    Wie a, b, a1, b1;
    bool ok = 0;
    for (int i = 0; i <= M; i++) {
        float t = o+i*6.28319f/M, x = cosf(t), z = sinf(t);
        bool k = Q({p.x+x*(r+w*.5f), p.z+z*(r+w*.5f)}, a1) && Q({p.x+x*(r-w*.5f), p.z+z*(r-w*.5f)}, b1);
        if (k && ok) {
            float u0 = (float)((i-1)%s)/s, u1 = u0+1.f/s;
            Wie q[4] = {a, b, b1, a1};
            for (auto&e : q) e.c = c;
            q[0].u = q[1].u = 1-u0;
            q[2].u = q[3].u = 1-u1;
            q[0].v = q[3].v = .01f;
            q[1].v = q[2].v = .99f;
            poly(texRu, q, 4);
        }
        a = a1;
        b = b1;
        ok = k;
    }
}

// ziemia frakcji na terenie: zawsze w tej samej kolejnosci, wiec nakladajace sie laty nie zamieniaja sie miejscami
static void linRing(V p, float r, unsigned c) {
    float a, b, la = 0, lb_ = 0;
    bool ok = 0;
    float pr = r*VH/std::max(1000.f, zoom*2.f);
    int N = std::max(24, std::min(160, int(pr*.35f)));
    for (int i = 0; i <= N; i++) {
        float t = i*6.28319f/N;
        bool k = proj(OX()+p.x+cosf(t)*r, 4, p.z+sinf(t)*r, a, b) && a>-300 && a<VW+300 && b>-300 && b<VH+300;
        if (k && ok) {
            float d = std::max(fabsf(a-la), fabsf(b-lb_));
            int m = std::min(200, int(d/(1.6f*K))+1);
            for (int j = 0; j<m; j++) {
                float x = la+(a-la)*j/m, y = lb_+(b-lb_)*j/m;
                if (x>0 && x<VW-PW() && y>0 && y<VH) rect(x-K, y-K, 2*K, 2*K, c);
            }
        }
        la = a;
        lb_ = b;
        ok = k;
    }
}

static void*texG[9] = {};  // kolko w kolorze gracza pod kazda widoczna jednostka
static void ziemia() {
    Rzut Q;
    Gleb g;
    for (int et = 0; et<2; et++)
        for (auto&z : ZI) {
            if (z.hq != (et == 0)) continue;
            void*t = texG[z.hq ? z.f : 4+z.f];
            Wie sr;
            if (!Q(z.p, sr) || !odkryte(z.p)) continue;
            float px = z.r*1.45f*F(Q.cm, 0x8E8, float)/std::max(100.f, zoom*F(Q.cm, 0x8E8, float)/(VW*.5f));
            if (sr.x+px<0 || sr.x-px>VW-PW() || sr.y+px<0 || sr.y-px>VH || !texOk(t)) continue;
            int K0 = std::max(5, std::min(14, int(z.r/195)));
            static Wie v[15][15];
            static bool k[15][15];
            for (int j = 0; j <= K0; j++)
                for (int i = 0; i <= K0; i++) {
                    float a = i/(float)K0, b = j/(float)K0;
                    Wie&w = v[j][i];
                    V p{z.p.x+(a*2-1)*z.r, z.p.z+(b*2-1)*z.r};
                    float dx = OX()+p.x-cp.x, dy = 7+W.wys(p)-cp.y, dz = p.z-cp.z, Z = dx*ca.x+dy*ca.y+dz*ca.z;
                    k[j][i] = Z>80;
                    if (Z <= 80) continue;
                    w.x = VW*.5f+(dx*cr.x+dy*cr.y+dz*cr.z)*F(Q.cm, 0x8E8, float)/Z;
                    w.y = VH*.5f-(dx*cu.x+dy*cu.y+dz*cu.z)*F(Q.cm, 0x8EC, float)/Z;
                    w.z = Q.zf/(Q.zf-Q.zn)*(1-Q.zn/std::max(Q.zn, Z-14));
                    if (z.o&1) std::swap(a, b);
                    if (z.o&2) a = 1-a;
                    w.u = .002f+.996f*a;
                    w.v = .002f+.996f*b;
                    w.c = 0xFFECECEC;
                }
            for (int j = 0; j<K0; j++)
                for (int i = 0; i<K0; i++) {
                    if (!k[j][i] || !k[j][i+1] || !k[j+1][i] || !k[j+1][i+1]) continue;
                    float a = std::min(fabsf(i*2.f/K0-1), fabsf((i+1)*2.f/K0-1)),
                        b = std::min(fabsf(j*2.f/K0-1), fabsf((j+1)*2.f/K0-1));
                    if (a*a+b*b>1) continue;
                    Wie q[4] = {v[j+1][i], v[j+1][i+1], v[j][i+1], v[j][i]};
                    poly(t, q, 4);
                }
        }
}

static int uiZad();
static float kolR(const Unit&u) {
    return u.ogn == 2 ? 290.f : u.type == SNI ? 430.f : u.type == KATA || u.type == TROLL ? 205.f : duzy(u.type) ? 125.f : u.type >= HERO0
        ? 115.f : u.od || u.dom ? 72.f : 95.f;
}

static void kolka() {
    static int ost = 0;
    int n = 0, M = ost>450 ? 2 : 3;
    for (size_t i = 0; i<W.U.size(); i++) {
        Unit&u = W.U[i];
        if (!u.on || u.own >= NEU || !widU(u)) continue;
        V p = i<4100 && uv[i].npc ? uv[i].p : u.p;
        float a, b;
        if (!proj(OX()+p.x, 0, p.z, a, b) || a<-60 || b<-60 || a>VW-PW()+60 || b>VH+60) continue;
        n++;
        krag(p, kolR(u), 0xE0000000|(PC[u.own]&0xFFFFFF), duzy(u.type) ? 5 : M);
    }
    ost = n;
}

static int klikD = 0;  // 1: kliknieto przycisk, 2: powrot albo zamkniecie; dzwiek gra raz na klatke
static void klikDzw() {
    if (klikD && TST) lg("klik %d", klikD);
    if (klikD) sndUi(klikD == 2 ? "MENU_ESC" : "MENU_SELECT", .9f);
    klikD = 0;
}
static bool click(float x, float y, float w, float h) {
    bool k = mx >= x && mx<x+w && my >= y && my<y+h && lb && !plb;
    if (k) klikD = std::max(klikD, 1);
    return k;
}
static bool powrot(const char*t) {
    static const char*const P[] = {"Wróć", "Wstecz", "Anuluj", "Gotowe", "Zamknij", "Powrót", "Rozłącz", "Wyjdź"};
    for (auto*p : P)
        if (!strncmp(t, p, strlen(p))) return 1;
    return 0;
}
static bool over(float x, float y, float w, float h) {return mx >= x && mx<x+w && my >= y && my<y+h;}
static bool rclick(float x, float y, float w, float h) {return over(x, y, w, h) && rb && !prb;}
static void*tSlot, *tSlotH, *tSlotE, *tBack, *tBtn, *tBar, *tBarH, *tBarM, *tBarN, *tLogo, *tTyt[5];
static const int IKFL = 101;  // ikony flag w RTS_ICO2 (za ikonami mocy)
static int IM_(int m) {return m<GOT ? 164+m : 176+m-GOT;}  // mapy gracza maja wlasna plansze
static const int IMAP = 164, IKOP = 163;  // miniatury map za 36 obrazkami budynkow, ostatni to kopiec rudy
// ramka z tekstury gry rozciagana w 9 czesciach: b - ramka zrodla (0..0.5), d - ramka na ekranie
static int bic(int f, int b, int var = 0) {
    if (b == FLA) return IKFL+f;
    if (b == SUP) return IKOP;
    if (b == XAR) return 206;
    if (b == KUZ) return 241+(f&3);
    if (b == MUR || b == BRA) return 252+(f&3);
    if (b == BAS) b = WIE;
    static const int L[7] = {0, 1, 4, 5, 6, 7, 8};
    int k = b == DOM ? 1+var%3 : L[b];
    if (f == 3) {
        if (b == KOS) k = 0;
        else if (k>4) k--;
    }
    return 128+f*9+k;
}

// ikony mocy: runy i zwoje z gry; ikony ulepszen: trzeci atlas
static int mocIk(int k) {return k == PW_SUPER ? IKOP : k == PW_GWARD ? 205 : k >= PW_OSTRZ ? 112+k-PW_OSTRZ : 89+k;}
static int uic(int f, int t);
static int ulIk(int k) {return k == UP_WYTRW ? uic(3, GUARD) : k<UP_BRON ? 201+k : k<UP_PANC ? 245 : k<UP_HARACZ ? 246 : 247+k-UP_HARACZ;}
static const char*ulWym(int k) {
    return UPS[k].typ<0 ? UPS[k].po >= 0 && W.has(me, KUZ) ? "Najpierw poprzedni stopień" : "Wymaga kuźni" : k == UP_AMUN ? "Wymaga koszar"
        : k == UP_MAGN ? "Wymaga Gomeza w służbie" : "Wymaga Bezimiennego w służbie";
}

static int uic(int f, int t) {
    return t == SZKIEL ? 87 : t == ZOMBI ? 88 : t == WAZ ? 106 : t == KRWIO ? 107 : dziki(t) ? 80+t-WILK : t == DEMON
        ? 27 : t == KATA ? 192+std::min(f, 2) : t == TROLL ? 195 : t == ELITA ? 196 : t == GOBL ? 208 : t == ORKN
        ? 209 : t == PELZ ? 210 : t == PELW ? 211 : t == BRZY ? 212 : t == YBER ? 197 : t == SNI ? 198 : t == SATUR
        ? 207 : t == LEE ? 200 : t >= HERO0 ? 52+t-HERO0 : t == WORK ? 62 : 19+f*8+t;
}

// Interfejs frakcji: ramka, wnetrze, pola i przyciski z materialow Gothica (ui_frakcje.py). Orkowie, menu i edytor: oryginal.
static int uiZad() {return W.zadT == 1 ? uic(0, WORK) : W.zadT == 2 ? uic(3, TROLL) : W.zadT == 3 ? uic(0, PELW) : uic(0, CIEN);}

static void*tZnk[3];  // okragle znaki obozow
static void*uiT[4][6];  // R ramka, P wnetrze, S pole, H wskazane, E wybrane, B przycisk
static int uiF = 3;
static void uiFrakcja(int f) {
    uiF = f >= 0 && f<3 && uiT[f][0] ? f : 3;
    void**t = uiT[uiF];
    tBack = t[0];
    tSlot = t[2];
    tSlotH = t[3];
    tSlotE = t[4];
    tBtn = t[5];
}

// material powtarzany co z pikseli
static void powtorz(void*t, float x, float y, float w, float h, float z, unsigned c) {
    for (float b = 0; b<h; b += z)
        for (float a = 0; a<w; a += z) {
            float p = std::min(z, w-a), q = std::min(z, h-b);
            tile(t, x+a, y+b, p, q, 0, 0, p/z, q/z, c);
        }
}

static void ramkaU(float x, float y, float w, float h, float d, unsigned c) {
    const float R = .21f, L = d*(1-2*R)/R;
    float e = d*.72f;
    powtorz(uiT[uiF][1], x+e, y+e, w-2*e, h-2*e, 200*K, c);
    for (float a = 0; a<w-2*d; a += L) {
        float p = std::min(L, w-2*d-a), u = R+(1-2*R)*p/L;
        tile(tBack, x+d+a, y, p, d, R, 0, u, R, c);
        tile(tBack, x+d+a, y+h-d, p, d, R, 1-R, u, 1, c);
    }
    for (float a = 0; a<h-2*d; a += L) {
        float p = std::min(L, h-2*d-a), u = R+(1-2*R)*p/L;
        tile(tBack, x, y+d+a, d, p, 0, R, R, u, c);
        tile(tBack, x+w-d, y+d+a, d, p, 1-R, R, 1, u, c);
    }
    tile(tBack, x, y, d, d, 0, 0, R, R, c);
    tile(tBack, x+w-d, y, d, d, 1-R, 0, 1, R, c);
    tile(tBack, x, y+h-d, d, d, 0, 1-R, R, 1, c);
    tile(tBack, x+w-d, y+h-d, d, d, 1-R, 1-R, 1, 1, c);
}

static void nine(void*t, float x, float y, float w, float h, float b, float d, unsigned c = 0xFFFFFFFF,
    float by = -1) {
    if (t == tBack && uiF<3) return ramkaU(x, y, w, h, d, c);
    if (by<0) by = b;
    float X[4] = {x, x+d, x+w-d, x+w}, Y[4] = {y, y+d, y+h-d, y+h}, U[4] = {0, b, 1-b, 1}, V[4] = {0, by, 1-by, 1};
    for (int j = 0; j<3; j++)
        for (int i = 0; i<3; i++)
            if (t == tBack && i == 1 && j == 1) {
                float a = (X[2]-X[1])/std::max(1.f, Y[2]-Y[1]);
                tile(t, X[1], Y[1], X[2]-X[1], Y[2]-Y[1], .12f, .12f, .12f+.5f*std::min(1.f, a),
                    .12f+.5f*std::min(1.f, 1/a), c);
            } else if (t == tBack)
                tile(t, X[i], Y[j], X[i+1]-X[i], Y[j+1]-Y[j], i == 1 ? .15f : U[i], j == 1 ? .15f : V[j],
                    i == 1 ? .6f : U[i+1], j == 1 ? .6f : V[j+1], c);
            else tile(t, X[i], Y[j], X[i+1]-X[i], Y[j+1]-Y[j], U[i], V[j], U[i+1], V[j+1], c);
}

static void board(float x, float y, float w, float h) {
    rect(x+4*K, y+4*K, w-8*K, h-8*K, 0xFF0C0A09);
    nine(tBack, x, y, w, h, .105f, 26*K);
}

static void*tGlow, *tStart, *tMask, *tPos;  // pozycja menu jak w Gothicu: sam napis, a pod wskazanym poswiata
// ozdobny naglowek: napis miedzy cienkimi kreskami
static bool button(float x, float y, float w, float h, const char*t, bool on = 0) {
    bool o = over(x, y, w, h);
    float e = h*.62f;
    // tlo tylko w otworze ramki: okucia po bokach sa zwezane, wiec prostokat do krawedzi wystawalby za nie
    float tx = x+e*.88f, tw_ = w-e*1.76f, ty = y+h*.06f, th = h*.88f;
    rect(tx, ty, tw_, th, 0xD00C0907);
    if (on || o)
        for (int i = 0; i<6; i++) {
            static const unsigned C1[6] = {0x5C1C10, 0x6E2414, 0x742816, 0x662010, 0x50180C, 0x3C1008},
                C2[6] = {0x2E2418, 0x382C1C, 0x3C301E, 0x34281A, 0x2A2014, 0x201810};
            rect(tx, ty+i*th/6, tw_, th/6+(i<5 ? .5f : 0), 0xF0000000|(on ? C1 : C2)[i]);
        }
    unsigned r = on ? 0xFFFFE0B0 : o ? 0xFFFFFFFF : 0xFFC4C0B8;
    tile(tBtn, x, y, e, h, 0, 0, .155f, 1, r);
    tile(tBtn, x+e, y, w-2*e, h, .155f, 0, .845f, 1, r);
    tile(tBtn, x+w-e, y, e, h, .845f, 0, 1, 1, r);
    float z = (t[1] ? 22 : 26)*K, m = w-e*1.75f;
    while (t[1] && tw(t, z)>m && z>11*K) z *= .96f;
    text(x+w/2, y+h/2-z*.56f, t, z, on ? 0xFFFFECB0 : o ? 0xFFFFF6D8 : 0xFFD0BC94, 1);
    bool k = click(x, y, w, h);
    if (k && powrot(t)) klikD = 2;
    return k;
}

static bool pozycja(float cx, float y, const char*t, float z, int id = 0) {
    static int ost = 0;
    float w = std::max(tw(t, z)+120*K, 300*K), h = z*1.5f;
    bool o = over(cx-w/2, y, w, h);
    if (o) {
        tile(tGlow, cx-w*.8f, y-h*.12f, w*1.6f, h*1.2f, 0, 0, 1, 1, 0xFFFFFFFF);
        if (ost != id) {
            ost = id;
            sndUi("MENU_BROWSE", 1);
        }
    } else if (ost == id) ost = 0;
    text(cx, y+(h-z*1.12f)/2, t, z, o ? 0xFFFFF4D0 : 0xFFC8AC7C, 1);
    bool k = click(cx-w/2, y, w, h);
    if (k && powrot(t)) klikD = 2;
    return k;
}

static void naglowek(float cx, float y, float w, const char*t, float z, unsigned c = 0xFFE8C890) {
    float q = tw(t, z)/2+14*K, L = w/2-q, Y = y+z*.58f;
    for (int i = 0; i<12 && L>0; i++) {
        unsigned a = (unsigned)(190*(1-i/12.f))<<24;
        float d = L/12;
        rect(cx-q-(i+1)*d, Y, d+.5f, 1.6f*K, a|0xA08858);
        rect(cx+q+i*d, Y, d+.5f, 1.6f*K, a|0xA08858);
    }
    text(cx, y, t, z, c, 1);
}

static void maska(float cx, float y, float w, unsigned c = 0xFFFFFFFF) {
    tile(tMask, cx-w/2, y, w, w*.5f, 0, 0, 1, 1, c);
}  // pasek jak w Gothicu: ozdobna rama w trzech czesciach i wypelnienie; pod rama cienka kreska koloru gracza
static void pasek(float x, float y, float w, float h, float f, void*t, unsigned kol = 0, bool zazn = 0) {
    f = std::max(0.f, std::min(1.f, f));
    float e = std::min(h*1.15f, w*.2f);
    if (zazn) rect(x-1.5f*K, y-1.5f*K, w+3*K, h+3*K, 0xFFFFD070);
    if (kol) {
        rect(x+e*.6f-K, y+h-K, w-e*1.2f+2*K, 4.5f*K, 0xE0080604);
        rect(x+e*.6f, y+h, w-e*1.2f, 2.5f*K, kol);
    }
    rect(x+K, y+K*.5f, w-2*K, h-K, 0xFF0A0808);
    tile(tBar, x, y, e, h, 0, 0, .075f, 1, 0xFFFFFFFF);
    tile(tBar, x+e, y, w-2*e, h, .075f, 0, .925f, 1, 0xFFFFFFFF);
    tile(tBar, x+w-e, y, e, h, .925f, 0, 1, 1, 0xFFFFFFFF);
    float X = x+e*.72f, L = w-e*1.44f;
    rect(X, y+h*.17f, L, h*.66f, 0xD0060505);
    if (f>0) tile(t, X, y+h*.17f, L*f, h*.66f, .03f, .26f, .03f+.94f*f, .84f, 0xFFFFFFFF);
}

static float PW() {return 252*KH;}
static std::string tip1, tip2;
static void minimap(float x, float y, float s) {
    nine(tBack, x-9*K, y-9*K, s+18*K, s+18*K, .105f, 20*K);
    static const unsigned MC5[5] = {0xFF2C4A22, 0xFF33402A, 0xFF4A4A2A, 0xFF44502E, 0xFF3A4428};
    rect(x, y, s, s, 0xFF14120F);
    float k = s/(2.f*W.S);
    auto MP = [&](V p) {return V2{x+s/2+(p.x-p.z)*k, y+s-(p.x+p.z)*k};};
    auto P = [&](V p, float r, unsigned c) {V2 q = MP(p); rect(q.x-r/2, q.y-r/2, r, r, c);};
    {
        int n = std::max(20, int(s/2.5f));
        float h = s/n;
        unsigned bc = MC5[MW[W.map]], CC[11] = {0xFF0B0A08, 0xFF000000|((bc>>1)&0x7F7F7F), bc, 0xFF263E48, 0xFF4C7C90,
            0xFF14283C, 0xFF28507A, 0xFF38363A, 0xFF706C6E, 0xFF3C3020, 0xFF8C6C40};
        for (int i = 0; i<n; i++) {
            float yy = (i+.5f)*h, w = s*(1-fabsf(yy*2/s-1)), x0 = (s-w)/2;
            int st = -1;
            float xs = x0;
            for (float X = x0; ; X += h) {
                bool kon = X >= x0+w;
                float m = (X+h/2-s/2)/k, v = (s-yy)/k;
                V mp{(v+m)/2, (v-m)/2};
                int f = kon ? -2 : cfgSpec || powM ? 2 : W.fogAt(mp);
                if (f>0) {
                    int t = W.terP(mp);
                    if (t == 1 || t == 4) f += t == 1 ? 2 : 8;
                    else if (t == 2 || t == 3) f += t == 2 ? 4 : 6;
                }
                if (f != st) {
                    if (st >= 0) rect(x+xs, y+i*h, std::min(X, x0+w)-xs, h+.5f, CC[st]);
                    st = f;
                    xs = X;
                }
                if (kon) break;
            }
        }
    }
    for (auto&r : W.R)
        for (size_t i = 0; i<r.size(); i += 2)
            if (odkryte(r[i])) P(r[i], 2.5f*K, 0xFF7A6844);
    for (auto&t : W.T)
        if (t.wood>0 && odkryte(t.p)) P(t.p, 2.5f*K, 0xFF1A2C14);
    for (auto&o : W.O)
        if (odkryte(o.p)) P(o.p, 7*K, 0xFF50B0FF);
    for (size_t i = 0; i<W.B.size(); i++)
        if (W.B[i].on && widB(i)) {
            if (flaga(W.B[i].type)) {
                if (W.B[i].type == XAR) P(W.B[i].p, 15*K, 0xFF1A0C24), P(W.B[i].p, 11*K, 0xFFB070FF);
                int o = size_t(i)<NBV && bv[i].wl >= 0 ? bv[i].wl : NEU;
                V2 q = MP(W.B[i].p);
                if (W.B[i].type == FLA && W.B[i].var) {  // osada: mniejszy znaczek w ksztalcie chaty
                    rect(q.x-5*K, q.y-4*K, 10*K, 8*K, 0xFF100C08);
                    rect(q.x-3*K, q.y-7*K, 6*K, 4*K, 0xFF100C08);
                    rect(q.x-4*K, q.y-3*K, 8*K, 6*K, PC[o]);
                    rect(q.x-2*K, q.y-6*K, 4*K, 3*K, PC[o]);
                    continue;
                }
                rect(q.x-1.5f*K, q.y-13*K, 3*K, 14*K, 0xFF100C08);
                rect(q.x, q.y-14*K, 11*K, 8*K, 0xFF100C08);
                rect(q.x+1*K, q.y-13*K, 9*K, 6*K, PC[o]);
            } else if (W.B[i].type == GNI) P(W.B[i].p, 9*K, 0xFF14100C), P(W.B[i].p, 6*K, 0xFFC08A50);
            else P(W.B[i].p, W.B[i].type == HQ ? 11*K : murow(W.B[i].type) ? 3.5f*K : 7*K, PC[W.B[i].own]);
        }
    for (auto&u : W.U)
        if (u.on && widU(u)) P(u.p, 3*K, PC[u.own]);
    if (W.zadT && !cfgSpec) {  // zadanie widac na mapie takze przez mgle
        V2 q = MP(W.zadP);
        float r = (12+2*sinf(GetTickCount()*.005f))*K;
        frame(q.x-r-2*K, q.y-r-2*K, 2*r+4*K, 2*r+4*K, 0xFFFFC040, 2*K);
        icon(uiZad(), q.x-r, q.y-r, 2*r);
    }
    for (auto&z : znV) {
        V2 q = MP(z.p);
        float r = (8+14*(z.t-floorf(z.t)))*K;
        unsigned c = z.typ == net::W_ATAK ? 0xFFFF5038 : 0xFF60B8FF;
        rect(q.x-4*K, q.y-4*K, 8*K, 8*K, c);
        frame(q.x-r, q.y-r, 2*r, 2*r, c, 2*K);
    }
    V a = plaski(0, 0), b = plaski(int(VW-PW()), 0), c = plaski(int(VW-PW()), VH), d = plaski(0, VH);
    auto cl = [&](V p) {V2 q = MP(p); return V2{std::max(x, std::min(x+s, q.x)), std::max(y, std::min(y+s, q.y))};};
    V2 q[4] = {cl(a), cl(b), cl(c), cl(d)};
    for (int i = 0; i<4; i++) line(q[i].x, q[i].y, q[(i+1)%4].x, q[(i+1)%4].y, 0xC0FFFFFF);
    float mu = (mx-x-s/2)/k, mv = (y+s-my)/k;
    V p{(mv+mu)/2, (mv-mu)/2};
    if (over(x, y, s, s) && mode == 1 && p.x >= 0 && p.z >= 0 && p.x <= W.S && p.z <= W.S) {
        bool alt = keyD[VK_MENU] && S.mecz;
        if (alt) {
            if (lb && !plb) sygnal(p, net::W_ATAK);
            if (rb && !prb) sygnal(p, net::W_OBRONA);
        } else if (lb && !drag) {
            SCX = p.x;
            SCZ = p.z;
        }
        if (rb && !prb && !alt) {
            std::vector<int>v;
            for (int r : sel)
                if (W.gu(r) && W.gu(r)->own == me) v.push_back(r);
            net::Roz q;
            q.typ = net::R_ROZKAZ;
            q.a = AMOVE;
            q.p = p;
            q.u = v;
            zlec(q);
        }
    }
}

static int tipO = -1, tipW = 0;
