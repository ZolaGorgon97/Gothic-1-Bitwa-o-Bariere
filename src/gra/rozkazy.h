// ==========================================================================
// Pola budowy, zaznaczanie i rozkazy
// Kafelki w panelu, wybór jednostek, rozkazy, imiona bohaterów i szyk.
// ==========================================================================
static void slot(int i, float x0, float y0, int ic, const char*name, int ore, int wood, float prog, int qn, bool ok,
    bool ready, const char*desc, bool&l, bool&r) {
    name = TL(name);
    float s = 107*K, h = 104*K, x = x0+(i%2)*(s+6*K), y = y0+(i/2)*(h+5*K);
    l = click(x, y, s, h);
    r = rclick(x, y, s, h);
    bool o = over(x, y, s, h), poor = W.pl[me].ore<ore || W.pl[me].wood<wood;
    rect(x+3*K, y+3*K, s-6*K, h-6*K, 0xC0060504);
    tile(ready ? tSlotE : o && ok ? tSlotH : tSlot, x, y, s, h, 0, 0, 1, 1, 0xFFFFFFFF);
    float z = 64*K;  // obrazek nie dotyka zdobien ramki
    icon(ic, x+(s-z)/2-3*K, y+11*K, z, !ok ? 0xFF585450 : poor && prog<0 ? 0xFFA09080 : o ? 0xFFFFFFFF : 0xFFECE8E0);
    if (prog >= 0 && !ready) {
        rect(x+4*K, y+4*K, s-8*K, (h-8*K)*(1-prog), 0xA0000000);
        textf(x+s/2, y+28*K, 28*K, 0xFFFFFFFF, 1, "%d%%", int(prog*100));
    }
    if (ready) text(x+s/2, y+32*K, "GOTOWE", 22*K, 0xFF90FF90, 1);
    if (qn>0) textf(x+9*K, y+5*K, 23*K, 0xFFFFE070, 0, "%d", qn);
    {
        std::string a = name, b;
        float t = 17*K, m = s-14*K;
        if (tw(name, t)>m) {
            size_t q = std::string::npos, k = 0;
            float bd = 1e9f;
            while ((k = a.find(' ', k)) != std::string::npos) {
                float d = fabsf(tw(a.substr(0, k).c_str(), t)-tw(a.substr(k+1).c_str(), t));
                if (d<bd) bd = d, q = k;
                k++;
            }
            if (q != std::string::npos) {
                b = a.substr(q+1);
                a = a.substr(0, q);
                t = 15.5f*K;
            }
            while (std::max(tw(a.c_str(), t), tw(b.c_str(), t))>m) t *= .96f;
        }
        unsigned c = ok ? 0xFFF0DCB0 : 0xFF8A8278;
        float H = b.empty() ? 22*K : 35*K;
        for (int i = 0; i<4; i++) rect(x+5*K, y+h-6*K-H-(3-i)*3*K, s-10*K, 3*K, (unsigned)(0x28*(i+1))<<24|0x060403);
        rect(x+5*K, y+h-6*K-H+3*K, s-10*K, H-3*K, 0xC0060403);
        if (b.empty()) text(x+s/2, y+h-25*K+(17*K-t)*.5f, a.c_str(), t, c, 1);
        else {
            text(x+s/2, y+h-39*K, a.c_str(), t, c, 1);
            text(x+s/2, y+h-23*K, b.c_str(), t, c, 1);
        }
    }
    if (o) {
        tip1 = name;
        tip2 = desc ? desc : "";
        tipO = ore;
        tipW = wood;
    }
}

static std::string skroc(std::string t, float w, float sz) {
    t = TL(t.c_str());
    if (tw(t.c_str(), sz) <= w) return t;
    while (t.size()>1 && tw((t+"...").c_str(), sz)>w) {
        do t.pop_back();
        while (!t.empty() && (t.back()&0xC0) == 0x80);
        if (!t.empty() && (t.back()&0x80)) t.pop_back();
    }
    return t+"...";
}

static void wybor(float cx, float cy) {
    float w = 640*K, x = cx-w/2, y = cy-355*K;
    board(x-40*K, y-10*K, w+80*K, 734*K);
    text(cx, y+14*K, "Wybierz muzykę", 36*K, 0xFFFFE0A0, 1);
    y += 76*K;
    const int N = 9;
    int st = ((int)UT.size()+N-1)/N;
    wybS = std::max(0, std::min(st-1, wybS));
    const Utw*ak = utwor();
    for (int i = wybS*N; i<(int)UT.size() && i<wybS*N+N; i++, y += 48*K) {
        Utw&q = UT[i];
        if (button(x, y, w, 44*K, skroc(TL(q.naz.c_str()), w-90*K, 22*K).c_str(), &q == ak)) {
            gUtw = q.id;
            musOn = 1;
            linStop();
            wybH = "";
        }
    }
    y = cy-355*K+76*K+N*48*K+4*K;
    if (button(x, y, w, 48*K, "Dodaj utwór z dysku")) dodaj();
    y += 56*K;
    text(cx, y, wybH.empty() ? "Możesz dodać pliki mp3, wav i wma" : skroc(wybH, w, 18*K).c_str(), 18*K, wybH.empty()
        ? 0xFFB8A888 : 0xFFFFB070, 1);
    y += 34*K;
    if (st>1) {
        if (button(x, y, 150*K, 48*K, "Wstecz")) wybS = (wybS+st-1)%st;
        if (button(x+w-150*K, y, 150*K, 48*K, "Dalej")) wybS = (wybS+1)%st;
        textf(cx, y+52*K, 18*K, 0xFFB8A888, 1, "Strona %d z %d", wybS+1, st);
    }
    if (button(cx-150*K, y, 300*K, 48*K, "Gotowe")) wybL = 0;
}

