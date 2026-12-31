// ==========================================================================
// Niszczenie budynków
// Uszkodzone modele, spadające odłamki, ogień i zawalanie się. Tylko obraz: na zasady meczu nie ma wpływu.
// ==========================================================================
// odlamek: leci, odbija sie od ziemi, lezy przez chwile i zapada sie
struct Gruz{void*v; V p; float y, vx, vy, vz, dir, wd, prz, wp, os, sc, t; bool lezy;};
static std::vector<Gruz>gruz;
// budynek w trakcie zawalania
struct Zawal{void*v[4]; V p; float h, kat, t, T, os, wys, r; int f; float n;};
static std::vector<Zawal>zawal;

static const char*budN(int typ, int var) {
    static const char*N[] = {"HQ", "DOM", "KOP", "KOS", "MAG", "LES", "WIE", "FLA", "SUP", "XAR", "GN", "KUZ", "MR", "BR", "WIE"},
        *OD[3] = {"DOM", "DOMB", "DOMC"};
    return typ == DOM ? OD[var%3] : N[typ];
}
static bool maRuine(int t) {return t != FLA && t != SUP && t != XAR && t != GNI;}
static float budH(int t) {return t == HQ ? 620.f : t == WIE || t == BAS ? 900.f : murow(t) ? 330.f : t == MAG ? 520.f : 380.f;}

static void odlamek(int f, V p, float y, V od, float sila) {
    if (gruz.size() >= 150) return;
    char n[32];
    sprintf(n, "RTS_ODL%d%d.3DS", f&3, rand()%6);
    float a = rand()%628*.01f, dx = p.x-od.x, dz = p.z-od.z, l = std::max(1.f, len(dx, dz)), s = sila*(.5f+rand()%100*.01f);
    Gruz g{0, p, y, dx/l*s+cosf(a)*90, 180.f+rand()%340, dz/l*s+sinf(a)*90, a, rand()%700*.01f-3.5f, 0, rand()%900*.01f-4.5f, a,
        .55f+rand()%70*.01f, 0, 0};
    g.v = vob(n, OX()+p.x, y, p.z, a, g.sc);
    gruz.push_back(g);
}

// ile odlamkow, z jakiego miejsca i z jaka sila
static void odlamki(int f, V p, float r, float h, int ile, float sila) {
    if (!widac(p) || dist(p, {SCX, SCZ})>zoom*1.7f+1500) return;
    for (int k = 0; k<ile; k++) {
        float a = rand()%628*.01f, d = r*sqrtf(rand()%100*.01f);
        odlamek(f, {p.x+cosf(a)*d, p.z+sinf(a)*d}, h*(.35f+rand()%70*.01f), p, sila);
    }
}

static void gruzUsun() {
    for (auto&g : gruz) rmVob(g.v);
    gruz.clear();
    for (auto&z : zawal)
        for (auto&v : z.v) rmVob(v);
    zawal.clear();
}

