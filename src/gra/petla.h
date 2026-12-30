// ==========================================================================
// Pętla gry, sieć i sceny próbne
// Krok gry w każdej klatce, łączność i sceny do testów.
// ==========================================================================
// siec: lacznosc w kazdej klatce, start meczu, a po zerwaniu polaczenia gra trwa dalej z komputerem
static int siecBlad(int t) {
    if (t == net::R_STAW) say("Tu nie można budować", 0xFFFF8070);
    else if (t == net::R_MOC) say("Nie ma tu odpowiedniego celu", 0xFFFF8070);
    return 0;
}

static void samDalej() {
    PRZ = S.prz;
    PRZ.siec = 0;
    zapS = 0;
    for (int i = 0; i<W.np; i++)
        if (i != me && W.pl[i].human) {
            net::Roz r;
            r.typ = net::R_ODSZEDL;
            PRZ.zapisz(i, r);
            net::wykonaj(W, i, r);
        }
}

static void siecKrok(float dt) {
    S.blad = siecBlad;
    S.mapaTekst = [](net::u32 h) {
        int m = net::mapaZ(h);
        return m>=GOT ? WLJ[m] : std::string();
    };
    S.zapisuj = zapiszMecz;
    probyOkien();
    S.znajdz = szukajZapisu;
    if (TST) {
        static int o = -1;
        int q = S.rola*1000+S.laczy*100+(int)S.kl.size()*10+S.powod;
        if (q != o) lg("siec: stan %d", o = q);
    }
    wiadomosci(dt);
    if (TST && cfgWalka == 66 && mode == 0 && S.rola == net::NIC) {  // proba: kampania we dwoch, zakladajacy
        static bool raz = 0;
        if (!raz) {
            raz = 1;
            kampWczyt();
            KA = Kamp();
            nowaWyprawa(0);
            for (int i = 0; i<NKM; i++)
                if (dostepne(i)) kaZ = i;
            menuT = 9;
            if (S.zaloz()) S.kampM = 1;
        }
    }
    if (S.rola == net::NIC && menuT == 5 && mode == 0) menuT = 4;
    if (TST && cfgWalka == 62 && getenv("WROCT")) {  // proba: zerwanie i powrot
        static int e = 0;
        static float t = 0;
        t += dt;
        if (!e && S.mecz && W.time>12) e = 1, t = 0, S.g.zle = 1;
        if (e == 1 && t>8 && S.rola == net::NIC) e = 2, powrotDoMeczu();
    }
    if (pwProba && S.rola == net::NIC) {  // nie udalo sie
        pwProba = 0;
        if (mode == 1) say(powodT(S.powod), 0xFFFF8070);
        if (S.powod == net::P_POWROT) pwZapisz(0);
    }
    if (S.rola == net::NIC) return;
    bool gral = S.mecz;
    if (TST && cfgWalka == 61 && !S.mecz && mode == 0 && S.ludzi()>1) {
        static float t = 0;
        if ((t += dt)>6) {
            if (!S.zZap) mpWyslij();
            if (!S.zZap || S.zapisGotowy()) S.start(12345);
        }
    }
    if (TST && cfgWalka == 66 && !S.mecz && mode == 0 && S.ludzi()>1) {
        static float t = 0;
        if ((t += dt)>8) t = 0, KA.cel = KA.cel<0 ? kaZ : KA.cel, kampMecz(KA.cel);
    }
    if (TST && (cfgWalka == 62 || cfgWalka == 66) && S.mecz && S.kampM && mode == 3) {
        static float t = 0;
        if ((t += dt)>6) t = 0, wrocKampania();
    }
    if (TST && (cfgWalka == 61 || cfgWalka == 62 || cfgWalka == 66) && S.mecz && mode == 1) {
        static float t = 0, l = 0;
        static int e = 0;
        t -= dt;
        l -= dt;
        if (l <= 0) {
            l = 5;
            lg("siec: tura %d czas %.1f czeka %d kolejka %zu powod %d rozkazy %d jednostki %d", S.tura, W.time,
                (int)S.czeka, S.kol.size(), S.powod, e, W.count(me, INF, 0));
        }
        if (t <= 0 && !getenv("WYGR")) {
            t = 1.1f;
            e++;
            if (e == 4) S.powiedz(net::W_CZAT, S.slot ? "Cześć, zaraz przyślę wojsko" : "Hej, budujemy koszary?");
            if (e == 6) S.powiedz(net::W_SOJ, "To widzi tylko sojusznik");
            if (e == 8) sygnal({W.pl[me].start.x*.75f+W.S*.125f, W.pl[me].start.z*.75f+W.S*.125f}, S.slot ? net::W_ATAK : net::W_OBRONA);
            if (e == 14 && !S.slot) zlecA(net::R_ZAPIS);
            static const int BU[6] = {KOP, DOM, LES, KOS, DOM, MAG};
            int g = W.gotowa(me);
            if (g >= 0) {
                int b = W.B[g].bJob;
                for (int k = 0; k<400; k++) {
                    int x = int(W.pl[me].start.x/CELL)-16+rand()%32, z = int(W.pl[me].start.z/CELL)-16+rand()%32;
                    if (W.canPlace(me, b, x, z)) {
                        zlecA(net::R_STAW, x, z, b);
                        break;
                    }
                }
            } else if (e%3 == 0) zlecA(net::R_BUDUJ, BU[e/3%6], -1);
            else if (e%3 == 1) zlecA(net::R_SZKOL, INF, -1);
            else {
                sel.clear();
                for (size_t i = 0; i<W.U.size(); i++)
                    if (W.U[i].on && W.U[i].own == me && !W.U[i].dom && W.U[i].type != WORK)
                        sel.push_back(W.uref((int)i));
                command({W.S*.5f+rand()%3000-1500, W.S*.5f+rand()%3000-1500}, 0, 1);
            }
        }
    }
    S.krok(W, dt*cfgSpeed, TV[S.lb.tempo]);
    if (S.dogania && !S.nowyStart) {
        if (S.nadrabiaj(W, 25)) lg("powrot: nadrobione, krok %u czas %.1f", S.prz.krok, W.time), pwProba = 0;
        return;
    }
    if (S.nowyStart) {
        S.nowyStart = 0;
        bool wr = S.wraca;
        startGame(1);
        if (wr) {
            if (S.mecz && pwStan) widokO(pwF.widok);
            return;
        }
        if (S.mecz && S.rola == net::GOSC) pwP = S.moja, pwStan = 0, pwZapisz(1);
        if (S.mecz && S.zZap) widokO(S.zp.widok);
        say("Mecz się zaczyna");
        say("Enter: czat, Alt + klik: sygnał dla sojuszników", 0xFF90D0FF);
        return;
    }
    for (int i : S.odeszli) {
        char b[120];
        sprintf(b, TL("%s: gracz wyszedł, dalej gra komputer"), stronaN(i).c_str());
        say(b, PC[i]);
    }
    S.odeszli.clear();
    for (int i : S.wrocili) {
        char b[120];
        sprintf(b, TL("%s: gracz wrócił do meczu"), stronaN(i).c_str());
        say(b, PC[i]);
        lg("powrot: gracz %d czas %.1f", i, W.time);
    }
    S.wrocili.clear();
    if (S.mecz && W.over && pwJest>0) pwZapisz(0);
    if (gral && (S.powod == net::P_ROZJAZD || S.rola == net::NIC)) {
        int p = S.powod;
        lg("siec: koniec, powod %d, czas %.1f tura %d", p, W.time, S.tura);
        S.koniec();
        if (mode == 1 || mode == 2) {
            if (p == net::P_ROZJAZD) pwZapisz(0);
            else if (pwJest>0) {
                net::Plik f;
                pwStan = !net::plikO(net::plikZ(S.prz, &W, widokZ()), f);
                if (pwStan) pwF = f;
            }
            samDalej();
            say(powodT(p), 0xFFFF8070);
            say("Grasz dalej z komputerem", 0xFFFFE070);
        }
    }
    if (S.mecz && mode == 3) W.E.clear();
}