static int suwB = -1;
static int suwA = -1, pauT = 0;  // pauT: opcje otwarte z menu pauzy
// poziom, doswiadczenie i dwie zdolnosci bohatera
static bool suwak(int id, float x, float y, float w, const char*n, int&v) {
    etyk(x, y, n, 22*K, 0xFFFFE8B0, 182*K);
    float bx = x+190*K, bw = w-270*K, h = 22*K, by = y+3*K;
    if (click(bx-10*K, by-6*K, bw+20*K, h+12*K)) suwA = id;
    bool k = 0;
    if (suwA == id) {
        v = std::max(0, std::min(100, int((mx-bx)/bw*100+.5f)));
        if (!lb) {
            suwA = -1;
            k = 1;
        }
    }
    bool su = over(bx-10*K, by-6*K, bw+20*K, h+12*K) || suwA == id;
    pasek(bx, by, bw, h, v*.01f, tBarH);
    float gx = bx+h*.83f+(bw-h*1.66f)*v*.01f, gz = (su ? 30 : 26)*K;
    tile(tPos, gx-gz/2, by+h/2-gz/2, gz, gz, 0, 0, 1, 1, su ? 0xFFFFFFFF : 0xFFD8D0C0);
    textf(x+w, y, 22*K, 0xFFFFF0C8, 2, "%d", v);
    return k;
}

static void zdolSel(int nr, V p) {
    bool byl = 0, maly = 0;
    for (int r : sel) {
        Unit*u = W.gu(r);
        if (!u || u->own != me || u->type<HERO0) continue;
        if (W.zdolOk(*u, nr)) zlecA(net::R_ZDOL, r, nr, 0, p), byl = 1;
        else maly |= u->poz<(nr ? POZ2 : 1);
    }
    if (!byl)
        say(maly ? (nr ? "Ta zdolność wymaga 5. poziomu bohatera" : "Ta zdolność wymaga 2. poziomu bohatera")
            : "Ta zdolność jeszcze się odnawia", 0xFFFF8070);
}

static void poziomPanel(float x, float y, float w, const Unit&u) {
    int m = pozM(u.type);
    if (!(kosR(u.type)+kosD(u.type)) || u.zycie>0) return;
    znakiPoz(x, y+1*K, 18*K, u.poz+1);
    float X = x+84*K, L = w-84*K;
    int a = u.poz ? progX(u.type, u.poz-1) : 0, b = u.poz<m ? progX(u.type, u.poz) : 0;
    rect(X, y+6*K, L, 9*K, 0xFF14100C);
    rect(X, y+6*K, b ? L*std::max(0.f, std::min(1.f, (u.xp-a)/(float)std::max(1, b-a))) : L, 9*K, 0xFFD8A040);
    frame(X, y+6*K, L, 9*K, 0xFF5C4B36);
    if (over(x, y, w, 20*K)) {
        char t[80];
        if (b) sprintf(t, TL("Doświadczenie: %d z %d"), u.xp, b);
        else strcpy(t, TL("Najwyższy poziom"));
        tip1 = t;
        sprintf(t, TL("Poziom %d"), u.poz+1);
        tip1 = std::string(t)+". "+tip1;
        sprintf(t, TL("+%d%% obrażeń i zdrowia"), int(pozB(u.type)*100*u.poz+.5f));
        tip2 = t;
        tipO = -1;
    }
    if (u.type<HERO0) return;
    for (int nr = 0; nr<2; nr++) {
        const ZDef&z = (nr ? ZD2 : ZD)[u.type-HERO0];
        float s = 58*K, bx = x+nr*w/2, by = y+24*K, t = nr ? u.zd2T : u.zdT;
        bool ma = u.poz >= (nr ? POZ2 : 1), o = over(bx, by, w/2-4*K, s), moj = u.own == me && !powt;
        rect(bx+3*K, by+3*K, s-6*K, s-6*K, zdS == nr && moj ? 0xFF502410 : 0xA0000000);
        tile(o && moj ? tSlotH : tSlot, bx, by, s, s, 0, 0, 1, 1, 0xFFFFFFFF);
        icon(z.ik, bx+8*K, by+9*K, s-18*K, ma && t <= 0 ? 0xFFFFFFFF : 0xFF706C64);
        if (ma && t>0) {
            rect(bx+4*K, by+4*K, s-8*K, (s-8*K)*std::min(1.f, t/z.cd), 0xA0000000);
            textf(bx+s/2, by+17*K, 21*K, 0xFFFFFFFF, 1, "%d", (int)ceilf(t/TV[tempoSel]));
        }
        text(bx+s+5*K, by+6*K, nr ? "[Y]" : "[R]", 19*K, ma ? 0xFFFFE070 : 0xFF807868);
        if (!ma) textf(bx+s+5*K, by+30*K, 14*K, 0xFFFF9070, 0, "poz. %d", nr ? POZ2+1 : 2);
        if (o) tip1 = TL(z.n), tip2 = TL(z.d), tipO = -1;
        if (o && moj && ma && click(bx, by, w/2-4*K, s) && mode == 1) {
            if (z.zas>0 && t <= 0) zdS = nr;
            else zdolSel(nr, u.p);
        }
    }
}