static void gruzKrok(float dt) {
    if (cfgWalka == 134) {  // proba: caly - 50% - 20% - zawalenie
        static int et = 0;
        const float t = W.time;
        const int e = t<4 ? 0 : t<8 ? 1 : t<13 ? 2 : 3;
        for (size_t i = 0; e && i<W.B.size(); i++) {
            Bld&b = W.B[i];
            if (!b.on || b.own || !maRuine(b.type)) continue;
            if (e<3) b.hp = int(b.maxhp*(e == 1 ? .5f : .2f));
            else if (et != 3 && b.type != HQ) b.hp = 1, W.hurt(W.bref((int)i), 9999, 1, 0);
        }
        static float naj = 0, suma = 0, wol = 0;  // plynnosc kazdego etapu
        static int kl = 0;
        static LARGE_INTEGER q0{}, fq{};
        LARGE_INTEGER q1;
        QueryPerformanceCounter(&q1), QueryPerformanceFrequency(&fq);
        const float kt = q0.QuadPart ? float(q1.QuadPart-q0.QuadPart)*1000/fq.QuadPart : 0;
        q0 = q1, naj = std::max(naj, kt), suma += kt, kl++, wol += kt>33;
        static float co = 0;
        if ((co += kt)>1000) {
            lg("klatki: srednio %.1f ms, najdluzsza %.0f ms, powyzej 33 ms: %.0f; odlamki %zu zawal %zu czasteczki %zu", suma/kl, naj, wol, gruz.size(), zawal.size(), pfxs.size());
            co = naj = suma = wol = 0, kl = 0;
        }
        if (e != et) lg("niszczenie etap %d fps=%.0f odlamki=%zu", e, fps, gruz.size());
        et = e;
    }
    dt = std::min(dt, .05f);
    for (size_t i = 0; i<gruz.size();) {
        Gruz&g = gruz[i];
        g.t += dt;
        if (!g.lezy) {
            g.vy -= 1500*dt;
            g.p.x += g.vx*dt, g.p.z += g.vz*dt, g.y += g.vy*dt;
            g.dir += g.wd*dt, g.prz += g.wp*dt;
            const float dol = 18*g.sc;
            if (g.y<dol) {
                g.y = dol;
                if (g.vy<-420 && gruz.size()<70) pfx("STOMPERDUST", g.p, 15, .9f);
                if (g.vy<-300) snd(rand()&1 ? "CS_IHL_ST_EA" : "CS_IHL_WO_EA", g.p, .35f);
                g.vy *= -.34f, g.vx *= .55f, g.vz *= .55f, g.wd *= .5f, g.wp *= .5f;
                if (g.vy<70) {
                    g.lezy = 1, g.t = 0;
                    g.prz = 3.14159f*floorf(g.prz/3.14159f+.5f)+(rand()%60-30)*.01f;  // kladzie sie plasko
                }
            }
        } else if (g.t>16) g.y -= 30*dt;
        if (g.lezy && g.t>19) {
            rmVob(g.v);
            gruz[i] = gruz.back();
            gruz.pop_back();
            continue;
        }
        if (!g.lezy || g.t>16 || g.t<=dt*2) tilt(g.v, OX()+g.p.x, g.y, g.p.z, g.dir, g.sc, g.prz, g.os);
        i++;
    }
    for (size_t i = 0; i<zawal.size();) {
        Zawal&z = zawal[i];
        z.t += dt;
        float q = z.t/z.T;
        if (q >= 1) {
            for (auto&v : z.v) rmVob(v);
            zawal[i] = zawal.back();
            zawal.pop_back();
            continue;
        }
        const float y = z.h-(z.wys+60)*q*q, tr = (1-q)*6*sinf(z.t*41);  // najpierw drzy, potem coraz szybciej siada
        for (auto&v : z.v)
            if (v) tilt(v, OX()+z.p.x+tr, y, z.p.z-tr, z.kat, 1, .2f*q*q, z.os);
        if ((z.n -= dt) <= 0) {
            z.n = .13f;
            float a = rand()%628*.01f;
            pfx(rand()%3 ? "STOMPERDUST" : "GOLEMDUST", {z.p.x+cosf(a)*z.r, z.p.z+sinf(a)*z.r}, 30, 1.7f);
            if (q<.75f) odlamki(z.f, z.p, z.r*.8f, z.wys*(1-q), 1, 260);
        }
        i++;
    }
}

// budynek przestal istniec: jego model sie zawala, a nie znika
static void zawalSie(const Bld&b, BV&v) {
    if (!v.v || v.typ<0 || !maRuine(v.typ) || !widac(v.p) || zawal.size() >= 14 || dist(v.p, {SCX, SCZ})>zoom*1.7f+1500) return;
    Zawal z{{v.v, v.cz[0], v.cz[1], v.cz[2]}, v.p, v.h, v.kat, 0, v.typ == HQ ? 2.6f : murow(v.typ) ? 1.2f : 1.9f, rand()%628*.01f, budH(v.typ),
        BD[v.typ].size*70.f, v.frk, 0};
    v.v = v.cz[0] = v.cz[1] = v.cz[2] = 0;
    zawal.push_back(z);
    odlamki(z.f, z.p, z.r*.7f, z.wys, v.typ == HQ ? 26 : murow(v.typ) ? 7 : 13, 420);
    snd("M_FALL_HUGE", z.p, .8f);
    snd("OW_WOOD_CRACKLE", z.p, 1);
}

// 0 caly, 1 ponizej 2/3 zdrowia, 2 ponizej 1/3; zapas 4%, zeby naprawa nie migala modelem
static void uszkodz(size_t i, Bld&b, BV&v) {
    if (!v.v || !maRuine(b.type)) return;
    const float q = b.hp/(float)std::max(1, b.maxhp);
    int s = q<.33f ? 2 : q<.66f ? 1 : 0;
    if (s<v.st && q<(v.st == 2 ? .37f : .70f)) s = v.st;
    if (s == v.st) return;
    static DWORD ost = 0;  // jedna podmiana na 25 ms: pierwsze wczytanie modelu chwile trwa
    if (GetTickCount()-ost<25) return;
    ost = GetTickCount();
    const DWORD t0 = GetTickCount();
    const bool gorzej = s>v.st;
    char n[40], u[8] = "";
    if (s) sprintf(u, "U%d", s);
    rmVob(v.v);
    sprintf(n, "RTS_%s%s%d.3DS", u, budN(b.type, b.var), v.frk);
    v.v = vob(n, OX()+b.p.x, v.h, b.p.z, b.kat);
    if (b.type == HQ)
        for (int k = 0; k<3; k++) {
            rmVob(v.cz[k]);
            sprintf(n, "RTS_%sHQ%d%c.3DS", u, v.frk, 66+k);
            v.cz[k] = vob(n, OX()+b.p.x, v.h, b.p.z, 0);
        }
    v.st = s;
    if (TST) lg("uszkodzenie %s stopien %d, %lu ms", n, s, GetTickCount()-t0);
    if (!gorzej || v.wiek<.5f) return;  // widziany pierwszy raz juz uszkodzony
    odlamki(v.frk, b.p, BD[b.type].size*60.f, budH(b.type), b.type == HQ ? 16 : murow(b.type) ? 5 : 9, 330);
    for (int k = 0; k<(b.type == HQ ? 7 : 3); k++) {
        float a = rand()%628*.01f, r = BD[b.type].size*60.f;
        pfx("STOMPERDUST", {b.p.x+cosf(a)*r, b.p.z+sinf(a)*r}, 60+rand()%200, 1.6f);
    }
    if (widac(b.p)) trzes = std::max(trzes, b.type == HQ ? .22f : .08f);
    snd(v.frk == 1 || b.type == MAG || b.type == HQ ? "PILLAR_CRASH" : "OW_WOOD_CRACKLE", b.p, .9f);
}