// szczegolowosc postaci: Gothic umie rysowac je z mniejszej liczby punktow; robimy to dopiero w tloku i z daleka.
// Tylko cialo i zbroja - drzewce, bron i budynki przy uproszczeniu znikaly
static float lodCialo = 1;
static bool lodTeraz = 0;
static int __attribute__((fastcall)) hkCialo(void*m, void*ctx, void*arg) {
    lodTeraz = lodCialo<.99f;
    int r = ((int(__attribute__((fastcall))*)(void*, void*, void*))0x5A6870)(m, ctx, arg);
    lodTeraz = 0;
    return r;
}
static float __attribute__((fastcall)) hkLod(void*m, void*ctx) {
    return lodTeraz ? lodCialo : ((float(__attribute__((fastcall))*)(void*, void*))0x5A66C0)(m, ctx);
}
static void lodKrok(float dt) {
    int n = 0;
    float r = zoom*1.5f;
    for (auto&u : W.U) n += u.on && fabsf(u.p.x-SCX)<r && fabsf(u.p.z-SCZ)<r && widU(u);
    float c = 1-std::max(0.f, std::min(1.f, (n-120)/330.f))*(zoom<1700 ? .3f : .6f);
    static const char*wym = TST ? getenv("LODM") : 0;
    if (wym) c = (float)atof(wym);
    lodCialo += (c-lodCialo)*std::min(1.f, dt*2);
}

// pomiar etapow klatki (tylko w probach)
enum{CZ_ZAS, CZ_ZDARZ, CZ_MGLA, CZ_SCENA, CZ_FX, CZ_SILNIK, CZ_N};
static double czE[CZ_N];
static int czK = 0;
static double teraz() {
    static LARGE_INTEGER f;
    LARGE_INTEGER n;
    if (!f.QuadPart) QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&n);
    return n.QuadPart*1000./f.QuadPart;
}