static void panel() {
    Player&p = W.pl[me];
    float w = PW(), x = VW-w, pd = 16*K;
    board(x, 0, w, (float)VH);
    tip1 = tip2 = "";
    tipO = -1;
    float ms = w-2*pd;
    minimap(x+pd, pd, ms);
    float y = ms+pd+6*K;
    y += 4*K;
    {
        char b[3][24];
        sprintf(b[0], "%d", p.ore);
        sprintf(b[1], "%d", p.wood);
        sprintf(b[2], "%d/%d", p.pop, p.cap);
        unsigned kc[3] = {0xFFA8D0FF, 0xFFE8C080, p.pop >= p.cap ? 0xFFFF7060 : 0xFFF0E8D8};
        float ws[3] = {68*K, 68*K, ms-144*K}, X = x+pd;
        for (int i = 0; i<3; i++) {
            rect(X, y, ws[i], 28*K, 0xD0050404);
            frame(X, y, ws[i], 28*K, 0xFF4A443A, 1.2f*K);
            icon(60+i, X+K, y+K, 26*K);
            float t = 20*K;
            while (tw(b[i], t)>ws[i]-32*K && t>9*K) t *= .96f;
            text(X+ws[i]-4*K, y+14*K-t*.56f, b[i], t, kc[i], 2);
            X += ws[i]+4*K;
        }
        y += 34*K;
    }
    static const char*TN[4] = {"Budynki", "Wojsko", "Magia", "Bohaterowie"};
    int hi = 52;
    for (int h = 7; h >= 0; h--)
        if (HF[h] == p.fac) hi = 52+h;
    int TI[4] = {bic(p.fac, HQ), uic(p.fac, GUARD), uic(p.fac, MAGE), hi};
    float bw = (ms-9*K)/4;
    for (int i = 0; i<4; i++) {
        float X = x+pd+i*(bw+3*K);
        bool o = over(X, y, bw, bw);
        rect(X+2*K, y+2*K, bw-4*K, bw-4*K, tab == i ? 0xFF502410 : 0x90000000);
        tile(tab == i ? tSlotE : o ? tSlotH : tSlot, X, y, bw, bw, 0, 0, 1, 1, 0xFFFFFFFF);
        icon(TI[i], X+7*K, y+8*K, bw-16*K, tab == i || o ? 0xFFFFFFFF : 0xFF989088);
        if (o) tip1 = std::string(TL(TN[i]))+" ["+"ZXCV"[i]+"]";
        if (click(X, y, bw, bw)) tab = i;
    }
    y += bw+3*K;
    naglowek(x+w/2, y, ms, TN[tab], 21*K);
    y += 27*K;
    int wy = -1;
    if (sel.size() == 1)
        if (auto*q = W.gb(sel[0]))
            if (q->own == me) wy = sel[0]&0xFFF;  // zaznaczony wlasny budynek pracuje na wlasnej kolejce
    static const char*OU[] = {0, "Dobrzy na wilki i bestie", "Dobrzy na wojowników", "Dobre na łuczników",
        "Dobrzy na zwiadowców", "Dobrzy na wszystko oprócz bohaterów", "Ranią obszarowo i leczą oddziały",
        "Kamienny, ognisty i lodowy: podpalają i spowalniają"};
    bool l, r;
    int n = 0;
    auto unit = [&](int t) {
        int b = W.prod(me, t);
        bool swoj = wy >= 0 && W.uczy(W.B[wy], me, t);
        int c = 0;
        float pr = -1;
        for (size_t bi = 0; bi<W.B.size(); bi++) {
            Bld&h = W.B[bi];
            if (!h.on || h.own != me || (swoj && (int)bi != wy)) continue;
            for (size_t k = 0; k<h.q.size(); k++)
                if (h.q[k].type == t) {
                    c++;
                    if ((int)k<W.slots(me, h.type)) pr = std::max(pr, h.q[k].t/czasS(t));
                }
        }
        bool lid = lider(t), ok = W.szkola(me, t) >= 0 && (t<HERO0 || W.heroOk(me, t));
        std::string d = lid && W.has(me, b) && W.szkola(me, t)<0 ? std::string(TL("Wymaga ulepszonego kopca rudy"))
            : lid && ok ? std::string(TL(t == GOMEZ ? "Zabójca bohaterów" : t == YBER
            ? "Przyzywa elitarną straż na stałe" : t == SNI ? "Przejmuje jednostki, nie rusza bohaterów"
            : "Mag i wojownik, przychodzą razem")) : t == KATA && ok
            ? std::string(TL("Bardzo daleki strzał, dobra na budynki")) : t == TROLL && ok
            ? std::string(TL("Rozrzuca wojsko i kruszy budynki")) : t <= GOLEM && ok ? std::string(TL(OU[t]))
            : !W.has(me, b) ? std::string(TL("Wymaga: "))+TL(BN[p.fac][b]) : t >= HERO0 && !ok && !c
            ? std::string("Już w służbie") : t >= HERO0 ? TL("Aura: +")+std::to_string(auraA(t))+TL("% ataku, +")
            +std::to_string(auraO(t))+TL("% obrony") : std::string();
        slot(n++, x+pd, y, t == SATUR ? 199 : uic(p.fac, t),
            (t == SATUR ? std::string(TL("Saturas i Lee")) : ile(t)>1 ? std::string(TL(uname(p.fac, t)))
            +" ×"+std::to_string(ileF(p.fac, t)) : std::string(TL(uname(p.fac, t)))).c_str(), kosR(t), kosD(t), pr, c,
            ok || c, 0, d.c_str(), l, r);
        if (l && ok) zlecA(net::R_SZKOL, t, wy);
        if (r) zlecA(net::R_ODSZKOL, t, wy);
    };
    auto ul = [&](int k) {
        if (!W.upFr(me, k)) return;
        bool m = p.upM[k];
        slot(n++, x+pd, y, 201+k, UPS[k].n, UPS[k].ore, UPS[k].wood, p.upT[k] >= 0 && !m ? p.upT[k]/UPS[k].time : -1,
            0, W.upOk(me, k) || m || p.upT[k] >= 0, m, !m && p.upT[k]<0 && !W.upOk(me, k)
            ? (k == UP_AMUN ? "Wymaga koszar" : k == UP_MAGN ? "Wymaga Gomeza w służbie"
            : "Wymaga Bezimiennego w służbie") : UPS[k].d, l, r);
        if (l && W.upOk(me, k)) zlecA(net::R_BADAJ, k);
        if (r) zlecA(net::R_ODBADAJ, k);
    };
    auto bud = [&](int b) {
        int c = W.wBud(me, b), g = W.gotowa(me, b), wo = W.wolnaHQ(me, wy);
        bool mo = b != SUP || c || W.mozeSup(me);
        float pr = -1;
        for (auto&h : W.B)
            if (h.on && h.own == me && h.bJob == b) pr = std::max(pr, std::min(1.f, h.bT/BD[b].time));
        std::string ds = b != SUP || mo ? std::string() : W.mocWieza(me)
            ? std::string("Możesz mieć tylko jeden kopiec") : std::string(TL("Wymaga: "))+TL(BN[p.fac][MAG]);
        if (wo<0 && !c && ds.empty()) ds = TL("Każda twierdza stawia jeden budynek naraz");
        slot(n++, x+pd, y, bic(p.fac, b, p.domN), BN[p.fac][b], BD[b].ore, BD[b].wood, pr, c>1 ? c : 0,
            (wo >= 0 || c) && mo, g >= 0, !ds.empty() ? ds.c_str() : p.fac == 3 && b == HQ
            ? "Rafineria, koszary, szamani i bohaterowie" : BD[b].desc, l, r);
        if (l) {
            if (g >= 0) placing = 1, plB = b;
            else if (wo >= 0 && mo) zlecA(net::R_BUDUJ, b, wy);
        }
        if (r && c) {
            zlecA(net::R_COFNIJ, b);
            placing = 0;
        }
    };
    if (tab == 0) {
        for (int b = 0; b<NB; b++)
            if (W.canBld(me, b) && b != SUP) bud(b);
    } else if (tab == 1) {
        for (int t = INF; t <= LORD; t++) unit(t);
        unit(p.fac == 3 ? TROLL : KATA);
        ul(UP_AMUN);
    } else if (tab == 2) {
        for (int t = MAGE; t<DEMON; t++) unit(t);
        bud(SUP);
    } else {
        for (int c = 0; c<2; c++)
            for (int h = 0; h<NHE; h++)
                if (HF[h] == p.fac && HERO0+h != LEE && lider(HERO0+h) == (c == 1)) unit(HERO0+h);
        for (int k : {UP_RUNY, UP_URI, UP_MAGN}) ul(k);
    }  // zaznaczenie: portret, nazwa, pasek zycia z gry; przy grupie portrety wedlug typu
    if (uiF<3 && tZnk[uiF] && sel.empty() && y+(n+1)/2*109*K<VH-160*K)
        tile(tZnk[uiF], x+w/2-62*K, VH-150*K, 124*K, 124*K, 0, 0, 1, 1, 0xF0FFFFFF);
    else if (sel.empty() && y+(n+1)/2*109*K<VH-130*K) maska(x+w/2, VH-112*K, 150*K, 0xB0FFFFFF);
    float iy = y+(n+1)/2*109*K+4*K;
    if (!sel.empty()) {
        int hp = 0, mhp = 0, cnt = 0, one = 0, mine = 0;
        float barS = 0, barM = 0;
        Bld*fb = sel.size() == 1 ? W.gb(sel[0]) : 0;
        if (fb && !flaga(fb->type)) fb = 0;
        bool les = 0, gnz = 0;
        const char*nm = "";
        int odd = 0, odt = 0, aa = 0, ao = 0, bh = 0;
        std::vector<int>so;
        std::vector<std::pair<int, int>>g;
        auto add = [&](int ic) {
            for (auto&e : g)
                if (e.first == ic) {
                    e.second++;
                    return;
                }
            g.push_back({ic, 1});
        };
        for (int s : sel) {
            if (auto*u = W.gu(s)) {
                hp += u->hp;
                mhp += u->maxhp;
                barS += u->bar;
                barM += W.maxBar(*u);
                cnt++;
                nm = u->zad == 5 ? "Wielki cieniostwór" : u->zad == 4 ? "Królowa pełzaczy" : u->zad == 3 ? "Wielki troll" : uname(ufac(*u), u->type);
                one = u->zad == 4 ? uic(0, PELW) : uic(ufac(*u), u->type);
                if (!u->od) add(one), odd++;
                else if (std::find(so.begin(), so.end(), u->od) == so.end()) so.push_back(u->od), add(one), odd++;
                odt = u->type;
                aa += u->aA;
                ao += u->aO;
                bh = u->type >= HERO0 ? u->type : 0;
            } else if (auto*b = W.gb(s)) {
                hp += b->hp;
                mhp += b->maxhp;
                cnt++;
                nm = b->type == GNI ? GNN[W.L[b->var].typ-WILK] : BN[W.pl[b->own].fac][b->type];
                gnz = b->type == GNI;
                one = b->type == GNI ? uic(0, W.L[b->var].typ) : bic(b->own == NEU ? 4 : W.pl[b->own].fac, b->type, b->var);
                add(one);
                if (W.crewed(*b)) mine = s, les = b->type == LES;
            }
        }
        auto life = [&](float X, float Y, float L) {
            bool br = barM>0;
            pasek(X, Y-(br ? 3 : 0)*K, L, (br ? 15 : 20)*K, hp/(float)std::max(1, mhp), tBarH);
            if (br) pasek(X, Y+11*K, L, 11*K, barS/barM, tBarN);
        };
        if (cnt && iy<VH-100*K) {
            if (cnt == 1 || (odd == 1 && !mine && g.size() == 1)) {
                float z = 82*K;
                rect(x+pd+3*K, iy+3*K, z-6*K, z-6*K, 0xA0000000);
                tile(tSlot, x+pd, iy, z, z, 0, 0, 1, 1, 0xFFFFFFFF);
                icon(one, x+pd+4*K, iy+4*K, z-8*K);
                float X = x+pd+z+6*K, t = 20*K;
                while (tw(nm, t)>ms-z-6*K) t *= .95f;
                text(X, iy+4*K, nm, t, 0xFFFFE8B0);
                if (fb && fb->type == XAR) {
                    int st = W.straz();
                    if (fb->own == NEU && st) textf(X, iy+30*K, 17*K, 0xFFFFB070, 0, "Straż: %d", st);
                    else
                        text(X, iy+30*K, fb->own == me ? "Należy do Ciebie" : fb->own == NEU ? "Niczyj"
                            : "Trzyma ją wróg", 17*K, fb->own == me ? 0xFFA0E0A0 : 0xFFFFB070);
                    text(X, iy+51*K, "Utrzymaj ją 8 minut", 16*K, 0xFFC8C0B0);
                } else if (fb) {
                    bool mj = fb->own == me;
                    text(X, iy+30*K, mj ? "Strefa budowy" : fb->own == NEU ? "Niczyj" : "Posterunek wroga", 17*K,
                        mj ? 0xFFA0E0A0 : 0xFFFFB070);
                    text(X, iy+51*K, mj ? "wokół flagi" : "Przejmij wojskiem", 16*K, 0xFFC8C0B0);
                } else life(X, iy+30*K, ms-z-6*K);
                if (!fb)
                    textf(X, iy+53*K, 16*K, 0xFFC8C0B0, 0, mine ? (les ? "Leśnicy %d/%d" : "Kopacze %d/%d") : cnt>1
                        ? "W oddziale: %d" : "%d / %d", mine ? W.crew(mine) : cnt>1 ? cnt : hp,
                        mine ? W.cmax(*W.gb(mine)) : mhp);
                if (gnz && cnt == 1) text(X, iy+70*K, "Zniszcz je dla rudy", 15*K, 0xFFFFD860);
                if (cnt>1 && !mine)
                    for (int q : sel)
                        if (auto*uu = W.gu(q))
                            if (uu->dow && uu->kto) {
                                textf(X, iy+70*K, 15*K, 0xFFFFD860, 0, "Dowódca: %s", imieU(*uu));
                                break;
                            }
                Bld*db = W.gb(sel[0]);
                if (db && db->own == me && W.mozeUl(*db)) {
                    bool hq = db->type == HQ;
                    int cr = W.ulR(*db), cd = W.ulD(*db);
                    float Y = iy+90*K, H = 46*K, X0 = x+pd;
                    bool g = db->ul >= 0, m = db->lvl >= W.ulMax(*db), kl = !g && !m, o = kl && over(X0, Y, ms, H);
                    if (fb) ;
                    else if (db->type == WIE)
                        text(X, iy+70*K, m ? (p.fac == 3 ? "Szaman razi grupy wrogów" : p.fac == 2
                            ? "Guru razi grupy wrogów" : "Mag razi grupy wrogów") : "Trzej strażnicy na pomoście",
                            14*K, 0xFFFFD860);
                    else if (db->type == SUP)
                        text(X, iy+70*K, m ? "Możesz wezwać przywódcę" : "Superbroń gotowa do ulepszenia", 14*K,
                            0xFFFFD860);
                    else if (!hq) textf(X, iy+70*K, 14*K, 0xFFFFD860, 0, "Limit populacji +%d", m ? DOMP*3 : DOMP);
                    else if (p.fac == 1)
                        textf(X, iy+70*K, 14*K, 0xFFFFD860, 0, "Obrażenia +%d%%", int(UND*100+.5f)*db->lvl);
                    else if (p.fac == 2)
                        textf(X, iy+70*K, 14*K, 0xFFFFD860, 0, "Bariera +%d%%", int(BARP*100+.5f)*db->lvl);
                    else if (p.fac == 0)
                        textf(X, iy+70*K, 14*K, 0xFFFFD860, 0, "Król/min: %d/%d", KROLR*db->lvl, KROLD*db->lvl);
                    rect(X0, Y, ms, H, o ? 0xF0502410 : 0xE0140F0A);
                    if (g) rect(X0, Y, ms*std::min(1.f, db->ul/W.ulT(*db)), H, 0xA0407030);
                    frame(X0, Y, ms, H, kl ? 0xFFD8A040 : 0xFF706040);
                    if (g)
                        textf(X0+ms/2, Y+13*K, 18*K, 0xFFFFFFFF, 1, fb ? "Budowa twierdzy %d%%" : "Ulepszanie %d%%",
                            int(db->ul/W.ulT(*db)*100));
                    else if (m) text(X0+ms/2, Y+13*K, "Ulepszona", 18*K, 0xFF90FF90, 1);
                    else {
                        text(X0+ms/2, Y+4*K, fb ? "Zbuduj twierdzę [U]" : db->type == WIE
                            ? (p.fac == 3 ? "Ulepsz [U]: szaman" : p.fac == 2 ? "Ulepsz [U]: guru"
                            : "Ulepsz [U]: mag") : db->type == SUP ? "Ulepsz [U]: przywódca" : hq
                            ? (p.fac == 1 ? "Ulepsz [U]: +15% obrażeń" : p.fac == 0 ? "Ulepsz [U]: dostawy króla"
                            : p.fac == 2 ? "Ulepsz [U]: bariera" : "Ulepsz [U]: +6 kopaczy") : "Ulepsz [U]: limit 30",
                            17*K, 0xFFFFE8B0, 1);
                        icon(60, X0+34*K, Y+22*K, 22*K);
                        textf(X0+58*K, Y+24*K, 16*K, p.ore<cr ? 0xFFFF7060 : 0xFFA0D0FF, 0, "%d", cr);
                        icon(61, X0+100*K, Y+22*K, 22*K);
                        textf(X0+124*K, Y+24*K, 16*K, p.wood<cd ? 0xFFFF7060 : 0xFFE8C080, 0, "%d", cd);
                        if (click(X0, Y, ms, H)) zlecA(net::R_ULEPSZ, sel[0]&0xFFF);
                    }
                }
                int pu = -1;
                for (int q : sel)
                    if (auto*uu = W.gu(q))
                        if (uu->type != WORK && uu->own<W.np && (pu<0 || uu->poz>W.U[pu].poz)) pu = q&0xFFF;
                if (pu >= 0 && !mine) poziomPanel(x+pd, iy+(bh ? 90 : 106)*K, ms, W.U[pu]);
                if (bh) textf(X, iy+70*K, 14*K, 0xFFFFD860, 0, "Aura +%d%% at. +%d%% obr.", auraA(bh), auraO(bh));
                else if (aa+ao)
                    textf(X, iy+(cnt>1 ? 87 : 70)*K, 14*K, 0xFFFFD860, 0, "+%d%% ataku, +%d%% obr.", aa/cnt, ao/cnt);
            } else {
                textf(x+pd, iy, 19*K, 0xFFFFE8B0, 0, odd ? "Oddziały: %d (%d)" : "Zaznaczono: %d", odd ? odd : cnt,
                    cnt);
                life(x+pd, iy+24*K, ms);
                float z = ms/5;
                for (size_t i = 0; i<g.size() && i<10; i++) {
                    float X = x+pd+(i%5)*z, Y = iy+48*K+(i/5)*z;
                    if (Y+z>VH-8*K) break;
                    tile(tSlot, X, Y, z-2*K, z-2*K, 0, 0, 1, 1, 0xFFFFFFFF);
                    icon(g[i].first, X+2*K, Y+2*K, z-6*K);
                    textf(X+z-5*K, Y+z-20*K, 16*K, 0xFFFFE070, 2, "%d", g[i].second);
                }
            }
        }
    }  // wlasna kolejka zaznaczonego budynku: budowa i szkolenie, klikniecie anuluje
    if (wy >= 0 && W.B[wy].on) {
        Bld&h = W.B[wy];
        bool hq = h.type == HQ;
        if (!h.q.empty() || h.bJob >= 0) {
            float Y = iy+(W.mozeUl(h) ? 142 : 90)*K, z = ms/5;
            int k = 0;
            auto pole = [&](int ic, float f, const char*nm) {
                float X = x+pd+(k%5)*z, y1 = Y+(k/5)*z;
                k++;
                if (y1+z>VH-4*K) return false;
                bool o = over(X, y1, z-2*K, z-2*K);
                rect(X+2*K, y1+2*K, z-6*K, z-6*K, 0xC0060504);
                tile(o ? tSlotH : tSlot, X, y1, z-2*K, z-2*K, 0, 0, 1, 1, 0xFFFFFFFF);
                icon(ic, X+3*K, y1+3*K, z-8*K);
                if (f<1) rect(X+3*K, y1+3*K, z-8*K, (z-8*K)*(1-std::max(0.f, f)), 0xA0000000);
                if (o) tip1 = TL(nm), tip2 = TL("Kliknij, aby anulować"), tipO = -1;
                return click(X, y1, z-2*K, z-2*K);
            };
            if (hq && h.bJob >= 0 && pole(bic(p.fac, h.bJob), h.bReady ? 1 : h.bT/BD[h.bJob].time,
                BN[p.fac][h.bJob])) {
                if (h.bReady) placing = 1, plB = h.bJob;
                else zlecA(net::R_COFNIJH, wy);
            }
            for (size_t i = 0; i<h.q.size(); i++) {
                int t = h.q[i].type;
                if (pole(t == SATUR ? 199 : uic(p.fac, t), h.q[i].t/czasS(t), t == SATUR ? "Saturas i Lee"
                    : uname(p.fac, t))) {
                    zlecA(net::R_ODSZKOL, t, wy);
                    break;
                }
            }
        }
    }
    if (!tip1.empty()) {
        float tz = 17*K, cw = tipO >= 0 ? 150*K : 0,
            wd = std::max(std::max(tw(tip1.c_str(), 21*K), tw(tip2.c_str(), tz)), cw)+36*K,
            hh = (40+(tipO >= 0 ? 28 : 0)+(tip2.empty() ? 0 : 22))*K+12*K, tx = x-wd-8*K,
            ty = std::min((float)my, VH-hh-6*K);
        rect(tx+3*K, ty+3*K, wd-6*K, hh-6*K, 0xF00C0A09);
        nine(tBack, tx, ty, wd, hh, .105f, 14*K);
        float Y = ty+13*K;
        text(tx+18*K, Y, tip1.c_str(), 21*K, 0xFFFFE8B0);
        Y += 27*K;
        if (tipO >= 0) {
            icon(60, tx+16*K, Y-2*K, 26*K);
            textf(tx+45*K, Y, 18*K, p.ore<tipO ? 0xFFFF7060 : 0xFFA0D0FF, 0, "%d", tipO);
            icon(61, tx+92*K, Y-2*K, 26*K);
            textf(tx+121*K, Y, 18*K, p.wood<tipW ? 0xFFFF7060 : 0xFFE8C080, 0, "%d", tipW);
            Y += 27*K;
        }
        if (!tip2.empty()) text(tx+18*K, Y, tip2.c_str(), tz, 0xFFD8D0C0);
    }
}

