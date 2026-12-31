// ==========================================================================
// Widok jednostek i budynków
// Co klatkę przenosi stan zasad gry na modele: ruch, walka, ozdoby, harpie, efekty.
// ==========================================================================
// katapulta: podwozie i osobne ramie, ktore wyrzuca glaz i wolno wraca
// modele ozdob z gry (RTS_BEZ: krzak z fioletowymi kisciami z plikow gry) i podniesienie, gdy srodek modelu jest nad
// jego spodem
static void kataV(size_t i, Unit&u, UV&v, float dt) {
    bool wid = widU(u);
    int ox = OX();
    if (!v.kat) {
        if (!wid) return;
        char n[24];
        sprintf(n, "RTS_KAT%d.3DS", std::min(ufac(u), 2));
        v = UV();
        v.gen = u.gen;
        v.p = u.p;
        v.dir = u.dir;
        v.kat = vob(n, ox+u.p.x, -4000, u.p.z, 0);
        v.ram = vob("RTS_RAM.3DS", ox+u.p.x, -4000, u.p.z, 0);
    }
    float k = 1-expf(-dt*9);
    v.p.x += (u.p.x-v.p.x)*k;
    v.p.z += (u.p.z-v.p.z)*k;
    float d = u.dir-v.dir;
    while (d>3.1416f) d -= 6.2832f;
    while (d<-3.1416f) d += 6.2832f;
    v.dir += d*(1-expf(-dt*3.5f));
    const float S = 1.5f;
    float y = (wid ? 0 : -4000)+(u.moving ? 2.5f*sinf(GetTickCount()*.02f+i) : 0), t = UD[KATA].cd-u.cd,
        a = u.cd <= 0 || t<0 ? -1.12f : t<.16f ? -1.12f+1.45f*t/.16f : t<.6f ? .33f
        : std::max(-1.12f, .33f-1.45f*(t-.6f)/2.8f);
    setPos(v.kat, ox+v.p.x, y, v.p.z, v.dir, S);
    float X = v.p.x+sinf(v.dir)*10*S, Z = v.p.z+cosf(v.dir)*10*S;
    tilt(v.ram, ox+X, y+75*S+wys(ox+v.p.x, v.p.z)-wys(ox+X, Z), Z, v.dir, S, a, v.dir);
}

// Bestia ZOLA: chomik zlozony z tulowia, dwoch lapek i dwoch stop. Podskakuje w marszu, przed ciosem odchyla sie i wali calym ciezarem.
static const struct {const char*n; float x, y, z;}CHOM[4] = {{"RTS_CHLP.3DS", 8.9f, 34.4f, 36.6f}, {"RTS_CHLL.3DS", -11.1f, 34, 35.8f},
    {"RTS_CHSP.3DS", 26.1f, 5.7f, 2.9f}, {"RTS_CHSL.3DS", -24.6f, 5.6f, 1.8f}};
static const float CHOMS = 5.6f;  // skala przesuniec; same siatki maja juz docelowa wielkosc
struct Obr {
    float m[3][3];
};
static Obr obr(float py, float px, float pz) {  // obrot: przechyl (z), pochyl (x), kierunek (y)
    float a = cosf(py), b = sinf(py), c = cosf(px), d = sinf(px), e = cosf(pz), f = sinf(pz);
    return {{{a*e+b*d*f, -a*f+b*d*e, b*c}, {c*f, c*e, -d}, {-b*e+a*d*f, b*f+a*d*e, a*c}}};
}
static V3 obroc(const Obr&o, float x, float y, float z) {
    return {o.m[0][0]*x+o.m[0][1]*y+o.m[0][2]*z, o.m[1][0]*x+o.m[1][1]*y+o.m[1][2]*z, o.m[2][0]*x+o.m[2][1]*y+o.m[2][2]*z};
}
static void ustaw(void*v, const Obr&o, float x, float y, float z) {
    M4 m{};
    for (int i = 0; i<3; i++)
        for (int j = 0; j<3; j++) m.m[i][j] = o.m[i][j];
    m.m[0][3] = x;
    m.m[1][3] = y;
    m.m[2][3] = z;
    m.m[3][3] = 1;
    T_<>(0x5EE760, v, &m);
}
static void chomU(void*tu, void**lap, V p, float y, float dir, float poch, float prz, float lapy, float krok) {
    const Obr o = obr(dir, poch, prz);
    const float X = OX()+p.x, Y = y+wys(OX()+p.x, p.z), Z = p.z;
    ustaw(tu, o, X, Y, Z);
    for (int k = 0; k<4; k++) {
        if (!lap[k]) continue;
        const bool st = k>1;
        const float f = st ? krok*(k == 2 ? 1 : -1) : 0;
        V3 q = obroc(o, CHOM[k].x*CHOMS, (CHOM[k].y+(st ? std::max(0.f, f)*9 : -lapy*9))*CHOMS, (CHOM[k].z+(st ? f*9 : lapy*7))*CHOMS);
        ustaw(lap[k], obr(dir, poch+(st ? -f*.35f : lapy*.9f), prz), X+q.x, Y+q.y, Z+q.z);
    }
}
static void chomV(Unit&u, UV&v, float dt) {
    const bool wid = widU(u);
    if (!v.kat) {
        if (!wid) return;
        if (v.npc) rmVob(v.npc), rmVob(v.glaz), rmVob(v.ban);
        v = UV();
        v.gen = u.gen;
        v.p = u.p;
        v.dir = u.dir;
        v.kat = vob("RTS_CHOM.3DS", OX()+u.p.x, -4000, u.p.z, 0);
        for (int k = 0; k<4; k++) v.lap[k] = vob(CHOM[k].n, OX()+u.p.x, -4000, u.p.z, 0);
    }
    const float k = 1-expf(-dt*9), ox = v.p.x, oz = v.p.z;
    v.p.x += (u.p.x-v.p.x)*k;
    v.p.z += (u.p.z-v.p.z)*k;
    float d = u.dir-v.dir;
    while (d>3.1416f) d -= 6.2832f;
    while (d<-3.1416f) d += 6.2832f;
    v.dir += d*(1-expf(-dt*5));
    const float s = len(v.p.x-ox, v.p.z-oz);
    v.sp += ((dt>0 ? s/dt : 0)-v.sp)*(1-expf(-dt*8));
    const float ruch = std::min(1.f, v.sp/140), pf = v.run;
    v.run += s*.0135f;
    if (ruch>.4f && int(pf/3.1416f) != int(v.run/3.1416f) && wid) snd("GOL_STEPBOOM", v.p, .4f), pfx("STOMPERDUST", v.p, 15, .8f), trzes = std::max(trzes, .05f);
    float poch = 0, lapy = .12f*sinf(GetTickCount()%3600000*.004f);
    const float t = 1.96f-u.atk;
    if (u.atk>0 && t<.14f) poch = -.32f+.78f*t/.14f, lapy = -.8f+2.1f*t/.14f;
    else if (u.atk>0 && t<1) poch = .46f*(1-(t-.14f)/.86f), lapy = 1.3f*(1-(t-.14f)/.86f);
    else if (u.tgt && u.kom+u.cd>0 && u.cd<.45f && ruch<.3f) poch = -.32f*(1-u.cd/.45f), lapy = -.8f*(1-u.cd/.45f);
    v.wal += (poch-v.wal)*(1-expf(-dt*22));
    if (v.dt<=0 && u.atk>0 && wid) snd("TRO_ATTACK", v.p, 1, 0, ZOLHZ), snd("GOL_FALLDOWN", v.p, .7f), pfx("STOMPERDUST", {v.p.x+sinf(v.dir)*260, v.p.z+cosf(v.dir)*260}, 20, 1.6f), trzes = std::max(trzes, .16f);
    v.dt = u.atk;
    if (TST) {
        static int li = 0;
        if (li++%60 == 0) lg("bestia p %.0f %.0f dir %.2f wal %.2f run %.2f sp %.0f wid %d wizual %p teren %.0f czas %.4f", v.p.x, v.p.z, v.dir, v.wal, v.run, v.sp, wid, F(v.kat, 0xB8, void*), wys(OX()+v.p.x, v.p.z), dt);
    }
    const float oddech = 1+.6f*sinf(GetTickCount()%3600000*.0021f);
    chomU(v.kat, v.lap, v.p, (wid ? 0 : -4000)+ruch*52*fabsf(sinf(v.run))+oddech, v.dir, v.wal+ruch*.07f, ruch*.11f*sinf(v.run), lapy, ruch*cosf(v.run));
}
static void chomPadl(UV&v) {
    ChTrup c{{v.kat, v.lap[0], v.lap[1], v.lap[2], v.lap[3]}, v.p, v.dir, 0};
    chT.push_back(c);
    v = UV();
}
static void chomTrupy(float dt) {  // przewraca sie na plecy, lezy i zapada w ziemie
    for (size_t i = 0; i<chT.size(); i++) {
        ChTrup&c = chT[i];
        const float o = c.t;
        c.t += dt;
        const float q = std::min(1.f, c.t/.9f);
        if (o<.85f && c.t >= .85f) snd("GOL_FALLDOWN", c.p, 1), pfx("STOMPERDUST", c.p, 30, 2.5f), trzes = std::max(trzes, .25f);
        chomU(c.c[0], c.c+1, c.p, q*q*150-std::max(0.f, c.t-4)*130, c.dir, -1.5f*q*q, 0, .6f*sinf(c.t*9)*std::max(0.f, 1-c.t/3), 0);
        if (c.t<8.5f) continue;
        for (auto&x : c.c) rmVob(x);
        chT.erase(chT.begin()+i--);
    }
}

