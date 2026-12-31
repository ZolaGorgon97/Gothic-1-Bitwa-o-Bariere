// lobby: wspolny ekran dla gry z komputerem i gry sieciowej
static std::string mpAdr;
static bool mpWcz = 0;
// wybor z trzech: rzad przyciskow
static const char*powodT(int p) {
    static const char*T[] = {"", "Inna wersja moda: zainstalujcie tę samą", "W tej grze nie ma wolnego miejsca",
        "Ten mecz już trwa", "Brak połączenia. Sprawdź adres i zaporę Windows.",
        "Zakładający grę zakończył połączenie", "Komputery policzyły mecz inaczej",
        "Wpisz adres IP, na przykład 26.12.34.56", "Gra jest już założona na tym komputerze",
        "Nie można już wrócić do tego meczu"};
    return T[p >= 0 && p<10 ? p : 0];
}

static void sekcja(float x, float y, float w, float h, const char*t) {
    rect(x, y, w, h, 0x90000000);
    frame(x, y, w, h, 0x70A08858, 1.5f*K);
    float z = 21*K, l = tw(t, z)+30*K;
    rect(x+18*K, y-12*K, l, 26*K, 0xFF14100C);
    frame(x+18*K, y-12*K, l, 26*K, 0x90A08858, 1.2f*K);
    text(x+18*K+l/2, y-11*K, t, z, 0xFFE8C890, 1);
}

// zakladanie gry i dolaczanie po adresie
static bool wyborR(float x, float y, float w, const char*const*t, int n, int&v, bool ed) {
    float b = (w-(n-1)*8*K)/n;
    bool zm = 0;
    for (int i = 0; i<n; i++)
        if (button(x+i*(b+8*K), y, b, 44*K, t[i], v == i) && ed && v != i) v = i, zm = 1;
    return zm;
}

static void wyslijWybor(int dr) {
    net::Zap z;
    z.b(facSel);
    z.b(dr);
    z.b(mojK);
    S.g.wyslij(net::M_WYBOR, z.s);
}

// karta opcji dodatkowych: lezy na ekranie potyczki; gosc widzi wybor zakladajacego, ale go nie zmienia
static bool opcKar = 0;
static void opcjeDod(bool gosc) {
    static const char*TN[2] = {"tak", "nie"}, *SN[SURN] = {"Skromne", "Zwykłe", "Duże", "Ogromne"},
        *LN_[LIMN] = {"100", "150", "200", "300", "400", "500"}, *MN_[MNON] = {"×1", "×2", "×3", "×4", "×5"};
    static const int SI_[SURN] = {1, 0, 2, 3}, LI_[LIMN] = {1, 2, 3, 0, 4, 5};
    const bool ed = !gosc, obr = trybSel == 2;
    Opcje o = opcO(gosc ? S.lb.bez : opcSel());
    float cx = VW*.5f, w = 1080*K, h = 700*K, x = cx-w/2, y = VH*.5f-h/2+16*K, lx = x+54*K, bx = x+400*K, bw = x+w-54*K-bx,
        ry = y+110*K;
    board(x, y, w, h);
    maska(cx, y-44*K, 150*K);
    naglowek(cx, y+30*K, w-120*K, "Opcje dodatkowe", 38*K, 0xFFFFE0A0);
    auto wiersz = [&](const char*n, const char*op, const char*const*t, int ile, int v) {
        rect(lx-14*K, ry, x+w-108*K-x+28*K, 82*K, 0x90000000);
        frame(lx-14*K, ry, x+w-108*K-x+28*K, 82*K, 0x60A08858, 1.2f*K);
        text(lx, ry+12*K, n, mies(n, 25*K, bx-lx-16*K), 0xFFFFE8A8);
        text(lx, ry+48*K, op, mies(op, 17*K, bx-lx-16*K), 0xFFB8A888);
        wyborR(bx, ry+19*K, bw, t, ile, v, ed);
        ry += 92*K;
        return v;
    };
    int m = wiersz("Mury", "Twierdze można otoczyć murem", TN, 2, o.bez&1),
        z = wiersz("Zadania dodatkowe", obr ? "W obronie zadań nie ma" : "Konwoje i wielkie potwory z nagrodą", TN, 2, obr ? 1 : o.bez>>1&1);
    char b[2][160];
    sprintf(b[0], TL("Każdy zaczyna z: %d rudy i %d drewna"), SURR[o.sur], SURD[o.sur]);
    int s = wiersz("Surowce na start", b[0], SN, SURN, int(std::find(SI_, SI_+SURN, o.sur)-SI_)),
        l = wiersz("Limit populacji", LIMV[o.lim]>300 ? "Najwięcej u gracza; komputer ma trzecią część" : "Najwięcej u gracza; komputer ma 100", LN_, LIMN, int(std::find(LI_, LI_+LIMN, o.lim)-LI_)),
        n = wiersz("Liczebność oddziałów", o.mno>1 ? "Cena bez zmian. Wymaga mocnego komputera" : "Cena i miejsce w populacji bez zmian", MN_, MNON, o.mno);
    if (ed) {
        bezMur = m;
        if (!obr) bezZad = z;
        surSel = SI_[s], limSel = LI_[l], mnoSel = n;
    }
    float dy = y+h-82*K;
    if (ed && pozycja(cx+240*K, dy, "Przywróć domyślne", 28*K, 72)) bezMur = bezZad = surSel = limSel = mnoSel = 0;
    if (pozycja(ed ? cx-240*K : cx, dy, "Gotowe", 32*K, 71) || hit(VK_ESCAPE)) opcKar = 0;
}