// zaznaczenie zawsze obejmuje cale wlasne oddzialy
static int pick(int x, int y, bool any = 1, bool work = 1) {
    int best = 0;
    float bd = 34*K;
    for (size_t i = 0; i<W.U.size(); i++) {
        Unit&u = W.U[i];
        if (!u.on || (u.dom && u.own == me) || (!any && u.own != me) || (u.type == WORK && (!work || u.own == me))
            || !widU(u))
            continue;
        float a, b;
        if (proj(OX()+u.p.x, 90, u.p.z, a, b)) {
            float d = len(a-x, b-y);
            if (d<bd) bd = d, best = W.uref((int)i);
        }
    }
    if (best) return best;
    V g0 = ground(x, y);
    float hz = wys(g0.x+OX(), g0.z);
    for (int h = 0; h <= 400; h += 130) {
        V g = plaski(x, y, hz+h);
        for (size_t i = 0; i<W.B.size(); i++) {
            Bld&b = W.B[i];
            if (!b.on || (!any && b.own != me) || !widB(i)) continue;
            float R = BD[b.type].size*100.f;
            if (fabsf(g.x-b.p.x)<R && fabsf(g.z-b.p.z)<R) return W.bref((int)i);
        }
    }
    return 0;
}

static int treeAt(int x, int y) {
    V g = ground(x, y);
    int b = 0;
    float bd = 45*K;
    for (size_t i = 0; i<W.T.size(); i++) {
        Tree&t = W.T[i];
        if (t.wood <= 0 || dist(t.p, g)>1500) continue;
        for (int h = 0; h<3; h++) {
            float a, c;
            if (proj(OX()+t.p.x, h*250.f, t.p.z, a, c)) {
                float d = len(a-x, c-y);
                if (d<bd) bd = d, b = W.tref((int)i);
            }
        }
    }
    return b;
}