// harpie: kraza nad cala mapa jak ptaki; nie sa jednostkami, wiec nikt ich nie atakuje
static const struct {
    const char*m;
    float y;
}OZM[36] = {{"OW_LOB_BUSH_V1", 0}, {"OW_LOB_BUSH_V7", 0}, {"OW_LOB_BUSH_V2", 0}, {"OW_BUSHES_01", 0}, {"RTS_BEZ", 0},
    {"OW_LOB_BUSH_V8", 4}, {"OW_LOB_BUSH_V2", 0}, {"OW_LOB_BUSH_REED_V1", 0}, {"MIN_LOB_COUPLESTONES", 60},
    {"OW_LOB_TREE_DESTROYED_V2", 0}, {"OW_LOB_TREE_ROOT_V2", 70}, {"ORC_SKELETON_V2", 16},
    {"OC_BARRELS_STRUBBELIG", 52}, {"OW_LOB_FENCE_V1", 0}, {"ORC_BROKENCART", 150}, {"OC_FIREWOOD_V2", 0},
    {"ITFO_PLANTS_HERB_03", 0}, {"ITFO_PLANTS_SERAPHIS_01", 1}, {0, 0}, {0, 0}, {"MIN_LOB_SOLDIERSHUT", 0},
    {"OW_PLANKHUTII", 60}, {"OW_BROKENHUT", 235},
    {"RTS_PAL0", 0}, {"RTS_PAL1", 0}, {"ORC_STATUE_02", 353}, {"ORC_SKULLSONSTAFF", 49}, {"ORC_SKULLSONFLOOR", 16},
    {"ORC_STANDING_LAMP_LARGE", 113}, {"ORC_SKELETON_V1", 34}, {"ORC_SKELETON_V3", 12}, {"ORC_SKELETON_V4", 17},
    {"RTS_TREE8", 0}, {"OW_LOOKOUT", 0}, {"OW_LOB_BUSH_WATER_V1", 0}, {"RTS_DOM3", 0}};

static void ozdobyV(float dt) {
    static float t = 0;
    if (ozV.size() != W.OZ.size()) {
        for (auto&o : ozV) rmVob(o.v);
        ozV.assign(W.OZ.size(), OzV());
        t = 0;
        for (size_t i = 0; i<W.OZ.size(); i++) {
            auto&o = W.OZ[i];
            if (!OZM[o.t].m) continue;
            char n[48];
            sprintf(n, "%s.3DS", OZM[o.t].m);
            ozV[i].v = vob(n, OX()+o.p.x, OZM[o.t].y*o.sc, o.p.z, o.dir, o.sc);
            ozV[i].y = wys(OX()+o.p.x, o.p.z);
        }
    }
    if ((t -= dt)>0) return;
    t = .4f;
    for (size_t i = 0; i<ozV.size(); i++) {
        auto&v = ozV[i];
        if (!v.v || v.off) continue;
        auto&o = W.OZ[i];
        for (auto&b : W.B)
            if (b.on && !World::ozTwarda(o.t) && dist(b.p, o.p)<BD[b.type].size*130+90) {
                v.off = 1;
                rmVob(v.v);
                break;
            }
        if (v.off) continue;
        float y = wys(OX()+o.p.x, o.p.z);
        if (fabsf(y-v.y)>3) v.y = y, setPos(v.v, OX()+o.p.x, OZM[o.t].y*o.sc, o.p.z, o.dir, o.sc);
    }
}

static void harpie(float dt) {
    auto los = [](float a, float b) {return a+(b-a)*(rand()/(float)RAND_MAX);};
    if (HA.empty()) {
        int n = std::max(4, std::min(12, W.S/2600));
        for (int i = 0; i<n; i++) {
            Harpia h;
            h.p = {los(.05f, .95f)*W.S, los(.05f, .95f)*W.S};
            if (TST && cfgWalka == 37) h.p = {SCX+los(-900, 900), SCZ+los(-700, 700)};
            h.cel = {los(.05f, .95f)*W.S, los(.05f, .95f)*W.S};
            if (TST && cfgWalka == 37) h.cel = {SCX, SCZ};
            h.dir = los(0, 6.28f);
            h.ob = los(0, 6.28f);
            h.y = los(520, 820);
            h.gl = los(4, 40);
            int wm;
            h.n = mkNpc(0, HARP, OX()+h.p.x, h.p.z, h.dir, &wm);
            if (h.n) HA.push_back(h);
        }
        if (HA.empty()) HA.push_back(Harpia());
    }
    for (auto&h : HA) {
        if (!h.n) continue;
        float o = dist(h.p, h.cel);
        if (o<700 && !(TST && cfgWalka == 37)) h.cel = {los(.04f, .96f)*W.S, los(.04f, .96f)*W.S};
        h.ob += dt*.5f;
        float d = atan2f(h.cel.x-h.p.x, h.cel.z-h.p.z)+.9f*sinf(h.ob*.7f)-h.dir;
        while (d>3.1416f) d -= 6.2832f;
        while (d<-3.1416f) d += 6.2832f;
        h.dir += std::max(-.75f, std::min(.75f, d))*dt;
        h.p.x += sinf(h.dir)*430*dt;
        h.p.z += cosf(h.dir)*430*dt;
        h.p.x = std::max(100.f, std::min(W.S-100.f, h.p.x));
        h.p.z = std::max(100.f, std::min(W.S-100.f, h.p.z));
        if ((h.chk -= dt) <= 0) {
            h.chk = .6f;
            if (!isAni(h.n, "S_FISTRUNL")) ani(h.n, "S_FISTRUNL");
        }
        if (void*m = model(h.n))
            for (int c = 0, ile = std::min(6, F(m, 0x34, int)); c<ile; c++)
                if (void*a = F(m, 0x38+4*c, void*))
                    if (void*pr = F(a, 0, void*)) F(pr, 0xE0, u8) &= ~0x10;
        bool wi = odkryte(h.p);
        setPos(h.n, OX()+h.p.x, wi ? h.y+70*sinf(h.ob*1.3f) : -4000, h.p.z, h.dir);
        if ((h.gl -= dt) <= 0) {
            h.gl = los(25, 70);
            if (wi && dist(h.p, {SCX, SCZ})<zoom) snd("HAR_AMBIENT", h.p, .35f);
        }
    }
}

// znak oddzialu na sztandarze dowodcy, numery jak ZN w baner.py
static int znakOd(int f, int t) {
    static const int Z[2][7] = {{-1, 0, 1, -1, 3, 4, 5}, {-1, 6, 2, -1, 7, 8, 9}};
    if (t<INF || t>MAGE) return -1;
    return t == ARCH && f == 0 ? 2 : Z[f == 3][t];
}

// Sztandar na plecach dowodcy (kolysze sie w marszu) albo ladunek robotnika: worek rudy lub skrzynka z drewnem.
static void naPlecach(size_t i, Unit&u, UV&v, float ox, bool wid) {
    if (u.dow && !przew(u)) {
        if (!v.ban) {
            char b[32];
            int zn = znakOd(ufac(u), u.type);
            if (u.own<GRM && zn >= 0) sprintf(b, "RTS_BJ%dK%d.3DS", zn, kolG[u.own]);
            else sprintf(b, "RTS_BAN%d.3DS", ufac(u));
            v.ban = vob(b, ox+v.p.x, -4000, v.p.z, v.dir);
        }
        float kr = std::min(1.f, v.sp/300), y = wid ? -6+7*kr*sinf(GetTickCount()*.012f+i) : -4000;
        setPos(v.ban, ox+v.p.x, y, v.p.z, v.dir+.05f*kr*sinf(GetTickCount()*.006f+i), 1.2f);
    } else if (World::niesie(u)) {  // skrzynia z ruda albo drewnem, niesiona przed soba w obu rekach
        Bld*b = W.gb(u.mine);
        const int pw = b && b->type == (u.ctype ? LES : KOP) ? b->lvl : 0;  // ulepszony budynek: wieksza skrzynia
        const bool ork = ufac(u) == 3;
        const float sk = (ork ? 1.4f : .84f)*(1+.1f*pw), z = ork ? 98 : 60+3*pw;
        if (!v.ban) v.ban = vob(u.ctype || (TST && getenv("DREWNO")) ? "RTS_SKR1.3DS" : "RTS_SKR0.3DS", ox+v.p.x, -4000, v.p.z, v.dir, sk);
        const float y = wid ? (ork ? 166 : 164)-34*sk+2*sinf(GetTickCount()*.0136f+i) : -4000;
        setPos(v.ban, ox+v.p.x+sinf(v.dir)*z, y, v.p.z+cosf(v.dir)*z, v.dir, sk);
    } else if (v.ban) rmVob(v.ban);
}

