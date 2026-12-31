// ==========================================================================
// Pola budowy, zaznaczanie i rozkazy
// Kafelki w panelu, wybór jednostek, rozkazy, imiona bohaterów i szyk.
// ==========================================================================
static void slot(int i, float x0, float y0, int ic, const char*name, int ore, int wood, float prog, int qn, bool ok,
    bool ready, const char*desc, bool&l, bool&r) {
    name = TL(name);
    float s = 70.6f*K, h = 72*K, x = x0+(i%3)*(s+4*K), y = y0+(i/3)*(h+3*K);
    l = click(x, y, s, h);
    r = rclick(x, y, s, h);
    bool o = over(x, y, s, h), poor = W.pl[me].ore<ore || W.pl[me].wood<wood;
    rect(x+3*K, y+3*K, s-6*K, h-6*K, 0xC0060504);
    tile(ready ? tSlotE : o && ok ? tSlotH : tSlot, x, y, s, h, 0, 0, 1, 1, 0xFFFFFFFF);
    float z = 52*K;  // obrazek nie dotyka zdobien ramki
    icon(ic, x+(s-z)/2, y+(h-z)/2, z, !ok ? 0xFF585450 : poor && prog<0 ? 0xFFA09080 : o ? 0xFFFFFFFF : 0xFFECE8E0);
    if (prog >= 0 && !ready) {
        rect(x+4*K, y+4*K, s-8*K, (h-8*K)*(1-prog), 0xA0000000);
        textf(x+s/2, y+24*K, 22*K, 0xFFFFFFFF, 1, "%d%%", int(prog*100));
    }
    if (ready) text(x+s/2, y+27*K, "GOTOWE", 15*K, 0xFF90FF90, 1);
    if (qn>0) textf(x+9*K, y+6*K, 20*K, 0xFFFFE070, 0, "%d", qn);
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
    bool byl = 0, maly = 0, ma = 0;
    for (int r : sel) {
        Unit*u = W.gu(r);
        if (!u || u->own != me || !maZd(u->type, nr)) continue;
        ma = 1;
        if (W.zdolOk(*u, nr)) zlecA(net::R_ZDOL, r, nr, 0, p), byl = 1;
        else maly |= u->poz<World::zdPoz(nr);
    }
    if (!byl && (ma || nr<2))
        say(maly ? (nr ? "Ta zdolność wymaga 5. poziomu bohatera" : "Ta zdolność wymaga 2. poziomu bohatera")
            : "Ta zdolność jeszcze się odnawia", 0xFFFF8070);
}

static int kolM = 0;  // przycisk kolejki: dziala jak trzymany Shift
static void wydaj(int i);
// male pole panelu: ramka, obrazek, postep, podpis klawisza; zwraca 1 po kliknieciu
static bool pole(float x, float y, float w, float h, int ic, bool ok, bool on = 0, float pr = -1, const char*kl = 0) {
    bool o = ic >= 0 && over(x, y, w, h);
    float d = std::min(w, h)*(ic >= 213 && ic<241 ? .07f : .13f), z = std::min(w, h)-2*d;
    rect(x+2*K, y+2*K, w-4*K, h-4*K, on ? 0xF0502410 : ic<0 ? 0x90000000 : 0xC0060504);
    tile(on ? tSlotE : o && ok ? tSlotH : tSlot, x, y, w, h, 0, 0, 1, 1, ic<0 ? 0xFF807A70 : 0xFFFFFFFF);
    if (ic<0) return 0;
    icon(ic, x+(w-z)/2, y+(h-z)/2, z, !ok ? 0xFF6A6660 : o ? 0xFFFFFFFF : 0xFFECE8E0);
    if (pr >= 0 && pr<1) rect(x+3*K, y+3*K, w-6*K, (h-6*K)*(1-pr), 0xA0000000);
    if (kl && *kl) text(x+5*K, y+3*K, kl, 13*K, ok ? 0xFFFFE070 : 0xFF908878);
    return click(x, y, w, h);
}

static int rozkazIk(int k) {return 213+uiF*7+k;}  // walka, stop, patrol, kolejka, pozycja, swobodnie, mlot
static void rozkazTrz(int a) {
    net::Roz q;
    q.typ = net::R_STOP;
    q.a = a;
    q.u = sel;
    zlec(q);
}

static void tipU(const std::string&n, const std::string&d, int o = -1, int w = 0) {
    tip1 = n;
    tip2 = d;
    tipO = o;
    tipW = w;
}