static void caleOddzialy() {
    std::vector<int>o;
    for (int r : sel)
        if (auto*u = W.gu(r))
            if (u->own == me && u->od && std::find(o.begin(), o.end(), u->od) == o.end()) o.push_back(u->od);
    if (o.empty()) return;
    for (size_t i = 0; i<W.U.size(); i++) {
        Unit&u = W.U[i];
        if (!u.on || u.own != me || !u.od || std::find(o.begin(), o.end(), u.od) == o.end()) continue;
        int r = W.uref((int)i);
        if (std::find(sel.begin(), sel.end(), r) == sel.end()) sel.push_back(r);
    }
}

// imie bohatera w ramce z tekstur gry; pasek koloru gracza, jasniejsza ramka gdy zaznaczony
static void command(V g, int t, bool am) {
    if (auto*f = W.gb(t))
        if (flaga(f->type)) {
            g = f->p;
            if (f->type == XAR) g.x -= 700, g.z -= 700;
            am |= f->own != me;
            t = 0;
        }  // flagi sie nie atakuje, tylko zajmuje
    V tp;
    int o = -1;
    float R;
    W.tinfo(t, tp, o, R);
    int n = 0;
    for (int r : sel)
        if (auto*u = W.gu(r)) n += u->own == me;
    if (!n) {
        for (int r : sel)
            if (auto*b = W.gb(r))
                if (b->own == me && b->type != KOP && b->type != DOM && b->type != LES && b->type != WIE
                    && !flaga(b->type)) {
                    net::Roz q;
                    q.typ = net::R_ZBIORKA;
                    q.p = g;
                    bool ws = keyD[VK_SHIFT];
                    if (ws)
                        for (size_t k = 0; k<W.B.size(); k++) {
                            Bld&c = W.B[k];
                            if (c.on && c.own == me && (c.type == HQ || c.type == KOS || c.type == MAG
                                || c.type == SUP))
                                q.u.push_back(W.bref((int)k));
                        }
                    else q.u = {r};
                    zlec(q);
                    fx.push_back({g, .7f, 0xFFFFFF60, 160});
                    say(ws ? "Wspólny punkt zbiórki dla wszystkich budynków" : "Ustawiono punkt zbiórki");
                    if (ws) break;
                }
        return;
    }
    bool en = t && (o<0 || W.wr(o, me));
    powiedzSel((en && o >= 0) || am ? 2 : 1);
    fx.push_back({en ? tp : g, .6f, en || am ? 0xFFFF5040 : 0xFF60FF60, en ? R+60 : 120});
    std::vector<int>v;
    for (int r : sel) {
        Unit*u = W.gu(r);
        if (u && u->own == me) v.push_back(r);
    }
    net::Roz q;
    q.typ = net::R_ROZKAZ;
    q.a = en ? ATTACK : am ? AMOVE : MOVE;
    q.b = en ? t : 0;
    q.p = en ? tp : g;
    q.u = v;
    zlec(q);
}

