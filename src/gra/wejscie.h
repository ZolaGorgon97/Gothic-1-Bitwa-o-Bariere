// ==========================================================================
// Mysz i klawiatura
// Skróty, zaznaczanie ramką, stawianie budynków i rozkazy.
// ==========================================================================
static WNDPROC oldWP;
static LRESULT CALLBACK wp(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_SETCURSOR && LOWORD(l) == HTCLIENT) {
        SetCursor(0);
        return 1;
    }
    if (gOkn) {
        if (m == WM_CLOSE) {
            lg("okno zamkniete krzyzykiem");
            F(G(void*, 0x85E9E4), 0x14, int) = 1;
            return 0;
        }
        if (m == WM_SETCURSOR || m == WM_NCHITTEST || (m >= WM_NCMOUSEMOVE && m <= WM_NCMBUTTONDBLCLK)
            || m == WM_SYSCOMMAND && (w&0xFFF0) != SC_KEYMENU)
            return DefWindowProcA(h, m, w, l);
    }
    return CallWindowProcA(oldWP, h, m, w, l);
}

static HHOOK mh;
// skroty: dwa szybkie nacisniecia przenosza kamere do zaznaczonych
static LRESULT CALLBACK mouseLL(int c, WPARAM w, LPARAM l) {
    if (c == 0 && w == WM_MOUSEWHEEL && GetForegroundWindow() == hwnd())
        InterlockedExchangeAdd((LONG*)&wheel, (short)HIWORD(((MSLLHOOKSTRUCT*)l)->mouseData));
    return CallNextHookEx(mh, c, w, l);
}

static DWORD WINAPI wheelThread(void*h) {
    mh = SetWindowsHookExA(WH_MOUSE_LL, mouseLL, (HINSTANCE)h, 0);
    MSG m;
    while (GetMessageA(&m, 0, 0, 0)>0) DispatchMessageA(&m);
    return 0;
}

static void kamDoSel() {
    V c{};
    int n = 0;
    for (int r : sel) {
        if (auto*u = W.gu(r)) c.x += u->p.x, c.z += u->p.z, n++;
        else if (auto*b = W.gb(r)) c.x += b->p.x, c.z += b->p.z, n++;
    }
    if (n) SCX = c.x/n, SCZ = c.z/n;
}

static bool dwa(int k) {
    static int o = 0;
    static DWORD t = 0;
    DWORD n = GetTickCount();
    bool r = o == k && n-t<400;
    o = k;
    t = n;
    return r;
}

static void nastBud(int typ) {
    if (W.pl[me].fac == 3) typ = HQ;
    int n = (int)W.B.size(), s = -1;
    if (sel.size() == 1 && W.gb(sel[0])) s = sel[0]&0xFFF;
    for (int k = 1; k <= n; k++) {
        int i = (s+k)%n;
        Bld&b = W.B[i];
        if (b.on && b.own == me && b.type == typ) {
            sel = {W.bref(i)};
            kamDoSel();
            return;
        }
    }
    say(typ == KOS ? "Nie masz jeszcze koszar" : "Nie masz jeszcze wieży magów", 0xFFFF8070);
}

static void nastOddz() {
    static int ost = 0;
    int best = 0, mn = 0, br = 0, mr = 0;
    for (size_t i = 0; i<W.U.size(); i++) {
        Unit&u = W.U[i];
        if (!u.on || u.own != me || !u.od) continue;
        if (u.od>ost && (!best || u.od<best)) best = u.od, br = W.uref((int)i);
        if (!mn || u.od<mn) mn = u.od, mr = W.uref((int)i);
    }
    if (!best) best = mn, br = mr;
    if (!best) return;
    ost = best;
    sel = {br};
    caleOddzialy();
    kamDoSel();
}

static void skroty() {
    for (int i = 0; i<4; i++)
        if (sk(SK_Z1+i)) tab = i;
    if (sk(SK_ZADANIA) && !keyD[VK_MENU]) zadO = !zadO;
    if (cfgSpec || powt) return;
    if (sk(SK_BOH)) {
        sel.clear();
        for (size_t i = 0; i<W.U.size(); i++)
            if (W.U[i].on && W.U[i].own == me && W.U[i].type >= HERO0) sel.push_back(W.uref((int)i));
        if (sel.empty()) say("Nie masz jeszcze bohatera", 0xFFFF8070);
        else if (dwa(KLW[SK_BOH])) kamDoSel();
    }
    if (sk(SK_KOSZ)) nastBud(KOS);
    if (sk(SK_WIEZA)) nastBud(MAG);
    if (sk(SK_ODDZ) && !keyD[VK_MENU]) nastOddz();
    if (sk(SK_ATAK) && atkB) {
        SCX = atkP.x;
        SCZ = atkP.z;
    }
}