static void lobby(bool siec) {
    if (siec && S.rola == net::GOSC && S.kampM) {
        kampGosc();
        return;
    }
    if (siec && S.zZap) {
        lobbyZapisu();
        return;
    }
    float K0 = K;
    K *= std::min(1.f, VW/(1440*K));
    struct KP{float v; ~KP() {K = v;}}kp{K0};
    bool gosc = siec && S.rola == net::GOSC, ed = !gosc;
    if (opcKar) {
        if (gosc) trybSel = S.lb.tryb;
        opcjeDod(gosc);
        if (siec && !gosc) mpWyslij();
        return;
    }
    int np, mapa = mapSel;
    if (gosc) {
        mapa = net::mapaZ(S.lb.mapa);
        if (mapa<0) mapa = 0;
        trybSel = S.lb.tryb;
    }
    np = MP[mapa];
    int ja = gosc ? S.slot : 0;
    if (palS >= np || (gosc && palS >= 0 && palS != ja) || (trybSel == 2 && !siec)) palS = -1;
    static float palX = 0, palY = 0;
    static_assert(sizeof PAL/4 == net::NKOL, "kolory");
    auto kolor = [&](int i) {return siec ? (int)S.lb.s[i].kol : kolSel[i];};
    auto zajety = [&](int k) {
        if (siec)
            for (int i = 0; i<np; i++)
                if (i != palS && S.lb.s[i].czlowiek && S.lb.s[i].kol == k) return 1;
        return 0;
    };
    const float pq = 46*K, pg = 6*K, pW = 7*pq+8*pg, pH = 2*pq+3*pg;
    if (palS >= 0 && lb && !plb) {
        for (int k = 0; k<net::NKOL; k++)
            if (over(palX+pg+k%7*(pq+pg), palY+pg+k/7*(pq+pg), pq, pq) && !zajety(k)) {
                kolZmien(palS == ja ? 0 : palS, k);
                if (palS == ja)
                    WritePrivateProfileStringA("OPCJE", "kolor", std::to_string(k).c_str(), (SYS+OPLIK()).c_str());
            }
        palS = -1;
        plb = 1;
    }  /* paleta lapie klikniecie przed reszta ekranu */
    int diff = gosc ? S.lb.diff : diffSel, tempo = gosc ? S.lb.tempo : tempoSel;
    float cx = VW*.5f, w = 1360*K, h = 858*K, x = cx-w/2, y = VH*.5f-h/2+16*K;
    board(x, y, w, h);
    maska(cx, y-44*K, 150*K);  // --- lewa strona: mapa i zasady
    naglowek(cx, y+30*K, w-120*K, siec ? "Multiplayer" : "Potyczka", 38*K, 0xFFFFE0A0);
    float lx = x+44*K, lw = 500*K, ly = y+104*K;
    sekcja(lx, ly, lw, 392*K, "Mapa");
    {
        float z = (NMAP>7 ? 226 : 286)*K, mx0 = lx+18*K, my0 = ly+26*K;
        rect(mx0, my0, z, z, 0xFF060504);
        bool obca = gosc && net::mapaZ(S.lb.mapa)<0;  // wlasna mapa zakladajacego, ktorej tu jeszcze nie ma
        static std::string oN;
        static unsigned oH = 0;
        if (obca && oH != S.mapaOdH) {
            EdM m;
            oH = S.mapaOdH;
            oN = eZTekstu(S.mapaOd, m) ? m.naz.substr(0, 40) : "";
        }
        const char*nm = !obca ? MN[mapa] : oN.empty() || S.mapaOdH != S.lb.mapa ? "?" : oN.c_str();
        if (obca) text(mx0+z/2, my0+z/2-50*K, "?", 100*K, 0xFFA89878, 1);
        else icon(IM_(mapa), mx0+8*K, my0+8*K, z-16*K);
        nine(tSlot, mx0, my0, z, z, .3f, 34*K);
        float tx = mx0+z+18*K, tw0 = lx+lw-14*K-tx;
        float s = mies(nm, 30*K, tw0);
        text(tx, my0+4*K, nm, s, 0xFFFFE8A8);
        if (!obca) textf(tx, my0+42*K, 20*K, 0xFFD0C0A0, 0, "%d graczy", np);
        if (!obca) {
            int a = MS[mapa];
            const char*r = a <= 20000 ? "Mała mapa" : a <= 26000 ? "Średnia mapa" : a <= 36000 ? "Duża mapa"
                : "Ogromna mapa";
            text(tx, my0+68*K, r, 20*K, 0xFFA89878);
        }
        for (int i = 0; i<np; i++) {
            int fr = gosc ? S.lb.s[i].fac : i ? siec && i<S.ludzi() ? S.lb.s[i].fac : enemySel[i-1] : facSel;
            icon(IKFL+fr, tx+i%4*38*K, my0+(104+i/4*42)*K, 36*K);
        }
        const int NK = NMAP>7 ? std::max(6, (NMAP+1)/2) : 7;
        float q = std::min(56*K, (lw-36*K)/NK-6*K), gx = lx+18*K, g0 = my0+z+(NMAP>7 ? 10 : 8)*K;
        for (int i = 0; i<NMAP; i++) {
            float X = gx+i%NK*(q+6*K), gy = g0+i/NK*(q+5*K);
            bool on = i == mapa && !obca, o = ed && over(X, gy, q, q);
            rect(X, gy, q, q, 0xFF060504);
            icon(IM_(i), X+3*K, gy+3*K, q-6*K, on || o ? 0xFFFFFFFF : 0xFF908C84);
            frame(X, gy, q, q, on ? 0xFFFFC850 : o ? 0xFFD0B070 : 0xFF504838, on ? 3*K : 1.5f*K);
            if (ed && click(X, gy, q, q) && !(siec && MP[i]<S.ludzi())) mapSel = mapa = i;
        }
        np = MP[mapa];
    }
    ly += 418*K;
    static const char*TG[3] = {"Zniszcz wroga", "Władca Wieży", "Obrona"},
        *OG[3] = {"Zniszcz wszystkie bazy wrogów", "Zajmij Wieżę Xardasa i utrzymaj ją 8 minut",
        "Odeprzyj szesnaście fal stworów"}, *D[3] = {"Łatwy", "Normalny", "Trudny"},
        *TT[3] = {"Wolne", "Normalne", "Szybkie"};
    sekcja(lx, ly, lw, 106*K, "Tryb gry");
    wyborR(lx+14*K, ly+22*K, lw-28*K, TG, 3, trybSel, ed);
    text(lx+lw/2, ly+74*K, OG[trybSel], mies(OG[trybSel], 19*K, lw-30*K), 0xFFC8B890, 1);
    ly += 130*K;
    // --- zasady: trudnosc, tempo, a reszta na karcie opcji dodatkowych
    sekcja(lx, ly, lw, 126*K, "Zasady meczu");
    {
        float pw = (lw-38*K)/2;
        auto zas = [&](int i, const char*wz, const char*war) {
            char t[120];
            sprintf(t, TL(wz), TL(war));
            return button(lx+14*K+i%2*(pw+10*K), ly+20*K+i/2*50*K, pw, 44*K, t) && ed;
        };
        if (zas(0, "Poziom: %s", D[diff])) diffSel = (diffSel+1)%3;
        if (zas(1, "Tempo: %s", TT[tempo])) tempoSel = (tempoSel+1)%3;
        const int op = gosc ? S.lb.bez : opcSel();
        if (button(lx+14*K, ly+70*K, lw-28*K, 44*K, op ? "Opcje dodatkowe (zmienione)" : "Opcje dodatkowe", op != 0)) opcKar = 1;
    }
    // --- prawa strona: gracze i frakcja
    float rx = lx+lw+28*K, rw = x+w-44*K-rx, ry = y+104*K;
    bool jedna = 0;
    if (trybSel == 2) {
        sekcja(rx, ry, rw, 318*K, siec ? "Wspólna obrona" : "Fale stworów");
        static const int FT[9] = {KRETO, SCIER, GOBL, ZEB, PELZ, PELW, BRZY, ORKN, SNI};
        float q = 118*K, g = (rw-40*K-5*q)/4;
        if (siec) {  // obok fal takze gracze, ktorzy bronia sie razem
            q = 56*K;
            g = (rw-40*K-9*q)/8;
            for (int i = 0; i<np && i<8; i++) {
                bool czl = gosc ? S.lb.s[i].czlowiek : i<S.ludzi(), to = i == ja;
                float W0 = (rw-38*K)/2, X = rx+14*K+i%2*(W0+10*K), Y = ry+104*K+i/2*50*K;
                rect(X, Y, W0, 46*K, to ? 0xD0301A0E : 0xC0100C09);
                frame(X, Y, W0, 46*K, to ? 0xFFC08838 : 0xFF40382C, 1.2f*K);
                if (!czl) {
                    text(X+W0/2, Y+14*K, "wolne miejsce", 17*K, 0xFF908468, 1);
                    continue;
                }
                rect(X+3*K, Y+4*K, 24*K, 38*K, PAL[kolor(i)]);
                if (to) {
                    frame(X+2*K, Y+3*K, 26*K, 40*K, over(X, Y, 30*K, 46*K) ? 0xFFFFE8A8 : 0xFF6A5A40, 1.5f*K);
                    if (click(X, Y, 30*K, 46*K)) palS = i, palX = X+34*K, palY = std::min(Y, y+h-pH-40*K), plb = 1;
                }
                int fr = i == ja ? facSel : S.lb.s[i].fac;
                icon(IKFL+fr, X+34*K, Y+4*K, 38*K);
                std::string t = (to && nikS(i).empty() ? std::string(TL("Ty")) : nikGr(i))+": "+TL(FN[fr]);
                text(X+80*K, Y+12*K, t.c_str(), mies(t.c_str(), 20*K, W0-90*K), to ? 0xFFFFE8A8 : 0xFFB8E0FF);
            }
        }
        for (int i = 0; i<9; i++) {
            int r = siec ? 0 : i/5, k = siec ? i : i%5;
            float X = rx+20*K+k*(q+g)+(r ? (q+g)/2 : 0), Y = ry+30*K+r*(q+18*K);
            rect(X, Y, q, q, 0xFF0A0806);
            icon(uic(3, FT[i]), X+6*K, Y+6*K, q-12*K);
            nine(tSlot, X, Y, q, q, .3f, 24*K, i == 8 ? 0xFFFFB0A0 : 0xFFFFFFFF);
        }
    } else {
        sekcja(rx, ry, rw, 318*K, np>2 ? "Gracze i drużyny" : "Gracze");
        static const char*DN[5] = {"-", "1", "2", "3", "4"};
        int tm[GRM];
        for (int i = 0; i<np; i++)
            tm[i] = np<3 ? 0 : gosc || (siec && i && i<S.ludzi()) ? S.lb.s[i].team : teamSel[i];
        jedna = tm[0]>0;
        for (int i = 1; i<np; i++) jedna &= tm[i] == tm[0];
        float hh = 68*K;
        bool dwie = np>4;
        for (int i = 0; i<np; i++) {
            int wi = dwie ? (np+1)/2 : np;
            float W0 = dwie ? (rw-38*K)/2 : rw-28*K, Y = ry+22*K+i%wi*(hh+5*K), X = rx+14*K+i/wi*(W0+10*K);
            bool czl = gosc ? S.lb.s[i].czlowiek : siec ? i<S.ludzi() : !i, to = i == ja, zmF = to || (!czl && ed);
            int fr = gosc || (siec && czl && i) ? S.lb.s[i].fac : i ? enemySel[i-1] : facSel;
            float B = np>2 ? 64*K : 0;
            bool o = zmF && over(X+30*K, Y, W0-B-30*K, hh);
            rect(X, Y, W0, hh, to ? 0xD0301A0E : o ? 0xD0201812 : 0xC0100C09);
            icon(bic(fr, HQ), X+36*K, Y+3*K, hh-6*K, 0xFFFFFFFF);
            {
                bool ko = zmF && over(X, Y, 30*K, hh);
                rect(X, Y, 30*K, hh, 0xFF0A0806);
                rect(X+4*K, Y+5*K, 22*K, hh-10*K, PAL[kolor(i)]);
                if (zmF) frame(X+3*K, Y+4*K, 24*K, hh-8*K, ko ? 0xFFFFE8A8 : 0xFF6A5A40, ko ? 2.5f*K : 1.2f*K);
                if (zmF && click(X, Y, 30*K, hh)) {
                    palS = i;
                    palX = X+34*K;
                    palY = std::min(Y, y+h-pH-40*K);
                    plb = 1;
                }
            }
            frame(X, Y, W0, hh, to ? 0xFFC08838 : o ? 0xFF907848 : 0xFF40382C, to ? 2*K : 1.2f*K);
            icon(IKFL+fr, X+102*K, Y+11*K, 46*K);
            std::string g = !to && !czl ? std::string(TL("Komputer")) : to && nikS(i).empty() ? std::string(TL("Ty")) : nikGr(i);
            text(X+156*K, Y+8*K, g.c_str(), mies(g.c_str(), 25*K, W0-B-160*K), to ? 0xFFFFE8A8 : czl ? 0xFFB8E0FF : 0xFFE0CCA0);
            text(X+156*K, Y+38*K, FN[fr], mies(FN[fr], 19*K, W0-B-160*K), 0xFFB8A888);
            if (dwie) ;
            else if (siec && !czl) {
                const char*q = "wolne miejsce";
                text(X+W0-B-16*K-tw(q, 17*K), Y+25*K, q, 17*K, 0xFF908468);
            } else if (o) {
                const char*q = "kliknij, aby zmienić";
                text(X+W0-B-16*K-tw(q, 17*K), Y+25*K, q, 17*K, 0xFFD0B070);
            }
            if (zmF && click(X+30*K, Y, W0-B-30*K, hh)) {
                if (to) {
                    facSel = (facSel+1)%4;
                } else enemySel[i-1] = (fr+1)%4;
            }
            if (np>2) {
                bool mg = to || (!czl && ed);
                if (button(X+W0-58*K, Y+9*K, 50*K, 50*K, DN[tm[i]], tm[i]>0) && mg)
                    teamSel[to ? 0 : i] = (tm[i]+1)%druzyn(np);
            }
        }
        const char*u = np<3 ? (siec ? "Pusty fotel zajmie komputer" : "Frakcję wroga zmienisz kliknięciem") : jedna
            ? "Wszyscy są w jednej drużynie: zmień numer" : "Ten sam numer oznacza sojusz, kreska grę samemu";
        text(rx+rw/2, ry+318*K-(np>3 && np != 5 && np != 6 ? 0 : 26)*K+(np>3 && np != 5 && np != 6 ? 3*K : 0), u,
            17*K, jedna ? 0xFFFF7060 : 0xFFA89878, 1);
    }
    ry += 352*K;
    sekcja(rx, ry, rw, 226*K, "Twoja frakcja");
    {
        float b = (rw-28*K-3*10*K)/4;
        for (int i = 0; i<4; i++)
            if (karta(rx+14*K+i*(b+10*K), ry+22*K, b, 192*K, bic(i, HQ), FN[i], facSel == i, IKFL+i)) facSel = i;
    }  // --- dol: siec i przyciski
    float dy = y+h-82*K;
    if (siec) {
        int bm = gosc ? -1 : S.bezMapy();
        static std::vector<std::string>ad;
        static DWORD at = 0;
        if (!gosc && GetTickCount()-at>5000) at = GetTickCount(), ad = net::adresy();
        std::string a;
        if (!gosc) {
            a = std::string(TL("Twój adres:"))+" ";
            for (size_t i = 0; i<ad.size() && i<3; i++) a += (i ? ",  " : "")+ad[i];
            if (ad.empty()) a += "?";
        } else a = TL("Połączono. Mecz zacznie zakładający grę.");
        if (bm>0) {
            char b[300];
            sprintf(b, TL("%s nie ma tej mapy: wybierz inną"), nikGr(bm).c_str());
            a = b;
        }
        bool brakM = gosc && net::mapaZ(S.lb.mapa)<0, maM = brakM && S.mapaOdH == S.lb.mapa && !S.mapaOd.empty();
        if (brakM) {
            bm = 1;
            a = TL(!maM ? "Nie masz tej mapy. Poczekaj na inną." : !jestEd() ? "Nie masz tej mapy ani edytora map."
                : "Nie masz tej mapy. Zbuduj ją (około minuty) i dołącz jeszcze raz.");
        }
        static const char*mKom = 0;
        if (!brakM) mKom = 0;
        if (mKom) a = TL(mKom);
        if (maM && jestEd() && pozycja(cx+330*K, dy-4*K, "Zbuduj mapę", 30*K, 6)) {
            int w = ePrzyjmij(S.mapaOd);
            lg("mapa od zakladajacego: %d", w);
            if (w == 1 && eBuduj()) {
                S.koniec();
                F(G(void*, 0x85E9E4), 0x14, int) = 1;
                return;
            }
            mKom = w ? "Nie udało się zapisać tej mapy." : "Brak wolnego miejsca. Wyczyść jedną mapę w edytorze.";
        }
        text(rx+rw/2, ry+240*K, a.c_str(), mies(a.c_str(), 21*K, rw), bm>0 ? 0xFFFF8070 : 0xFF90D0FF, 1);
        bool mozna = !gosc && S.ludzi()>1 && bm<0 && !jedna;
        if (!gosc && S.ludzi()<2) text(cx+330*K, dy+44*K, "Czekam, aż ktoś dołączy", 18*K, 0xFFA89878, 1);
        if (pozycja(cx-330*K, dy, gosc ? "Rozłącz" : "Zamknij grę", 30*K, 5) || hit(VK_ESCAPE)) {
            S.koniec();
            menuT = 4;
            return;
        }
        if (!gosc) {
            if (mozna && (pozycja(cx+330*K, dy-4*K, "Rozpocznij", 36*K, 6))) {
                mpWyslij();
                S.start(GetTickCount()|1);
                return;
            }
            mpWyslij();
        } else {
            static int of = -1, ot = -1, ok = -1;
            if (of != facSel || ot != teamSel[0] || ok != mojK || S.lb.s[ja].fac != facSel
                || S.lb.s[ja].team != (np<3 ? 0 : teamSel[0]%druzyn(np))) {
                static DWORD t = 0;
                if (of != facSel || ot != teamSel[0] || ok != mojK || GetTickCount()-t>700) {
                    t = GetTickCount();
                    of = facSel;
                    ot = teamSel[0];
                    ok = mojK;
                    wyslijWybor(np<3 ? 0 : teamSel[0]%druzyn(np));
                }
            }
        }
    } else {
        if (pozycja(cx-330*K, dy, "Wróć", 30*K, 5)) menuT = 0;
        if (!jedna && (pozycja(cx+330*K, dy-4*K, "Rozpocznij", 36*K, 6) || hit(VK_RETURN))) startGame();
    }
    if (palS >= 0) {
        if (palX <= 0) palX = rx+48*K, palY = y+130*K;
        rect(palX-3*K, palY-3*K, pW+6*K, pH+6*K, 0xFF000000);
        rect(palX, palY, pW, pH, 0xFF1A140C);
        frame(palX, palY, pW, pH, 0xFFC08838, 2*K);
        for (int k = 0; k<net::NKOL; k++) {
            float X = palX+pg+k%7*(pq+pg), Y = palY+pg+k/7*(pq+pg);
            bool z = zajety(k), o = !z && over(X, Y, pq, pq), t = kolor(palS) == k;
            rect(X, Y, pq, pq, z ? (PAL[k]&0xFFFFFF)|0x40000000 : PAL[k]);
            frame(X, Y, pq, pq, t || o ? 0xFFFFFFFF : 0xFF0A0806, t || o ? 3*K : 1.5f*K);
            if (z) text(X+pq/2, Y+8*K, "X", 26*K, 0xFFA89878, 1);
        }
    }
}