// Spokojne stworzenia: skubia trawe, drapia sie, wesza, spia. sp: nic sie nie dzieje, w: rodzaj ruchu (0 stoi).
static void zachowanie(Unit&u, UV&v, float dt, bool sp, int w) {
    if (sp && w == 0 && v.an == 0 && dziki(u.type)) {
        static const char*Z[9][4] = {{"R_SCRATCH", "R_HOWL", "T_STAND_2_EAT", "R_SCRATCH"},
            {"T_STAND_2_EAT", "T_STAND_2_EAT", "T_STAND_2_EAT", "R_PICKFLY"},
            {"T_DIG", "T_SNIFF", "R_SCRATCH", "T_DIG"}, {"T_STAND_2_EAT", "T_STAND_2_SLEEP", "T_PERCEPTION",
            "T_STAND_2_EAT"}, {"R_CLEAN", "T_STAND_2_EAT", "R_HAPPY", "R_CLEAN"},
            {"R_SCRATCHFLOOR", "R_SNIFF", "R_SCRATCH", "R_SNIFF"}, {"T_STAND_2_SLEEP", "R_SCRATCH2", "R_SNIFF",
            "T_STAND_2_SLEEP"}, {"S_FISTWALK", "S_FISTWALK", "S_FISTWALK", "S_FISTWALK"}, {0, 0, 0, 0}};
        v.zT -= dt;
        if (v.zach) {
            bool dl = strncmp(v.zach, "T_STAND_2", 9) == 0 || v.zach[0] == 'S';
            if (v.zT <= 0 || (!dl && v.zT<5.6f && !isAni(v.npc, v.zach))) {
                if (dl) ani(v.npc, strstr(v.zach, "EAT") ? "T_EAT_2_STAND" : "S_FISTRUN");
                v.zach = 0;
                v.chk = dl ? 1.f : 0;
                v.zT = 1.f+(rand()%50)*.1f;
            }
        } else if (v.zT <= 0) {
            v.zach = Z[u.type-WILK][rand()&3];
            v.zT = v.zach ? 6.f+(rand()%50)*.1f+(u.type == WAZ ? 14 : 0) : 5;
            if (v.zach) ani(v.npc, v.zach);
        }
    } else if (v.zach) {
        v.zach = 0;
        v.zT = 1.5f;
        v.chk = 0;
        if (w) animate(v, w, wygT(u), 1);
    }
}

// jak szybko niesie postac chod z plikow Gothica (cm/s w skali moda): z bronia w reku krok jest dluzszy
static float chodG(const UV&v, bool ork) {
    const int p = preW(v);
    const bool br = p>1 && p != 7;
    return 1.4f*(ork ? br ? 244 : p == 7 ? 169 : 165 : br ? 195 : 143);
}

// Wszyscy walczacy wrecz (wojownicy, straznicy, magnaci, bohaterowie, zaloga budynkow) nosza bron na plecach albo przy pasie, dobywaja jej do walki; robotnik ze skrzynia odklada narzedzie na plecy.
// Dobywanie i chowanie broni oryginalnymi ruchami Gothica (T_MOVE_2_1HMOVE i podobne). Graja tylko gorna polowa ciala,
// wiec dzialaja tez w marszu, a bron przechodzi miedzy reka i pasem w tej samej klatce co w grze.
static void rece(Unit&u, UV&v, float dt) {
    const bool ork = ufac(u) == 3 || (u.type >= HERO0 && HF[u.type-HERO0] == 3), strz = v.pre == 5 || v.pre == 6 || v.pre == 8;
    const bool wrecz = World::szermierz(u.type) && u.type != SZKIEL && (v.pre == 3 || v.pre == 4);
    if (wrecz || (World::piechur(u.type) && u.type != WORK && (strz || v.pre == 7))) {
        const char*sch = v.pre == 3 ? "ZS_SWORD" : v.pre == 4 ? "ZS_LONGSWORD" : v.pre == 5 ? "ZS_BOW" : "ZS_CROSSBOW";
        const bool wal = u.tgt || u.atk>0 || u.walT>0 || u.hurt>0 || u.blok>0 || u.cof || u.okr || u.chw>0;
        const bool nowy = v.wal == 0 && !wal;  // swiezo wyszkolony ma bron schowana od razu
        if (wal) v.wal = 3.5f;
        else v.wal -= dt;
        const bool chce = v.wal <= 0;
        char b[40];
        sprintf(b, v.scho ? "T_MOVE_2_%sMOVE" : "T_%sMOVE_2_MOVE", PRE[v.pre]);
        if (v.dob>0 && (chce == v.scho || u.atk>0)) {  // zmiana zdania albo cios: konczy ruch od razu
            if (void*x = gra(v.npc, b)) F(x, 0xC, float) = 60;
            v.dob = 0;
        }
        bool zmien = 0;
        if (v.dob>0) zmien = (v.dob -= dt) <= 0;
        else if (chce != v.scho) {
            zmien = nowy || u.atk>0 || !widac(u.p);
            if (!zmien) {
                ani(v.npc, b);
                const float kl = v.pre == 7 ? 14 : 7, n = ork ? 20 : v.pre == 5 || v.pre == 7 ? 19 : v.pre == 6 ? 39 : 24;
                v.dob = (v.scho ? kl : n-kl)/25;
                if (!isAni(v.npc, b)) zmien = 1, v.dob = 0;
                if (TST) {
                    static int li[9][2] = {};
                    if (li[v.pre][v.scho]++%20 == 0) lg("ruch broni %s gra=%d frakcja %d typ %d", b, isAni(v.npc, b), ufac(u), u.type);
                }
            }
        }
        if (zmien) {
            bool ok = v.pre == 7;
            if (v.scho) ok = ok || przeloz(v.npc, sch, v.lewa ? "ZS_LEFTHAND" : "ZS_RIGHTHAND");
            else if (!ok) {
                ok = przeloz(v.npc, "ZS_RIGHTHAND", sch);
                if (!ok) ok = v.lewa = przeloz(v.npc, "ZS_LEFTHAND", sch);
            }
            v.scho = !v.scho;
            v.dob = 0;
            if (TST) {
                static int li[9][2] = {};
                if (li[v.pre][v.scho]++%20 == 0) lg("bron %s %s ok=%d frakcja %d typ %d dom %d", v.scho ? "schowana na" : "dobyta z", sch, ok, ufac(u), u.type, (int)u.dom);
            }
            if (ok && v.pre != 7 && !v.scho && widac(u.p)) snd(strz ? "DRAWSOUND_BOW" : "DRAWSOUND_ME", u.p, .3f);
            v.an = -1;
        }
    }
    if (u.type == WORK && World::niesie(u) != v.nies) {
        v.nies = !v.nies;
        if (v.nies) przeloz(v.npc, "ZS_RIGHTHAND", "ZS_LONGSWORD");
        else przeloz(v.npc, "ZS_LONGSWORD", "ZS_RIGHTHAND");
        v.an = -1;
    }
}