// ramki imion: kolejne odsuwane w gore, az nie zachodza na wczesniejsze; przesuniecie wygladzone
static void probaZb(float dt) {
    static float t = 0;
    static int e = 0;
    t += dt;
    if (e == 0 && t>4) {
        e = 1;
        t = 0;
        int n = 0;
        sel.clear();
        for (size_t k = 0; k<W.B.size(); k++)
            if (W.B[k].on && W.B[k].own == me && W.B[k].type == KOS && sel.empty()) sel.push_back(W.bref((int)k));
        keyD[VK_SHIFT] = 1;
        command({SCX, SCZ}, 0, 0);
        keyD[VK_SHIFT] = 0;
    }
    if (e == 1 && t>1) {
        e = 2;
        int n = 0, m = 0;
        for (auto&b : W.B)
            if (b.on && b.own == me && (b.type == HQ || b.type == KOS || b.type == MAG || b.type == SUP))
                m++, n += b.hasRally;
        lg("wspolna zbiorka: %d z %d budynkow", n, m);
        sel.clear();
    }
}

static void tab_imie(float cx, float y, const char*n, unsigned c, bool zazn, int poz = 0) {
    float t = 16*K, zn = poz ? znakiPoz(-1, 0, 16*K, poz+1)+5*K : 0, w = tw(n, t)+22*K+zn, h = 27*K, x = cx-w/2;
    rect(x+2*K, y+2*K, w-4*K, h-4*K, zazn ? 0xE8382410 : 0xD80E0B08);
    rect(x+4*K, y+h-6*K, w-8*K, 2*K, (c&0xFFFFFF)|0xD0000000);
    nine(tBack, x, y, w, h, .105f, 7*K);
    if (zazn) frame(x, y, w, h, 0xFFFFD070);
    text(cx-zn/2, y+4*K, n, t, zazn ? 0xFFFFF0C0 : 0xFFF0DCA8, 1);
    if (poz) znakiPoz(x+w-6*K-zn, y+5*K, 16*K, poz+1);
}