// dol panelu: zaznaczony oddzial albo budynek, jego zdolnosci, ulepszenia i pasek rozkazow
static const float DOLH = 340;
static void dolPanel(float X, float M, int wy) {
    Player&p = W.pl[me];
    float Y = VH-16*K-DOLH*K;
    int hp = 0, mhp = 0, cnt = 0, one = -1, mine = 0, odd = 0, moje = 0, aa = 0, ao = 0, pu = -1, trz = 0, zol = 0;
    float barS = 0, barM = 0;
    const char*nm = FN[p.fac];
    struct Gru{int ic, n, ile;};
    std::vector<Gru>g;
    std::vector<int>so, ics;
    auto add = [&](int ic, bool nowy) {
        for (auto&e : g)
            if (e.ic == ic) {
                e.n += nowy;
                e.ile++;
                return;
            }
        g.push_back({ic, 1, 1});
    };
    Unit*hu = 0;
    for (int s : sel) {
        int ic = -1;
        if (auto*u = W.gu(s)) {
            hp += u->hp;
            mhp += u->maxhp;
            barS += u->bar;
            barM += W.maxBar(*u);
            cnt++;
            nm = u->ogn == 2 ? "Bestia ZOLA" : u->ogn ? "Ognisty jaszczur" : u->zad == 5 ? "Wielki cieniostwór" : u->zad == 4 ? "Królowa pełzaczy" : u->zad == 3 ? "Wielki troll"
                : uname(ufac(*u), u->type);
            one = ic = u->ogn == 2 ? 950 : u->zad == 4 ? uic(0, PELW) : uic(ufac(*u), u->type);
            bool no = !u->od || std::find(so.begin(), so.end(), u->od) == so.end();
            if (no && u->od) so.push_back(u->od);
            odd += no;
            add(ic, no);
            aa += u->aA;
            ao += u->aO;
            if (u->own == me) moje++, zol += u->type != WORK, trz += u->trz;
            if (u->type != WORK && u->own<W.np && (pu<0 || u->poz>W.U[pu].poz)) pu = s&0xFFF;
            if (u->type >= HERO0) hu = u;
        } else if (auto*b = W.gb(s)) {
            hp += b->hp;
            mhp += b->maxhp;
            cnt++;
            nm = b->type == GNI ? GNN[W.L[b->var].typ-WILK] : b->type == FLA && b->var ? "Osada"
                : BN[W.pl[b->own].fac][b->type];
            one = ic = b->type == GNI ? uic(0, W.L[b->var].typ) : bic(b->own == NEU ? 4 : W.pl[b->own].fac, b->type, b->type == FLA ? 0 : b->var);
            add(ic, 1);
            if (W.crewed(*b)) mine = s;
        }
        ics.push_back(ic);
    }
    bool wiele = g.size()>1;
    Bld*db = sel.size() == 1 ? W.gb(sel[0]) : 0;
    Bld*fb = db && flaga(db->type) ? db : 0;
    if (odd>1 || !hu || cnt>1) hu = 0;
    // nazwa
    rect(X, Y, M, 25*K, 0xE0080605);
    frame(X, Y, M, 25*K, 0xFF6A5A40, 1.2f*K);
    char t[160];
    if (wiele) sprintf(t, TL(odd ? "Oddziały: %d (%d)" : "Zaznaczono: %d"), odd ? odd : cnt, cnt);
    else if (odd>1) snprintf(t, sizeof t, "%s ×%d", TL(nm), odd);
    else snprintf(t, sizeof t, "%s", TL(nm));
    text(X+M/2, Y+3*K, t, mies(t, 18*K, M-12*K), 0xFFFFE8B0, 1);
    Y += 29*K;
    float z = 53*K, PZ = 108*K;
    if (wiele) {  // kilka rodzajow wojska: klikniecie zostawia tylko jeden
        int wyb = -1;
        for (int i = 0; i<8; i++) {
            float a = X+(i%4)*(M-z)/3, b = Y+(i/4)*(z+2*K);
            bool ma = i<(int)g.size();
            if (pole(a, b, z, z, ma ? g[i].ic : -1, 1)) wyb = g[i].ic;
            if (!ma) continue;
            textf(a+z-6*K, b+z-20*K, 16*K, 0xFFFFE070, 2, "%d", g[i].n);
            if (over(a, b, z, z)) tipU(TL("Kliknij, aby zostawić tylko ten rodzaj"), "");
        }
        if (wyb >= 0) {
            std::vector<int>s;
            for (size_t i = 0; i<sel.size(); i++)
                if (ics[i] == wyb) s.push_back(sel[i]);
            sel = s;
            return;
        }
    } else {
        // portret po prawej, po lewej cztery pola: zdolnosci bohatera albo kolejka budynku
        float px = X+M-PZ;
        rect(px+3*K, Y+3*K, PZ-6*K, PZ-6*K, 0xB0000000);
        tile(tSlot, px, Y, PZ, PZ, 0, 0, 1, 1, 0xFFFFFFFF);
        if (one >= 0) icon(one, px+13*K, Y+13*K, PZ-26*K);
        else if (uiF<3 && tZnk[uiF]) tile(tZnk[uiF], px+14*K, Y+14*K, PZ-28*K, PZ-28*K, 0, 0, 1, 1, 0xF0FFFFFF);
        else maska(px+PZ/2, Y+PZ*.32f, PZ*.74f, 0xE0FFFFFF);
        if (pu >= 0 && W.U[pu].poz) znakiPoz(px+13*K, Y+PZ-32*K, 17*K, W.U[pu].poz+1);
        if (mine) {
            Bld&b = *W.gb(mine);
            textf(px+PZ-14*K, Y+PZ-34*K, 18*K, 0xFFFFE070, 2, "%d/%d", W.crew(mine), W.cmax(b));
        } else if (cnt>1) textf(px+PZ-14*K, Y+PZ-34*K, 18*K, 0xFFFFE070, 2, "%d", cnt);
        struct Q{int ic; float pr; const char*n; int t;};
        std::vector<Q>kq;
        if (wy >= 0 && W.B[wy].on) {
            Bld&h = W.B[wy];
            if (h.bJob >= 0) kq.push_back({bic(p.fac, h.bJob), h.bReady ? 1 : h.bT/BD[h.bJob].time, BN[p.fac][h.bJob], -1});
            for (auto&j : h.q)
                kq.push_back({j.type == SATUR ? 199 : uic(p.fac, j.type), j.t/czasS(j.type), j.type == SATUR
                    ? "Saturas i Lee" : uname(p.fac, j.type), j.type});
        }
        for (int i = 0; i<4; i++) {
            float a = X+(i%2)*(z+2*K), b = Y+(i/2)*(z+2*K);
            if (hu && maZd(hu->type, i)) {
                const ZDef&zd = zdef(hu->type, i);
                float ct = World::zdCz(*hu, i);
                bool ma = hu->poz >= World::zdPoz(i), moj = hu->own == me && !powt;
                bool k = pole(a, b, z, z, zd.ik, ma && ct <= 0, zdS == i && moj, ma && ct>0 ? 1-std::min(1.f, ct/zd.cd) : -1,
                    moj ? skNaz(KLW[SK_ZD1+i]).c_str() : 0);
                if (ma && ct>0) textf(a+z/2, b+16*K, 20*K, 0xFFFFFFFF, 1, "%d", (int)ceilf(ct/TV[tempoSel]));
                if (!ma) textf(a+z/2, b+z-19*K, 13*K, 0xFFFF9070, 1, "poz. %d", i ? POZ2+1 : 2);
                if (over(a, b, z, z)) tipU(TL(zd.n), TL(zd.d));
                if (k && moj && ma && mode == 1) {
                    if (zd.zas>0 && ct <= 0) zdS = i;
                    else zdolSel(i, hu->p);
                }
            } else if (i<(int)kq.size()) {
                Q&q = kq[i];
                bool k = pole(a, b, z, z, q.ic, 1, q.t<0 && q.pr >= 1, q.pr);
                if (i == 3 && kq.size()>4) textf(a+z-7*K, b+z-20*K, 16*K, 0xFFFFE070, 2, "+%d", (int)kq.size()-4);
                if (over(a, b, z, z)) tipU(TL(q.n), TL(q.t<0 && q.pr >= 1 ? "Gotowy: kliknij i wskaż miejsce" : "Kliknij, aby anulować"));
                if (k) {
                    if (q.t >= 0) zlecA(net::R_ODSZKOL, q.t, wy);
                    else if (q.pr >= 1) placing = 1, plB = W.B[wy].bJob;
                    else zlecA(net::R_COFNIJH, wy);
                }
            } else pole(a, b, z, z, -1, 0);
        }
        if (over(px, Y, PZ, PZ) && one >= 0) {
            char s[120] = "";
            if (hu) sprintf(s, TL("Aura +%d%% at. +%d%% obr."), auraA(hu->type), auraO(hu->type));
            else if (aa+ao) sprintf(s, TL("+%d%% ataku, +%d%% obr."), aa/cnt, ao/cnt);
            tipU(TL(nm), s);
        }
    }
    Y += PZ+4*K;
    // zycie, a pod nim jedna linia opisu
    if (cnt && !fb) {
        bool br = barM>0;
        pasek(X, Y, M, (br ? 11 : 17)*K, hp/(float)std::max(1, mhp), tBarH);
        if (br) pasek(X, Y+10*K, M, 9*K, barS/barM, tBarN);
        if (!br) textf(X+M/2, Y+1*K, 14*K, 0xFFFFF0E0, 1, "%d / %d", hp, mhp);
    } else pasek(X, Y, M, 17*K, fb ? fb->own == NEU ? fb->zaj : 1 : 0, tBarM);
    Y += 20*K;
    std::string o1;
    unsigned oc = 0xFFD8CCB0;
    if (fb && fb->type == XAR) {
        int st = W.straz();
        if (fb->own == NEU && st) sprintf(t, TL("Straż: %d"), st), o1 = t;
        else o1 = TL(fb->own == me ? "Należy do Ciebie" : fb->own == NEU ? "Niczyj" : "Trzyma ją wróg");
        oc = fb->own == me ? 0xFFA0E0A0 : 0xFFFFB070;
    } else if (fb) {
        int os = -1;
        for (auto&q : W.OS)
            if (q.fl && W.gb(q.fl) == fb) os = q.stan ? 0 : W.osadaIle(q);
        if (os>0) sprintf(t, TL("Garnizon: %d"), os), o1 = t;
        else if (os == 0 && fb->own == me) sprintf(t, TL("+%d rudy i +%d drewna na minutę"), World::OSDR*4, World::OSDD*4), o1 = t;
        else o1 = TL(fb->own == me ? "Strefa budowy" : fb->own == NEU ? "Przejmij wojskiem" : "Posterunek wroga");
        oc = fb->own == me ? 0xFFA0E0A0 : 0xFFFFB070;
    } else if (db && db->type == GNI) o1 = TL("Zniszcz je dla rudy");
    else if (db && db->own == me && db->type == DOM) sprintf(t, TL("Limit populacji +%d"), db->lvl ? DOMP*3 : DOMP), o1 = t;
    else if (db && db->own == me && db->type == KOP) {  // cecha kopalni frakcji
        if (p.fac == 1) sprintf(t, TL("Magowie: +%d rudy/min"), CECHN), o1 = t;
        else o1 = TL(p.fac == 0 ? "Strażnicy bronią kopalni" : p.fac == 2 ? "Ziele: szybszy marsz z rudą" : "Niewolnicy: +2 kopaczy");
    }
    else if (db && db->own == me && db->type == HQ && db->lvl && p.fac<3) {
        if (p.fac == 1) sprintf(t, TL("Obrażenia +%d%%"), int(UND*100+.5f)*db->lvl);
        else if (p.fac == 2) sprintf(t, TL("Bariera +%d%%"), int(BARP*100+.5f)*db->lvl);
        else sprintf(t, TL("Król/min: %d/%d"), KROLR*db->lvl, KROLD*db->lvl);
        o1 = t;
    } else if (cnt>1 && odd == 1)
        for (int q : sel)
            if (auto*uu = W.gu(q))
                if (uu->dow && uu->kto) sprintf(t, TL("Dowódca: %s"), TL(imieU(*uu))), o1 = t;
    if (o1.empty() && aa+ao && cnt) sprintf(t, TL("+%d%% ataku, +%d%% obr."), aa/cnt, ao/cnt), o1 = t;
    if (!o1.empty()) text(X+M/2, Y, o1.c_str(), mies(o1.c_str(), 15*K, M), oc, 1);
    Y += 19*K;
    // ulepszenia: poziom oddzialu, ulepszenie budynku i badania, ktore go dotycza
    float uw = (M-8*K)/3, uh = 60*K;
    int n = 0;
    auto miej = [&] {return X+(n++)*(uw+4*K);};
    if (pu >= 0 && kosR(W.U[pu].type)+kosD(W.U[pu].type) && W.U[pu].zycie <= 0) {
        const Unit&u = W.U[pu];
        int m = pozM(u.type), a = u.poz ? progX(u.type, u.poz-1) : 0, b = u.poz<m ? progX(u.type, u.poz) : 0;
        float x = miej(), f = b ? std::max(0.f, std::min(1.f, (u.xp-a)/(float)std::max(1, b-a))) : 1;
        rect(x+2*K, Y+2*K, uw-4*K, uh-4*K, 0xC0060504);
        tile(over(x, Y, uw, uh) ? tSlotH : tSlot, x, Y, uw, uh, 0, 0, 1, 1, 0xFFFFFFFF);
        textf(x+uw/2, Y+9*K, 14*K, 0xFFFFE8B0, 1, "Poziom %d", u.poz+1);
        float zw = znakiPoz(-1, 0, 15*K, u.poz+1), s = std::min(15*K, 15*K*(uw-16*K)/zw);
        znakiPoz(x+(uw-zw*s/(15*K))/2, Y+25*K, s, u.poz+1);
        rect(x+9*K, Y+44*K, uw-18*K, 7*K, 0xFF14100C);
        rect(x+9*K, Y+44*K, (uw-18*K)*f, 7*K, 0xFFD8A040);
        frame(x+9*K, Y+44*K, uw-18*K, 7*K, 0xFF5C4B36);
        if (over(x, Y, uw, uh)) {
            char s1[80], s2[80];
            if (b) sprintf(s1, TL("Doświadczenie: %d z %d"), u.xp, b);
            else strcpy(s1, TL("Najwyższy poziom"));
            sprintf(s2, TL("+%d%% obrażeń i zdrowia"), int(pozB(u.type)*100*u.poz+.5f));
            tipU(s1, s2);
        }
    }
    if (db && db->own == me && W.mozeUl(*db)) {
        const bool rob = db->type == KOP || db->type == LES;
        auto trwa = [&](int k) {  // chaty, kopalnie i lesniczowki ulepszaja sie razem: postep moze isc w innym budynku
            const Bld*r = 0;
            for (auto&b : W.B)
                if (b.on && b.own == me && b.ul >= 0 && b.ulk == k && (&b == db || (ogolny(b.type) && b.type == db->type))) r = &b;
            return r;
        };
        const Bld*wt = trwa(0);
        const bool hq = db->type == HQ, trw = db->ul >= 0, tr = wt, m = db->lvl >= W.ulMax(*db);
        const int cr = W.ulR(*db), cd = W.ulD(*db);
        const float post = wt ? std::min(1.f, wt->ul/W.ulT(*wt)) : -1;
        float x = miej();
        const int ic = !rob ? rozkazIk(6) : db->type == KOP && !db->lvl ? 940 : 941;
        bool k = pole(x, Y, uw, uh, ic, !m, m, tr ? post : -1, skNaz(KLW[SK_ULEPSZ]).c_str());
        if (tr) textf(x+uw/2, Y+20*K, 19*K, 0xFFFFFFFF, 1, "%d%%", int(post*100));
        else if (W.ulMax(*db)>1) textf(x+uw-7*K, Y+uh-20*K, 15*K, 0xFFFFE070, 2, "%d/%d", db->lvl, W.ulMax(*db));
        if (over(x, Y, uw, uh) && rob) {
            char o[120];
            const bool kop = db->type == KOP;
            sprintf(o, TL(kop ? "Kopacze przyniosą +%d%% rudy z kursu" : "Leśnicy przyniosą +%d%% drewna z kursu"),
                WORP[p.fac&3]*std::min(db->lvl+1, KOPU));
            tipU(TL(!kop ? "Skrzynie na drewno" : db->lvl ? "Wielkie skrzynie" : "Większe skrzynie"), o, m || trw || tr ? -1 : cr, cd);
        } else if (over(x, Y, uw, uh))
            tipU(TL(m ? "Ulepszona" : fb ? "Zbuduj twierdzę" : "Ulepsz budynek"), TL(m && hq ? "" : fb ? "Kwatera w miejscu flagi"
                : db->type == WIE ? (p.fac == 3 ? "Szaman razi grupy wrogów" : p.fac == 2 ? "Guru razi grupy wrogów"
                : "Mag razi grupy wrogów") : db->type == SUP ? "Możesz wezwać przywódcę" : hq ? (p.fac == 1
                ? "+10% obrażeń całego wojska" : p.fac == 0 ? "Stałe dostawy króla i szybsze szkolenie" : p.fac == 2
                ? "Magiczna bariera całego wojska" : "+6 kopaczy") : "Każda chata: limit populacji +30 zamiast +10"), m || trw || tr ? -1 : cr, cd);
        if (k && !trw && !tr && !m) zlecA(net::R_ULEPSZ, sel[0]&0xFFF);
        for (int d = 1; d<3; d++) {  // dodatkowe ulepszenia kopalni i chaty lesniczego
            if (!W.jestDod(*db, d)) continue;
            const Bld*wd = trwa(d);
            const bool jest = db->dod>>d&1, tenT = wd, kop = db->type == KOP;
            const float post = wd ? std::min(1.f, wd->ul/W.ulT(*wd)) : -1;
            x = miej();
            const bool kl = pole(x, Y, uw, uh, !kop ? 943 : d == 1 ? uic(p.fac, WORK) : 942, !jest, jest, tenT ? post : -1);
            if (tenT) textf(x+uw/2, Y+20*K, 19*K, 0xFFFFFFFF, 1, "%d%%", int(post*100));
            if (over(x, Y, uw, uh))
                tipU(TL(!kop ? "Szkółka leśna" : d == 1 ? "Dodatkowi kopacze" : "Lepsze kilofy"), TL(!kop
                    ? "Sadzonki wokół chat rosną dwa razy szybciej" : d == 1 ? "+2 kopaczy w każdej kopalni"
                    : "Kopacze dwa razy szybciej odkuwają rudę"), jest || trw || tenT ? -1 : W.dodR(*db, d), W.dodD(*db, d));
            if (kl && !trw && !tenT && !jest) {
                net::Roz q;
                q.typ = net::R_ULEPSZ;
                q.a = sel[0]&0xFFF;
                q.b = d+1;
                zlec(q);
            }
        }
    }
    if (db && db->own == me && db->type == HQ && !W.BEZM && p.fac != 3) {  // mury obronne wokol strefy budowy
        int cr, cd;
        W.murKoszt(sel[0]&0xFFF, cr, cd);
        bool tr = db->murT >= 0, m = !tr && !cr;
        float x = miej(), f = tr ? std::min(1.f, db->murT/db->mcd) : -1;
        bool k = pole(x, Y, uw, uh, bic(p.fac, MUR), !m, m, f);
        if (tr) textf(x+uw/2, Y+20*K, 19*K, 0xFFFFFFFF, 1, "%d%%", int(f*100));
        if (over(x, Y, uw, uh))
            tipU(TL(m ? "Mury stoją" : cr<World::MURK ? "Napraw mury" : "Mury obronne"),
                TL("Bramy dla swoich, baszty i strzelcy na murach"), m || tr ? -1 : cr, cd);
        if (k && !tr && !m) {
            net::Roz q;
            q.typ = net::R_ULEPSZ;
            q.a = sel[0]&0xFFF;
            q.b = 1;
            zlec(q);
        }
    }
    if (db && db->own == me && db->type == MUR && !W.BEZM) {  // odcinek muru w brame, sasiednie w baszty
        int m[3];
        const int co = W.mozeBrama(me, sel[0]&0xFFF, m);
        float x = miej();
        bool k = pole(x, Y, uw, uh, bic(p.fac, BRA), !co, 0, -1);
        if (over(x, Y, uw, uh))
            tipU(TL("Zamień w bramę"), TL(co == 1 ? "Po obu stronach muszą stać odcinki muru" : co ? "Przejście jest zastawione"
                : "Sąsiednie odcinki muru staną się basztami"), World::BRMR, World::BRMD);
        if (k && !co) {
            net::Roz q;
            q.typ = net::R_ULEPSZ;
            q.a = sel[0]&0xFFF;
            q.b = 4;
            zlec(q);
        }
    }
    auto bad = [&](int k) {
        if (n>2 || !W.upFr(me, k)) return;
        bool m = p.upM[k], tr = p.upT[k] >= 0 && !m;
        float x = miej();
        int st = k<UP_BRON || k >= UP_HARACZ ? 0 : W.upSt(me, k<UP_PANC ? UP_BRON : UP_PANC);
        bool l = pole(x, Y, uw, uh, ulIk(k), W.upOk(me, k) || m || tr, m, tr ? p.upT[k]/UPS[k].time : -1);
        if (tr) textf(x+uw/2, Y+20*K, 19*K, 0xFFFFFFFF, 1, "%d%%", int(p.upT[k]/UPS[k].time*100));
        else if (k >= UP_BRON && k<UP_HARACZ) textf(x+uw-7*K, Y+uh-20*K, 15*K, 0xFFFFE070, 2, "%d/3", st);
        if (over(x, Y, uw, uh))
            tipU(TL(UPS[k].n), TL(!m && !tr && !W.upOk(me, k) ? ulWym(k) : UPS[k].d), m || tr ? -1 : UPS[k].ore, UPS[k].wood);
        if (l && W.upOk(me, k)) zlecA(net::R_BADAJ, k);
    };
    {
        bool ko = 0, bz = 0, go = 0, ku = 0;
        for (int s : sel) {
            if (auto*u = W.gu(s)) {
                if (u->own == me) ko |= u->type == KATA, bz |= u->type == HERO0, go |= u->type == GOMEZ || u->type == LORD;
            } else if (auto*b = W.gb(s))
                if (b->own == me) ko |= b->type == KOS, bz |= b->type == HQ, go |= b->type == SUP, ku |= b->type == KUZ;
        }
        if (ko) bad(UP_AMUN);
        if (bz) bad(UP_RUNY), bad(UP_URI), bad(UP_WYTRW);
        if (go) bad(UP_MAGN);
        if (ku) bad(W.upNast(me, UP_BRON)), bad(W.upNast(me, UP_PANC)), bad(p.fac == 3 && p.upM[UP_FURIA] ? int(UP_GLAZY) : UP_HARACZ+p.fac);
    }
    while (n<3) pole(miej(), Y, uw, uh, -1, 0);
    Y += uh+5*K;
    // pasek rozkazow
    static const char*RN[6] = {"Idź i walcz", "Zatrzymaj oddział", "Patrol", "Kolejka rozkazów", "Trzymaj pozycję",
        "Walcz swobodnie"}, *RO[6] = {"Wskaż miejsce: wojsko bije wszystko po drodze", "Przerywa marsz, atak, patrol i kolejkę",
        "Wskaż miejsce: oddział chodzi tam i z powrotem", "Kolejne rozkazy dopisują się jeden po drugim",
        "Bije tylko tych, których dosięga, i nie goni", "Rusza na wrogów, których zobaczy w pobliżu"};
    static const int RK[6] = {SK_WALKA, SK_STOJ, SK_PATROL, SK_KOLEJKA, SK_POZYCJA, SK_SWOBODA};
    float rw = (M-6*K)/3, rh = 45*K;
    for (int i = 0; i<6; i++) {
        float x = X+i%3*(rw+3*K), Y1 = Y+i/3*(rh+2*K);
        bool ok = zol>0 && !powt && !cfgSpec, on = ok && (i == 0 ? amoveMode == 1 : i == 2 ? amoveMode == 2 : i == 3
            ? kolM || (keyD[VK_SHIFT] && moje) : i == 4 ? trz*2>zol : i == 5 ? trz*2 <= zol : 0);
        bool k = pole(x, Y1, rw, rh, rozkazIk(i), ok, on);
        if (over(x, Y1, rw, rh))
            tipU(std::string(TL(RN[i]))+" ["+(i == 3 ? "Shift, " : "")+skNaz(KLW[RK[i]])+"]", TL(RO[i]));
        if (k && ok) wydaj(i);
    }
}