static void syncScene(float dt) {
    int ox = OX();
    ozdobyV(dt);
    zycie(dt);
    chomTrupy(dt);
    harpie(dt);  // fale i blyskawice Bariery
    if (wodV) {
        DWORD n = GetTickCount();
        static DWORD nx[3] = {};
        static bool on[3] = {};
        for (int k = 1; k<3; k++)
            if (n>nx[k]) {
                on[k] = !on[k];
                nx[k] = n+(on[k] ? 90+rand()%260 : 500+rand()%2600);
                setPos(barV[k], ox, on[k] ? 0 : -6000, 0, 0);
            }
    }
    if (cfgWalka == 138) {  // proba bestii
        static float gt = 0;
        static int gk = 0;
        if ((gt += dt)>.8f && gk<3)
            for (auto&u : W.U) if (u.on && u.ogn == 2 && (gt = 0, 1)) powiedz(W.pl[me].fac, u.type, gk++, ZOLHZ);
        for (auto&u : W.U) if (u.on && u.ogn == 2) SCX = u.p.x, SCZ = u.p.z-100;
        zoom = getenv("ZM") ? atof(getenv("ZM")) : 1500;
    }
    if (cfgWalka == 137) {  // proba chodu
        static float t = 1;
        static int k = 0;
        if ((t -= dt) <= 0) {
            t = 2.4f;
            k++;
            if (getenv("WROG") && k == 3)
                for (int q = 0; q<5; q++) {
                    int w = W.addU(1, GOLEM, {W.pl[0].start.x-1700+q*700, W.pl[0].start.z-3700});
                    if (w >= 0) W.U[w].hp = W.U[w].maxhp = 700;
                }
            if (getenv("WROG") && k>2) k = 100;
            else
            for (size_t i = 0; i<W.U.size(); i++)
                if (Unit&u = W.U[i]; u.on && !u.own && u.type != WORK && !u.dom && u.p.z<W.pl[0].start.z-1000) W.order((int)i, MOVE, {u.p.x+(k%2 ? 520 : -520), u.p.z});
        }
        SCX = W.pl[0].start.x-300, SCZ = W.pl[0].start.z-2400;
        zoom = getenv("ZM") ? atof(getenv("ZM")) : 1500;
    }
    for (size_t i = 0; i<W.U.size() && i<4100; i++) {
        Unit&u = W.U[i];
        UV&v = uv[i];
        if (v.kat && v.lap[0] && (!u.on || v.gen != u.gen || u.ogn != 2)) chomPadl(v);
        if (v.kat && !v.lap[0] && (!u.on || v.gen != u.gen || u.type != KATA)) {
            V q = v.p;
            rmVob(v.kat);
            rmVob(v.ram);
            v = UV();
            pfx("STOMPERDUST", q, 40, 2);
            pfx("CPFX_WOOD", q, 90, 1.5f);
            pfx("FIRE_SMOKE", q, 30, 3);
        }
        if (v.npc && (!u.on || v.gen != u.gen)) {
            ani(v.npc, "T_DEADB");
            corpses.push_back({v.npc, 6});
            rmVob(v.glaz);
            rmVob(v.ban);
            v = UV();
        }
        if (!u.on) continue;
        if (u.ogn == 2) {
            chomV(u, v, dt);
            continue;
        }
        if (u.type == KATA) {
            kataV(i, u, v, dt);
            continue;
        }
        bool wid = widU(u);
        int zb = u.type == HERO0 ? W.upMa(u.own, UP_RUNY)+2*W.upMa(u.own, UP_URI) : 0;
        if (v.npc && zb != v.zbr) {
            rmVob(v.npc);
            rmVob(v.glaz);
            v = UV();
        }
        upW = zb;
        if (!v.npc && !wid) continue;
        if (v.npc && (v.fores != u.fores || v.prz != przew(u))) {
            rmVob(v.npc);
            rmVob(v.glaz);
            rmVob(v.ban);
            v = UV();
        }
        if (!v.npc) {
            v.fores = u.fores;
            v.prz = przew(u);
            v.zbr = zb;
            v.npc = mkNpc(ufac(u), u.fores ? -1 : wygT(u), ox+u.p.x, u.p.z, u.dir, &v.pre, u.zad == 4 ? -2 : przew(u) || u.zad == 3 ? -1 : u.zad == 5 ? -3 : u.ogn ? -4 : u.kto,
                u.od || u.type == GOLEM ? u.wz : (int)i*3+u.gen);
            if (v.npc && u.type == TROLL && u.own<NEU && !u.fores) zakuj(v.npc);
            if (v.pre == 6 && ufac(u) == 3) v.pre = 8;
            if (v.npc && World::piechur(u.type) && u.type != WORK && u.type != HERO0 && ufac(u) != 3 && !(u.type >= HERO0 && HF[u.type-HERO0] == 3))
                nakladka(v.npc, v.pre == 7 ? "HUMANS_MAGE.MDS" : "HUMANS_MILITIA.MDS");  // chod straznikow i magow z Gothica; Bezimienny ma wlasny
            if (v.npc && u.type == WORK) nakladka(v.npc, ufac(u) == 3 ? "ORC_RTSN.MDS" : "HUMANS_RTSN.MDS");
            v.gen = u.gen;
            v.p = u.p;
            v.dir = u.dir;
            v.an = -1;
            if (!v.npc) continue;
        }
        if (wid && World::szermierz(u.type)) szkolenie(v, World::styl(u), ufac(u) == 3);
        float k = 1-expf(-dt*11);
        V op = v.p;
        V cel = u.p;
        if (i<4100 && wilczy(u)) {
            Gryz&g = gryz[i];
            if (g.gen != u.gen) g = Gryz(), g.gen = u.gen;
            if (g.walka>0) {
                float o = (wypad(g.t)*105-45)*(przew(u) ? 1.4f : 1)*std::min(1.f, g.walka*3);
                cel.x += sinf(u.dir)*o;
                cel.z += cosf(u.dir)*o;
            }
        }
        if (u.atk>0 && !wilczy(u) && World::szermierz(u.type)) {  // wypad w przod przy ciosie
            float o = 34*sinf(3.14159f*std::min(1.f, u.atk/.66f));
            cel.x += sinf(u.dir)*o;
            cel.z += cosf(u.dir)*o;
        }
        v.p.x += (cel.x-v.p.x)*k;
        v.p.z += (cel.z-v.p.z)*k;
        float stp = dist(op, v.p);
        v.sp += (stp/std::max(dt, .001f)-v.sp)*(1-expf(-dt*9));
        float d = u.dir-v.dir;
        while (d>3.1416f) d -= 6.2832f;
        // wysokosc z kosci stop, na biezaco; szczyt z ostatniej chwili, zeby bieg nie wbijal postaci w ziemie
        while (d<-3.1416f) d += 6.2832f;
        v.dir += d*(1-expf(-dt*8));
        static float off[4100];
        if (v.t <= 0 || (wid && ((GetTickCount()>>4)+i)%4 == 0)) {
            float k = kosc(v.npc), n;
            if (u.type == DEMON) {
                void*m = model(v.npc);
                n = m && F(m, 0xE8, float)<-10 && F(m, 0xE8, float)>-400 ? -F(m, 0xE8, float) : 150;
            } else n = k>-400 && k<-10 ? -k+4*usc(u.type) : 100;
            if (v.t <= 0) off[i] = n, v.t = 1;
            else off[i] = n>off[i] ? std::min(n, off[i]+20) : std::max(n, off[i]-2.5f);
        }  // baner na plecach dowodcy, kolysze sie w marszu
        setPos(v.npc, ox+v.p.x, off[i]-(wid ? 0 : 4000), v.p.z, v.dir);
        naPlecach(i, u, v, ox, wid);
        rece(u, v, dt);
        if (TST && v.nies) {  // proba NIES: kamera przy niosacym skrzynie
            static const char*nx = getenv("NIES");
            static int kt = -1;
            if (nx && (kt<0 || !W.U[kt].on || !World::niesie(W.U[kt])) && u.ctype == atoi(nx)) kt = (int)i;
            if (nx && kt == (int)i) SCX = u.p.x, SCZ = u.p.z, zoom = 620;
        }
        bool sp = World::spokoj(u);
        bool work = (u.ord == GORE || u.ord == GWOOD || u.ord == PLANT) && u.atk>0 && !u.moving;
        bool mv;
        if (u.moving) v.hold = .4f;
        else v.hold -= dt;
        mv = v.an == 1 ? (v.sp>70 && v.hold>0 && (u.moving || u.atk <= 0)) : (u.moving && v.sp>100);
  // bieg tylko przy faktycznym ruchu; zablokowany w tloku stoi
        if (sp) mv = u.moving || (v.an == 4 && v.sp>25 && v.hold>0);
        if (World::niesie(u)) mv = u.moving || (v.sp>25 && v.hold>0);
        if (u.okr || u.cof || u.blok>0) mv = 0;
        int w = mv ? (sp || u.type == WAZ || World::niesie(u) || World::idzie(u) ? 4 : 1) : u.blok>0 ? 5 : (u.atk>0 ? (work ? 3 : 2) : 0);
        if (u.okr) v.kr = .15f, v.krS = u.okr;
        else v.kr -= dt;
        if (w == 0 && v.kr>0) w = v.krS>0 ? 6 : 7;
        if (u.cof) w = 7+u.cof, v.kr = 0;
        v.cs = u.cios;
        bool re = w == 2 && u.atk>v.dt+.01f, wGryz = 0;
        if (i<4100 && wilczy(u)) {
            Gryz&g = gryz[i];
            if (u.atk>v.dt+.01f) g.ile = std::min(g.ile+1, 2), g.walka = 2.5f;
            g.walka -= dt;
            if (g.t>0) g.t -= dt;
            if (w == 1) g = Gryz(), g.gen = u.gen;
            if (g.t <= 0 && g.ile) {
                g.ile--;
                g.t = GRYZ_T;
                ani(v.npc, "S_FISTATTACK");
                v.an = 2;
                v.run = 0;
                v.lf = -1;
            }
            wGryz = g.t>0;
            if (w == 2) w = 0, re = 0;
        }
        v.dt = u.atk;
        if ((w == 3 || w == 0) && v.an == w) {
            static float chk[4100];
            chk[i] -= dt;
            if (chk[i] <= 0) {
                chk[i] = 1.2f;
                re = 1;
            }
        }
        if ((w == 6 || w == 7) && v.an == w) {
            static float c3[4100];
            if ((c3[i] -= dt) <= 0) {
                c3[i] = .25f;
                char b[32];
                sprintf(b, "T_%sRUNSTRAFE%c", PRE[v.pre], w == 6 ? 'L' : 'R');
                re = !isAni(v.npc, b);
            }
        }
        if (w == 1 && v.an == 1) {
            static float ch2[4100];
            ch2[i] -= dt;
            if (ch2[i] <= 0) {
                ch2[i] = .8f;
                char b[32];
                anBg(b, preW(v));
                if (v.nies) strcpy(b, "S_WALKWL");
                re = !isAni(v.npc, b);
            }
        }  // spokojne stworzenie: skubie trawe, drapie sie, weszy, spi
        // animacje z flaga "bezczynnosc" silnik zamraza z dala od kamery (nogi zastygaly w pol kroku), wiec zdejmujemy flage
        if (i<4100 && zachwiany(v, u, dt)) stz[i].f = 0, gryz[i] = Gryz();
        else if (wGryz) {}  // ugryzienie trwa do konca
        else if (i<4100 && u.type == SNI && !mv && (sniC[i]>0 || (u.tgt && u.cd<.5f && u.cd>.05f && v.an != 12))) {
            if (sniC[i]>0) {
                sniC[i] -= dt;
                if (v.an != 13) ani(v.npc, "T_SLECAST"), v.an = 13;
                if (sniC[i] <= 0) v.an = -1;
            } else if (u.cios || u.tgt>>28 == 2) {
                const char*a = "S_FISTATTACK";
                ani(v.npc, a);
                if (TST) lg("Sniacy %s gra=%d", a, isAni(v.npc, a));
                v.an = 12;
            }
            if (v.an >= 12) v.run = 0, v.lf = -1;
        } else if (i<4100 && u.type == SNI && !mv && v.an >= 12 && (u.atk>0 || u.cd<.5f)) {}
        else if (i<4100 && v.pre == 7 && !mv && u.type != SNI && ((u.tgt && u.kom) || u.atk>0 || leczL[i]
            || stz[i].f == 5)) {
            Strz&s = stz[i];
            if (s.gen != u.gen) s = Strz(), s.gen = u.gen;
            static float pc[4100];
            bool nw = u.cd<.2f && pc[i] >= .2f && u.tgt && u.kom;
            pc[i] = u.cd;
            if (re && !leczL[i] && s.f != 2 && s.f != 3) nw = 1;
            czaruj(v.npc, ufac(u) == 3, s, nw, leczL[i], dt);
            leczL[i] = 0;
            v.an = 2;
            v.run = 0;
            v.lf = -1;
        } else if (i<4100 && u.type == ARCH && (v.pre == 5 || v.pre == 6 || v.pre == 8) && !mv
            && ((u.tgt && u.kom) || u.atk>0)) {
            Strz&s = stz[i];
            if (s.gen != u.gen) s = Strz(), s.gen = u.gen;
            strzal(v.npc, v.pre, s, re, dt);
            v.an = 2;
            v.run = 0;
            v.lf = -1;
        } else if (i<4100 && (u.type == ARCH || v.pre == 7) && stz[i].f) {
            stz[i].f = 0;
            v.an = -1;
            animate(v, w == 2 ? 0 : w, wygT(u), 1);
        } else if (w == 3 && u.type == WORK && u.ord != PLANT) {
            int f = u.work<(u.fores ? 1.f : W.RUDT)*.4f ? 0 : 1;
            if (TST && u.fores) {  // proba LESX: kamera przy pierwszym rabiacym lesniczym
                static const bool lx = getenv("LESX");
                static int kt = -1;
                if (lx && kt<0) kt = (int)i;
                if (lx && kt == (int)i) SCX = u.p.x, SCZ = u.p.z;
            }
            v.an = 3;
            v.run = 0;
            v.lf = -1;  // zamach zgrany z uderzeniem: ludzie oburacz, orkowie znad glowy jedna reka, jak w Gothicu
            if (f != v.kf) {
                v.kf = f;
                if (f) ani(v.npc, rand()&1 ? "T_2HATTACKL" : "T_2HATTACKR");
            }
        } else {
            if (v.pre != 8 || w != 2) v.kf = -1;
            if (w == 2 && (v.pre == 3 || v.pre == 4) && World::szermierz(u.type)) {
                if (re || v.an != 2) cios(v, u.cios, ufac(u) == 3);
                v.an = 2;
                v.run = 0;
                v.lf = -1;
            } else animate(v, w, wygT(u), re && w != 0);
            if (v.pre == 8 && w == 2) {
                if (re || v.kf<0) v.kf = 0;
                if (!v.kf && u.atk<.6f) v.kf = 1, ani(v.npc, "T_CBOWRELOAD");
            }
        }  // strzal, potem naciaganie kuszy
        zachowanie(u, v, dt, sp, w);
        if (void*m = model(v.npc))
            for (int c = 0, ile = std::min(6, F(m, 0x34, int)); c<ile; c++)
                    if (void*a = F(m, 0x38+4*c, void*))
                        if (void*pr = F(a, 0, void*)) F(pr, 0xE0, u8) &= ~0x10;
        if (w == 0 && u.chw <= 0 && !v.zach && v.an<12 && !(i<4100 && stz[i].f) && (v.chk -= dt) <= 0) {
            v.chk = .2f;
            char b[32];
            anSt(b, preW(v));
            if (v.nies) strcpy(b, "S_WALKWL");
            if (!isAni(v.npc, b)) ani(v.npc, b);
        }  // silnik czasem gubi przejscie do stania
        if (TST) {
            char b[32];
            anBg(b, preW(v));
            float wg = 1;
            if (void*m = model(v.npc))
                if (F(m, 0x34, int)>0)
                    if (void*a = F(m, 0x38, void*)) wg = F(a, 0x7C, float);
            if (v.sp<40 && (isAni(v.npc, b) || (w == 0 && wg<.5f))) {
                v.zle += dt;
                zleMax = std::max(zleMax, v.zle);
                if (v.zle>.3f && v.zle-dt <= .3f) zleN++;
            } else v.zle = 0;
            if (w == 0 && v.an == 0) zleSt++;
        }
        if (void*m = model(v.npc)) {
            float ks = krok(ufac(u), wygT(u), preW(v))*usc(u.type), ts = w == 4
                ? std::max(.5f, std::min(1.9f, v.sp/(v.nies ? ufac(u) == 3 ? 221.f : 190.f : World::idzie(u) && !sp ? chodG(v, ufac(u) == 3) : World::chod(u.type)))) : v.nies ? .02f : sp ? 1.f : w == 1
                ? std::max(.35f, std::min(2.2f, v.sp/ks)) : w == 6 || w == 7
                ? std::max(.5f, std::min(1.5f, v.sp/((ufac(u) == 3 ? 463 : 349)*usc(u.type)))) : w == 8
                ? std::max(.6f, std::min(1.9f, v.sp/World::chod(u.type))) : w == 9 && v.pre == 4 && ufac(u) != 3
                ? 1.6f*TV[tempoSel] : TV[tempoSel];
            F(m, 0x1D0, float) = u.stan == 1 && u.sen>0 ? .02f : ts;
            if (TST) {  // proba: kamera przy idacym wojowniku i spis chodow
                static const char*id = getenv("IDZIE");
                static int kt = -1;
                if (id && (kt<0 || !W.U[kt].on) && u.own == 0 && u.type == atoi(id)) kt = (int)i;
                if (id && kt == (int)i) SCX = u.p.x, SCZ = u.p.z, zoom = 420;
                static int lc = 0;
                if (w == 4 && World::piechur(u.type) && u.type != WORK && lc++%90 == 0)
                    lg("chod typ %d frakcja %d styl %d schowana %d S_WALKL=%d tempo %.2f szybkosc %.0f", u.type, ufac(u), v.pre, v.scho, isAni(v.npc, "S_WALKL"), ts, v.sp);
            }
            if (TST && w == 1) {
                v.run += dt;
                if (void*a = F(m, 0x38, void*)) {
                    float fr = F(a, 0xC, float), df = fr-v.lf;
                    if (v.run>1.f && v.lf >= 0 && df >= 0 && df<6) {
                        mStr[u.type] += df/25*ks;
                        mDis[u.type] += stp;
                    }
                    v.lf = fr;
                }
            }
        }
    }
    for (size_t i = 0; i<W.B.size() && i<NBV; i++) {
        Bld&b = W.B[i];
        BV&v = bv[i];
        if (v.v && (!b.on || v.gen != b.gen)) {
            zawalSie(b, v);
            rmVob(v.v);
            for (auto&c : v.cz) rmVob(c);
            rmVob(v.flag);
            for (auto&f : v.fire) rmVob(f);
            for (auto&f : v.str) rmVob(f);
            v = BV();
        }
        if (!b.on) continue;
        if (!v.seen) {
            if (b.own != me && !cfgSpec && !powM && !flaga(b.type) && !W.fogB(b)) continue;
            v.seen = 1;
        }
        if (!v.v) {
            static const char*N[] = {"HQ", "DOM", "KOP", "KOS", "MAG", "LES", "WIE", "FLA", "SUP", "XAR", "GN", "KUZ", "MR", "BR", "WIE"},
                *OD[3] = {"", "B", "C"};
            char n[40];
            sprintf(n, "RTS_%s%s%d.3DS", N[b.type], b.type == DOM ? OD[b.var%3] : "", W.pl[b.own].fac);
            if (b.type == FLA) strcpy(n, "RTS_FLA.3DS");
            if (b.type == XAR) strcpy(n, "RTS_XAR.3DS");
            if (b.type == SUP) strcpy(n, "RTS_SUP0.3DS");
            if (b.type == GNI) {
                int t = W.L[b.var].typ-WILK;
                if (t) sprintf(n, "RTS_GN%d.3DS", t);
                else strcpy(n, "RTS_JASK.3DS");
            }
            const bool ml = b.type == MUR || b.type == BRA;  // mur idzie za terenem, bez rownania ziemi
            if (!murow(b.type)) wyrownaj(b);
            v.h = ml ? 0 : podest(b);
            v.v = vob(n, ox+b.p.x, v.h, b.p.z, b.kat);
            v.typ = b.type, v.frk = W.pl[b.own].fac, v.kat = b.kat, v.p = b.p;
            if (b.type == HQ)
                for (int k = 0; k<3; k++) {
                    sprintf(n, "RTS_HQ%d%c.3DS", W.pl[b.own].fac, 66+k);
                    v.cz[k] = vob(n, ox+b.p.x, v.h, b.p.z, 0);
                }  // jeden plik >1 MB wywala silnik, stad czesci
            if (b.type == KUZ && widac(b.p)) {  // kowal kuje, gdy trwa ulepszenie
                static DWORD mlot[NEU+1];
                bool kuje = 0;
                for (int k = UP_BRON; k<NUP; k++) kuje |= W.pl[b.own].upT[k] >= 0 && !W.pl[b.own].upM[k];
                if (kuje && GetTickCount()-mlot[b.own]>1100) {
                    mlot[b.own] = GetTickCount();
                    V q{b.p.x-60, b.p.z-305};
                    pfx("MFX_THUNDERBALL_COLLIDE_SPARKS", q, v.h+130, .5f);
                    snd(rand()%2 ? "FORGE_ANVIL" : "FORGE_ANVIL_A1", q, .5f);
                }
            }
            if (b.type == HQ) {
                bool jest = 0;
                for (auto&g : ZI) jest |= g.hq && dist(g.p, b.p)<80 && g.f == W.pl[b.own].fac;
                if (!jest) ZI.push_back({b.p, W.pl[b.own].fac, 1, 2730*gndSc(b.p), 0});
                gndH.push_back({b.p, v.h});
            } else if (b.type != FLA && b.type != GNI && !murow(b.type)) {
                bool X = b.type == XAR;
                int f = X ? 4 : W.pl[b.own].fac;
                bool jest = 0;
                for (size_t k = 0; k<ZI.size();) {
                    Zi&g = ZI[k];
                    if (!g.hq && dist(g.p, b.p)<80) {
                        if (g.f != f) {
                            ZI.erase(ZI.begin()+k);
                            continue;
                        }
                        jest = 1;
                    }
                    k++;
                }
                if (!jest)
                    ZI.push_back({b.p, f, 0, X ? 1440*(W.wyspa ? .81f : 1.28f) : 900*BD[b.type].size/4.f,
                        X ? 0 : (int)i%4});
            }  // ziemia frakcji zostaje takze po zburzeniu
            v.gen = b.gen;
        }
        v.wiek += dt;
        uszkodz(i, b, v);
        plonie(b, v, dt);
        const bool mst = b.type == MUR, kst = W.straz2(b);  // kst: straznicy przy kopalni Starego Obozu
        if ((mst ? b.var != 0 : b.type == BAS || kst) && !widac(b.p)) {  // strzelcy na murach istnieja tylko w kadrze
            for (auto&f : v.str)
                if (f) rmVob(f), f = 0;
        } else if ((b.type == WIE || b.type == BAS || kst || (mst && b.var)) && b.age>1.5f && b.own<NEU) {
            static const float PY[4] = {800, 864, 751, 503}, PM[4] = {228, 236, 212, 335};
            int fa = W.pl[b.own].fac;
            for (int k = 0; k<(mst ? 1 : b.type == BAS || kst ? 2 : b.lvl>0 ? 4 : 3); k++) {
                bool mg = k == 3;
                int&stP = mg ? v.stM : v.stP;
                V st = mst ? World::naMurze(b) : kst ? World::przyKop(b, k) : World::naWiezy(b, k);
                if (!v.str[k]) {
                    if (b.type != WIE) v.stD[k] = mst ? b.kat : b.kat+(k ? .5f : -.5f);
                    v.str[k] = mkNpc(fa, mg ? MAGE : ARCH, ox+st.x, st.z, v.stD[k], &stP, 0, (int)i*3+k);
                    if (stP == 6 && fa == 3) stP = 8;
                    v.stF[k] = 0;
                    if (!v.str[k]) continue;
                    char a[32];
                    anSt(a, stP);
                    ani(v.str[k], a);
                }
                bool nw = 0;
                if (v.stT[k]>0) v.stT[k] -= dt;
                for (auto&q : W.P)
                    if (q.src == W.bref((int)i) && (q.kind == 1) == mg && q.t<.08f && dist(q.a, st)<30
                        && v.stT[k]<(mg ? 1.f : 2.2f)) {
                        v.stT[k] = 2.6f;
                        nw = 1;
                        v.stD[k] = atan2f(q.b.x-st.x, q.b.z-st.z);
                    }
                if (v.stT[k]>0) {
                    Strz s;
                    s.f = v.stF[k];
                    s.t = v.stC[k];
                    if (mg) czaruj(v.str[k], fa == 3, s, nw, 0, dt);
                    else strzal(v.str[k], v.stP, s, nw, dt);
                    v.stF[k] = s.f;
                    v.stC[k] = s.t;
                } else if (v.stF[k]) {
                    v.stF[k] = 0;
                    char a[32];
                    anSt(a, stP);
                    ani(v.str[k], a);
                }
                void*m = model(v.str[k]);
                float of = 140;
                if (m) {
                    float y0 = kosc(v.str[k]);
                    if (y0<-10 && y0>-400) of = -y0+6;
                    for (int c = 0, ile = std::min(6, F(m, 0x34, int)); c<ile; c++)
                        if (void*a = F(m, 0x38+4*c, void*))
                            if (void*pr = F(a, 0, void*)) F(pr, 0xE0, u8) &= ~0x10;
                }
                setPos(v.str[k], ox+st.x, kst ? of : (mst ? PM[fa] : PY[fa])+v.h+of+wys(ox+b.p.x, b.p.z)-wys(ox+st.x, st.z), st.z, v.stD[k]);
            }
        }
        if (flaga(b.type)) {
            float fd = b.type == XAR ? -590.f : 0, fs = b.type == XAR ? 2.6f : b.var ? 1.25f : 1.38f, fk = b.type == XAR ? -2.356f
                : .785f;
            if (v.wl<0 || ((cfgSpec || powM || b.own == me || v.wl == me || W.fogB(b)) && v.wl != b.own)) {
                bool byl = v.wl >= 0;
                v.wl = b.own;
                rmVob(v.flag);
                char n[32];
                sprintf(n, b.type == XAR ? "RTS_BAN%d.3DS" : b.var ? "RTS_OS%d.3DS" : "RTS_ZB%d.3DS", b.own == NEU ? 4 : W.pl[b.own].fac);
                v.flag = b.type == XAR && b.own == NEU ? 0 : vob(n, ox+b.p.x+fd, v.h, b.p.z+fd, fk, fs);
                if (byl) fx.push_back({b.p, .9f, PC[b.own], b.type == XAR ? World::XR : World::FLR});
            }
            if (v.flag)
                setPos(v.flag, ox+b.p.x+fd, v.h, b.p.z+fd, fk+.06f*sinf(GetTickCount()*.0017f+i)*(b.type != XAR), fs);
        }
        if (b.lvl && b.type == SUP && !v.up) {
            v.up = 1;
            char n[32];
            sprintf(n, "RTS_BAN%d.3DS", W.pl[b.own].fac);
            v.cz[0] = vob(n, ox+b.p.x-430, 0, b.p.z-430, -2.356f, 1.6f);
        }
        if (b.lvl && b.type == DOM && !v.up) {
            v.up = 1;
            setPos(v.v, ox+b.p.x, v.h, b.p.z, 0, 1.22f);
            char n[32];
            sprintf(n, "RTS_BAN%d.3DS", W.pl[b.own].fac);
            v.cz[0] = vob(n, ox+b.p.x-330, 0, b.p.z-370, -2.356f, 1.35f);
        }  // ulepszona chata: wieksza, z banerem
        float g = std::min(1.f, b.age/1.2f);
        if (b.age<1.5f && !v.up) {
            setPos(v.v, ox+b.p.x, v.h+(b.type == HQ ? -1500 : murow(b.type) && b.type != BAS ? -500 : -900)*(1-g), b.p.z, b.kat);
            for (auto c : v.cz)
                if (c) setPos(c, ox+b.p.x, v.h-1500*(1-g), b.p.z, 0);
        }
    }  // drzewa: rosna, drza od uderzen, a wyczerpane przewracaja sie, odbijaja i zapadaja w ziemie
    if (tv.size()<W.T.size()) tv.resize(W.T.size());
    for (size_t i = 0; i<W.T.size(); i++) {
        Tree&t = W.T[i];
        TreeV&v = tv[i];
        bool up = t.wood>0 || t.grow<1;
        float x = ox+t.p.x, z = t.p.z, yaw = z*.013f+t.p.x*.01f, sc = .9f+.0008f*(int(z)%400);
        if (TST && getenv("LESX")) sc = .22f;  // proba: male drzewa nie zaslaniaja lesniczego
        if (v.gen != t.gen) {
            rmVob(v.v);
            v = TreeV();
            v.gen = t.gen;
        }
        if (!v.v) {
            if (!up || v.fall >= 0) continue;
            v.v = vob(drzewo(t.p, t.vis, W.biom(t.p)), x, -10, z, yaw, t.grow<1 ? .12f*sc : sc);
            v.dirty = t.grow<1;
        }
        if (up) {
            if (t.grow<1) {
                setPos(v.v, x, -10, z, yaw, sc*(.12f+.88f*t.grow));
                v.dirty = 1;
            } else if (t.hit>0) {
                tilt(v.v, x, -10, z, yaw, sc, .035f*sinf(t.hit*45)*t.hit/.3f, z);
                v.dirty = 1;
            } else if (v.dirty) {
                setPos(v.v, x, -10, z, yaw, sc);
                v.dirty = 0;
            }
            continue;
        }
        float o = v.fall;
        if (o<0) v.fall = 0;
        v.fall += dt;
        float f = v.fall, a = 1.46f*powf(std::min(1.f, f/1.5f), 2.6f);
        if (f>1.5f && f<2.1f) a -= .09f*sinf((f-1.5f)/.6f*3.1416f);
        if (o<1.5f && f >= 1.5f) {
            for (int k = 1; k<4; k++) pfx("STOMPERDUST", {t.p.x+sinf(t.fdir)*k*210, z+cosf(t.fdir)*k*210}, 25, 1.6f);
            pfx("CPFX_WOOD", {t.p.x+sinf(t.fdir)*450, z+cosf(t.fdir)*450}, 60, 1.2f);
            snd("CS_IHO_WO_EA", t.p, 1);
            snd("GOL_FALLDOWN", t.p, .35f);
        }
        if (f>5) rmVob(v.v);
        else tilt(v.v, x, -10-(f>2.8f ? (f-2.8f)*190 : 0), z, yaw, sc, a, t.fdir);
    }
    for (size_t i = 0; i<corpses.size();) {
        corpses[i].t -= dt;
        if (corpses[i].t <= 0) {
            rmVob(corpses[i].npc);
            corpses[i] = corpses.back();
            corpses.pop_back();
        } else i++;
    }
}