struct Imie{float x, y, w; int u; bool s;};
static std::vector<Imie>IM;
static float imO[4100];
static int imieZ(const Unit&u) {return u.poz;}  // znaki poziomu przy imieniu; swiezy nie ma zadnych

// szyk rozciagany prawym przyciskiem: znaczniki miejsc i strzalka frontu
static void imiona() {
    static DWORD t0 = 0;
    DWORD t = GetTickCount();
    float e = std::min(1.f, (t-t0)*.012f);
    t0 = t;
    std::sort(IM.begin(), IM.end(), [](const Imie&a, const Imie&b) {return a.u<b.u;});
    float h = 29*K;
    std::vector<float>Y;
    for (size_t i = 0; i<IM.size(); i++) {
        Imie&q = IM[i];
        q.w = tw(imieU(W.U[q.u]), 16*K)+24*K+(imieZ(W.U[q.u]) ? znakiPoz(-1, 0, 16*K, imieZ(W.U[q.u])+1)+5*K : 0);
        float y = q.y;
        for (int p = 0; p<40; p++) {
            bool ok = 1;
            for (size_t j = 0; j<i; j++)
                if (fabsf(IM[j].x-q.x)<(IM[j].w+q.w)/2 && fabsf(Y[j]-y)<h-.5f) {
                    y = Y[j]-h;
                    ok = 0;
                }
            if (ok) break;
        }
        Y.push_back(y);
        float&o = imO[q.u];
        o += (q.y-y-o)*e;
    }
    for (auto&q : IM)
        if (imO[q.u]>3*K) rect(q.x-1*K, q.y-imO[q.u]+26*K, 2*K, imO[q.u]+4*K, 0xC0D8B878);
    for (auto&q : IM) {
        Unit&u = W.U[q.u];
        tab_imie(q.x, q.y-imO[q.u], imieU(u), PC[u.own], q.s, imieZ(u));
    }
}