// ogien i dym: im mniej zdrowia, tym wiecej miejsc sie pali
static void plonie(Bld&b, BV&v, float dt) {
    static const float ax[NOG] = {-.4f, .6f, 0, .75f, -.75f, .15f}, az[NOG] = {-.5f, .1f, .6f, -.7f, .55f, -.1f},
        pr[NOG] = {.66f, .5f, .33f, .27f, .2f, .13f};
    const float R = BD[b.type].size*45.f, q = b.hp/(float)std::max(1, b.maxhp);
    const int ile = murow(b.type) ? 2 : b.type == HQ ? NOG : 5;
    const bool blisko = dist(b.p, {SCX, SCZ})<zoom*1.9f+2500;  // wspolna pula czasteczek: daleko plonie najwyzej jedno miejsce
    for (int k = 0; k<NOG; k++) {
        bool w = k<ile && q<pr[k]*(murow(b.type) ? .7f : 1.f) && maRuine(b.type) && (k<1 || blisko);
        if (w && !v.fire[k])
            v.fire[k] = pfxVob(k == 0 ? "FIRE_SMOKE" : k%2 ? "FIRE_HOT" : "FIRE", OX()+b.p.x+ax[k]*R,
                k == 0 ? 160.f : murow(b.type) ? 30.f : 90.f+k%3*85, b.p.z+az[k]*R);
        else if (!w && v.fire[k]) rmVob(v.fire[k]);
    }
    if (v.fire[1] && blisko && (v.ogT -= dt) <= 0) {
        v.ogT = 2.2f+rand()%150*.01f;
        snd(rand()&1 ? "FIRE_MEDIUM" : "FIRE_LARGE", b.p, .5f);
        if (v.st == 2 && rand()%2) odlamki(v.frk, b.p, R, budH(b.type)*.8f, 1, 60);  // cos jeszcze odpada
    }
}

// Silnik kompiluje model przy pierwszym uzyciu (do pol sekundy) i zapisuje wynik na dysku. Robimy to przed meczem,
// zeby pierwsza rana budynku nie zatrzymala gry; najwyzej 8 sekund naraz, reszta przy nastepnym meczu.
static void przygotujRuiny() {
    const DWORD t0 = GetTickCount();
    static bool byl[4] = {};
    int n = 0;
    auto wez = [&](const char*v) {
        void*p = vob(v, OX(), -9000, 0, 0);
        rmVob(p);
        n++;
    };
    for (int o = 0; o<W.np; o++) {
        const int f = W.pl[o].fac&3;
        if (byl[f]) continue;
        static const char*T[] = {"MR", "BR", "WIE", "DOM", "DOMB", "DOMC", "KOP", "LES", "KUZ", "HQ", "HQ.B", "HQ.C", "HQ.D", "KOS", "MAG"};
        char b[40];
        for (int k = 0; k<6; k++) sprintf(b, "RTS_ODL%d%d.3DS", f, k), wez(b);
        bool cale = 1;
        for (auto*t : T)
            for (int s = 1; s<3; s++) {
                if (f == 3 && (!strcmp(t, "KOS") || !strcmp(t, "MAG"))) continue;
                if (GetTickCount()-t0>8000) {
                    cale = 0;
                    continue;
                }
                if (t[0] == 'H' && t[2]) sprintf(b, "RTS_U%dHQ%d%c.3DS", s, f, t[3]);
                else sprintf(b, "RTS_U%d%s%d.3DS", s, t, f);
                wez(b);
            }
        byl[f] = cale;
    }
    lg("ruiny przygotowane: %d modeli, %lu ms", n, GetTickCount()-t0);
}