static const struct MF {
    const char*fly, *hit, *sc, *sh;
}MAGIC[4] = {{"MFX_FIREBALL_CAST_L2", "MFX_FIREBALL_INVEST_BLAST", "MFX_FIREBALL_CAST", "MFX_FIREBALL_COLLIDE2"},
    {"MFX_ICECUBE_CAST", "MFX_ICESPELL_COLLIDE", "MFX_ICECUBE_CAST", "MFX_ICECUBE_COLLIDE"},
    {"MFX_DESTROYUNDEAD_CAST", "MFX_DESTROYUNDEAD_COLLIDE", "MFX_DESTROYUNDEAD_CAST", "MFX_DESTROYUNDEAD_COLLIDE"},
    {"MFX_THUNDERBALL_CAST_L2", "MFX_THUNDERBALL_INVEST_BLAST", "MFX_THUNDERBALL_CAST", "MFX_THUNDERBALL_COLLIDE2"}};

static void ogien(float dt) {
    {
        static float zp[4100];
        for (size_t i = 0; i<W.U.size() && i<4100; i++) {
            Unit&u = W.U[i];
            float z = u.on ? u.zim : 0;
            if (z>zp[i]+1.f && widU(u)) pfx("MFX_ICESPELL_COLLIDE", u.p, 90, 1.f);
            if (z <= 0 || z>zp[i]+1.f) zp[i] = z;
        }
    }
    for (size_t i = 0; i<W.U.size() && ogV.size()<50; i++) {
        Unit&u = W.U[i];
        if (!u.on || u.ogT <= 0 || !widU(u)) continue;
        int r = W.uref((int)i);
        bool j = 0;
        for (auto&o : ogV) j |= o.u == r;
        if (!j) ogV.push_back({pfxVob("FIRE_MEDIUM", OX()+u.p.x, 60, u.p.z), r, 0});
    }
    for (size_t i = 0; i<ogV.size();) {
        auto&o = ogV[i];
        Unit*u = W.gu(o.u);
        if (!u || u->ogT <= 0 || !widU(*u)) {
            rmVob(o.v);
            o = ogV.back();
            ogV.pop_back();
        } else {
            size_t k = u-&W.U[0];
            V q = k<4100 && uv[k].npc ? uv[k].p : u->p;
            setPos(o.v, OX()+q.x, 60, q.z, 0);
            i++;
        }
    }
}