struct Pas {
    float br = 0, bm = 0;
    int hp = 0, mx = 0, n = 0, own = 0, a = 0, o = 0, poz = 0;
    bool s = 0, d = 0, im = 0;
    float x = 0, y = 0;
};

static bool fDrag = 0;
static int fx0, fy0;
static V fA{};
static std::vector<int>swoi() {
    std::vector<int>v;
    for (int r : sel) {
        Unit*u = W.gu(r);
        if (u && u->own == me && u->type != WORK) v.push_back(r&0xFFF);
    }
    return v;
}

static void podgladSzyku() {
    if (!fDrag || abs(mx-fx0)+abs(my-fy0)<16*KB) return;
    V b = ground(mx, my), d;
    auto v = swoi();
    if (v.empty() || dist(fA, b)<150) return;
    auto l = W.linia(v, fA, b, d);
    int n = (int)v.size(), co = n>500 ? 3 : n>250 ? 2 : 1;
    unsigned c = keyD[VK_CONTROL] ? 0xFFFF7050 : 0xFF90FF80;
    for (auto&q : l)
        for (size_t k = 0; k<q.u.size(); k += co) {
            V e = W.wLinii(q, (int)k, d);
            krag(e, duzy(q.t) ? 120 : q.dow && !k ? 75 : 52, q.dow && !k ? 0xFFFFD860 : c, 3);
        }
    V m{(fA.x+b.x)/2, (fA.z+b.z)/2};
    float x0, y0, x1, y1;
    auto L = [&](V p, V q) {
        if (proj(OX()+p.x, 6, p.z, x0, y0) && proj(OX()+q.x, 6, q.z, x1, y1)) line(x0, y0, x1, y1, c);
    };
    V t{m.x+d.x*420, m.z+d.z*420};
    L({m.x+d.x*110, m.z+d.z*110}, t);
    for (int s : {-1, 1}) L(t, {t.x-d.x*120+d.z*90*s, t.z-d.z*120-d.x*90*s});
}