// probnik (tylko w probach, PROBNIK=1): co milisekunde zapisuje, gdzie jest glowny watek i kto go wywolal
static HANDLE prW;
static std::map<unsigned, int>prS, prI;
static DWORD WINAPI probnik(void*) {
    Sleep(14000);
    static unsigned st[3000];
    int n = 0;
    for (DWORD t = GetTickCount(); GetTickCount()-t<9000; n++) {
        Sleep(1);
        if (SuspendThread(prW) == (DWORD)-1) break;
        CONTEXT c{};
        c.ContextFlags = CONTEXT_CONTROL;
        GetThreadContext(prW, &c);
        SIZE_T ile = 0;
        ReadProcessMemory(GetCurrentProcess(), (void*)c.Esp, st, sizeof st, &ile);
        ResumeThread(prW);
        prS[c.Eip>>4<<4]++;
        std::map<unsigned, bool>by;
        for (unsigned k = 0; k<ile/4; k++) {
            unsigned a = st[k];
            if (a<0x401000 || a>0x7D0000) continue;
            u8*q = (u8*)a;
            if (q[-5] != 0xE8) continue;
            unsigned f = a+*(int*)(q-4);
            if (f>0x401000 && f<0x7D0000) by[f] = 1;
        }
        for (auto&x : by) prI[x.first]++;
    }
    std::vector<std::pair<int, unsigned>>v;
    for (auto&x : prI) v.push_back({x.second, x.first});
    std::sort(v.rbegin(), v.rend());
    for (size_t k = 0; k<v.size() && k<60; k++) lg("PR funkcja %06X %d/%d", v[k].second, v[k].first, n);
    v.clear();
    for (auto&x : prS) v.push_back({x.second, x.first});
    std::sort(v.rbegin(), v.rend());
    for (size_t k = 0; k<v.size() && k<40; k++) lg("PR miejsce %08X %d", v[k].second, v[k].first);
    return 0;
}