// rozkaz z paska albo z klawisza
static void wydaj(int i) {
    int n = 0;
    for (int r : sel)
        if (auto*u = W.gu(r)) n += u->own == me && u->type != WORK;
    if (!n || powt || cfgSpec) return;
    if (i == 0) amoveMode = amoveMode == 1 ? 0 : 1;
    else if (i == 2) amoveMode = amoveMode == 2 ? 0 : 2;
    else if (i == 3) kolM = !kolM;
    else rozkazTrz(i == 1 ? 0 : i == 4 ? 1 : 2), kolM = 0, amoveMode = 0;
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
        if (o) tip1 = std::string(TL(TN[i]))+" ["+skNaz(KLW[SK_Z1+i])+"]";
        if (click(X, y, bw, bw)) tab = i;
    }
    y += bw+6*K;
    int wy = -1;
    if (sel.size() == 1)
        if (auto*q = W.gb(sel[0]))
            if (q->own == me) wy = sel[0]&0xFFF;  // zaznaczony wlasny budynek pracuje na wlasnej kolejce
    static const char*OU[] = {0, "Dobrzy na wilki i dzikie stwory, uważaj na strażników", "Dobrzy na strażników i magnatów, uważaj na wilki", "Dobre na magów i łuczników, uważaj na zwiadowców",
        "Dobrzy na zwiadowców, uważaj na łuczników i magnatów", "Dobrzy na strażników, magów i golemy, uważaj na łuczników", "Ranią obszarowo i leczą oddziały, uważaj na wilki i magnatów",
        "Dobre na budynki, podpalają i spowalniają, uważaj na magnatów"};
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
            ? "Przyzywa elitarną straż na stałe" : t == SNI ? "Zdolnością przejmuje wojsko wroga"
            : "Mag i wojownik, przychodzą razem")) : t == KATA && ok
            ? std::string(TL("Bardzo daleki strzał, dobra na budynki, słaba na wojsko")) : t == TROLL && ok
            ? std::string(TL("Rozrzuca wojsko i kruszy budynki")) : t <= GOLEM && ok ? std::string(TL(OU[t]))
            : !W.has(me, b) ? std::string(TL("Wymaga: "))+TL(BN[p.fac][b]) : t >= HERO0 && !ok && !c
            ? std::string("Już w służbie") : t >= HERO0 ? TL("Aura: +")+std::to_string(auraA(t))+TL("% ataku, +")
            +std::to_string(auraO(t))+TL("% obrony") : std::string();
        slot(n++, x+pd, y, t == SATUR ? 199 : uic(p.fac, t),
            (t == SATUR ? std::string(TL("Saturas i Lee")) : ile(t)>1 ? std::string(TL(uname(p.fac, t)))
            +" ×"+std::to_string(W.ileW(p.fac, t)) : std::string(TL(uname(p.fac, t)))).c_str(), kosR(t), kosD(t), pr, c,
            ok || c, 0, d.c_str(), l, r);
        if (l && ok) zlecA(net::R_SZKOL, t, wy);
        if (r) zlecA(net::R_ODSZKOL, t, wy);
    };
    auto ul = [&](int k) {
        if (!W.upFr(me, k)) return;
        bool m = p.upM[k];
        slot(n++, x+pd, y, ulIk(k), UPS[k].n, UPS[k].ore, UPS[k].wood, p.upT[k] >= 0 && !m ? p.upT[k]/UPS[k].time : -1,
            0, W.upOk(me, k) || m || p.upT[k] >= 0, m, !m && p.upT[k]<0 && !W.upOk(me, k)
            ? ulWym(k) : UPS[k].d, l, r);
        if (l && W.upOk(me, k)) zlecA(net::R_BADAJ, k);
        if (r) zlecA(net::R_ODBADAJ, k);
    };
    auto bud = [&](int b) {
        int c = W.wBud(me, b), g = W.gotowa(me, b), wo = W.wolnaHQ(me, wy);
        bool mo = c || (b == SUP ? W.mozeSup(me) : b != KUZ || W.mozeKuz(me));
        float pr = -1;
        for (auto&h : W.B)
            if (h.on && h.own == me && h.bJob == b) pr = std::max(pr, std::min(1.f, h.bT/BD[b].time));
        std::string ds = mo ? std::string() : b == KUZ ? std::string(TL("Wymaga: "))+TL(BN[p.fac][KOS]) : W.mocWieza(me)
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
        ul(UP_WYTRW);
        if (W.has(me, KUZ)) ul(W.upNast(me, UP_BRON)), ul(W.upNast(me, UP_PANC)), ul(UP_HARACZ+p.fac), ul(UP_GLAZY);
    } else if (tab == 2) {
        for (int t = MAGE; t<DEMON; t++) unit(t);
        bud(SUP);
    } else {
        for (int c = 0; c<2; c++)
            for (int h = 0; h<NHE; h++)
                if (HF[h] == p.fac && HERO0+h != LEE && lider(HERO0+h) == (c == 1)) unit(HERO0+h);
        for (int k : {UP_RUNY, UP_URI, UP_MAGN}) ul(k);
    }
    dolPanel(x+pd, ms, wy);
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
static void command(V g, int t, bool am, bool pat = 0) {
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
                if (b->own == me && b->type != KOP && b->type != DOM && b->type != LES && b->type != WIE && b->type != KUZ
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
    q.p = en && !pat ? tp : g;
    q.c = pat ? 2 : keyD[VK_SHIFT] || kolM ? 1 : 0;
    if (pat) q.a = AMOVE, q.b = 0;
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

// kolejne miejsca z kolejki albo patrolu zaznaczonego oddzialu
static void podgladKolejki() {
    if (cfgSpec) return;
    std::vector<int>w;
    for (int r : sel) {
        Unit*u = W.gu(r);
        if (!u || u->own != me || !u->kol || std::find(w.begin(), w.end(), u->kol) != w.end()) continue;
        w.push_back(u->kol);
        for (auto&k : W.KO_) {
            if (k.id != u->kol) continue;
            unsigned c = k.pat ? 0xFF70C0FF : 0xFF90FF80;
            V o = k.pat ? k.k[k.n-1].g : u->goal;
            for (int i = 0; i<k.n; i++) {
                V g = k.k[i].g;
                float a, b, d, e;
                if (proj(OX()+o.x, 8, o.z, a, b) && proj(OX()+g.x, 8, g.z, d, e) && (a<VW-PW() || d<VW-PW()))
                    line(a, b, d, e, (c&0xFFFFFF)|0x90000000);
                krag(g, 90, k.k[i].ord == MOVE ? c : k.pat ? c : 0xFFFF7050, 4);
                o = g;
            }
        }
    }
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