static bool powrotJest();
static void powrotDoMeczu();
static void mpMenu() {
    if (!mpWcz) {
        mpWcz = 1;
        char b[80];
        GetPrivateProfileStringA("OPCJE", "adres", "", b, 80, (SYS+OPLIK()).c_str());
        mpAdr = b;
    }
    float cx = VW*.5f, w = 720*K, h = 560*K, x = cx-w/2, y = VH*.5f-h/2;
    board(x, y, w, h);
    maska(cx, y-44*K, 150*K);
    naglowek(cx, y+30*K, w-100*K, "Multiplayer", 38*K, 0xFFFFE0A0);
    if (S.rola == net::GOSC) {
        if (S.laczy) {
            char b[120];
            sprintf(b, "%s", TL("Łączę..."));
            text(cx, y+230*K, b, 30*K, 0xFFFFE8B0, 1);
            text(cx, y+274*K, mpAdr.c_str(), 22*K, 0xFFB8A888, 1);
            if (pozycja(cx, y+h-90*K, "Anuluj", 28*K, 4) || hit(VK_ESCAPE)) S.koniec();
            return;
        }
        if (S.lb.mapa) menuT = 5;
        return;
    }
    float lx = x+40*K, lw = w-80*K, ly = y+110*K;
    sekcja(lx, ly, lw, 120*K, "Załóż grę");
    text(lx+20*K, ly+26*K, "Znajomy dołączy, wpisując Twój adres IP.",
        mies("Znajomy dołączy, wpisując Twój adres IP.", 20*K, lw-40*K), 0xFFC8B890);
    if (button(lx+lw/2+10*K, ly+60*K, 280*K, 48*K, "Wczytaj mecz z zapisu")) {
        menuT = 8;
        otworzPliki(2);
        return;
    }
    if (button(lx+lw/2-290*K, ly+60*K, 280*K, 48*K, "Załóż grę")) {
        if (S.zaloz()) {
            mpWyslij();
            menuT = 5;
            return;
        }
    }
    ly += 150*K;
    sekcja(lx, ly, lw, 172*K, "Dołącz do gry");
    text(lx+20*K, ly+24*K, "Adres IP zakładającego grę:", 20*K, 0xFFC8B890);
    float fw = lw-200*K;
    rect(lx+20*K, ly+54*K, fw, 44*K, 0xE0060504);
    frame(lx+20*K, ly+54*K, fw, 44*K, 0xFFA08858, 1.5f*K);
    text(lx+34*K, ly+62*K, (mpAdr+(GetTickCount()/450&1 ? "_" : "")).c_str(), 25*K, 0xFFFFF0C0);
    for (int c = '0'; c <= '9'; c++)
        if ((hit(c) || hit(VK_NUMPAD0+c-'0')) && !keyD[VK_CONTROL] && !keyD[VK_SHIFT] && mpAdr.size()<22)
            mpAdr += (char)c;
    if ((hit(VK_OEM_PERIOD) || hit(VK_DECIMAL) || hit(VK_OEM_COMMA)) && mpAdr.size()<22) mpAdr += '.';
    if (hit(VK_OEM_1) && keyD[VK_SHIFT] && mpAdr.size()<22) mpAdr += ':';
    if (hitR(VK_BACK) && !mpAdr.empty()) mpAdr.pop_back();
    if (button(lx+lw-164*K, ly+54*K, 144*K, 44*K, "Wklej") || (keyD[VK_CONTROL] && hit('V'))) {
        std::string a;
        for (char c : schowek())
            if ((c >= '0' && c <= '9') || c == '.' || c == ':') a += c;
        mpAdr = a.substr(0, 22);
    }
    if (button(lx+lw/2-140*K, ly+112*K, 280*K, 48*K, "Dołącz") || hit(VK_RETURN)) {
        if (S.dolacz(mpAdr)) WritePrivateProfileStringA("OPCJE", "adres", mpAdr.c_str(), (SYS+OPLIK()).c_str());
        return;
    }
    if (powrotJest() && button(cx-150*K, y+62*K, 300*K, 36*K, "Wróć do przerwanego meczu")) {
        powrotDoMeczu();
        return;
    }
    if (S.powod) {
        const char*t = powodT(S.powod);
        text(cx, ly+182*K, t, mies(t, 20*K, lw), 0xFFFF8070, 1);
    }
    if (pozycja(cx, y+h-78*K, "Wróć", 30*K, 5) || hit(VK_ESCAPE)) {
        S.powod = 0;
        menuT = 0;
    }
}