static void frameStep() {
    if (TST && !prW && getenv("PROBNIK")) {
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &prW, 0, 0, DUPLICATE_SAME_ACCESS);
        CloseHandle(CreateThread(0, 0, probnik, 0, 0, 0));
    }
    static LARGE_INTEGER f, l;
    LARGE_INTEGER n;
    QueryPerformanceCounter(&n);
    if (!f.QuadPart) {
        QueryPerformanceFrequency(&f);
        l = n;
        timeBeginPeriod(1);
    }
    while (double(n.QuadPart-l.QuadPart)/f.QuadPart<1/144.) {
        Sleep(1);
        QueryPerformanceCounter(&n);
    }
    float dt = float(double(n.QuadPart-l.QuadPart)/f.QuadPart);
    l = n;
    fps = fps*.95+.05/std::max(.0001f, dt);
    dt = std::min(dt, .1f);
    if (!inited) setup();
    trybKrok(dt);
    if (TST && cfgWalka == 34 && mode == 1) {
        static float t = 0;
        static int e = 0;
        t += dt;
        gKraw = 0;
        if (e<4 && t>4+e*4) tab = e++%4;
        if (e >= 1 && sel.empty())
            for (size_t i = 0; i<W.B.size(); i++)
                if (W.B[i].on && !W.B[i].own && W.B[i].type == (W.pl[0].fac == 3 ? HQ : KOS)) {
                    sel = {W.bref((int)i)};
                    break;
                }
    }
    if (TST && cfgWalka == 35 && mode == 1) {
        static float t = 0;
        static int e = 0;
        t += dt;
        gKraw = 0;
        static V c{SCX, SCZ};
        SCX = c.x;
        SCZ = c.z;
        if (!e) {
            e = 1;
            for (size_t i = 0; i<W.U.size(); i++)
                if (W.U[i].on && !W.U[i].own && W.U[i].type != WORK) sel.push_back(W.uref((int)i));
        }
        V a{c.x-1300, c.z+500}, b{c.x+700, c.z-1200};
        float x, y;
        proj(OX()+a.x, 4, a.z, x, y);
        fx0 = x;
        fy0 = y;
        fA = a;
        proj(OX()+b.x, 4, b.z, x, y);
        if (t<9) fDrag = 1, mx = x, my = y;
        else if (e == 1) {
            e = 2;
            fDrag = 0;
            W.formacja(swoi(), MOVE, a, b);
        }
        if (t>9 && t<9.2f) lg("szyk: %zu jednostek", swoi().size());
    }
    if (TST && cfgWalka == 36 && mode == 1 && W.xar >= 0) {
        static float t = 0;
        t += dt;
        gKraw = 0;
        static bool j = 0;
        if (t>7 && !j) {
            j = 1;
            V q = W.B[W.xar].p;
            W.addU(0, HERO0, {q.x+700, q.z-700});
            W.addU(0, HERO0, {q.x-700, q.z+500});
            for (auto&u : W.U)
                if (u.on && u.own == 0) u.hp = u.maxhp = 9999;
        }
        if (t>13 && j == 1) {
            j = 0;
            t = -99;
            for (auto&u : W.U)
                if (u.on && u.own == NEU) u.on = 0;
            W.oddzial(0, INF, {W.B[W.xar].p.x-900, W.B[W.xar].p.z-300});
        }
        if (W.xarT>1 && W.xarT<400) W.xarT = 425;
    }
    if (TST && cfgWalka == 33 && mode) {
        static float t = 0;
        static int e = 0;
        t += dt;
        auto opis = [&](const char*c) {
            RECT r, k;
            GetWindowRect(hwnd(), &r);
            GetClientRect(hwnd(), &k);
            lg("proba okna %s: okno %ld,%ld %ldx%ld srodek %ldx%ld obraz %dx%d ramka %d", c, r.left, r.top,
                r.right-r.left, r.bottom-r.top, k.right, k.bottom, VW, VH,
                (GetWindowLongA(hwnd(), GWL_STYLE)&WS_CAPTION) == WS_CAPTION);
        };
        if (!e) {
            e = 1;
            mode = 2;
            pauT = 1;
        }
        if (e == 1 && t>3) {
            e = 2;
            opis("start");
            gOkn = 1;
        }
        if (e == 2 && t>6) {
            e = 3;
            opis("w oknie");
            ustawTryb(1280, 720);
        }
        if (e == 3 && t>9) {
            e = 4;
            opis("1280");
            SetWindowPos(hwnd(), 0, 40, 50, 1000, 640, SWP_NOZORDER);
        }
        if (e == 4 && t>12) {
            e = 5;
            opis("rozciagniete");
            gOkn = 0;
        }
        if (e == 5 && t>15) {
            e = 6;
            opis("pelny");
            gOkn = 1;
        }
        if (e == 6 && t>18) {
            e = 7;
            opis("koniec");
        }
    }
    if (blysk>0) blysk -= std::min(dt, .05f)*2.2f;
    if (TST && cfgWalka == 121 && getenv("TAB1")) tab = 1;
    if (TST && cfgWalka == 121 && mode == 1 && getenv("MOCK")) {
        static float t = 0;
        static bool e = 0;
        if ((t += dt)>3 && !e) e = 1, lg("moc %d: %d", atoi(getenv("MOCK")), W.moc(0, atoi(getenv("MOCK")), {SCX, SCZ-1500})), SCZ -= 1500;
    }
    if (TST && cfgWalka == 32 && mode == 1) {
        static float t = 0;
        static int e = 0;
        t += dt;
        V c = W.pl[1].start;
        if (!e) {
            e = 1;
            Player&p = W.pl[0];
            p.ore = p.wood = 5000;
            p.bJob = SUP;
            p.bReady = 1;
            int h = int(p.start.x/CELL), k = int(p.start.z/CELL);
            bool ok = 0;
            for (int r = 7; r<22 && !ok; r++)
                for (int a = -r; a <= r && !ok; a += 2) ok = W.place(0, h+a, k-r) || W.place(0, h-r, k+a);
            p.bJob = -1;
            for (auto&b : W.B)
                if (b.on && b.type == SUP) SCX = b.p.x, SCZ = b.p.z, sel = {W.bref(int(&b-&W.B[0]))};
            zoom = 2400;
            tab = 2;
            lg("kopiec %d, moc gotowa %d", ok, W.mocOk(0, PW_SUPER));
            for (int q : {DOM, KOS, KOP, DOM, WIE}) {
                Player&z = W.pl[1];
                z.bJob = q;
                z.bReady = 1;
                bool o2 = 0;
                int hh = int(c.x/CELL), kk = int(c.z/CELL);
                for (int r = 6; r<18 && !o2; r++)
                    for (int a = -r; a <= r && !o2; a += 2) o2 = W.place(1, hh+a, kk-r) || W.place(1, hh-r, kk+a);
                z.bJob = -1;
            }
            W.oddzial(1, GUARD, {c.x-1500, c.z-1500});
            V sr{SCX, SCZ};
            W.addU(0, HERO0+5, {sr.x-900, sr.z-1000});
            W.oddzial(0, GUARD, {sr.x-300, sr.z-1500});
        }
        if (e == 1 && t>2) {
            static int f = 0;
            int h = 0;
            if (!f)
                for (size_t i = 0; i<W.U.size(); i++)
                    if (W.U[i].on && W.U[i].own == 0 && W.U[i].type >= HERO0) h = W.uref((int)i);
            if (h) sel = {h}, f = 1, SCX -= 500, SCZ -= 600;
            if (f == 1 && t>4.2f) f = 2, mocS = PW_SUPER;
            if (f == 2 && t>5.6f) {
                f = 3;
                mocS = -1;
                Player&p = W.pl[0];
                SCX = p.start.x;
                SCZ = p.start.z;
                zoom = 5200;
                sel.clear();
                for (size_t i = 0; i<W.B.size(); i++)
                    if (W.B[i].on && W.B[i].own == 0 && W.B[i].type == HQ) sel = {W.bref((int)i)};
            }
        }
        if (e == 1 && t>7) {
            e = 2;
            W.addU(0, HERO0+5, {c.x-3200, c.z-3200});
            W.addU(0, GUARD, {c.x-1200, c.z-1800});
            mocS = PW_OSTRZ;
            SCX = c.x-700;
            SCZ = c.z-1100;
            zoom = 3300;
            sel.clear();
            W.pl[0].pcd[PW_SUPER] = 0;
        }
        if (e == 2 && t>10) {
            e = 3;
            mocS = -1;
            int b = 0;
            for (auto&x : W.B) b += x.on && x.own == 1;
            bool m = W.moc(0, PW_SUPER, {c.x-900, c.z-1300});
            lg("odpalenie %d, budynki wroga %d, wojsko %d", m, b, W.ilu({c.x-900, c.z-1300}, 1150, 0, 0));
        }
        if (e == 3 && t>18) {
            e = 4;
            int b = 0;
            for (auto&x : W.B) b += x.on && x.own == 1;
            lg("po wybuchu: budynki wroga %d, wojsko %d, moc %.0f", b, W.ilu({c.x-900, c.z-1300}, 1150, 0, 0),
                W.pl[0].pcd[PW_SUPER]);
        }
    }
    if (TST && cfgWalka == 31 && mode == 1) {
        static float t = 0;
        static int e = 0, ost = -1;
        t += dt;
        auto L = [&](const char*o) {
            HWND f = GetForegroundWindow();
            RECT c;
            GetClientRect(hwnd(), &c);
            lg("proba %d %s: film %d stan %d/%d czas %d/%d pauza %d glos %d okno %d,%d gra %dx%d klient %ldx%ld przod %d", e, o, (int)linF, (int)yt::stan, (int)str::stan, (int)(linF ? yt::poz : str::poz), (int)(linF ? yt::dl : str::dl), (int)yt::pauza, (int)yt::glos, (int)yt::rx, (int)yt::ry, VW, VH, c.right, c.bottom, f == hwnd() ? 1 : f == yt::okno ? 2 : 0);
        };
        auto Gr = [&](const char*a) {
            linStart();
            linT = a;
            linGraj();
            linO = 0;
        };
        const char*YA = "https://youtu.be/WjVSZSD2ius", *WA = "http://127.0.0.1:8791/ton.wav";
        static int po = 0;
        auto N = [&](const char*o) {
            L(o);
            e++;
            t = 0;
        };
        if (e == 0 && t>2) {
            Gr(YA);
            N("start filmu");
        } else if (e == 1 && (linF && yt::stan == 2 && t>4 || t>25)) {
            N("gra");
            yt::przewin(135);
        } else if (e == 2 && t>3) {
            N("po przewinieciu");
            yt::pauza = 1;
        } else if (e == 3 && t>1.5f) {
            po = yt::poz;
            N("pauza");
        } else if (e == 4 && t>2) {
            L(po == yt::poz ? "czas stoi" : "CZAS IDZIE");
            yt::pauza = 0;
            N("wznowienie");
        } else if (e == 5 && t>1) {
            if (TR.empty()) tryby();
            for (size_t i = 0; i<TR.size(); i++)
                if (TR[i].first == 1280 && TR[i].second == 720) {
                    resX = VW;
                    resY = VH;
                    resZ = (int)i;
                    resT = 15;
                }
            N("zmiana na 1280x720");
        } else if (e == 6 && t>4) {
            N("w 1280x720");
            resT = .0001f;
        } else if (e == 7 && t>3) {
            N("powrot rozdzielczosci");
            linStop();
        } else if (e == 8 && t>1) {
            N("film zamkniety");
            Gr(YA);
        } else if (e == 9 && (yt::stan == 2 && t>2 || t>25)) {
            N("drugi raz");
            Gr(WA);
        } else if (e == 10 && t>4) {
            N("plik wav");
            str::skok = 20;
        } else if (e == 11 && t>2) {
            N("wav przewiniety");
            Gr(YA);
        } else if (e == 12 && (linF && yt::stan == 2 && t>2 || t>25)) {
            N("film po wav, wyjscie z gry");
            F(G(void*, 0x85E9E4), 0x14, int) = 1;
        }
    }
    if (TST && cfgWalka == 21 && resZ<0) {
        static float t = 0;
        static int e = 0;
        t += dt;
        auto U = [&](int w, int h) {
            if (TR.empty()) tryby();
            for (size_t i = 0; i<TR.size(); i++)
                if (TR[i].first == w && TR[i].second == h) {
                    resX = VW;
                    resY = VH;
                    resZ = (int)i;
                    resT = 15;
                }
        };
        if (e == 0 && t>5) {
            e = 1;
            lg("test: 1280x720 bez potwierdzenia");
            U(1280, 720);
        }
        if (e == 1 && t>26) {
            e = 2;
            lg("test: po odliczaniu %dx%d", VW, VH);
            U(1600, 900);
        }
        if (e == 2 && t>30) {
            e = 3;
            resT = 0;
            zapiszTryb();
            lg("test: zapisane %dx%d", VW, VH);
        }
    }
    if (static bool raz = 1; TST && mode == 1 && raz && getenv("GESTO")) {  // proba przejsc: gesta baza i wojsko idace przez nia
        raz = 0;
        for (size_t i = 0; i<W.B.size(); i++) {
            if (!W.B[i].on || W.B[i].own != me || W.B[i].type != HQ) continue;
            const V c = W.B[i].p;
            static const int BU[] = {DOM, KOP, KOS, MAG, LES, KUZ, DOM, DOM};
            srand(5);
            for (int k = 0; k<6000; k++) {
                int t = BU[rand()%8], x = int(c.x/CELL)-22+rand()%40, z = int(c.z/CELL)-22+rand()%40;
                if (!W.canPlace(me, t, x, z)) continue;
                W.wytnij(x, z, BD[t].size);
                int n = W.addB(me, t, x, z);
                W.B[n].hp = W.B[n].maxhp;
                W.B[n].age = 99;
            }
            V a = W.freeNear({c.x-3400, c.z-1500}, c), e = W.freeNear({c.x+3400, c.z-1500}, c);
            for (int k = 0; k<24; k++) W.order(W.addU(me, k%6 ? INF : GOLEM, W.freeNear({a.x+k%6*100.f, a.z+k/6*100.f}, a)), MOVE, e);
            SCX = c.x;
            SCZ = c.z-1500;
            break;
        }
    }
    if (TST && mode == 1 && getenv("DUCH"))  // proba podgladu budowy na drzewach
        for (auto&b : W.B)
            if (b.on && b.own == me && b.type == HQ) b.bJob = plB = DOM, b.bReady = placing = 1;
    music(dt);
    {
        static std::vector<int>os;
        os = sel;
        bool dr = drag;
        input(dt);
        if (sel != os) {
            caleOddzialy();
            if (sel.size() == 1)
                if (auto*b = W.gb(sel[0]))
                    if (b->own == me)
                        tab = b->type == KOS || b->type == KUZ ? 1 : b->type == MAG ? 2 : b->type == SUP ? 3 : b->type == HQ
                            ? (W.pl[me].fac == 3 ? 1 : 3) : 0;
        }
        if (mode == 1 && !sel.empty() && (sel != os || (dr && !drag))) powiedzSel(0);
    }
    if (TST && cfgWalka == 19 && mode == 1) {
        static V c{SCX, SCZ};
        SCX = c.x;
        SCZ = c.z;
        zoom = 2300;
        gKraw = 0;
        for (auto&u : W.U)
            if (u.on && u.own == 0 && u.type == INF && u.hp>u.maxhp*6/10) u.hp = u.maxhp*35/100;
    }
    if (TST && cfgWalka == 26 && mode == 1 && !W.wolna) {
        for (int i = 0; i<4000 && W.time<900 && !W.over; i++) {
            W.tick(.05f);
            W.E.clear();
            statProbka(0);
        }
        if (W.time >= 900 || W.over) {
            W.winner = me;
            W.over = 1;
            lg("symulacja: czas %.0f probek %zu", W.time, ST.size());
        }
    }
    if (TST && cfgWalka == 25 && mode == 1 && W.wolna && W.time>15) {
        for (size_t i = 0; i<W.B.size(); i++)
            if (W.B[i].on && W.B[i].type == HQ && W.B[i].own == me) W.hurt(W.bref((int)i), 999999, 1, 0);
    }
    if (TST && cfgWalka == 25 && mode == 1 && W.time>3 && !W.wolna && !W.over) {
        static bool r = 0;
        if (!r) {
            r = 1;
            for (size_t i = 0; i<W.B.size(); i++)
                if (W.B[i].on && W.B[i].type == HQ && W.B[i].own != me && W.B[i].own != NEU)
                    W.hurt(W.bref((int)i), 999999, me, 0);
        }
    }
    if (TST && cfgWalka == 25) {
        static int k = -1, m = -1;
        if (int(W.time)/3 != k || mode != m) {
            k = int(W.time)/3;
            m = mode;
            lg("koniec: czas %.0f tryb %d over %d wolna %d", W.time, mode, W.over, W.wolna);
        }
    }
    if (TST && cfgWalka == 23 && mode == 1) {
        static float t = 0;
        t += dt;
        static int e = 0;
        int f = -1;
        for (size_t i = 0; i<W.B.size(); i++)
            if (W.B[i].on && W.B[i].type == FLA && dist(W.B[i].p, {SCX, SCZ})<900) f = (int)i;
        if (!e && f >= 0 && t>14) sel = {W.bref(f)};
        if (!e && f >= 0 && t>20) {
            e = 1;
            W.B[f].ul = W.ulT(W.B[f])-9;
            lg("flaga wlasciciel %d", W.B[f].own);
            sel = {W.bref(f)};
        }
        if (e == 1 && t>39) {
            e = 2;
            for (size_t i = 0; i<W.B.size(); i++)
                if (W.B[i].on && W.B[i].type == HQ && dist(W.B[i].p, {SCX, SCZ})<900) {
                    lg("twierdza %zu poziom %d h %.0f", i, W.B[i].lvl, bv[i].h);
                    W.hurt(W.bref((int)i), 99999, 1, 0);
                    break;
                }
            lg("zyje %d kwatery %d", W.pl[0].alive, W.count(0, HQ, 1));
        }
    }
    if (TST && cfgWalka == 22 && mode == 1) {
        static const char*AN[] = {"S_CBOW", "S_CBOWSHOOT", "T_CBOWRELOAD", "S_2HRUN", "S_2HRUNL", "S_RUN", "S_RUNL",
            "S_FISTRUNL"};
        static void*nn[8] = {};
        static V c = W.freeNear({W.S*.33f, W.S*.33f}, W.pl[0].start);
        static float t = 0;
        SCX = c.x;
        SCZ = c.z;
        zoom = 1300;
        t -= dt;
        for (int i = 0; i<8; i++) {
            V q{c.x+(i%4-1.5f)*230+(i/4)*120, c.z-(i%4-1.5f)*230+(i/4)*330-150};
            if (!nn[i]) {
                int w;
                nn[i] = mkNpc(3, ARCH, OX()+q.x, q.z, -2.356f, &w);
                lg("kusznik %d tryb %d", i, w);
            }
            setPos(nn[i], OX()+q.x, 140, q.z, -2.356f+(i/4 ? .9f : 0), 1.4f);
            if (t <= 0) ani(nn[i], AN[i]);
            if (t <= 0) lg("%s %d", AN[i], isAni(nn[i], AN[i]));
        }
        if (t <= 0) t = 1.5f;
    }
    if (TST && cfgWalka == 20 && mode == 1) {
        static const char*EN[] = {"MFX_HEAL_START", "MFX_HEAL_INVEST", "MFX_HEAL_INIT", "MFX_BERZERK_TARGET",
            "MFX_CONTROL_TARGET", "MFX_SLEEP_TARGET"};
        static void*ev[6] = {};
        static float te = 0;
        static V c = W.freeNear({W.S*.33f, W.S*.33f}, W.pl[0].start);
        static bool j = 0;
        if (!j) {
            j = 1;
            for (int i = 0; i<6; i++) W.addU(0, INF, {c.x-750+i*300.f, c.z});
        }
        gKraw = 0;
        SCX = c.x;
        SCZ = c.z;
        zoom = 2200;
        te -= dt;
        if (te <= 0) {
            te = 4;
            for (int i = 0; i<6; i++) {
                rmVob(ev[i]);
                ev[i] = pfxVob(EN[i], OX()+c.x-750+i*300.f, 110, c.z);
            }
        }
        for (int i = 0; i<6; i++) setPos(ev[i], OX()+c.x-750+i*300.f, 110, c.z, 0);
    }
    if (TST && cfgWalka == 18 && mode == 1) {
        static float t18 = 0;
        static bool ul = 0;
        t18 += dt;
        gKraw = 0;
        int k = W.zoneOre(W.pl[0].start);
        if (k >= 0) {
            SCX = W.O[k].p.x;
            SCZ = W.O[k].p.z;
        }
        zoom = 1000.f;
        static V kam{};
        static float kt = 0;
        kt -= dt;
        if (kt <= 0)
            for (auto&u : W.U)
                if (u.on && u.own == 0 && u.ord == GORE && u.atk>0) {
                    kam = u.p;
                    kt = 8;
                    break;
                }
        if (kt>-90 && kam.x>0) {
            SCX = kam.x;
            SCZ = kam.z;
        }
        static bool od = 0;
        if (!od && kam.x>0 && W.pl[0].fac == 3) {
            od = 1;
            W.oddzial(0, GUARD, W.freeNear({kam.x+350, kam.z-350}, kam));
        }
        for (size_t i = 0; i<W.B.size(); i++)
            if (W.B[i].on && W.B[i].own == 0 && W.B[i].type == HQ) {
                sel = {W.bref((int)i)};
                if (t18>18 && !ul) ul = 1, lg("ulepszenie: %d", W.ulepsz(0, (int)i));
                if (W.B[i].ul >= 0) W.B[i].ul += dt*3;
                if (W.B[i].lvl && W.pl[0].krol<50) W.pl[0].krol = 57;
            }
    }
    if (TST && cfgWalka == 9 && mode == 1) {
        static float ct = 2, lt = 5;
        static int n = 0;
        static V q;
        if (!n) q = {SCX, SCZ-900};
        ct -= dt;
        lt -= dt;
        if (ct <= 0) {
            ct = 2.6f;
            n++;
            for (size_t i = 0; i<W.U.size(); i++)
                if (W.U[i].on && !W.U[i].own && W.U[i].type != WORK)
                    W.order((int)i, MOVE, {q.x+(n%2 ? 1100.f : -500.f), q.z+(n%3)*200.f});
        }
        if (lt <= 0) {
            lt = 5;
            lg("nogi biegna lub zastygly: %d przypadkow, najdluzej %.1f s", zleN, zleMax);
        }
    }
    if (TST && cfgWalka == 8 && mode == 1) {
        static float ct = 2;
        static V c{0, 0};
        if (!c.x) {
            c = {0, 1e9f};
            for (auto&t : W.T)
                if (dist(t.p, W.pl[0].start)<4500 && t.p.z<c.z) c = t.p;
        }
        SCX = c.x+300;
        SCZ = c.z;
        zoom = 2300;
        static bool dom = 0;
        if (!dom) {
            dom = 1;
            for (int i = 0; i<4; i++) {
                char n[24];
                sprintf(n, "RTS_LES%d.3DS", i);
                vob(n, OX()+c.x-1100+i*1000, 0, c.z-350, 0);
            }
        }
        ct -= dt;
        if (ct <= 0) {
            ct = 6;
            Tree*b = 0;
            for (auto&t : W.T)
                if (t.wood>0 && dist(t.p, c)<1500 && (!b || t.p.z<b->p.z)) b = &t;
            if (b) W.cut(*b, 999, {b->p.x-300, b->p.z+150});
        }
    }
    if (mode != 1) stopP = 0;
    {
        static bool z = 0;
        if (z != stopP) {
            z = stopP;
            T_<>(0x607640, (void*)0x008CF1E8, stopP ? .0001f : 1.f);
        }
    }
    double cz = teraz();
    auto et = [&](int k) {double t = teraz(); czE[k] += t-cz; cz = t;};
    siecKrok(dt);
    if (mode == 1 || (mode == 2 && S.mecz)) {
        // stale kroki, takie same jak w sieci: dzieki nim powtorka policzy dokladnie ten sam mecz
        bool kon = 0;
        if (!stopP && !S.mecz) {
            net::Rowno rowne;
            DWORD t0 = GetTickCount();
            zapS += dt*cfgSpeed*(powt ? TV[PRZ.tempo]*powS : TV[tempoSel]);
            while (zapS >= net::DT && !kon && (powt || !W.over)) {
                zapS -= net::DT;
                if (powt) kon = !krokPowtorki();
                else {
                    net::krokSwiata(W, PRZ);
                    if (PRZ.krok%net::Sesja::AUTOZ == 0) zapiszMecz(1);
                }
                if (GetTickCount()-t0>60) zapS = std::min(zapS, net::DT);  // komputer nie nadaza: gra zwalnia
            }
            if (powt && powS>4 && W.E.size()>200) W.E.resize(200);
        }
        et(CZ_ZAS);
        events();
        sel.erase(std::remove_if(sel.begin(), sel.end(), [](int r) {return !W.gu(r) && !W.gb(r);}), sel.end());
        statProbka(0);
        bool soj = 0;  // sojusznik zyje: mecz ogladamy do konca
        for (int i = 0; i<W.np; i++) soj |= i != me && W.pl[i].alive && W.tm[me] && !W.wr(i, me);
        static bool padl = 0;
        if (W.pl[me].alive || W.time<1) padl = 0;
        else if (soj && !padl && !W.over && !powt) {
            padl = 1;
            say("Tracisz ostatnią bazę, ale sojusznik walczy dalej", 0xFFFF8070);
        }
        if (powt ? kon : W.over || (!W.pl[me].alive && !soj && !cfgSpec)) {
            zapiszPowtorke();
            kampKoniec(W.winner >= 0 && !W.wr(W.winner, me));
            mode = 3;
            statProbka(1);
        }
    }
    if (mode) {
        et(CZ_ZDARZ);
        fogKrok(std::min(dt, .1f));
        et(CZ_MGLA);
        sel.erase(std::remove_if(sel.begin(), sel.end(), [](int r) {auto*u = W.gu(r); return u && !widU(*u);}),
            sel.end());
        lodKrok(dt);
        syncScene(stopP ? 0 : dt);
        et(CZ_SCENA);
        syncFx(stopP ? 0 : dt);
        et(CZ_FX);
    }
    for (size_t i = 0; i<msgs.size();)
        if ((msgs[i].t -= dt) <= 0) msgs.erase(msgs.begin()+i);
        else i++;
    for (size_t i = 0; i<fx.size();)
        if ((fx[i].t -= dt) <= 0) fx.erase(fx.begin()+i);
        else i++;
    atkMsg -= dt;
    static float tl = 0;
    tl -= dt;
    if (tl <= 0) {
        tl = 30;
        if (ogame()) ((void(TC*)(void*, int, int, int))0x63A910)(ogame(), 0, 12, 0);
    }
    static float mxd = 0;
    mxd = std::max(mxd, dt);
    static float ll = 0;
    ll -= dt;
    if (TST && ll <= 0) {
        ll = 10;
        lg("najdluzsza klatka %.0f ms, efekty %zu, pociski %zu", mxd*1000, pfxs.size(), pjs.size());
        mxd = 0;
        czK = std::max(1, czK);
        lg("klatka ms: zasady %.1f zdarzenia %.1f mgla %.1f scena %.1f efekty %.1f silnik %.1f", czE[0]/czK, czE[1]/czK, czE[2]/czK,
            czE[3]/czK, czE[4]/czK, czE[5]/czK);
        memset(czE, 0, sizeof czE);
        czK = 0;
        int u = 0;
        for (auto&x : W.U) u += x.on;
        lg("t=%.0f fps=%.0f jednostki=%d tryb=%d mysz=%d,%d ruda=%d drewno=%d", W.time, fps, u, mode, mx, my,
            W.pl[0].ore, W.pl[0].wood);
        for (int t = 0; t<NT; t++)
            if (mDis[t]>500) lg("krok/droga typ %d = %.2f (%.0f cm)", t, mStr[t]/mDis[t], mDis[t]);
    }
    camera();
}

