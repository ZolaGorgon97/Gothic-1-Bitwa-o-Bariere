// ==========================================================================
// Menu, mgła wojny, moce i konsola
// Menu główne, pasek mocy po lewej i konsola.
// ==========================================================================
// mgla: poziome paski o wyrownanej przezroczystosci, liczone z punktu ziemi pod pikselem (w wierszu ekranu ziemia
// zmienia sie liniowo)
// pasek mocy po lewej: wspolne i frakcyjne, klawisze F1-F5
static void menu() {
    {
        static bool raz = 1;
        if (raz) {
            raz = 0;
            if (TST && cfgWalka == 61)
                menuT = 5, mapSel = getenv("WYGR") ? 0 : cfgMap, trybSel = 0, teamSel[0] = 1, S.zaloz(), probaZapisu();
            if (TST && cfgWalka == 64) menuT = 2, trybSel = 2, mapSel = 5;
            if (TST && cfgWalka == 62) menuT = 4, facSel = 3, teamSel[0] = 1, S.dolacz("127.0.0.1");
            if (TST && cfgWalka == 63) menuT = 4;
            if (TST && (cfgWalka == 50 || cfgWalka == 52))
                menuT = cfgWalka == 50 ? 2 : 0, mapSel = cfgMap ? cfgMap : 3, trybSel = 0, teamSel[0] = teamSel[1] =
                    1, teamSel[2] = teamSel[3] = 2, palS = getenv("PALETA") ? atoi(getenv("PALETA")) : -1;
            std::string c = GetCommandLineA();
            for (auto&z : c) z = (char)tolower((u8)z);
            if (c.find("-edytor") != std::string::npos && jestEd()) {
                menuT = 3;
                eStart();
            }
        }
    }
    {
        static int o = 0;
        if (o != menuT) {
            o = menuT;
            lg("menu %d enter %d esc %d", o, (int)hit(VK_RETURN), (int)hit(VK_ESCAPE));
        }
    }
    static const bool ED = jestEd();
    float cx = VW*.5f;
    auto KON = [&]{F(G(void*, 0x85E9E4), 0x14, int) = 1;};
    if (linO) {
        tloMenu(0xA0000000);
        linOkno(cx, VH*.5f);
        return;
    }
    if (wybL) {
        tloMenu(0xA0000000);
        if (hit(VK_ESCAPE)) wybL = 0;
        wybor(cx, VH*.5f);
        return;
    }
    if (menuT == 3) {
        int r = edytor();
        if (r) menuT = 0;
        if (r == 2) KON();
        return;
    }
    if (menuT == 9) {
        tloMenu(0xB0000000);
        kampania();
        return;
    }
    if (menuT >= 6) {
        tloMenu(0xA0000000);
        if (oknoPlikow(cx, VH*.5f) && !mode) menuT = menuT == 8 ? (S.zZap ? 5 : 4) : 0;
        return;
    }
    if (!menuT) {
        tloMenu(0);
        // logo i tytul u gory, zeby nie zaslanialy Sniacego
        const float s = VH/1080.f;
        // numer wersji z tego samego pliku, ktory czyta aktualizator
        static std::string wer;
        if (wer.empty()) {
            char b[32] = "";
            GetPrivateProfileStringA("INFO", "Version", "?", b, sizeof b, (SYS+"GothicRTS.ini").c_str());
            wer = b;
        }
        textf(VW-14*s, VH-32*s, 21*s, 0xFFB8AC94, 2, "Wersja %s", wer.c_str());
        tile(tLogo, cx-330*s, -4*s, 660*s, 165*s, 0, 0, 1, 1, 0xFFFFFFFF);
        tile(tTyt[gJez], cx-285*s, 104*s, 570*s, 142.5f*s, 0, 0, 1, 1, 0xFFFFFFFF);
        float y;
        y = VH*.5f+(ED ? 81 : 86)*K;
        const float mz = (ED ? 30 : 32)*K;
        if (pozycja(cx, y, "Potyczka", mz, 1)) menuT = 2;
        float od = (ED ? 40 : 45)*K;
        y += od;
        if (pozycja(cx, y, "Kampania", mz, 18)) menuT = 9;
        y += od;
        if (pozycja(cx, y, "Multiplayer", mz, 14)) menuT = 4;
        y += od;
        if (pozycja(cx, y, "Samouczek", mz, 15)) {
            startSamouczka();
            return;
        }
        y += od;
        if (pozycja(cx, y, "Wczytaj mecz", mz, 16)) menuT = 6, otworzPliki(0);
        y += od;
        if (pozycja(cx, y, "Powtórki", mz, 17)) menuT = 7, otworzPliki(1);
        y += od;
        if (ED) {
            if (pozycja(cx, y, "Edytor map", mz, 9)) {
                menuT = 3;
                eStart();
            }
            y += od;
        }
        if (pozycja(cx, y, "Opcje", mz, 2)) {
            menuT = 1;
            suwA = -1;
        }
        y += od;
        if (pozycja(cx, y, "Wyjdź z gry", mz, 3)) KON();
        if (hit(VK_RETURN)) menuT = 2;
        return;
    }
    tloMenu(0xA8000000);
    if (menuT == 1) {
        if (skrO) {
            bool c = skC >= 0;
            skEkran(cx, VH*.5f);
            if (!c && hit(VK_ESCAPE)) skrO = 0;
            return;
        }
        if (hit(VK_ESCAPE) && resT <= 0) menuT = 0;
        float w = 640*K, x = cx-w/2, y = VH*.5f-372*K;
        board(x-50*K, y-20*K, w+100*K, 744*K);
        maska(cx, y-78*K, 150*K);
        naglowek(cx, y+18*K, w, "Opcje", 38*K);
        y += 78*K;
        opcjeBlok(x, y, w);
        if (pozycja(cx+170*K, VH*.5f+286*K, "Skróty klawiszowe", 30*K, 60)) skrO = 1;
        if (pozycja(cx-210*K, VH*.5f+286*K, "Wróć", 30*K, 4)) {
            menuT = 0;
            suwA = -1;
        }
        return;
    }
    if (menuT == 2 && hit(VK_ESCAPE)) {
        menuT = 0;
        return;
    }
    if (menuT == 4) {
        mpMenu();
        return;
    }
    lobby(menuT == 5);
}

