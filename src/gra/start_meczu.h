// ==========================================================================
// Start meczu
// Sprzątanie po poprzednim meczu i ustawienie wszystkiego na mapie.
// ==========================================================================
static void scenaStart(bool nowy);
static std::string przN;  // plik powtorki tego meczu
// widok meczu: nowego, wczytanego z zapisu albo powtorki
static void startGame(bool siec = 0, bool nauka = 0, const net::Przebieg*got = 0) {
    if (!siec && !nauka && !got && jednaDruzyna()) return;
    zapiszPowtorke();
    clearScene();
    if (TST && (cfgWalka == 51 || cfgWalka == 50))
        for (int i = 0; i<GRM; i++) teamSel[i] = 1+i/2;
    me = 0;
    powt = powM = 0;
    zapS = 0;
    if (siec) {
        if (!S.swiat(W)) {
            mode = 0;
            menuT = 4;
            return;
        }
        me = S.slot;
        if (TST) wygrTest(W);
    } else if (got) {
        PRZ = *got;
        net::swiatOd(W, PRZ);
    } else {
        net::Przebieg p;
        p.mapa = net::mapaH(mapSel);
        p.seed = GetTickCount()|1;
        p.tryb = trybSel;
        p.diff = diffSel;
        p.tempo = tempoSel;
        p.bez = nauka ? 0 : opcSel();
        p.ludzie = !cfgSpec;
        p.nauka = nauka;
        for (int i = 0; i<GRM; i++) {
            p.fac[i] = nauka ? i%4 : i ? enemySel[i-1] : facSel;
            p.team[i] = !nauka && i<MP[mapSel] && teamSel[i]<druzyn(MP[mapSel]) ? teamSel[i] : 0;
            p.kol[i] = kolSel[i];
        }
        PRZ = p;
        net::swiatOd(W, PRZ);
    }
    scenaStart(!(siec && (S.zZap || S.wraca)));
}