static void TC hkWorld(void*w, void*cam) {
    if (w && G(void*, 0x8DBBB0)) frameStep();
    double t = teraz();
    T_<>(0x5F3EC0, w, cam);
    czE[CZ_SILNIK] += teraz()-t;
    czK++;
}

static void shotCheck() {
    static float t = 0;
    static DWORD l = 0;
    DWORD n = GetTickCount();
    if (n-l<200) return;
    l = n;
    std::string q = SYS+"GothicRTS.shot";
    if (GetFileAttributesA(q.c_str()) == INVALID_FILE_ATTRIBUTES) return;
    DeleteFileA(q.c_str());
    struct{u8*p; unsigned pitch, w, h, bpp, rm, gm, bm;}d{};
    void*r = rnd();
    ((void(TC*)(void*))(*(unsigned**)r)[3])(r);
    int ok = T_<int>(0x71F080, r, &d);
    lg("zrzut lock=%d %p %ux%u bpp %u maski %x", ok, d.p, d.w, d.h, d.bpp, d.rm);
    if (!d.p) return;
    FILE*f = fopen((SYS+"GothicRTS.bmp").c_str(), "wb");
    BITMAPFILEHEADER bf{0x4D42, 54+d.w*d.h*4, 0, 0, 54};
    BITMAPINFOHEADER bi{40, (LONG)d.w, -(LONG)d.h, 1, 32, 0, 0, 0, 0, 0, 0};
    fwrite(&bf, 14, 1, f);
    fwrite(&bi, 40, 1, f);
    for (unsigned y = 0; y<d.h; y++) fwrite(d.p+y*d.pitch, 4, d.w, f);
    fclose(f);
    T_<int>(0x71F130, r);
}