static bool gWe = 1;  /* kursor nad obrazem gry; w oknie klik obok i na ramce nie nalezy do gry */
static void input(float dt) {
    if (TST && cfgWalka == 35) return;
    if (TST && getenv("KLIK")) {
        static float t = -3;
        t += dt;
        const char*s = getenv("KLIK");
        int n = (int)(t/.6f);
        plb = lb;
        lb = 0;
        for (int i = 0; s && *s && t>0; i++) {
            float a = 0, b = 0;
            int kl = 0, tr = 0;  // trzecia liczba: klawisz, czwarta: trzymany przez caly krok
            sscanf(s, "%f,%f,%d,%d", &a, &b, &kl, &tr);
            if (i == n) {
                mx = int(a*VW);
                my = int(b*VH);
                lb = t-n*.6f>.3f && !kl;
                memcpy(keyP, keyD, 256);
                memset(keyD, 0, 256);
                if (kl) keyD[kl] = tr || t-n*.6f>.3f;
                if (kl) skLapie();
                if (kl && nikP) {
                    size_t d = nikT.size();
                    nikKlawisze();
                    if (nikT.size() != d) lg("nick: %s", nikT.c_str());
                }
            }
            s = strchr(s, ';');
            if (s) s++;
        }
        return;
    }
    plb = lb;
    prb = rb;
    memcpy(keyP, keyD, 256);
    HWND h = hwnd();
    bool f = GetForegroundWindow() == h;
    for (int i = 1; i<256; i++) keyD[i] = f && (GetAsyncKeyState(i)&0x8000);
    lb = keyD[GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON];
    rb = keyD[GetSystemMetrics(SM_SWAPBUTTON) ? VK_LBUTTON : VK_RBUTTON];
    if (f) {
        POINT p;
        GetCursorPos(&p);
        ScreenToClient(h, &p);
        RECT c;
        GetClientRect(h, &c);
        if (c.right && c.bottom) {
            mx = std::max(0, std::min(VW-1, int(p.x*VW/c.right)));
            my = std::max(0, std::min(VH-1, int(p.y*VH/c.bottom)));
        }
        gWe = !gOkn || PtInRect(&c, p);
        if (!gWe) {
            lb = lb && plb;
            rb = rb && prb;
        }
    }
    if (mode != 1 || S.mecz || powt) conO = 0;
    else if (conO) {
        konsolaKlawisze();
        wheel = 0;
        drag = 0;
        return;
    } else if (hit(VK_OEM_3) && !S.mecz && !powt) {
        conO = 1;
        conT = "";
        placing = amoveMode = 0;
        return;
    }
    if (skLapie()) {
        memcpy(keyP, keyD, 256);
        wheel = 0;
        return;
    }
    if (nikKlawisze()) {
        memcpy(keyP, keyD, 256);
        wheel = 0;
        return;
    }
    if (czatKlawisze()) {
        memcpy(keyP, keyD, 256);
        wheel = 0;
        drag = 0;
        return;
    }
    if (sk(SK_MUZ) && !(mode == 0 && ePis) && !linO) {
        if (linC) linStop(), musOn = 1;
        else musOn = !musOn;
        if (mode) say(musOn ? "Muzyka włączona" : "Muzyka wyłączona");
    }
    if (!lb) opcjeZapisz();
    if (mode == 0 || resT>0) {
        wheel = 0;
        return;
    }
    if (hit(VK_ESCAPE)) {
        if (placing || amoveMode || mocS >= 0 || zdS >= 0) placing = amoveMode = 0, mocS = zdS = -1;
        else if (mode == 1 && zadO) zadO = 0;
        else if (mode == 1) mode = 2;
        else if (mode == 2 && (linO || plO)) ;
        else if (mode == 2 && wybL) wybL = 0;
        else if (mode == 2 && pauT && skrO) skrO = 0;
        else if (mode == 2 && pauT) pauT = 0, suwA = -1;
        else if (mode == 2) mode = 1;
    }
    if (mode != 1) {
        wheel = 0;
        drag = fDrag = 0;
        return;
    }
    if (sk(SK_PAUZA) && !S.mecz) stopP = !stopP;
    if (hit(VK_PRIOR) || hit(VK_ADD)) wheel += 120;
    if (hit(VK_NEXT) || hit(VK_SUBTRACT)) wheel -= 120;
    zoom = std::max(1300.f, std::min(4400.f, zoom*powf(.88f, wheel/120.f)));
    wheel = 0;
    float s = dt*zoom*(.3f+gPrz*.016f);
    bool e = f && !drag && !fDrag && gKraw && gWe;
    int mr = gOkn ? std::max(4, VH/75) : 2;
    float jx = 0, jz = 0;
    if (keyD[VK_LEFT] || keyD[KLW[SK_LEWO]] || (e && mx <= mr)) jx -= s;
    if (keyD[VK_RIGHT] || keyD[KLW[SK_PRAWO]] || (e && mx >= VW-mr)) jx += s;
    if (keyD[VK_UP] || keyD[KLW[SK_GORA]] || (e && my <= mr)) jz += s*1.3f;
    if (keyD[VK_DOWN] || keyD[KLW[SK_DOL]] || (e && my >= VH-mr)) jz -= s*1.3f;
    SCX += (jx+jz)*.7071f;
    SCZ += (jz-jx)*.7071f;
    SCX = std::max(300.f, std::min(W.S-300.f, SCX));
    SCZ = std::max(300.f, std::min(W.S-300.f, SCZ));
    bool ctl = keyD[VK_CONTROL];
    for (int i = 1; i<10; i++)
        if (hit('0'+i)) {
            if (ctl) grp[i] = sel;
            else {
                sel.clear();
                for (int r : grp[i])
                    if (W.gu(r) || W.gb(r)) sel.push_back(r);
                if (dwa('0'+i)) kamDoSel();
            }
        }
    if (sk(SK_ULEPSZ) && !cfgSpec) {
        int i = -1;
        if (sel.size() == 1)
            if (auto*b = W.gb(sel[0]))
                if (b->own == me && W.mozeUl(*b) && b->lvl<W.ulMax(*b)) i = sel[0]&0xFFF;
        if (i<0) i = W.chata(me);
        if (i<0) say("Nie masz chaty do ulepszenia", 0xFFFF8070);
        else zlecA(net::R_ULEPSZ, i);
    }
    static const int RK[6] = {SK_WALKA, SK_STOJ, SK_PATROL, SK_KOLEJKA, SK_POZYCJA, SK_SWOBODA};
    for (int i = 0; i<6; i++)
        if (sk(RK[i])) wydaj(i);
    if (sel.empty()) kolM = 0;
    if (sk(SK_TWIER) || hit(VK_SPACE))
        for (auto&b : W.B)
            if (b.on && b.own == me && b.type == HQ) {
                SCX = b.p.x;
                SCZ = b.p.z;
            }
    if (sk(SK_WOJSKO)) {
        sel.clear();
        for (size_t i = 0; i<W.U.size(); i++)
            if (W.U[i].on && W.U[i].own == me && !W.U[i].dom && W.U[i].type != WORK) sel.push_back(W.uref((int)i));
        if (dwa(KLW[SK_WOJSKO])) kamDoSel();
    }
    skroty();
    if (!cfgSpec)
        for (int i = 0; i<mocIle(); i++)
            if (i<6 && sk(SK_M1+i)) wybierzMoc(mocN(i));
    if (sk(SK_ZD1)) zdolSel(0, ground(mx, my));
    if (sk(SK_ZD2)) zdolSel(1, ground(mx, my));
    if (sk(SK_ZD3)) zdolSel(2, ground(mx, my));
    if (placing || amoveMode) mocS = -1;
    if (placing || amoveMode || mocS >= 0 || sel.empty()) zdS = -1;
    bool ip = mx >= VW-PW() || (!powt && nadMoc()) || nadOdt() || nadZad() || nadPowt() || nadSam() || nadOsa() || nadPw();
    if (fDrag && !f) fDrag = 0;
    if (ip && !drag && !fDrag) return;
    if (placing) return;
    if (keyD[VK_MENU] && S.mecz) {
        if (lb && !plb) sygnal(ground(mx, my), net::W_ATAK);
        if (rb && !prb) sygnal(ground(mx, my), net::W_OBRONA);
        drag = fDrag = 0;
        return;
    }
    if (zdS >= 0) {
        drag = 0;
        if (rb && !prb) zdS = -1;
        else if (lb && !plb) zdolSel(zdS, ground(mx, my)), zdS = -1;
        return;
    }
    if (mocS >= 0) {
        drag = 0;
        if (rb && !prb) {
            mocS = -1;
            return;
        }
        if (lb && !plb) {
            V g = ground(mx, my);
            if (!(widac(g) || (mocS == PW_SUPER && odkryte(g)))) say("Nie widzisz tego miejsca", 0xFFFF8070);
            else if ((!S.mecz || W.mocOk(me, mocS)) && zlecA(net::R_MOC, mocS, 0, 0, g)) mocS = -1;
            else say("Nie ma tu odpowiedniego celu", 0xFFFF8070);
        }
        return;
    }
    // prawy przycisk: krotko to rozkaz, przytrzymany i przeciagniety rozciaga szyk (z Ctrl: ida, walczac po drodze)
    if (lb && !plb) {
        if (amoveMode) {
            int t = pick(mx, my);
            if (!t) t = treeAt(mx, my);
            V p;
            int o = me;
            float R;
            W.tinfo(t, p, o, R);
            command(ground(mx, my), o == me ? 0 : t, 1, amoveMode == 2);
            if (!keyD[VK_SHIFT] && !kolM) amoveMode = 0;
            return;
        }
        drag = 1;
        dx0 = mx;
        dy0 = my;
    }
    if (!lb && drag) {
        drag = 0;
        bool sh = keyD[VK_SHIFT];
        if (!sh) sel.clear();
        if (abs(mx-dx0)+abs(my-dy0)<8) {
            int r = pick(mx, my, 1, 0);
            static DWORD last;
            static int lr;
            if (r) {
                DWORD n = GetTickCount();
                if (W.gu(r) && W.gu(r)->own == me && lr>0 && W.gu(lr) && W.gu(lr)->type == W.gu(r)->type
                    && n-last<350) {
                    float a, b;
                    int ty = W.gu(r)->type;
                    sel.clear();
                    for (size_t i = 0; i<W.U.size(); i++)
                        if (W.U[i].on && W.U[i].own == me && !W.U[i].dom && W.U[i].type == ty
                            && proj(OX()+W.U[i].p.x, 90, W.U[i].p.z, a, b) && a>0 && b>0 && a<VW-PW() && b<VH)
                            sel.push_back(W.uref((int)i));
                } else sel.push_back(r);
                last = n;
                lr = r;
            }
        } else {
            float a, b, x0 = std::min(mx, dx0), x1 = std::max(mx, dx0), y0 = std::min(my, dy0),
                y1 = std::max(my, dy0);
            for (size_t i = 0; i<W.U.size(); i++)
                if (W.U[i].on && W.U[i].own == me && !W.U[i].dom && W.U[i].type != WORK && proj(OX()+W.U[i].p.x, 90,
                    W.U[i].p.z, a, b) && a >= x0 && a <= x1 && b >= y0 && b <= y1) {
                    int r = W.uref((int)i);
                    if (std::find(sel.begin(), sel.end(), r) == sel.end()) sel.push_back(r);
                }
        }
    }
    if (rb && !prb) {
        if (amoveMode) {
            amoveMode = 0;
            return;
        }
        fDrag = 1;
        fx0 = mx;
        fy0 = my;
        fA = ground(mx, my);
    }
    if (!rb && fDrag && !(TST && cfgWalka == 35)) {
        fDrag = 0;
        auto v = swoi();
        V b = ground(mx, my);
        if (abs(mx-fx0)+abs(my-fy0) >= 16*KB && !v.empty() && dist(fA, b) >= 150) {
            bool a = keyD[VK_CONTROL];
            {
                net::Roz q;
                q.typ = net::R_SZYK;
                q.a = a ? AMOVE : MOVE;
                q.p = fA;
                q.q = b;
                for (int i : v) q.u.push_back(W.uref(i));
                zlec(q);
            }
            powiedzSel(a ? 2 : 1);
        } else command(ground(fx0, fy0), pick(fx0, fy0), 0);
    }
}