static void scenaStart(bool nowy) {
    stNowy = 1;
    przN = "";
    zdS = -1;
    znV.clear();
    for (int i = 0; i<GRM; i++) kolG[i] = prz().kol[i]%net::NKOL, PC[i] = PAL[kolG[i]];
    SCX = W.pl[me].start.x;
    SCZ = W.pl[me].start.z;
    zoom = 2600;
    terenStart();
    {
        char n[32];
        for (int k = 0; k<(int)LW[W.map].size(); k++) {
            V c = LW[W.map][k];
            float x = OX()+c.x;
            sprintf(n, "RTS_WOD%d_%d.3DS", W.map, k);
            gnd.push_back(szklo(vob(n, x, -wys(x, c.z), c.z, 0)));
        }
        wodV = gnd.empty() ? 0 : gnd.back();
        for (int k = 0; k<3; k++) {
            sprintf(n, "RTS_BAR%d%c.3DS", W.map, 65+k);
            gnd.push_back(szklo(vob(n, OX(), k ? -6000 : 0, 0, 0)));
            barV[k] = gnd.back();
        }
        for (int k = 0; k<(int)MO[W.map].size(); k++) {
            V c = MO[W.map][k];
            float x = OX()+c.x;
            sprintf(n, "RTS_MOST%d_%d.3DS", W.map, k);
            gnd.push_back(vob(n, x, -wys(x, c.z), c.z, 0));
        }
    }
    conO = 0;
    mocS = -1;
    trzes = blysk = 0;
    atkB = 0;
    met.clear();
    conL.clear();
    if (W.wyspa && W.xar >= 0) {
        V c = W.B[W.xar].p;
        gnd.push_back(vob("RTS_WYSPA.3DS", OX()+c.x, -wys(OX()+c.x, c.z), c.z, 0));
        for (auto&g : W.GR_)
            gnd.push_back(vob("RTS_GROBLA.3DS", OX()+g.x, -wys(OX()+g.x, g.z), g.z, atan2f(g.x-c.x, g.z-c.z)));
    }
    for (auto&o : W.O) ov.push_back(vob("RTS_ORE.3DS", OX()+o.p.x, -5, o.p.z, o.p.x));
    if (!nowy) {
        fogKrok(9);
        mode = 1;
        tab = 0;
        placing = 0;
        return;
    }
    if (cfgWalka == 9) {
        Player&p = W.pl[0];
        p.bJob = LES;
        p.bReady = 1;
        int h = int(p.start.x/CELL), k = int(p.start.z/CELL);
        bool ok = 0;
        for (int r = 6; r<16 && !ok; r++)
            for (int a = -r; a <= r && !ok; a++)
                for (int q = 0; q<4 && !ok; q++)
                    ok = W.place(0, h+(q<2 ? a : q == 2 ? r : -r), k+(q<2 ? (q ? r : -r) : a));
        p.ore = p.wood = 2000;
        for (auto&b : W.B)
            if (b.on && b.type == LES) SCX = b.p.x, SCZ = b.p.z, W.grove({b.p.x+900, b.p.z-500}, 500, 6);
        for (int i = 0; i<18; i++)
            W.addU(0, i%3 == 0 ? GUARD : i%3 == 1 ? ARCH : BEAST, {SCX-900.f+(i%6)*150, SCZ-900-(i/6)*150});
        for (auto&t : W.T)
            if (dist(t.p, {SCX, SCZ})<1700) t.wood = 28;
    }
    if (cfgWalka && cfgWalka<8) {
        V c{W.S*.5f, W.S*.5f};
        SCX = c.x;
        SCZ = c.z;
        int e = cfgWalka-1;
        W.pl[1].fac = e;
        for (auto&b : W.B)
            if (b.on && b.own == 1) b.on = 0;
        int hb = W.addB(1, HQ, int(c.x/CELL)+6, int(c.z/CELL)-5);
        W.B[hb].hp = W.B[hb].maxhp*6/10;
        for (int o = 0; o<2; o++)
            for (int t = INF; t<HERO0+8; t++) {
                if (t >= WILK && t<HERO0) continue;
                if (t >= HERO0 && HF[t-HERO0] != W.pl[o].fac) continue;
                for (int k = 0; k<(t<LORD ? 3 : t<HERO0 ? 2 : 1); k++) {
                    int u = W.addU(o, t, {c.x+(o ? 500.f : -900.f)+k*110, c.z-600+(t-1)*150});
                    if (u >= 0) W.order(u, AMOVE, {c.x+(o ? -700.f : 1500.f), c.z});
                }
            }
    }
    if (cfgWalka == 10) {
        int h = int(W.pl[0].start.x/CELL)+7, k = int(W.pl[0].start.z/CELL)-1;
        for (auto&t : W.T)
            if (dist(t.p, {(h+2)*CELL*1.f, (k+2)*CELL*1.f})<900) t.wood = 0;
        W.addB(0, MAG, h, k);
        SCX = (h+2)*CELL;
        SCZ = (k+2)*CELL;
        zoom = 1500;
    }
    if (cfgWalka == 11) {
        for (auto&l : W.L)
            if (l.jas) {
                SCX = l.p.x;
                SCZ = l.p.z;
                zoom = 1700;
                for (int i = 0; i<5; i++) W.addU(NEU, WILK, {l.p.x-300+i*70, l.p.z-500});
                break;
            }
        SCX -= 500;
        SCZ -= 500;
        for (int i = 0; i<4; i++) W.addU(0, MAGE, {SCX-900+i*150, SCZ-600});
    }
    if (cfgWalka == 15) {
        for (int z = 0; z<W.G; z++)
            for (int x = 0; x<W.G; x++)
                if (W.ter(x, z) == 4) {
                    SCX = x*CELL;
                    SCZ = z*CELL;
                    z = x = W.G;
                }
        zoom = 2600;
        if (W.map>4 && !MO[W.map].empty()) {
            SCX = MO[W.map][0].x;
            SCZ = MO[W.map][0].z;
            int u = W.oddzial(0, INF, W.freeNear({SCX-1700, SCZ-700}, {SCX-2000, SCZ-900}));
            W.rozkaz(W.sklad(u), MOVE, {SCX+2300, SCZ+900});
        } else if (NL_[W.map]) {
            const float*q = KL[W.map];
            if (W.map != 0 && W.map != 4) SCX = q[0], SCZ = q[1];
        }
        W.oddzial(0, INF, {SCX-500, SCZ-900});
    }
    if (cfgWalka == 18) {
        W.pl[0].ore = W.pl[0].wood = 2000;
        int k = W.zoneOre(W.pl[0].start);
        if (k >= 0) {
            SCX = W.O[k].p.x;
            SCZ = W.O[k].p.z;
        }
        zoom = 1900;
        for (size_t i = 0; i<W.B.size(); i++)
            if (W.B[i].on && W.B[i].own == 0 && W.B[i].type == HQ) sel = {W.bref((int)i)};
    }
    if (cfgWalka == 19) {
        V c = W.freeNear({W.S*.33f, W.S*.33f}, W.pl[0].start);
        SCX = c.x;
        SCZ = c.z;
        zoom = 2600;
        W.addB(0, MAG, int(c.x/CELL)+5, int(c.z/CELL)+4);
        int k = 0;
        for (int t : {INF, GUARD, ARCH, MAGE}) {
            W.oddzial(0, t, W.freeNear({c.x-700+k%2*1000.f, c.z-600+k/2*900.f}, c));
            k++;
        }
        W.pl[0].ulv = 3;
        for (auto&u : W.U)
            if (u.on && u.own == 0 && (u.type == INF || u.type == GUARD)) u.hp = u.maxhp*35/100;
    }
    if (cfgWalka == 17) {
        V c = W.freeNear({W.S*.36f, W.S*.36f}, W.pl[0].start);
        SCX = c.x;
        SCZ = c.z;
        zoom = 2900;
        int x = int(c.x/CELL), z = int(c.z/CELL);
        W.addB(0, KOS, x-9, z-2);
        W.addB(0, DOM, x+4, z+3);
        W.addB(0, MAG, x-2, z+5);
        W.addB(0, DOM, x+5, z-7);
        for (int t : {INF, GUARD, MAGE}) {
            int u = W.oddzial(0, t, W.freeNear({c.x-1800+t*300.f, c.z-1500}, c));
            W.rozkaz(W.sklad(u), MOVE, {c.x+(t == INF ? 900.f : t == GUARD ? -1000.f : 0.f),
                c.z+(t == MAGE ? 900.f : 400.f)});
        }
    }
    if (cfgWalka == 16) {
        SCX = SCZ = W.S-1800;
        zoom = 3400;
        for (int t = INF; t <= MAGE; t++) W.oddzial(0, t, {W.S-3000-(t-1)%3*900, W.S-3000-(t-1)/3*900});
    }
    if (cfgWalka == 14) {
        V c = W.pl[0].start;
        zoom = 4200;
        for (int i = 0; i<(getenv("ODZ") ? atoi(getenv("ODZ")) : 110); i++) W.oddzial(0, i%3 ? INF : ARCH, {c.x-3500+i%10*850, c.z+2200+i/10*700});
        SCX = c.x;
        SCZ = c.z+4000;
        W.pl[0].capB = 2000;
        W.recount(0);
    }
    if (cfgWalka == 23) {
        V c{};
        float bd = 1e9f;
        for (auto&b : W.B)
            if (b.type == FLA && dist(b.p, W.pl[0].start)<bd) bd = dist(b.p, W.pl[0].start), c = b.p;
        SCX = c.x;
        SCZ = c.z;
        zoom = 2700;
        for (int t : {INF, ARCH, GUARD}) W.oddzial(0, t, {c.x-300+t*350, c.z-900});
        for (int h = 0; h<8; h++)
            if (HF[h] == W.pl[0].fac) W.addU(0, HERO0+h, {c.x-700+h*180, c.z-500});
        W.pl[0].ulv = 2;
        W.pl[0].ore = W.pl[0].wood = 5000;
        W.pl[0].capB = 100;
        for (auto&u : W.U)
            if (u.own == 0 && u.type != WORK) u.hp = std::max(1, u.maxhp*(40+rand()%50)/100);
    }
    if (cfgWalka == 24) {
        V c = W.freeNear({W.S*.33f, W.S*.33f}, W.pl[0].start);
        SCX = c.x;
        SCZ = c.z;
        zoom = 1300;
        W.pl[0].ore = W.pl[0].wood = 9000;
        W.oddzial(0, ARCH, {c.x-100, c.z-200});
        for (auto&u : W.U)
            if (u.own == 0 && u.type != ARCH && u.type != WORK) u.on = 0;
        W.oddzial(1, INF, {c.x-1000, c.z-150});
        for (auto&u : W.U)
            if (u.own == 1 && u.type == INF) u.hp = u.maxhp = 9000, u.sen = 99, u.stan = 1;
        for (auto&t : W.T)
            if (dist(t.p, c)<1900) t.wood = 0;
    }
    if (cfgWalka == 83) {  // proba: stada wilkow i orkowych psow z czarnymi przewodnikami
        V c = W.freeNear({W.S*.4f, W.S*.4f}, W.pl[0].start);
        for (auto&t : W.T)
            if (dist(t.p, c)<2500) t.wood = 0;
        W.oddzial(0, BEAST, {c.x-450, c.z+200});
        W.oddzial(1, BEAST, {c.x+450, c.z-200});
        for (auto&u : W.U)
            if (u.type == BEAST) u.hp = u.maxhp = 999999, u.sen = 99;
        SCX = c.x;
        SCZ = c.z;
        zoom = 1000;
    }
    if (cfgWalka == 13) {
        V c = W.pl[0].start;
        int k = 0;
        W.pl[0].ore = W.pl[0].wood = 5000;
        W.pl[0].capB = 60;
        W.addB(0, KOS, int(c.x/CELL)-12, int(c.z/CELL)-3);
        W.addB(0, DOM, int(c.x/CELL)-8, int(c.z/CELL)-10);
        W.addB(0, DOM, int(c.x/CELL)-3, int(c.z/CELL)-10);
        for (int t : {INF, ARCH, BEAST, GUARD, LORD, MAGE}) W.oddzial(0, t, {c.x-1700+k++*800, c.z-2700});
        W.oddzial(0, GOLEM, {c.x+3200, c.z-2700});
        for (int h = 0; h<8; h++)
            if (HF[h] == W.pl[0].fac) W.addU(0, HERO0+h, {c.x-900+h*300, c.z-1750});
        W.addB(0, MAG, int(c.x/CELL)+9, int(c.z/CELL)+2);
        W.recount(0);
        for (auto&b : W.B)
            if (b.on && b.type == KOS) b.hasRally = 1, b.rally = {b.p.x+300, b.p.z-1900};
        SCX = c.x;
        SCZ = c.z-2300;
        zoom = 3000;
    }
    if (cfgWalka == 12) {
        Player&p = W.pl[0];
        V c = p.start;
        int n = 0;
        for (int t : {DOM, DOM, DOM, WIE, KOS, WIE}) {
            p.bJob = t;
            p.bReady = 1;
            int h = int(c.x/CELL), k = int(c.z/CELL);
            bool ok = 0;
            for (int r = 7; r<20 && !ok; r++)
                for (int a = -r; a <= r && !ok; a += 2) ok = W.place(0, h+a, k-r) || W.place(0, h-r, k+a);
            p.bJob = -1;
        }
        zoom = 3000;
        for (int i = 0; i<9; i++) W.addU(NEU, SCIER, {c.x-1500+i*60, c.z-3300});
    }
    if (cfgWalka == 98) przegladBroni();
    if ((cfgWalka >= 71 && cfgWalka <= 79) || cfgWalka == 99) {
        V c = W.freeNear({W.S*.36f, W.S*.36f}, W.pl[0].start);
        SCX = c.x;
        SCZ = c.z;
        zoom = 1500;
        W.pl[0].ore = W.pl[0].wood = 20000;
        W.pl[0].capB = 250;
        for (auto&t : W.T)
            if (dist(t.p, c)<3000) t.wood = 0;
        for (auto&u : W.U)
            if (dist(u.p, c)<3000) u.on = 0;
        int cx = int(c.x/CELL), cz = int(c.z/CELL);
        if (cfgWalka == 71) {
            W.oddzial(0, GUARD, {c.x-500, c.z-300});
            W.oddzial(0, LORD, {c.x+300, c.z-700});
            W.oddzial(1, GUARD, {c.x+200, c.z+500});
            W.oddzial(1, INF, {c.x+900, c.z+100});
            W.addU(0, HERO0, {c.x, c.z});
        }
        if (cfgWalka == 72) {
            W.oddzial(0, MAGE, {c.x-900, c.z-500});
            W.oddzial(0, ARCH, {c.x-300, c.z-1000});
            int d = W.addU(0, DEMON, {c.x+100, c.z+100});
            W.U[d].hp = W.U[d].maxhp = 4000;
            for (int k = 0; k<2; k++) W.oddzial(1, INF, {c.x+500+k*300, c.z+600-k*500});
            W.oddzial(1, MAGE, {c.x+900, c.z+900});
        }
        if (cfgWalka == 73 || cfgWalka == 75) {
            zoom = cfgWalka == 75 ? 2400 : 1700;
            SCX += 900;
            SCZ += 250;
            SCX += 700;
            SCZ += 250;
            W.addB(0, DOM, cx-6, cz-2);
            W.addB(0, DOM, cx-1, cz-3);
            W.B[W.addB(0, WIE, cx+4, cz-2)].lvl = 1;
            W.addB(0, KOS, cx-4, cz+4);
            W.addB(0, DOM, cx+3, cz+3);
            W.addU(1, INF, {c.x+1500, c.z-1400});
            for (int k = 0; k<4; k++) {
                int u = W.addU(1, GUARD, {c.x+1700+k*90, c.z-1200});
                W.U[u].hp = W.U[u].maxhp = 2500;
            }
        }
        if (cfgWalka == 77) {
            zoom = 700;
            SCX -= 150;
            SCZ += 150;
            W.oddzial(0, MAGE, {c.x-300, c.z+200});
            W.oddzial(1, GUARD, {c.x+700, c.z-800});
            for (auto&u : W.U)
                if (u.on && u.own == 1 && dist(u.p, c)<2500) u.hp = u.maxhp = 90000, u.sen = 99, u.stan = 1;
        }
        if (cfgWalka == 99) {  // wszystkie oddzialy obok siebie: sztandary
            zoom = 1700;
            if (zoom<1000) SCZ -= 900;
            static const int T[5] = {INF, ARCH, GUARD, LORD, MAGE}; W.NIES = W.NIESO = .08f;
            for (int k = 0; k<5; k++) W.oddzial(0, T[k], {c.x-1100+k*550, c.z+550-k*550});
            for (auto&b : W.B)
                if (b.on && b.type == FLA && dist(b.p, c)<2500 && W.pl[0].fac != 3) b.own = 0;
            for (int k = 0; k<2; k++) {
                int u = W.addU(0, WORK, {c.x-450+k*300, c.z-950.f});
                W.U[u].carry = 20;
                W.U[u].ctype = k;
                W.U[u].fores = 0;
                for (size_t q = 0; q<W.B.size(); q++)
                    if (W.B[q].on && W.B[q].own == 0 && W.B[q].type != FLA) {W.U[u].mine = W.bref((int)q); break;}
                W.U[u].ord = RET;
            }
        }
        if (cfgWalka == 79) {
            zoom = 2300;
            W.oddzial(0, INF, {c.x-1900, c.z});
            W.addU(1, HERO0+2, c);
            for (auto&u : W.U)
                if (u.on && u.own == 1 && dist(u.p, c)<2500) u.hp = u.maxhp = 90000, u.sen = 99, u.stan = 1;
            W.Z.push_back({PW_OGIEN, 0, c, 60, 0});
        }
        if (cfgWalka == 78) {
            zoom = 1300;
            sel = {W.uref(W.addU(0, SNI, {c.x-500, c.z+300}))};
            W.oddzial(1, GUARD, {c.x+900, c.z-300});
            W.oddzial(1, GUARD, {c.x+900, c.z+300});
            for (auto&u : W.U)
                if (u.on && u.own == 1 && dist(u.p, c)<2500) u.hp = u.maxhp = 90000, u.sen = 99, u.stan = 1;
        }
        if (cfgWalka == 76) {
            zoom = 520;
            SCX -= 250;
            SCZ += 150;
            W.oddzial(0, ARCH, {c.x-300, c.z+200});
            for (auto&u : W.U)
                if (u.on && u.own == 0 && u.type == ARCH && u.wz%5>3) u.on = 0;
            W.oddzial(1, GUARD, {c.x+700, c.z-800});
            for (auto&u : W.U)
                if (u.on && u.own == 1 && dist(u.p, c)<2500) u.hp = u.maxhp = 90000, u.sen = 99, u.stan = 1;
        }
        if (cfgWalka == 74) {
            zoom = 2300;
            W.oddzial(0, GOLEM, {c.x+300, c.z+300});
            int u = W.addU(0, SNI, {c.x-900, c.z-900});
            W.order(u, MOVE, {c.x+1500, c.z-900});
        }
        W.recount(0);
    }
    if (cfgWalka == 121) {  // kuznia i moce 4.9 (MOCK = numer mocy rzucanej na wroga)
        V c = W.freeNear({W.S*.36f, W.S*.36f}, W.pl[0].start);
        SCX = c.x, SCZ = c.z, zoom = getenv("ZOOM") ? atoi(getenv("ZOOM")) : 2100;
        Player&p = W.pl[0];
        p.ore = p.wood = 20000, p.capB = 250;
        for (auto&t : W.T)
            if (dist(t.p, c)<2800) t.wood = 0;
        int cx = int(c.x/CELL), cz = int(c.z/CELL);
        W.addB(0, KOS, cx-10, cz+1), W.addB(0, MAG, cx+5, cz+2);
        int k = W.addB(0, KUZ, cx-2, cz-1);
        W.recount(0);
        if (!getenv("MOCK")) {
            p.upM[UP_BRON] = 1;
            W.badaj(0, UP_PANC), p.upT[UP_PANC] = 6;
            sel = {W.bref(k)}, tab = 1;
        } else for (int i = 0; i<4; i++) W.oddzial(1, i%2 ? GUARD : INF, {c.x-900+i*600, c.z-1700});
        for (int i = 0; i<3; i++) W.oddzial(0, i ? INF : GUARD, {c.x-1100+i*900, c.z-1000});
    }
    if (cfgWalka == 122) {  // zwarcie 5.0: POJ=1 pojedynki, inaczej oddzialy; AWA awanse, FRB frakcja wroga
        V c = W.freeNear({W.S*.36f, W.S*.36f}, W.pl[0].start);
        SCX = c.x, SCZ = c.z, zoom = getenv("ZOOM") ? atoi(getenv("ZOOM")) : 1300;
        for (auto&t : W.T)
            if (dist(t.p, c)<2600) t.wood = 0;
        if (getenv("FRB")) W.pl[1].fac = atoi(getenv("FRB"));
        bool poj = getenv("POJ"), duzo = getenv("DUZO");
        if (duzo)
            for (int k = 0; k<24; k++)
                for (int s = 0; s<2; s++)
                    for (int j : W.sklad(W.oddzial(s, k%3 ? INF : GUARD, {c.x+(k%6-2.5f)*520, c.z+(s ? 500 : -500)*(1+k/6*.8f)})))
                        W.U[j].hp = W.U[j].maxhp = W.U[j].maxhp*20;
        int aw = getenv("AWA") ? atoi(getenv("AWA")) : 0;
        for (int k = 0; k<(duzo ? 0 : poj ? 6 : 4); k++) {
            int t = poj ? (k%3 == 0 ? INF : k%3 == 1 ? GUARD : LORD) : k%2 ? GUARD : INF;
            V a = poj ? V{c.x-700+k%3*700, c.z-500+k/3*700} : V{c.x-500+(k/2)*1000, c.z+(k%2 ? 350 : -350)};
            for (int s = 0; s<2; s++) {
                V q{a.x+(s ? 220 : -220)*(poj ? 1 : 2.2f), a.z};
                int i = poj ? W.addU(s, t, q) : W.oddzial(s, t, q);
                for (int j : W.sklad(i)) W.U[j].poz = poj ? aw : s ? 0 : aw, W.U[j].hp = W.U[j].maxhp = W.U[j].maxhp*(poj ? 40 : 8);
            }
        }
    }
    if (cfgWalka == 34) {
        V c = W.freeNear({W.S*.36f, W.S*.36f}, W.pl[0].start);
        SCX = c.x;
        SCZ = c.z;
        zoom = 2300;
        Player&p = W.pl[0];
        p.ore = p.wood = 20000;
        p.capB = 250;
        for (auto&t : W.T)
            if (dist(t.p, c)<2600) t.wood = 0;
        int cx = int(c.x/CELL), cz = int(c.z/CELL);
        int k = W.addB(0, SUP, cx-9, cz-2);
        W.B[k].lvl = 1;
        W.addB(0, KOS, cx-3, cz+7);
        W.addB(0, MAG, cx+4, cz+6);
        if (p.fac == 1 || p.fac == 0) p.upM[UP_RUNY] = p.upM[UP_URI] = p.upM[UP_AMUN] = 1;
        int n = 0;
        for (int t : {(int)KATA, (int)TROLL, (int)ELITA, (int)YBER, (int)SNI, (int)SATUR, (int)LEE, (int)GOMEZ,
            (int)HERO0}) {
            int i = W.addU(0, t, {c.x-900+n%5*520.f, c.z-700-n/5*560.f});
            W.U[i].dir = -2.356f;
            n++;
        }
        for (int t : {INF, GUARD}) W.oddzial(1, t, {c.x+300+t*300, c.z-3200});
        W.recount(0);
        for (int i = 0; i<3; i++) W.train(0, i%2 ? ARCH : INF);
        W.train(0, GUARD);
        W.startB(0, DOM);
        W.recount(0);
    }
    if (cfgWalka == 35) {
        V c = W.freeNear({W.S*.36f, W.S*.36f}, W.pl[0].start);
        SCX = c.x;
        SCZ = c.z;
        zoom = 2500;
        for (auto&t : W.T)
            if (dist(t.p, c)<2600) t.wood = 0;
        for (int t : {INF, GUARD, ARCH, LORD})
            for (int i : W.sklad(W.oddzial(0, t, {c.x-1500+t*500, c.z-1700}))) (void)i;
        W.addU(0, KATA, {c.x-1500, c.z-2100});
        W.addU(0, GOMEZ, {c.x-1200, c.z-2300});
    }
    if (cfgWalka == 36 && W.xar >= 0) {
        V c = W.B[W.xar].p;
        SCX = c.x-250;
        SCZ = c.z-250;
        zoom = 3300;
    }
    if (cfgWalka == 38 && W.tryb == 2) {
        int f = mapSel == 2 ? 4 : mapSel == 0 ? 8 : mapSel == 1 ? 10 : mapSel == 3 ? 12 : 15;
        V c = W.pl[0].start;
        zoom = 3300;
        W.pl[0].capB = 200;
        for (int t : {INF, ARCH, GUARD, LORD})
            for (int k = 0; k<2; k++) W.oddzial(0, t, {c.x+900+t*260, c.z+900+k*400});
        W.falaN = f;
        W.falaT = .1f;
        V d = W.faP[0];
        float l = dist(c, d);
        W.faP = {{c.x+(d.x-c.x)/l*4000, c.z+(d.z-c.z)/l*4000}};
        SCX = c.x+(d.x-c.x)/l*2500;
        SCZ = c.z+(d.z-c.z)/l*2500;
    }
    if (cfgWalka == 39) {
        for (int i = 0; i<(int)W.OZ.size(); i++)
            if (W.OZ[i].t == World::OZ_CHATA+cfgFac%3) {
                SCX = W.OZ[i].p.x;
                SCZ = W.OZ[i].p.z;
                break;
            }
        zoom = 2600;
        W.addU(0, INF, W.freeNear({SCX+900, SCZ}, {SCX, SCZ}));
        W.addU(0, INF, W.freeNear({SCX-900, SCZ+500}, {SCX, SCZ}));
    }
    if (cfgWalka >= 111 && cfgWalka <= 115) {  // biomy
        for (int i = 0; i<NB_[W.map]; i++)
            if (int(KBI[W.map][i*5+3]) == cfgWalka-110) {
                SCX = KBI[W.map][i*5];
                SCZ = KBI[W.map][i*5+1];
                break;
            }
        zoom = 3600;
        for (V d : {V{0, 0}, V{1500, 900}, V{-1500, 900}, V{900, -1500}, V{-900, -1500}})
            W.oddzial(0, INF, W.freeNear({SCX+d.x, SCZ+d.z}, {SCX, SCZ}));
    }
    if (cfgWalka == 41) {
        V c = W.freeNear({W.S*.36f, W.S*.36f}, W.pl[0].start);
        SCX = c.x;
        SCZ = c.z-100;
        zoom = 1500;
        for (auto&t : W.T)
            if (dist(t.p, c)<2600) t.wood = 0;
        W.L.push_back({{c.x, c.z}, SCIER, 0, 0, 90});
        for (int k = 0; k<9; k++) {
            int t = WILK+k;
            for (int q = 0; q<(t == SCIER ? 3 : 1); q++) {
                int i = W.addU(NEU, t, {c.x-900+(k%5)*450+q*120, c.z+500-(k/5)*750-q*150});
                W.U[i].mine = (int)W.L.size()-1;
                W.U[i].home = W.U[i].p;
                W.U[i].work = k%3 ? 99 : 3;
                W.U[i].dir = -2.3f+k*.3f;
            }
        }
    }
    if (cfgWalka >= 99 && cfgWalka <= 102) {  // zadania: 99 konwoj, 100 troll, 101 krolowa pelzaczy, 102 cieniostwor
        W.zadF = 0;
        W.zadK = cfgWalka-99;
        W.zadStart();
        SCX = W.zadP.x;
        SCZ = W.zadP.z;
        zoom = 2300;
        zadO = getenv("ZADO") != 0;
        V q = W.freeNear({SCX-900, SCZ-900}, {SCX, SCZ});
        for (int i = 0; i<4; i++) W.oddzial(0, i%2 ? ARCH : GUARD, {q.x+i*350.f, q.z-i*350.f});
    }
    if (cfgWalka == 103) {  // legowisko: GNT rodzaj stwora (0 wilki), GNA=1 oddzialy atakuja
        int t = getenv("GNT") ? atoi(getenv("GNT")) : 1;
        for (auto&l : W.L)
            if (Bld*b = W.gb(l.gn)) {
                if (l.jas != (t == 0)) continue;
                l.typ = WILK+t;
                for (auto&u : W.U)
                    if (u.on && u.own == NEU && u.mine == b->var) u.on = 0;
                for (int k = 0; k<3; k++) W.stwor(b->var);
                b->hp = b->maxhp = GNH[t];
                SCX = b->p.x;
                SCZ = b->p.z;
                zoom = 1900;
                V q = W.freeNear({SCX-1100, SCZ-900}, {SCX, SCZ});
                for (int i = 0; i<3; i++) {
                    int u = W.oddzial(0, i%2 ? ARCH : GUARD, {q.x+i*350.f, q.z-i*350.f});
                    if (getenv("GNA")) W.rozkaz(W.sklad(u), ATTACK, b->p, l.gn);
                }
                sel = {l.gn};
                if (getenv("GNP")) {  // bohaterowie i oddzialy z kolejnymi poziomami
                    int p = 0;
                    for (int h : {0, 5, 6, 7}) {
                        int i = W.addU(0, HERO0+h, {q.x-900+p*420.f, q.z-900+p*420.f});
                        W.U[i].poz = p == 0 ? 9 : p == 1 ? 6 : p == 2 ? 4 : 2;
                        if (!p) sel = {W.uref(i)};
                        p++;
                    }
                    p = 1;
                    for (auto&u : W.U) if (u.on && !u.own && u.dow) u.poz = p++;
                }
                break;
            }
    }
    if (cfgWalka == 120 && !W.OS.empty()) {  // osada: OSB=1 pokonany garnizon, SELW wybor zaznaczenia
        Osa&o = W.OS[0];
        SCX = o.p.x;
        SCZ = o.p.z;
        zoom = 2900;
        if (getenv("OSB"))
            for (auto&u : W.U)
                if (u.on && u.own == NEU && u.mine == o.leg) W.hurt(W.uref(int(&u-&W.U[0])), 99999, 0, 0);
        V q = W.freeNear({o.p.x+sinD(o.kat)*2100, o.p.z+cosD(o.kat)*2100}, o.p);
        int a = W.oddzial(0, GUARD, q), b = W.oddzial(0, ARCH, {q.x+700, q.z});
        W.pl[0].capB = 100;
        for (int i : W.sklad(a)) sel.push_back(W.uref(i)), W.U[i].poz = 2;
        int s = getenv("SELW") ? atoi(getenv("SELW")) : 0;
        if (s)
            for (int i : W.sklad(b)) sel.push_back(W.uref(i));
        V g = W.freeNear({q.x+900, q.z-600}, q);
        W.rozkaz(W.sklad(a), MOVE, g);
        W.kolDodaj(W.sklad(a), 0, {AMOVE, W.freeNear({g.x-1200, g.z-500}, g), 0}, 0);
        W.kolDodaj(W.sklad(a), 0, {MOVE, W.freeNear({g.x-1800, g.z+500}, g), 0}, 0);
        if (s) W.kolDodaj(W.sklad(b), 0, {AMOVE, {q.x-900, q.z+500}, 0}, 1);
    }
    if (cfgWalka == 138) {  // bestia z kodu ZOLA: idzie na dwa oddzialy; BIJ=1 slaba, zeby zobaczyc upadek
        V c = W.pl[0].start;
        for (auto&t : W.T) if (dist(t.p, c)<6000) t.wood = 0, t.grow = 1, t.dead = 99;
        zlecA(net::R_KOD, 4);
        for (size_t i = 0; i<W.U.size(); i++)
            if (W.U[i].on && W.U[i].ogn == 2) {
                Unit&u = W.U[i];
                u.p = u.goal = u.home = {c.x-300, c.z+2600};
                if (getenv("BIJ")) u.hp = 1;
                if (getenv("DIR")) {  // sam model z wybranej strony
                    u.dir = atof(getenv("DIR"));
                    break;
                }
                for (int k = 0; k<2; k++) W.oddzial(1, k ? GUARD : INF, {c.x-600+k*600, c.z+4300});
                W.order((int)i, AMOVE, {c.x-300, c.z+4300});
                SCX = u.p.x, SCZ = u.p.z-500;
                break;
            }
    }
    if (cfgWalka == 137) {  // chod: wszystkie rodzaje wojska spaceruja tam i z powrotem (rozkazy w syncScene)
        V c = W.pl[0].start;
        for (auto&t : W.T) if (dist(t.p, c)<6000) t.wood = 0, t.grow = 1, t.dead = 99;
        const int T5[5] = {INF, GUARD, LORD, MAGE, ARCH};
        for (int k = 0; k<5; k++) W.oddzial(0, T5[k], {c.x-1700+k*700, c.z-2600});
        W.addU(0, HERO0+(W.pl[0].fac == 3 ? 3 : 0), {c.x+100, c.z-1900});
    }
    if (cfgWalka == 136) {  // ognisty jaszczur: cztery oddzialy ida na niego
        for (auto&u : W.U)
            if (u.on && u.ogn) {
                V c = u.p;
                SCX = c.x, SCZ = c.z;
                for (int k = 0; k<4; k++)
                    for (int i : W.sklad(W.oddzial(0, k<2 ? GUARD : k == 2 ? ARCH : MAGE, {c.x+(k-1.5f)*420, c.z-1500})))
                        W.order(i, AMOVE, c);
                break;
            }
    }
    if (cfgWalka == 134 || cfgWalka == 135) {  // niszczenie: budynki frakcji gracza traca zdrowie i walą sie (krok w gruzKrok)
        V c = W.pl[0].start;
        const int hx = int(c.x/CELL), hz = int(c.z/CELL), T8[8] = {DOM, KOS, KOP, KUZ, WIE, MAG, LES, DOM};
        int k = 0;
        for (auto&t : W.T) if (dist(t.p, c)<5000) t.wood = 0, t.grow = 1, t.dead = 99;
        for (int r = 9; r<22 && k<8; r++)
            for (int a = 0; a<24 && k<8; a++) {
                const int s = BD[T8[k]].size, x = hx+int(sinf(a*.2618f)*r)-s/2, z = hz+int(cosf(a*.2618f)*r)-s/2;
                bool ok = 1;
                for (int i = -1; i <= s; i++)
                    for (int j = -1; j <= s; j++) ok = ok && W.in(x+i, z+j) && !W.blk[z+j][x+i];
                if (!ok) continue;
                int h = W.addB(0, T8[k], x, z);
                if (h >= 0) W.B[h].hp = W.B[h].maxhp, k++;
            }
        if (getenv("MUR"))
            for (size_t h = 0; h<W.B.size(); h++)
                if (W.B[h].on && W.B[h].type == HQ && !W.B[h].own) {
                    W.budujMury((int)h);
                    break;
                }
        SCX = c.x;
        SCZ = c.z;
        zoom = getenv("ZM") ? atof(getenv("ZM")) : 3600;
        memset(W.fog, 2, sizeof W.fog);
        lg("niszczenie: budynkow %d", k);
    }
    if (cfgWalka == 133) {  // glosy stworow: kazdy gatunek walczy ze straznikiem
        static const int G[16] = {WILK, SCIER, KRETO, JASZ, ZEB, TOPI, CIEN, WAZ, KRWIO, GOBL, PELZ, ORKN, BEAST, GOLEM, DEMON, ZOMBI};
        V c = W.pl[0].start;
        c.z += 4200;
        for (auto&t : W.T) if (dist(t.p, c)<3000) t.wood = 0, t.grow = 1, t.dead = 99;
        for (auto&u : W.U) if (dist(u.p, c)<3000) u.on = 0;
        for (int i = 0; i<16; i++) {
            V q{c.x-900+i%4*600, c.z-900+i/4*600};
            int a = W.addU(1, G[i], q), b = W.addU(0, GUARD, {q.x+180, q.z});
            W.U[a].hp = W.U[a].maxhp = W.U[b].hp = W.U[b].maxhp = 900;
            W.order(a, ATTACK, q, W.uref(b));
            W.order(b, ATTACK, q, W.uref(a));
        }
        SCX = c.x;
        SCZ = c.z;
        zoom = 2000;
        memset(W.fog, 2, sizeof W.fog);
    }
    if (cfgWalka == 132) {  // flagi: z przodu osady, z tylu zwykle posterunki, wszystkie frakcje i niczyja
        V c = W.pl[0].start;
        c.z += 4200;
        for (auto&t : W.T) if (dist(t.p, c)<3500) t.wood = 0, t.grow = 1, t.dead = 99;
        for (auto&u : W.U) if (dist(u.p, c)<3500) u.on = 0;
        for (int r = 0; r<2; r++)
            for (int k = 0; k<5; k++) {
                int b = W.addB(k<4 ? k : int(NEU), FLA, int((c.x-1500+k*750)/CELL), int((c.z-450+r*1100)/CELL));
                W.B[b].var = !r;
            }
        SCX = c.x;
        SCZ = c.z;
        zoom = getenv("MZ") ? (float)atof(getenv("MZ")) : 1500;
        sel.clear();
        memset(W.fog, 2, sizeof W.fog);
    }
    if (cfgWalka == 131) {  // worki kopaczy: kopalnie na poziomach 0, 1 i 2, kopacze z ladunkiem ida obok siebie
        zoom = getenv("MZ") ? (float)atof(getenv("MZ")) : 900;
        V c{W.pl[0].start.x, W.pl[0].start.z+1500};
        for (auto&p : W.pl) p.ore = p.wood = 5000;
        W.NIES = W.NIESO = .08f;
        int kop = -1;
        for (int k = 0; k<3; k++) {
            V q = W.freeNear({c.x-900+k*900, c.z+900}, c);
            int b = W.addB(0, KOP, int(q.x/CELL)-1, int(q.z/CELL)-1);
            W.B[b].hp = W.B[b].maxhp;
            W.B[b].lvl = k;
            if (k == 1) kop = b;
            for (int j = 0; j<2; j++) {
                int u = W.addU(0, WORK, {c.x-520+k*420+j*150, c.z-300.f-j*120});
                W.U[u].carry = 20;
                W.U[u].ctype = 0;
                W.U[u].mine = W.bref(b);
                W.U[u].ord = RET;
            }
        }
        if (getenv("LESX")) {
            V q{c.x-400, c.z-1300};  // chata przy najblizszym drzewie
            float naj = 1e9f;
            for (auto&t : W.T)
                if (t.wood>0 && dist(t.p, c)>900 && dist(t.p, c)<naj) naj = dist(t.p, c), q = t.p;
            q = W.freeNear({q.x+(c.x-q.x)*500/dist(q, c), q.z+(c.z-q.z)*500/dist(q, c)}, c);
            kop = W.addB(0, LES, int(q.x/CELL)-1, int(q.z/CELL)-1);
            W.B[kop].hp = W.B[kop].maxhp;
        }
        sel = {W.bref(kop)};
        SCX = c.x;
        SCZ = c.z-300;
        memset(W.fog, 2, sizeof W.fog);
    }
    if (cfgWalka == 133) {  // zaznaczona twierdza gracza: przyciski ulepszen i straz
        for (auto&p : W.pl) p.ore = p.wood = 20000;
        for (size_t h = 0; h<W.B.size(); h++)
            if (W.B[h].on && W.B[h].type == HQ && !W.B[h].own) sel = {W.bref((int)h)};
    }
    if (cfgWalka == 130) {  // mury: MW=0 wlasna brama, 1 troll rzuca w mur wroga, 2 osada; ustawia kamere
        auto ev = [](const char*n, float d) {const char*v = getenv(n); return v ? (float)atof(v) : d;};
        int mw = (int)ev("MW", 0), o = mw == 1;
        for (auto&p : W.pl) p.ore = p.wood = 20000;
        for (size_t h = 0; h<W.B.size(); h++)
            if (W.B[h].on && W.B[h].type == HQ && W.B[h].own == o && !getenv("OW")) {
                W.budujMury((int)h);
                break;
            }
        if (mw == 4) {  // druga twierdza obok: nakladajace sie odcinki obu murow maja zniknac
            int h1 = -1, h2 = -1, s = BD[HQ].size;
            for (size_t h = 0; h<W.B.size(); h++)
                if (h1<0 && W.B[h].on && W.B[h].type == HQ && !W.B[h].own) h1 = (int)h;
            V c = W.B[h1].p;
            for (int q = 0; q<900 && h2<0; q++) {
                float a = q*.31f, d = ev("OD", 6000)+q*4.f;
                int x = int((c.x+sinD(a)*d)/CELL), z = int((c.z+cosD(a)*d)/CELL);
                bool ok = 1;
                for (int i = -s/2-1; i <= s/2+1; i++)
                    for (int j = -s/2-1; j <= s/2+1; j++) ok = ok && W.in(x+i, z+j) && W.blk[z+j][x+i] <= 1;
                if (ok) h2 = W.addB((int)ev("OW", 0), HQ, x-s/2, z-s/2);
            }
            if (h2 >= 0) {
                W.B[h2].hp = W.B[h2].maxhp;
                W.budujMury(h2);
                if (getenv("OW")) W.budujMury(h1);
                int n = 0, r = 0;
                V m[2]{}, g = W.B[h2].p;
                for (auto&p : W.murP) {
                    n += p.pom;
                    if (p.z && !p.pom && (!r || dist(p.p, m[0])>2500) && r<2) m[r++] = p.p;
                }
                lg("dwie twierdze: usunietych czesci %d, rogow %d", n, r);
                V w = ev("RG", 0) == 1 ? m[0] : ev("RG", 0) == 2 ? m[1] : V{(c.x+g.x)*.5f, (c.z+g.z)*.5f};
                if (ev("ZM", 0)>0) zoom = ev("ZM", 0);
                SCX = w.x;
                SCZ = w.z;
                memset(W.fog, 2, sizeof W.fog);
            }
        }
        for (auto&b : W.B) {
            if (mw == 4 || !b.on || !(mw == 2 ? b.type == FLA && b.var : b.type == BRA && b.own == o)) continue;
            V n{sinD(b.kat), cosD(b.kat)};
            SCX = b.p.x;
            SCZ = b.p.z;
            if (mw == 0) {
                W.oddzial(0, GUARD, {b.p.x-n.x*700, b.p.z-n.z*700});
                int e = W.oddzial(1, INF, {b.p.x+n.x*1500, b.p.z+n.z*1500});
                for (int i : W.sklad(e)) W.order(i, AMOVE, b.p);
            }
            if (mw == 1) {
                W.pl[0].upM[UP_GLAZY] = 1;
                for (int k = -1; k<2; k++) {
                    int i = W.addU(0, TROLL, {b.p.x+n.x*1250+n.z*k*420, b.p.z+n.z*1250-n.x*k*420});
                    W.U[i].hp = W.U[i].maxhp = 9000;
                    W.order(i, ATTACK, b.p, W.bref(int(&b-&W.B[0])));
                }
                SCX += n.x*600;
                SCZ += n.z*600;
            }
            if (mw == 2 && ev("MO", 0)) b.own = 0;
            break;
        }
        if (mw == 5)  // odcinek muru zamieniony w brame: MB=0 tylko zaznaczony, MB=1 zamieniony
            for (size_t h = 0; h<W.B.size(); h++) {
                int m[3];
                if (!W.B[h].on || W.B[h].type != MUR || W.B[h].own != o || W.mozeBrama(o, (int)h, m) || m[1]<0 || m[2]<0) continue;
                SCX = W.B[h].p.x;
                SCZ = W.B[h].p.z;
                W.pl[o].ore = W.pl[o].wood = 5000;
                if (ev("MB", 0)>0) lg("w brame: %d", W.wBrame(o, (int)h));
                sel = {W.bref((int)h)};
                break;
            }
        if (mw == 3)
            for (size_t h = 0; h<W.B.size(); h++)
                if (W.B[h].on && W.B[h].type == HQ && !W.B[h].own) {
                    for (auto&b : W.B)
                        if (b.on && murow(b.type) && int(&b-&W.B[0])%3) b.on = 0, W.zwolnij(int(&b-&W.B[0]));
                    sel = {W.bref((int)h)};
                }
        zoom = ev("MZ", 2300);
    }
    if (cfgWalka == 40) {
        for (auto&o : W.OZ)
            if (o.t == 4) {
                SCX = o.p.x;
                SCZ = o.p.z;
                break;
            }
        zoom = 1700;
        for (int k = -1; k<2; k += 2) W.addU(0, INF, W.freeNear({SCX+k*700, SCZ+300*k}, {SCX, SCZ}));
    }
    if (cfgWalka == 37) {
        V c = W.freeNear({W.S*.36f, W.S*.36f}, W.pl[0].start);
        SCX = c.x;
        SCZ = c.z;
        zoom = 3000;
        for (int k = -1; k<2; k++) W.addU(0, INF, W.freeNear({SCX+k*1300, SCZ+(k ? 700 : -700)}, {SCX, SCZ}));
    }
    if (cfgWalka)
        for (auto&x : W.pl[0].pcd) x = 0;
    fogKrok(9);
    przygotujRuiny();
    mode = 1;
    tab = 0;
    placing = 0;
    if (W.nauka) return;
    say(W.tryb == 2 ? "Obroń się przed szesnastoma falami stworów!" : W.tryb
        ? "Zdobądź Wieżę Xardasa i utrzymaj ją przez 8 minut!" : "Zniszcz wszystkie kwatery główne wroga!");
    if (!cfgSpec) say("Kopacze sami wydobywają rudę. Drewno zbierają leśnicy z chaty leśniczego", 0xFFFFE070);
    static const char*CH[3] = {"napastnik, atakuje wcześnie", "budowniczy, stawia na rozwój",
        "łowca, poluje na posterunki i osady"};
    if (!cfgSpec && W.tryb != 2)
        for (int i = 0, n = 0; i<W.np && n<4; i++)
            if (W.pl[i].alive && !W.pl[i].human && W.wr(i, me))
                n++, say((std::string(TL(FN[W.pl[i].fac]))+": "+TL(CH[W.pl[i].chr])).c_str(), PC[i]);
    lg("start mapa %d frakcja %d drzewa %zu", mapSel, facSel, W.T.size());
}

static int wygT(const Unit&u) {return u.type;}
static bool przew(const Unit&u) {return u.type == BEAST && u.dow;}  // wiekszy przewodnik stada