static void probaZb(float dt);
static void*kosc(void*m, const char*nazwa) {
    void**L = F(m, 0x64, void**);
    for (int k = 0, c = F(m, 0x6C, int); k<c; k++) {
        const char*n = F(F(L[k], 4, void*), 4+8, const char*);
        if (n && !strcmp(n, nazwa)) return L[k];
    }
    return 0;
}

// Troll z ulepszeniem "Ciskanie glazow" nosi skale w lewej dloni; po rzucie podnosi nastepna
static constexpr float GLAZS = .3f;
static void skaly(float dt) {
    for (size_t i = 0; i<W.U.size() && i<4100; i++) {
        Unit&u = W.U[i];
        UV&v = uv[i];
        bool ma = u.on && v.npc && v.gen == u.gen && u.type == TROLL && !u.fores && u.own<NEU && W.upMa(u.own, UP_GLAZY) && widU(u);
        for (auto&p : W.P)
            if (ma && p.src == W.uref((int)i) && p.kind == 2 && p.t >= .05f) ma = 0;  // skala wlasnie leci
        void*m = ma ? model(v.npc) : 0;
        if (!m) {
            rmVob(v.glaz);
            v.gS = 0;
            continue;
        }
        void*b = kosc(m, "BIP01 L HAND");
        if (!b) continue;
        M4 t{};
        T_<>(0x560BF0, m, &t, b);
        const M4&w = F(v.npc, 0x3C, M4);
        float q[3];
        for (int r = 0; r<3; r++)
            q[r] = w.m[r][0]*t.m[0][3]+w.m[r][1]*t.m[1][3]+w.m[r][2]*t.m[2][3]+w.m[r][3];
        v.gS = std::min(1.f, v.gS+dt*4);
        float sc = GLAZS*v.gS, c = cosf(v.dir)*sc, s = sinf(v.dir)*sc;  // srodek skaly (68, 208, 0) w dloni
        v.gP = {q[0]-68*c, q[2]+68*s};
        v.gY = q[1]-208*sc-wys(v.gP.x, v.gP.z);
        if (!v.glaz) v.glaz = vob("MIN_LOB_STONE_V2_30.3DS", v.gP.x, v.gY, v.gP.z, v.dir, sc);
        if (v.glaz) setPos(v.glaz, v.gP.x, v.gY, v.gP.z, v.dir, sc);
        if (TST && getenv("GLT") && i%1 == 0) lg("glaz %zu reka %.0f %.0f %.0f troll %.0f %.0f %.0f atk %.2f", i, t.m[0][3], t.m[1][3], t.m[2][3], (W.S*0.f)+u.p.x-q[0], q[1], u.p.z-q[2], u.atk);
    }
}