static void mgla() {
    if (cfgWalka == 41 || cfgWalka == 37) return;
    if (cfgSpec) return;
    float st = 8*KB, w = VW-PW();
    int nx = int(w/st)+1;
    for (float y = 0; y<VH; y += st) {
        V a = plaski(0, int(y+st/2)), b = plaski(int(w), int(y+st/2));
        int old = 0;
        float xs = 0;
        for (int i = 0; i <= nx+1; i++) {
            int q = 0;
            float X = i*st;
            if (i <= nx) {
                float t = (X+st/2)/w, gx = (a.x+(b.x-a.x)*t)/CELL-.5f, gz = (a.z+(b.z-a.z)*t)/CELL-.5f;
                gx = std::max(0.f, std::min(W.G-1.01f, gx));
                gz = std::max(0.f, std::min(W.G-1.01f, gz));
                int x = int(gx), z = int(gz);
                float u = gx-x, v = gz-z;
                q = int(((FV[z][x]*(1-u)+FV[z][x+1]*u)*(1-v)+(FV[z+1][x]*(1-u)+FV[z+1][x+1]*u)*v)*28+.5f);
            }
            if (q != old || i>nx) {
                if (old>0) rect(xs, y, std::min(X, w)-xs, st, (unsigned)(old*255/28)<<24|0x060504);
                old = q;
                xs = X;
            }
        }
    }
}

static int mocIle() {
    int n = 0;
    for (auto&q : PD) n += q.fac<0 || q.fac == W.pl[me].fac;
    return n;
}

static float mocY() {return VH*.5f-(mocIle()*42+2)*K;}
static bool nadMoc() {return mx<92*K && my >= mocY()-8*K && my<mocY()+mocIle()*84*K;}
static void wybierzMoc(int k) {
    if (k == PW_GWARD && !W.mocMa(me, k)) {
        say("Najpierw wezwij Y'Beriona z ulepszonego kopca", 0xFFFF8070);
        return;
    }
    if (k == PW_GWARD && W.count(me, ELITA, 0) >= 12) {
        say("Masz już 12 elitarnych strażników", 0xFFFF8070);
        return;
    }
    if (k == PW_SUPER && !W.mocMa(me, k)) {
        say("Najpierw zbuduj kopiec rudy (zakładka Magia)", 0xFFFF8070);
        return;
    }
    if (!W.mocMa(me, k)) {
        say((std::string(TL("Moce odblokuje budynek: "))+TL(BN[W.pl[me].fac][MAG])).c_str(), 0xFFFF8070);
        return;
    }
    if (W.pl[me].pcd[k]>0) {
        say("Ta moc jeszcze się odnawia", 0xFFFF8070);
        return;
    }
    placing = amoveMode = 0;
    if (PD[k].cel) mocS = mocS == k ? -1 : k;
    else zlecA(net::R_MOC, k, 0, 0, W.pl[me].start);
}

static int mocN(int i) {
    int n = 0;
    for (int k = 0; k<NPW; k++)
        if (PD[k].fac<0 || PD[k].fac == W.pl[me].fac)
            if (n++ == i) return k;
    return -1;
}

static void moce() {
    Player&p = W.pl[me];
    if (cfgSpec && !TST) return;
    float z = 78*K, x = 10*K, y = mocY();
    board(x-9*K, y-11*K, z+18*K, mocIle()*84*K+16*K);
    int nad = -1;
    for (int i = 0; i<mocIle(); i++, y += 84*K) {
        int k = mocN(i);
        if (k<0) break;
        bool wz = W.mocMa(me, k), g = wz && p.pcd[k] <= 0, o = over(x, y, z, z);
        rect(x+3*K, y+3*K, z-6*K, z-6*K, mocS == k ? 0xFF502410 : 0xA0000000);
        tile(mocS == k ? tSlotE : o ? tSlotH : tSlot, x, y, z, z, 0, 0, 1, 1, 0xFFFFFFFF);
        icon(k == PW_SUPER ? IKOP : k == PW_GWARD ? 205 : 89+k, x+7*K, y+7*K, z-14*K, g ? 0xFFFFFFFF : 0xFF706C64);
        if (!wz) {
            rect(x+4*K, y+4*K, z-8*K, z-8*K, 0x90000000);
            if (k == PW_GWARD) icon(uic(2, YBER), x+z*.42f, y+z*.42f, z*.5f, 0xFFC8C0B0);
            else if (k != PW_SUPER) icon(bic(p.fac, MAG), x+z*.42f, y+z*.42f, z*.5f, 0xFFC8C0B0);
        } else if (!g) {
            float f = std::min(1.f, p.pcd[k]/PD[k].cd);
            rect(x+4*K, y+4*K, z-8*K, (z-8*K)*f, 0xA0000000);
            textf(x+z/2, y+26*K, 26*K, 0xFFFFFFFF, 1, "%d", (int)ceilf(p.pcd[k]/TV[tempoSel]));
        } else frame(x+2*K, y+2*K, z-4*K, z-4*K, 0xFFD8A040);
        if (i<6) text(x+7*K, y+5*K, skNaz(KLW[SK_M1+i]).c_str(), 15*K, 0xFFFFE070);
        if (o) nad = i;
        if (o && click(x, y, z, z) && mode == 1) wybierzMoc(k);
    }
    if (nad >= 0) {
        int k = mocN(nad);
        float w = std::max(tw(PD[k].n, 21*K), tw(PD[k].d, 17*K))+36*K, X = x+z+10*K, Y = mocY()+nad*84*K;
        rect(X+3*K, Y+3*K, w-6*K, 86*K, 0xF00C0A09);
        nine(tBack, X, Y, w, 92*K, .105f, 14*K);
        text(X+18*K, Y+12*K, PD[k].n, 21*K, 0xFFFFE8B0);
        text(X+18*K, Y+38*K, PD[k].d, 17*K, 0xFFD8D0C0);
        if (W.mocMa(me, k))
            textf(X+18*K, Y+61*K, 16*K, 0xFFA89880, 0, "Odnawia się %d s", int(PD[k].cd/TV[tempoSel]));
        else
            textf(X+18*K, Y+61*K, 16*K, 0xFFFF9070, 0, "Wymaga: %s",
                TL(k == PW_GWARD ? HN[YBER-HERO0] : BN[p.fac][k == PW_SUPER ? SUP : MAG]));
    }
    if (mocS >= 0 && mode == 1 && mx<VW-PW() && !nadMoc()) {
        V g = TST && cfgWalka == 32 ? ground(int(VW*.42f), int(VH*.5f)) : ground(mx, my);
        bool ok = widac(g) || (mocS == PW_SUPER && odkryte(g));
        {
            unsigned kc = ok ? 0xFFC040 : 0xFF4030;
            float R = PD[mocS].r, o = GetTickCount()%3600000*.0005f;
            ring(g, R, 0xFF000000|kc);
            bool su = mocS == PW_SUPER;
            pieczec(g, R*(su ? .62f : .8f), su ? texSy : texPi, 0x90000000|kc, su ? 0 : -o);
        }
        text((VW-PW())/2, VH-40*K,
            (std::string(TL(PD[mocS].n))+TL(": wskaż miejsce, prawy przycisk anuluje")).c_str(), 24*K, 0xFFFFC080, 1);
    }
}