static void syncFx(float dt) {
    int ox = OX();
    if (TST && cfgWalka == 75) SCX += 170*dt;
    if (TST && cfgWalka == 73) probaZb(dt);
    ogien(dt);  // oryginalny deszcz ognia z Gothica: smugi i plomienie na ziemi z jednego efektu gry
    for (auto&z : W.Z)
        if (z.typ == PW_OGIEN) {
            if (z.nx_ != 2 && int((z.t+.45f)/1.6f) != int((z.t+.45f+dt)/1.6f)) {
                for (int k = 0; k<4; k++)
                    pfx("MFX_FIRERAIN_RAIN", {z.p.x+cosf(k*1.5708f+.6f)*760, z.p.z+sinf(k*1.5708f+.6f)*760}, 0, 4.5f,
                        1);
            }
        }
    for (size_t i = 0; i<zbV.size();) {
        Bld*b = W.gb(zbV[i].r);
        if (!b || !b->hasRally || std::find(sel.begin(), sel.end(), zbV[i].r) == sel.end()) {
            rmVob(zbV[i].v);
            zbV[i] = zbV.back();
            zbV.pop_back();
        } else i++;
    }
    for (int r : sel)
        if (auto*b = W.gb(r))
            if (b->own == me && b->hasRally) {
                Zb*q = 0;
                for (auto&z : zbV)
                    if (z.r == r) q = &z;
                if (!q) {
                    char n[32];
                    sprintf(n, "RTS_ZB%d.3DS", W.pl[me].fac);
                    zbV.push_back({vob(n, ox+b->rally.x, 0, b->rally.z, 0), r});
                    q = &zbV.back();
                }
                setPos(q->v, ox+b->rally.x, 0, b->rally.z, .785f+.06f*sinf(GetTickCount()*.0017f));
            }
    for (size_t i = 0; i<wyb.size();) {
        Wyb&w = wyb[i];
        if ((w.t -= dt)>0) {
            i++;
            continue;
        }
        static const char*N[6] = {"MFX_FIREBALL_INVEST_BLAST", "MFX_THUNDERBALL_INVEST_BLAST",
            "MFX_FIRESTORM_INVESTBLAST4", "STOMPERDUST", "EXPLOSION2", "GOLEMDUST"};
        Wyb q = w;
        wyb[i] = wyb.back();
        wyb.pop_back();
        pfx(N[q.n%6], q.p, 70+(q.n%3)*110.f, 2.2f);
        if (q.n%5 == 0) pfx("FIRE_HOT", q.p, 20, 8);
        if (q.n%5 == 2) pfx("FIRE_SMOKE", q.p, 40, 9);
        if (q.n%4 == 0) snd("MFX_FIREBALL_COLLIDE4", q.p, .9f);
    }
    gruzKrok(dt);
    for (size_t i = 0; i<odl.size();) {
        Odl&o = odl[i];
        o.t += dt;
        float q = o.t/o.T;
        if (q >= 1) {
            rmVob(o.v);
            V k = o.k;
            odl[i] = odl.back();
            odl.pop_back();
            pfx("STOMPERDUST", k, 30, 1.5f);
            continue;
        }
        setPos(o.v, ox+o.p.x+(o.k.x-o.p.x)*q, 60+o.h*4*q*(1-q), o.p.z+(o.k.z-o.p.z)*q, o.o+o.t*7, .6f);
        i++;
    }
    for (size_t i = 0; i<met.size();) {
        Met&m = met[i];
        m.t -= dt;
        if (m.t <= 0) {
            rmVob(m.v);
            V q = m.p;
            met[i] = met.back();
            met.pop_back();
            pozar(q, 0);
            snd("MFX_FIREBALL_COLLIDE2", q, .7f);
        } else {
            setPos(m.v, ox+m.p.x-m.t*1270, 40+m.t*2300, m.p.z+m.t*900, 0);
            i++;
        }
    }
    for (size_t i = 0; i<pozV.size();)
        if ((pozV[i].t -= dt) <= 0) {
            rmVob(pozV[i].v);
            pozV[i] = pozV.back();
            pozV.pop_back();
        } else i++;
    static int nid = 0;
    for (auto&j : pjs) j.seen = 0;
    skaly(dt);
    for (auto&p : W.P) {
        float t = std::max(0.f, std::min(1.f, p.t/p.T)), x = ox+p.a.x+(p.b.x-p.a.x)*t, z = p.a.z+(p.b.z-p.a.z)*t,
            y = 130+p.h*(1-t)+(p.kind == 1 ? 0 : p.kind ? 120*(1-t)-90*t+std::min(2600.f, dist(p.a, p.b))*t*(1-t)
            : 300*t*(1-t))-(p.t >= 0 && widac({x-ox, z}) ? 0 : 5000), dir = atan2f(p.b.x-p.a.x, p.b.z-p.a.z);
        PJ*j = 0;
        if (!p.id) {
            p.id = ++nid;
            if (pjs.size()<80) {
                int f = W.pl[p.own].fac;
                pjs.push_back({p.id, p.kind == 4 ? pfxVob("MFX_FIREBALL_CAST_L4", x, y, z) : p.kind>1
                    ? vob(p.kind == 3 ? "MIN_ORE_BIG_V1.3DS" : "MIN_LOB_STONE_V2_30.3DS", x, y, z, dir, p.kind == 3
                    ? .5f : .42f) : p.kind ? pfxVob(MAGIC[f].fly, x, y, z)
                    : vob(belt(p) ? "ITAM_BOLT_01.3DS" : "ITAM_ARROW_01.3DS", x, y, z, dir, 2.2f), 1});
            }
        }
        for (auto&q : pjs)
            if (q.id == p.id) j = &q;
        if (j) {
            j->seen = 1;
            if (p.kind == 2 && p.typ == TROLL && p.t >= 0) {  // glaz wylatuje dokladnie z dloni trolla
                if (!j->z && y>-3000) {
                    j->z = 1;
                    if (Unit*u = W.gu(p.src))
                        if (UV&v = uv[u-&W.U[0]]; v.glaz) j->dx = v.gP.x-x, j->dy = v.gY-y, j->dz = v.gP.z-z, rmVob(v.glaz);
                }
                x += j->dx*(1-t);
                y += j->dy*(1-t);
                z += j->dz*(1-t);
            }
            setPos(j->v, x, y, z, p.kind>1 ? dir+t*6 : p.kind ? dir : dir+1.5708f, p.kind == 3 ? .5f : p.kind == 2 || p.kind == 5
                ? (p.typ == TROLL ? GLAZS : .42f) : p.kind ? 1 : belt(p) ? 5.5f : 2.2f);
            if (!p.kind) {
                if (!widac({x-ox, z})) sladUsun(j->sl);
                else {
                    if (!j->sl) j->sl = sladNowy(j->v);
                    if (j->sl) {
                        int us = 0;
                        float&st = F(j->sl, 0x50, float);
                        if (st>12) st = 12;
                        if (cfgSpeed>0) T_<>(0x618A80, j->sl, j->v, &us);
                    }
                }
            }
        }
    }
    for (size_t i = 0; i<pjs.size();)
        if (!pjs[i].seen) {
            sladUsun(pjs[i].sl);
            rmVob(pjs[i].v);
            pjs[i] = pjs.back();
            pjs.pop_back();
        } else i++;
    for (size_t i = 0; i<pfxs.size();)
        if ((pfxs[i].t -= dt) <= 0) {
            rmVob(pfxs[i].v);
            pfxs[i] = pfxs.back();
            pfxs.pop_back();
        } else i++;
    for (size_t i = 0; i<lecV.size();) {
        auto&l = lecV[i];
        auto*u = W.gu(l.u);
        if ((l.t -= dt) <= 0 || !u || !widU(*u)) {
            rmVob(l.v);
            l = lecV.back();
            lecV.pop_back();
        } else {
            setPos(l.v, ox+u->p.x, 215, u->p.z, 0);
            i++;
        }
    }
}