static void komenda(std::string t) {
    conL.push_back("> "+t);
    std::string n, l;
    for (char c : t) {
        if (c == ' ') continue;
        if (c >= '0' && c <= '9') l += c;
        else n += c;
    }
    int v = l.empty() ? -1 : atoi(l.substr(0, 6).c_str());
    Player&p = W.pl[me];
    char b[300];
    if (n == "MARVIN") {
        v = v<0 ? 5000 : std::min(v, 99999);
        zlecA(net::R_KOD, 1, v);
        sprintf(b, TL("+%d rudy i +%d drewna"), v, v);
    } else if (n == "GOMEZ") {
        v = v<0 ? 50 : v;
        v = std::min(v, 99999-p.capB);
        zlecA(net::R_KOD, 2, v);
        sprintf(b, TL(v ? "Limit populacji +%d, razem %d" : "Limit populacji jest już najwyższy%.0d (%d)"), v, p.cap);
    } else if (n == "POMOC") strcpy(b, TL("marvin [ile] - ruda i drewno,  gomez [ile] - limit populacji"));
    else strcpy(b, TL("Nieznana komenda. Wpisz: pomoc"));
    conL.push_back(b);
    while (conL.size()>6) conL.erase(conL.begin());
    lg("konsola: %s -> %s", t.c_str(), b);
}

static void konsola() {
    float w = 620*K, h = 206*K, x = 14*K, y = VH-h-14*K;
    rect(x+4*K, y+4*K, w-8*K, h-8*K, 0xD00C0A09);
    nine(tBack, x, y, w, h, .105f, 16*K);
    float Y = y+14*K;
    for (auto&l : conL) {
        text(x+20*K, Y, l.c_str(), 18*K, l[0] == '>' ? 0xFFC8B890 : 0xFFA0E0A0);
        Y += 23*K;
    }
    rect(x+14*K, y+h-42*K, w-28*K, 28*K, 0xC0301C10);
    text(x+22*K, y+h-39*K, (conT+((GetTickCount()/400)&1 ? "_" : "")).c_str(), 20*K, 0xFFFFF0C0);
    if (conL.empty()) text(x+20*K, y+14*K, "Konsola. Wpisz komendę i Enter. Lista komend: pomoc", 18*K, 0xFFC8B890);
}

static void konsolaKlawisze() {
    for (int c = 'A'; c <= 'Z'; c++)
        if (hit(c) && conT.size()<24) conT += char(c);
    for (int c = '0'; c <= '9'; c++)
        if ((hit(c) || hit(VK_NUMPAD0+c-'0')) && conT.size()<24) conT += char(c);
    if (hit(VK_SPACE) && conT.size()<24) conT += ' ';
    if (hit(VK_BACK) && !conT.empty()) conT.pop_back();
    if (hit(VK_UP)) conT = conH;
    if (hit(VK_RETURN) && !conT.empty()) {
        conH = conT;
        komenda(conT);
        conT = "";
    }
    if (hit(VK_ESCAPE) || hit(VK_OEM_3)) conO = 0;
}
