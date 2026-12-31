// ==========================================================================
// Nakładka na mapie i zdarzenia
// Paski życia, strefy budowy oraz reakcje na zdarzenia z zasad gry.
// ==========================================================================
static void overlay() {
    int ox = OX();
    float a, b;
    std::vector<Pas>PO;
    kolka();
    for (int r : sel) {
        if (auto*u = W.gu(r)) {
            size_t ui = u-&W.U[0];
            V kp = ui<4100 && uv[ui].npc ? uv[ui].p : u->p;
            float kr = kolR(*u);
            krag(kp, kr, 0xFF000000|PC[u->own], 3);
            krag(kp, kr*1.3f, 0xFFFFFFFF, sel.size()>400 ? 1 : sel.size()>150 ? 3 : 5);
        } else if (auto*h = W.gb(r)) {
            float R = BD[h->type].size*100.f;
            V c[4] = {{h->p.x-R, h->p.z-R}, {h->p.x+R, h->p.z-R}, {h->p.x+R, h->p.z+R}, {h->p.x-R, h->p.z+R}};
            for (int i = 0; i<4; i++) {
                V A = c[i], B = c[(i+1)%4];
                unsigned kc = h->own == me ? 0x70FF70 : W.wr(h->own, me) ? 0xFF5038 : 0x60B8FF;
                auto od = [&](float t0, float t1, unsigned al, float g) {
                    float a0, b0, a1, b1;
                    if (proj(ox+A.x+(B.x-A.x)*t0, 4, A.z+(B.z-A.z)*t0, a0, b0) && proj(ox+A.x+(B.x-A.x)*t1, 4,
                        A.z+(B.z-A.z)*t1, a1, b1))
                        for (float q = 0; q<g; q++) line(a0, b0+q*1.6f*K, a1, b1+q*1.6f*K, al<<24|kc);
                };
                od(0, 1, 0x50, 1);
                od(0, .22f, 0xFF, 3);
                od(.78f, 1, 0xFF, 3);
            }
            if (h->hasRally && h->own == me) {
                float t = GetTickCount()*.0022f;
                t -= floorf(t);
                krag(h->rally, 190, 0xFFFFD860, 7);
                krag(h->rally, 190+230*t, (unsigned)(200*(1-t))<<24|0xFFD860, 7);
                V a0 = h->p, d{h->rally.x-a0.x, h->rally.z-a0.z};
                float l = len(d.x, d.z), R0 = BD[h->type].size*100.f;
                for (float q = R0; q<l-220; q += 130) {
                    float x0, y0, x1, y1;
                    if (proj(ox+a0.x+d.x*q/l, 4, a0.z+d.z*q/l, x0, y0) && proj(ox+a0.x+d.x*(q+70)/l, 4,
                        a0.z+d.z*(q+70)/l, x1, y1))
                        line(x0, y0, x1, y1, 0xA0FFD860);
                }
            }
        }
    }
    znakiMapy();
    IM.clear();
    for (size_t i = 0; i<W.U.size(); i++) {
        Unit&u = W.U[i];
        if (!u.on || !widU(u)) continue;
        if (!proj(ox+u.p.x, u.zad == 5 ? 720 : u.ogn == 2 ? 640 : u.type == TROLL ? (u.zad ? 600 : 430) : u.type == SNI ? 800 : duzy(u.type) ? 340 : 285, u.p.z, a, b)
            || a<-40 || a>VW-PW() || b<-20 || b>VH+20)
            continue;
        bool s = 0;
        for (int r : sel) s |= r == W.uref((int)i);
        if (u.bar>0 && u.barT>BARC-.35f) krag(u.p, 80, 0xFF58B8FF, 3);
        if (u.sen>0 || u.szal>0 || u.trans>0 || u.las>0)
            krag(u.p, 95, u.sen>0 ? (u.stan == 1 ? 0xFF70D0FF : 0xFFC0A0FF) : u.szal>0 ? 0xFFFF4030 : KOW, 3);
        if (u.zycie>0) {
            rect(a-15*K, b-5*K, 30*K, 3*K, 0xC0101010);
            rect(a-15*K, b-5*K, 30*K*std::min(1.f, u.zycie/60), 3*K, 0xFFB090FF);
        }
        if (u.od) {
            if (u.od >= (int)PO.size()) PO.resize(u.od+1);
            Pas&q = PO[u.od];
            q.hp += u.hp;
            q.mx += u.maxhp;
            q.br += u.bar;
            q.bm += W.maxBar(u);
            q.n++;
            q.s |= s;
            q.own = u.own;
            q.poz = std::max(q.poz, u.poz);
            q.a += u.aA;
            q.o += u.aO;
            if (u.dow || !q.d) {
                float a2 = a, b2 = b;
                proj(ox+u.p.x, u.dow && u.type != BEAST ? 674.f : 300.f, u.p.z, a2, b2);
                q.x = a2;
                q.y = b2;
                q.d = u.dow;
                if (u.dow && u.kto) IM.push_back({a2, b2-52*K, 0, (int)i, s}), q.im = 1;
            }
            continue;
        }
        bool bo = u.type >= HERO0;
        float w = (bo ? 68 : 48)*K, h = (bo ? 11 : 9)*K, m = W.maxBar(u);
        if (s || u.hp<u.maxhp || bo || (m>0 && u.bar<m)) {
            if (m>0) pasek(a-w/2, b-h*.9f, w, h*.85f, u.bar/m, tBarN);
            pasek(a-w/2, b, w, h, u.hp/(float)u.maxhp, tBarH, PC[u.own], s && bo);
        } else rect(a-4*K, b+1*K, 8*K, 3*K, PC[u.own]);
        if (u.type >= HERO0) IM.push_back({a, b-(W.maxBar(u)>0 ? 39 : 31)*K, 0, (int)i, s});
    }
    for (auto&q : PO)
        if (q.n) {
            float w = 80*K, h = 11.5f*K, X = q.x-w/2, Y = q.y-12*K;
            if (q.bm>0) pasek(X, Y-h*.86f, w, h*.85f, q.br/q.bm, tBarN);
            pasek(X, Y, w, h, q.hp/(float)std::max(1, q.mx), tBarH, PC[q.own], q.s);
            if (q.poz && !q.im) znakiPoz(X+1*K, Y-(q.bm>0 ? h*.86f : 0)-15*K, 14*K, q.poz+1);
            if (q.a+q.o>0 && q.own == me)
                textf(q.x+w/2+5*K, Y-4*K, 15*K, 0xFFFFD860, 0, "+%d%% / +%d%%", q.a/q.n, q.o/q.n);
        }
    for (auto&u : W.U)
        if (u.on && u.type >= HERO0 && widU(u)) {
            bool z = 0;
            for (int r : sel) z |= W.gu(r) == &u;
            float g = .5f+.5f*sinf(GetTickCount()*.003f);
            unsigned kc = u.own == me ? 0xFFD070 : PC[u.own]&0xFFFFFF;
            V q = &u-&W.U[0]<4100 && uv[&u-&W.U[0]].npc ? uv[&u-&W.U[0]].p : u.p;
            ring(q, AUR, (unsigned)((z ? 170 : 105)+(z ? 80 : 45)*g)<<24|kc);
            pieczec(q, z ? 330 : 230, texGw, (unsigned)((z ? 170 : 115)+45*g)<<24|kc, GetTickCount()%3600000*.0004f);
        }
    imiona();
    podgladSzyku();
    podgladKolejki();
    for (size_t i = 0; i<W.B.size(); i++) {
        Bld&h = W.B[i];
        if (!h.on) continue;
        if (flaga(h.type)) {
            if ((h.own == me || cfgSpec || powM || W.fogB(h)) && proj(ox+h.p.x, 1330, h.p.z, a, b) && a<VW-PW()+60*K
                && a>-80 && (h.zaj>0 || h.sporny)) {
                float w = 120*K;
                pasek(a-w/2, b, w, 14*K, h.zaj, tBarM, h.zajO >= 0 ? PC[h.zajO] : 0);
                text(a, b-22*K, h.sporny ? "Miejsce sporne" : h.own == me
                    ? (h.type == XAR ? "Tracisz wieżę!" : "Tracisz posterunek!") : h.zajO == me ? "Przejmowanie"
                    : "Wróg przejmuje", 18*K, h.own == me && !h.sporny ? 0xFFFF8070 : 0xFFFFE8B0, 1);
            } else if (h.ul >= 0 && h.own == me && proj(ox+h.p.x, 1330, h.p.z, a, b) && a<VW-PW()+60*K && a>-80) {
                float w = 120*K;
                pasek(a-w/2, b, w, 14*K, h.ul/W.ulT(h), tBarM, PC[me]);
                text(a, b-22*K, "Budowa twierdzy", 18*K, 0xFFFFE8B0, 1);
            }
            continue;
        }
        if ((h.own == me || cfgSpec || powM || W.fogB(h)) && (h.hp<h.maxhp || h.type == HQ)
            && proj(ox+h.p.x, 650, h.p.z, a, b) && a<VW-PW()+60*K && a>-80) {
            float w = (h.type == HQ ? 150 : 104)*K;
            pasek(a-w/2, b, w, (h.type == HQ ? 16 : 13)*K, h.hp/(float)h.maxhp, tBarH, PC[h.own]);
        }
    }  // scinane drzewa: ile drewna zostalo, na pasku oddechu
    {
        static std::vector<DWORD>dz;
        DWORD t = GetTickCount();
        if (dz.size()<W.T.size()) dz.resize(W.T.size());
        for (size_t i = 0; i<W.T.size(); i++) {
            Tree&q = W.T[i];
            if (q.hit>0 && q.wood>0) dz[i] = t+2500;
            if (dz[i] <= t || q.wood <= 0 || q.wood >= TWOOD || !widac(q.p)) continue;
            if (proj(ox+q.p.x, 330, q.p.z, a, b) && a>-40 && a<VW-PW()+30*K && b>-20 && b<VH) {
                float w = 54*K;
                pasek(a-w/2, b, w, 9.5f*K, q.wood/(float)TWOOD, tBarM);
            }
        }
    }
    for (auto&f : fx) {
        if (f.r>420) {
            unsigned al = (unsigned)(std::min(1.f, f.t*2.2f)*230)<<24|(f.c&0xFFFFFF);
            ring(f.p, f.r*(.4f+f.t), al);
            pieczec(f.p, f.r*(.34f+f.t*.85f), texPi, al, f.t*2);
        } else krag(f.p, f.r*1.2f*(.4f+f.t), f.c, 6);
    }
}

// wypelniony czworokat wypukly z poziomych paskow
static void mineZone(V c, int m = 0) {
    bool o = W.zoneOre(c) >= 0;
    ring(c, World::MZONE, o ? 0xFFFFC040 : 0xFFFF5040, 110);
    if (o) ring(W.O[W.zoneOre(c)].p, 420, 0xFF60B8FF, 30);
    float a, b;
    if (proj(OX()+c.x, 700, c.z, a, b)) {
        char t[120];
        if (m) sprintf(t, TL("Kopacze %d/%d"), W.crew(m), W.cmax(*W.gb(m)));
        else strcpy(t, TL("Strefa kopalni"));
        textf(a, b-26*K, 20*K, 0xFFFFE8B0, 1, "%s", t);
        textf(a, b, 18*K, o ? 0xFFA0E0A0 : 0xFFFFB070, 1, "Ruda: %s", TL(o ? "tak" : "brak"));
    }
}

static void lesZone(V c, int m = 0) {
    int n = 0, y = 0;
    for (auto&t : W.T)
        if (dist(t.p, c) <= World::LZONE) n += t.wood>0, y += t.grow<1;
    ring(c, World::LZONE, 0xFF70D050, 90);
    float a, b;
    if (proj(OX()+c.x, 500, c.z, a, b)) {
        if (m) textf(a, b-26*K, 20*K, 0xFFFFE8B0, 1, "Leśnicy %d/%d", W.crew(m), World::LCREW);
        else text(a, b-26*K, "Strefa leśniczych", 20*K, 0xFFFFE8B0, 1);
        textf(a, b, 18*K, 0xFFA0E0A0, 1, "Drzewa: %d   Sadzonki: %d", n, y);
    }
}

static void romb(V2*q, unsigned c) {
    float y0 = 1e9f, y1 = -1e9f;
    for (int i = 0; i<4; i++) y0 = std::min(y0, q[i].y), y1 = std::max(y1, q[i].y);
    if (y1<0 || y0>VH) return;
    int n = std::max(3, std::min(14, int((y1-y0)/2)));
    float h = (y1-y0)/n;
    for (int r = 0; r<n; r++) {
        float y = y0+(r+.5f)*h, a = 1e9f, b = -1e9f;
        for (int i = 0; i<4; i++) {
            V2 p = q[i], w = q[(i+1)%4];
            if ((p.y <= y) != (w.y <= y)) {
                float X = p.x+(w.x-p.x)*(y-p.y)/(w.y-p.y);
                a = std::min(a, X);
                b = std::max(b, X);
            }
        }
        if (b>a) rect(a, y-h/2, b-a, h, c);
    }
}

static void placeGhost() {
    static const bool DUCH = TST && getenv("DUCH");  // proba: dom ustawiany na drzewach obok bazy
    if (!placing || W.gotowa(me, plB)<0) {
        placing = 0;
        return;
    }
    int s = BD[plB].size, ox = OX();
    V g = ground(mx, my);
    if (DUCH) {
        float bd = 1e9f;
        V h{SCX, SCZ};
        for (auto&t : W.T)
            if (t.wood>0 && dist(t.p, h)<bd && W.canPlace(me, plB, int(t.p.x/CELL)-s/2, int(t.p.z/CELL)-s/2)) bd = dist(t.p, h), g = t.p;
        if (bd<1e8f) SCX = g.x, SCZ = g.z;
    }
    int cx = int(floorf(g.x/CELL))-s/2, cz = int(floorf(g.z/CELL))-s/2;
    for (auto&b : W.B)
        if (b.on && !W.wr(b.own, me) && (b.type == HQ || b.type == FLA))  // moje i sojusznikow
            ring(b.p, b.type == HQ ? World::ZONE : World::OZONE, b.own == me ? 0xFF60A0FF : 0xFF60E0A0, 90);
    {
        V c{(cx+s*.5f)*CELL, (cz+s*.5f)*CELL};
        if (plB == KOP || plB == HQ) mineZone(c);
        else if (plB == LES) lesZone(c);
        else if (plB == WIE) ring(c, W.TRANGE, 0xFFFF9060, 80);
    }
    bool ciasno = 0;  // za malo miejsca na przejscie obok budynku, rudy albo muru
    for (int z = -1; z <= s; z++)
        for (int x = -1; x <= s; x++) {
            const bool obok = x<0 || z<0 || x == s || z == s;  // dookola widac tylko drzewa, ktore budynek zniszczy
            if (obok && (!W.in(cx+x, cz+z) || !W.drz(cx+x, cz+z))) continue;
            bool ok = obok || W.cellOk(me, plB, cx+x, cz+z);
            if (!ok) ciasno |= W.in(cx+x, cz+z) && W.fr(cx+x, cz+z) && W.ciasno(cx+x, cz+z);
            V2 q[4];
            static const float U[4] = {.06f, .94f, .94f, .06f}, H[4] = {.06f, .06f, .94f, .94f};
            bool v = 1;
            for (int i = 0; i<4; i++) v &= proj(ox+(cx+x+U[i])*CELL, 3, (cz+z+H[i])*CELL, q[i].x, q[i].y);
            bool dr = ok && W.drz(cx+x, cz+z);  // drzewo, ktore budynek zniszczy
            if (v) romb(q, dr ? 0x90E0B030 : ok ? 0x8050E050 : 0x90E04030);
        }
    if (mx<VW-PW()) {
        if (lb && !plb) {
            if ((!S.mecz || (W.gotowa(me, plB) >= 0 && W.canPlace(me, plB, cx, cz))) && zlecA(net::R_STAW, cx, cz,
                plB)) {
                placing = 0;
                for (int k = 0; k<4; k++)
                    pfx("STOMPERDUST", {(cx+(k&1 ? s : 0))*200.f, (cz+(k&2 ? s : 0))*200.f}, 20, 1.5f);
                snd("HAMMER", g, 1, 1);
            } else say(ciasno ? "Zostaw przejście obok budynku" : "Tu nie można budować", 0xFFFF8070);
        }
        if (rb && !prb) placing = 0;
    }
}

static bool edgeB(const Bld&b, V p) {
    float R = BD[b.type].size*100.f+60;
    return fabsf(p.x-b.p.x)<R && fabsf(p.z-b.p.z)<R;
}

// Glosy stworow z Gothica: atak i bol. Trzyliterowy poczatek nazwy nagrania albo 0, gdy to czlowiek lub machina.
static const char*stwor(const Unit*u, int t) {
    static const char*const WP[9] = {"WOL", "SCA", "MOL", "WAR", "SNA", "LUR", "SHA", "SWA", "BLO"};
    if (u && u->zad == 4) return "CRW";
    if (u && u->zad == 5) return "SHA";
    return t == BEAST ? "WOL" : dziki(t) ? WP[t-WILK] : t == GOBL ? "GOB" : t == PELZ || t == PELW ? "CRW" : t == BRZY ? "SNA"
        : t == ORKN ? "ORC" : t == TROLL ? "TRO" : t == ZOMBI ? "ZOM" : t == SZKIEL ? "SKE" : t == GOLEM ? "GOL"
        : t == DEMON ? "DEM" : 0;
}
// walcza zebami, pazurami albo piesciami, wiec bez brzeku metalu
static bool pazury(int t) {
    return t == BEAST || dziki(t) || t == PELZ || t == PELW || t == BRZY || t == TROLL || t == ZOMBI || t == GOLEM || t == DEMON;
}
static void glosStwora(const Unit*u, int t, bool bol, V p) {
    const char*s = stwor(u, t);
    if (!s) return;
    const std::string n(s);
    if (bol ? n == "LUR" || n == "GOL" : n == "SKE" || t == TROLL) return;  // brak nagrania; ryk trolla gra przy powaleniu
    if (!widac(p)) return;
    static std::map<std::string, DWORD>ost;  // w duzej bitwie jeden gatunek odzywa sie najwyzej 4 razy na sekunde
    DWORD&o = ost[n+(bol ? "b" : "a")], t0 = GetTickCount();
    if (t0-o<250) return;
    o = t0;
    const bool dwa = n != "TRO" && n != "GOL" && !(bol && n == "DEM");  // drugie nagranie na zmiane
    snd((n+(bol ? "_HURT" : "_ATTACK")+(dwa && rand()&1 ? "_A1" : "")).c_str(), p, .8f, 0, u && u->ogn == 2 ? ZOLHZ : -1);
}

// odglos broni zalezy od tego, czym i w co sie bije; wszystko to nagrania z Gothica
static void dzwBroni(const Unit*kto, int t, bool bl, const Bld*b, const Unit*c, V p) {
    if (!widac(p)) return;
    static DWORD ost = 0;  // wielka bitwa: najwyzej 14 uderzen na sekunde, inaczej robi sie szum
    const DWORD t0 = GetTickCount();
    if (t0-ost<70) return;
    ost = t0;
    const int f = kto ? ufac(*kto) : 0, hz = 40000+rand()%9000;  // lekko rozna wysokosc, zeby ciosy sie nie powtarzaly
    const bool palka = t == WORK || (f == 1 && t == INF), ciezka = f == 3 || t == LORD || t == ELITA || t >= HERO0;
    auto los = [](std::initializer_list<const char*>L) {return L.begin()[rand()%L.size()];};
    if (rand()%3 == 0) snd("WHOOSH", p, .35f, 0, ciezka ? 36000 : 46000);
    if (bl) {
        const int bf = b ? W.pl[b->own].fac : 0;
        const bool kam = b && (b->type == MAG || b->type == HQ || (murow(b->type) && bf == 1));
        snd(kam ? los({"CS_IHL_ME_ST", "CS_IHL_ST_ST"}) : los({"CS_IHL_ME_WO", "CS_IHO_ME_WO", "CS_IAO_ME_WO"}), p, .6f, 0, hz);
        return;
    }
    if (c && (c->type == GOLEM || c->type == TROLL) && c->ogn != 2) snd("CS_IHL_ME_ST", p, .6f, 0, hz);
    else if (c && (c->type == GUARD || c->type == LORD || c->type == ELITA) && rand()%2)  // cios w pancerz
        snd(los({"CS_IAI_ME_ME", "CS_IHO_ME_ME", "CS_IHL_ME_ME", "CS_IAO_ME_ME"}), p, .6f, 0, hz);
    else snd(palka ? "CS_IAM_WO_FL" : "CS_IAM_ME_FL", p, .65f, 0, ciezka ? hz-7000 : hz);
}

static void events() {
    for (auto&e : W.E)
        switch (e.k) {
        case EV_OGNJ:
            if (e.b == me && !cfgSpec) {
                char b[160];
                sprintf(b, TL("Ognisty jaszczur pokonany: +%d rudy, złoże jest wolne"), e.a);
                say(b, 0xFFFFC040);
            }
            pfx("MFX_FIREBALL_INVEST_BLAST", e.p, 90, 1.6f);
            break;
        case EV_LECZ:
            if (e.b >= 0 && e.b<4100) leczL[e.b] = 1;
            if (widac(e.p)) {
                static DWORD ost = 0;
                int r = W.uref(e.a);
                bool jest = 0;
                for (auto&l : lecV) jest |= l.u == r;
                if (!jest && lecV.size()<45 && dist(e.p, {SCX, SCZ})<zoom*1.6f+600)
                    lecV.push_back({pfxVob("MFX_HEAL_INVEST", OX()+e.p.x, 215, e.p.z), r, 3.5f});
                if (GetTickCount()-ost>1200) ost = GetTickCount(), snd("MFX_HEAL_CAST", e.p, .5f);
            }
            break;
        case EV_FLAGA:
            if (!cfgSpec && W.xar >= 0 && dist(e.p, W.B[W.xar].p)<50) {
                if (e.a == me)
                    say("Wieża Xardasa jest Twoja: utrzymaj ją przez 8 minut!", 0xFF90FF90),
                        snd("LEVELUP", e.p, .8f, 1);
                else {
                    say(e.b == me ? "Straciłeś Wieżę Xardasa!" : "Wróg zajął Wieżę Xardasa!", 0xFFFF6050);
                    atkP = e.p;
                    atkB = 1;
                    snd("MFX_FEAR_CAST", e.p, .5f, 1);
                }
            } else if (!cfgSpec) {
                if (e.a == me) {
                    say("Posterunek przejęty: możesz wokół niego budować", 0xFF90FF90);
                    snd("LEVELUP", e.p, .8f, 1);
                } else if (e.b == me) {
                    say("Straciłeś posterunek!", 0xFFFF8070);
                    atkP = e.p;
                    atkB = 1;
                }
            }
            break;
        case EV_KROL:
            if (e.a == me && !cfgSpec) {
                char b[90];
                sprintf(b, TL("Dostawa od króla: +%d rudy, +%d drewna"), KROLR*e.b, KROLD*e.b);
                say(b, 0xFFFFE070);
            }
            break;
        case EV_BADANIE:
            if (e.a == me && !cfgSpec) {
                say((std::string(TL("Ulepszenie gotowe: "))+TL(UPS[e.b].n)).c_str(), 0xFF90FF90);
                snd("LEVELUP", e.p, .7f, 1);
                if (e.b <= UP_URI)
                    for (auto&u : W.U)
                        if (u.on && u.own == me && u.type == HERO0) pfx("MFX_TELEPORT_CAST", u.p, 60, 2);
            }
            break;
        case EV_PRZEJ:
            for (size_t k = 0; k<W.U.size() && k<4100; k++)
                if (W.U[k].on && W.U[k].type == SNI && W.U[k].own == e.b && W.U[k].atk>0) sniC[k] = 1.8f;
            pfx("MFX_CONTROL_TARGET", e.p, 120, 1.8f);
            pfx("MFX_SLEEP_ORIGIN", e.p, 70, 1.4f);
            snd("MFX_CONTROL_CAST", e.p, .7f);
            if (e.a >= 0 && widac(e.p)) fx.push_back({e.p, .6f, 0xFFFF60FF, 110});
            if (e.a >= 0 && W.wr(e.b, me) && !cfgSpec && widac(e.p))
                say("Śniący przejmuje kontrolę nad wojskiem!", 0xFFFF80FF);
            break;
        case EV_GLAZ:
            if (e.a == 4) {
                pozar(e.p, 1);
                pfx("MFX_FIRERAIN_RAIN", e.p, 0, 4.5f, 1);
                snd("MFX_FIREBALL_COLLIDE4", e.p, .8f);
                break;
            }
            if (e.a == 3) {
                pfx("MFX_THUNDERBALL_INVEST_BLAST", e.p, 90, 2);
                pfx("MFX_ICESPELL_COLLIDE", e.p, 60, 1.4f);
                snd("MFX_THUNDERBALL_COLLIDE2", e.p, .7f);
            }
            for (int k = 0; k<4; k++)
                pfx(k ? "STOMPERDUST" : "CPFX_STONE", {e.p.x+cosf(k*2.1f)*150*(k>0), e.p.z+sinf(k*2.1f)*150*(k>0)},
                    30, 1.6f);
            snd("PILLAR_CRASH", e.p, .6f);
            break;
        case EV_OBSZAR:
            if (widac(e.p)) {
                int t = e.a;
                float R = t >= HERO0 ? std::max(OBSH, W.obszar(t, e.b)) : W.obszar(t, e.b);
                auto wok = [&](const char*n, int m, float zy) {
                    for (int k = 0; k<m; k++)
                        pfx(n, {e.p.x+cosf(k*6.2832f/m)*R*.7f, e.p.z+sinf(k*6.2832f/m)*R*.7f}, 50, zy);
                };
                if (t == DEMON) {
                    wok("MFX_FIRESTORM_INVESTBLAST4", 5, 1.3f);
                    pfx("MFX_FIREBALL_INVEST_BLAST", e.p, 80, 1.4f);
                    snd("MFX_FIREBALL_COLLIDE2", e.p, .7f);
                } else if (t == GOLEM || t == TROLL) wok("GOLEMDUST", 4, 1.3f);
                else if (t == LORD || t == ELITA || (t >= HERO0 && !UD[t].rng)) wok("STOMPERDUST", 3, 1.f);
            }
            break;
        case EV_AWANS:
            if (e.a<0 || e.a >= (int)W.U.size() || !widac(e.p)) break;
            {
                Unit&u = W.U[e.a];
                pfx("MFX_HEAL_START", e.p, 100, 1.8f);
                if (u.own != me || cfgSpec) break;
                snd("LEVELUP", e.p, u.type >= HERO0 ? .8f : .4f);
                if (u.type<HERO0) break;
                char b[200];
                sprintf(b, TL("%s: poziom %d"), TL(imieU(u)), e.b+1);
                std::string t = b;
                if (e.b == 1) t += std::string(", ")+TL("nowa zdolność [R]: ")+TL(ZD[u.type-HERO0].n);
                if (e.b == POZ2)
                    t += std::string(", ")+TL("ataki obszarowe i nowa zdolność [Y]: ")+TL(ZD2[u.type-HERO0].n);
                say(t.c_str(), 0xFFFFE070);
            }
            break;
        case EV_ZDOL:
            {
                const ZDef&z = zdef(HERO0+(e.a>>2), e.a&3);
                if (!widac(e.p)) break;
                fx.push_back({e.p, .6f, 0xFFFFC040, z.r});
                auto pole = [&](const char*n, int m, float zy) {
                    for (int k = 0; k<m; k++) {
                        float a = k*2.4f, d = z.r*.9f*sqrtf((k+.3f)/m);
                        pfx(n, {e.p.x+cosf(a)*d, e.p.z+sinf(a)*d}, 60, zy);
                    }
                };
                auto nasi = [&](const char*n) {
                    int m = 0;
                    for (auto&u : W.U)
                        if (u.on && u.own == e.b && u.type != WORK && dist(u.p, e.p)<z.r && m++<40)
                            pfx(n, u.p, 110, 1.8f);
                };
                switch (z.typ) {
                case Z_CIOS:
                    pole("STOMPERDUST", e.a&3 ? 16 : 8, 1.4f);
                    snd("GOL_STEPBOOM", e.p, .9f);
                    if (e.a&3) trzes = std::max(trzes, .4f);
                    break;
                case Z_KULA:
                    pole("MFX_FIRESTORM_INVESTBLAST4", 8, 1.4f);
                    pfx("MFX_FIREBALL_INVEST_BLAST", e.p, 80, 1.6f);
                    snd("MFX_FIREBALL_COLLIDE4", e.p, .9f);
                    break;
                case Z_OGIEN:
                    snd("MFX_FIRERAIN_INVEST", e.p, 1);
                    break;
                case Z_SZAL:
                case Z_TRANS:
                case Z_GEN:
                    nasi("MFX_BERZERK_TARGET");
                    snd("ORC_HAPPY", e.p, .8f);
                    break;
                case Z_LECZ:
                    nasi("MFX_HEAL_START");
                    snd("MFX_HEAL_CAST", e.p, 1);
                    break;
                case Z_SEN:
                    pole("MFX_SLEEP_ORIGIN", 9, 1.8f);
                    snd("MFX_SLEEP_CAST", e.p, 1);
                    break;
                case Z_LOD:
                case Z_ZIMA:
                    pole("MFX_ICESPELL_COLLIDE", z.typ == Z_ZIMA ? 16 : 9, 1.6f);
                    pfx("MFX_ICEWAVE_WAVE", e.p, 80, 2);
                    snd("MFX_ICEWAVE_CAST", e.p, 1);
                    break;
                case Z_KONTR:
                    snd("MFX_CONTROL_CAST", e.p, 1);
                    break;
                case Z_STRACH:
                case Z_ZGROZA:
                    pole("MFX_CONTROL_TARGET", 7, 1.6f);
                    if (z.typ == Z_ZGROZA) pfx("MFX_MASSDEATH_CAST", e.p, 80, 2.5f);
                    snd("MFX_FEAR_CAST", e.p, .9f);
                    break;
                case Z_TRZES:
                    pole("GOLEMDUST", 10, 1.6f);
                    trzes = std::max(trzes, .4f);
                    snd("GOL_STEPBOOM", e.p, 1);
                }
                if (e.b == me && !cfgSpec) break;
                if (W.wr(e.b, me) && !cfgSpec && e.a&3)
                    say((std::string(TL(HN[e.a>>2]))+": "+TL(z.n)+"!").c_str(), 0xFFFF9060);
            }
            break;
        case EV_BLOK:
            pfx("PFX_METALSPARKS", e.p, 170, .7f);
            {
                static const char*B[4] = {"CS_IAI_ME_ME", "CS_IAO_ME_WO", "CS_IHO_ME_ME", "CS_IAO_ME_ME"};
                snd(B[rand()%4], e.p, .55f, 0, 40000+rand()%9000);
            }
            break;
        case EV_WALNIE:
            if (widac(e.p)) {
                for (int k = 0; k<(e.a == TROLL ? 4 : 2); k++)
                    pfx("STOMPERDUST", {e.p.x+cosf(k*1.6f)*130, e.p.z+sinf(k*1.6f)*130}, 25, 1.3f);
                if (e.a == TROLL) trzes = std::max(trzes, .12f), snd(e.b == NEU && W.zadT == 3 ? "CRW_ATTACK" : e.b == NEU && W.zadT == 4 ? "SHA_ATTACK" : "TRO_ATTACK", e.p, .8f);
                if (e.a != ELITA) snd("GOL_STEPBOOM", e.p, .5f);
            }
            break;
        case EV_ULEP:
            if (e.a == me && !cfgSpec) {
                say(e.b == BRA ? "Brama gotowa, po bokach stanęły baszty" : e.b == MUR ? "Mury obronne gotowe" : e.b == KOP ? "Kopalnia ulepszona: kopacze noszą więcej rudy" :
                    e.b == LES ? "Chata ulepszona: leśnicy noszą więcej drewna" : e.b == (KOP|1<<8) ? "Do kopalni idzie 2 nowych kopaczy" :
                    e.b == (KOP|2<<8) ? "Kopacze dostali lepsze kilofy" : e.b == (LES|1<<8) ? "Szkółka gotowa: sadzonki rosną szybciej" : e.b == WIE ? (W.pl[me].fac == 3 ? "Na wieży stanął szaman" : W.pl[me].fac == 2
                    ? "Na wieży stanął guru" : "Na wieży stanął mag") : e.b == SUP
                    ? "Kopiec ulepszony: możesz wezwać przywódcę frakcji" : e.b == HQ
                    ? (W.pl[me].fac == 1 ? "Twierdza ulepszona: całe wojsko +10% obrażeń" : W.pl[me].fac == 0
                    ? "Król zwiększa dostawy, wojsko szkoli się szybciej" : W.pl[me].fac == 2
                    ? "Świątynia ulepszona: silniejsza bariera wojowników"
                    : "Twierdza ulepszona: przybędzie 6 kopaczy") : "Ulepszenie gotowe: +20 do limitu populacji",
                    0xFF90FF90);
                fx.push_back({e.p, .8f, 0xFF90FF90, 500});
            }
            break;
        case EV_FALA:
            {
                char t[160];
                sprintf(t, TL("Fala %d z %d: %s"), e.a, (int)World::FALE, TL(uname(0, e.b)));
                say(t, 0xFFFFA060);
                if (e.a == World::FALE) say("Nadchodzi Śniący!", 0xFFFF7050);
                atkP = e.p, atkB = 1;
                snd("MFX_FEAR_CAST", e.p, .6f, 1);
                break;
            }
        case EV_GNI:
            if (e.b == me && !cfgSpec) {
                char t[200];
                snprintf(t, sizeof t, TL("%s - zniszczone: +%d rudy"), TL(GNN[e.a]), GNO[e.a]);
                say(t, 0xFFFFE070);
                snd("LEVELUP", e.p, .4f, 1);
            }
            break;
        case EV_OSADA:
            if (cfgSpec) break;
            if (!e.a) {
                if (e.b == me) say("Garnizon osady pokonany: wybierz nagrodę", 0xFFFFE070), snd("LEVELUP", e.p, .7f, 1);
                else say((stronaN(e.b)+": "+TL("zdobyta osada")).c_str(), 0xFFC8B890);
            } else if (e.b == me) {
                say(e.a == 2 ? "Najemnicy dołączyli do Ciebie" : "Skrzynia rudy z osady jest Twoja", 0xFF90FF90);
                say("Zajmij flagę osady: trzymana daje rudę i drewno", 0xFFFFE070);
            }
            break;
        case EV_ZAD:
            {
                if (cfgSpec) break;
                char t[200];
                if (e.a<10) {
                    say(skTekst(e.a == 1 ? "Nowe zadanie: konwój z rudą (%s - zadania)"
                        : e.a == 2 ? "Nowe zadanie: wielki troll (%s - zadania)"
                        : e.a == 3 ? "Nowe zadanie: królowa pełzaczy (%s - zadania)"
                        : "Nowe zadanie: wielki cieniostwór (%s - zadania)", {SK_ZADANIA}).c_str(), 0xFFFFD070);
                    snd("MFX_FEAR_CAST", e.p, .5f, 1);
                    break;
                }
                if (e.a == 21) {
                    if (e.b != me) break;
                    sprintf(t, TL("Ruda z konwoju: +%d"), World::KONR);
                    say(t, 0xFFFFE070);
                    snd("LEVELUP", e.p, .5f, 1);
                    break;
                }
                if (e.b == -2) say("Konwój uszedł z rudą", 0xFFC8B890);
                else if (e.a >= 12 && e.b == me) {
                    if (e.a == 12) sprintf(t, TL("Wielki troll pokonany: +%d rudy, +%d drewna"), World::POTR, World::POTD);
                    else if (e.a == 14) sprintf(t, TL("Wielki cieniostwór pokonany: +%d rudy, +%d drewna"), World::CIER, World::CIED);
                    else sprintf(t, TL("Królowa pełzaczy pokonana: +%d rudy, +%d drewna"), World::KROR, World::KROD);
                    say(t, 0xFFFFE070);
                    snd("LEVELUP", e.p, .8f, 1);
                } else if (e.a >= 12 && e.b >= 0) {
                    sprintf(t, TL(e.a == 12 ? "Wielkiego trolla pokonał: %s" : e.a == 14 ? "Wielkiego cieniostwora pokonał: %s" : "Królową pełzaczy pokonał: %s"), TL(FN[W.pl[e.b].fac]));
                    say(t, 0xFFC8B890);
                }
                break;
            }
        case EV_READY:
            if (e.a == me && !cfgSpec)
                say((std::string(TL("Budynek gotowy: "))+TL(BN[W.pl[me].fac][e.b])).c_str(), 0xFF90FF90);
            break;
        case EV_NOMONEY:
            if (e.a == me) say("Za mało surowców", 0xFFFF8070);
            break;
        case EV_POP:
            if (e.a == me) say("Limit populacji - zbuduj dom", 0xFFFF8070);
            break;
        case EV_ATTACKED:
            if (e.a == me) atkP = e.p, atkB = 1;
            if (e.a == me && atkMsg <= 0) {
                atkMsg = 14;
                alarm();
                say(skTekst("Jesteśmy atakowani! (%s - pokaż)", {SK_ATAK}).c_str(), 0xFFFF6050);
            }
            break;
        case EV_BEZTW:
            {
                char t[200];
                if (e.a == me) say(TL("Twierdza padła! Zaznacz flagę i naciśnij U, żeby zbudować nową"), 0xFFFF8070);
                else {
                    sprintf(t, TL("%s: twierdza zniszczona, zostały bazy: %d"), stronaN(e.a).c_str(), e.b);
                    say(t, PC[e.a]);
                }
            }
            break;
        case EV_OUT:
            {
                std::string s = stronaN(e.a)+TL(e.a == me ? " - Tracisz ostatnią bazę"
                    : " - wyeliminowani!");
                say(s.c_str(), PC[e.a]);
            }
            break;
        case EV_NEW:
            if (e.b >= GOLEM && e.b != KATA && e.b != TROLL) {
                pfx(e.b == SZKIEL || e.b == ZOMBI ? "MFX_SPAWN_CAST" : e.b == DEMON ? "SPAWN_DEMON" : e.b == GOLEM
                    ? "SPAWN_GOLEM" : "MFX_TELEPORT_CAST", e.p, 60, 2);
                snd(e.b<HERO0 ? "MFX_SPAWN_CAST" : "MFX_TELEPORT_CAST", e.p, .9f);
            }
            if (e.a == me && e.b >= HERO0) powiedz(W.pl[me].fac, e.b, 3);
            if (e.a == me && e.b >= HERO0)
                say((std::string(TL(HN[e.b-HERO0]))+TL(" dołącza do walki")).c_str(), 0xFFFFE070);
            break;
        case EV_SHOT:
            {
                int f = 0;
                if (e.b<0) f = W.pl[-1-e.b].fac;
                else if (e.b<(int)W.U.size()) f = W.pl[W.U[e.b].own].fac;
                if (e.a == TROLL) snd("TRO_ATTACK", e.p, .8f), snd("GOL_FALLDOWN", e.p, .25f);
                else if (e.a == KATA) snd("OW_WOOD_CRACKLE", e.p, .9f), snd("CS_IHO_WO_WO", e.p, .5f);
                else if (e.a == ARCH) snd(f == 3 ? "CROSSBOWSHOOT" : "BOWSHOOT", e.p, .6f);
                else snd(MAGIC[f].sc, e.p, .8f);
            }
            break;
        case EV_HIT:
            if (e.a == MAGE && e.b<0) {
                int f = W.pl[-1-e.b].fac;
                pfx(MAGIC[f].hit, e.p, 130, 1.5f);
                if (widac(e.p)) {
                    static const unsigned KO[4] = {0xFFFF8030, 0xFF70C8FF, 0xFFFFF0A0, 0xFFB080FF};
                    (void)KO;
                    for (int k = 0; k<5; k++) {
                        float a = k*1.2566f+.4f;
                        pfx(f ? MAGIC[f].hit : "MFX_FIRESTORM_INVESTBLAST4",
                            {e.p.x+cosf(a)*W.AOE*.62f, e.p.z+sinf(a)*W.AOE*.62f}, 70, 1.1f);
                    }
                }
                snd(MAGIC[f].sh, e.p, .8f);
            } else {
                bool bl = 0;
                const Bld*blB = 0;
                for (auto&b : W.B)
                    if (b.on && edgeB(b, e.p)) bl = 1, blB = &b;
                pfx(bl ? "CPFX_STONE" : "PFX_BLOOD", e.p, 120, 1);
                const Unit*kto = e.a != ARCH && e.b >= 0 && e.b<(int)W.U.size() ? &W.U[e.b] : 0;
                const Unit*c = 0;  // kto oberwal
                float naj = 160;
                if (!bl)
                    for (auto&u : W.U)
                        if (u.on && &u != kto && dist(u.p, e.p)<naj) naj = dist(u.p, e.p), c = &u;
                glosStwora(kto, e.a, 0, e.p);
                if (e.a != ARCH && !pazury(e.a))  // zwierzeta i demony nie maja broni: slychac tylko ich glos
                    dzwBroni(kto, e.a, bl, blB, c, e.p);
                if (!bl) {
                    if (c && rand()%3) glosStwora(c, c->type, 1, e.p);
                }
            }
            break;
        case EV_ORE:
            if (widac(e.p)) {
                pfx("PICKORE", e.p, 130, .8f);
                snd("PICKORE", e.p, .35f, 0, 40000+rand()%8000);
            }
            break;
        case EV_CHOP:
            pfx("CPFX_WOOD", e.p, 70, .7f);
            snd("CS_IAL_ME_WO_01", e.p, .4f, 0, 36000+rand()%10000);
            break;
        case EV_FELL:
            snd("OW_WOOD_CRACKLE", e.p, 1);
            break;
        case EV_DIE:
            {
                static char D[24];
                auto smierc = [](int v) {sprintf(D, "SVM_%d_DEAD", v ? v : 1); return (const char*)D;};
                int t = W.U[e.a].type, f = W.pl[e.b].fac;
                static const char*WD[9] = {"WOL_DIE", "SCA_DIE", "MOL_DIE", "WAR_DIE", "SNA_DIE", "LUR_DIE",
                    "SHA_DIE", "SWA_DIE", "BLO_DIE"};
                snd(W.U[e.a].zad == 4 ? "CRW_DIE" : t == TROLL ? "TRO_DIE" : t == SNI ? "SLE_HURT" : t == KATA ? "OW_WOOD_CRACKLE" : t == SZKIEL
                    ? "SKE_DIE" : t == GOBL ? "GOB_DIE" : t == ORKN ? "ORC_DIE" : t == PELZ || t == PELW ? "CRW_DIE"
                    : t == BRZY ? "SNA_DIE" : t == ZOMBI ? "ZOM_DIE" : dziki(t) ? WD[t-WILK] : t == BEAST ? "WOL_DIE"
                    : t == GOLEM ? "GOL_DIE" : t == DEMON ? "DEM_DIE" : f == 3 ? "ORC_DIE" : smierc(glos(f, t).v),
                    e.p, W.U[e.a].ogn == 2 ? 1 : .8f, 0, W.U[e.a].ogn == 2 ? ZOLHZ : -1);
                if (t == GOLEM) pfx("GOLEMDUST", e.p, 60, 2);
                if (t == DEMON) pfx("BFX_DEMON_DEAD", e.p, 120, 2);
            }
            break;
        case EV_MOC:
            {
                static const char*DZ[NPW] = {"MFX_FIRERAIN_INVEST", "MFX_SPAWN_CAST", "MFX_SPAWN_CAST",
                    "MFX_TELEPORT_CAST", "", "MFX_ICEWAVE_CAST", "MFX_HEAL_CAST", "MFX_SLEEP_CAST",
                    "MFX_CONTROL_CAST", "ORC_HAPPY", "MFX_EARTHQUAKE", "MFX_SPAWN_CAST", "", "MFX_TELEPORT_CAST", "PILLAR_CRASH", "MFX_HEAL_CAST",
                    "MFX_THUNDERBALL_INVEST4", "MFX_SPAWN_CAST", "MFX_FIRESTORM_CAST", "MFX_WINDFIST_CAST", "MFX_SPAWN_CAST", "MFX_FEAR_CAST"};
                int k = e.a;
                if (k == PW_SUPER) break;
                float r = PD[k].r;
                bool ja = e.b == me && !cfgSpec;
                if (ja && k == PW_DOSTAWA) say("Dostawa zza Bariery: +400 rudy, +300 drewna", 0xFF90FF90);
                else if (ja && k == PW_GWARD) say("Elitarna straż świątynna wchodzi do służby", 0xFF90FF90);
                else if (ja && k == PW_WEZW) say("Wielkie Przyzwanie: całe wojsko silniejsze przez 25 s", 0xFF90FF90);
                else if (!ja && k != PW_DOSTAWA && widac(e.p))
                    say((stronaN(e.b)+": "+TL(PD[k].n)+"!").c_str(), 0xFFFF9060);
                if (k == PW_WEZW) {
                    snd(DZ[k], ja ? V{SCX, SCZ} : e.p, 1.2f);
                    int n = 0;
                    for (auto&u : W.U)
                        if (u.on && u.own == e.b && u.type != WORK && widac(u.p)) {
                            fx.push_back({u.p, .7f, KOW, 90});
                            if (n++<40) pfx("MFX_HEAL_START", u.p, 100, 1.6f);
                        }
                    break;
                }
                if (DZ[k][0]) snd(DZ[k], e.p, 1.2f);
                if (!widac(e.p) || k == PW_DOSTAWA) break;
                static const unsigned KO[NPW] = {0xFFFF7020, 0xFFFF5030, 0xFFB0B0A0, 0xFFFF6060, 0, 0xFF70D0FF,
                    0xFF70FF80, 0xFFB0A0FF, 0xFFFF70FF, 0xFFFF4030, 0xFFC09060, 0xFF90FF60, 0, 0xFF60E070, 0xFFC0B090, 0xFFFFE890, 0xFF80B0FF, 0xFF90E0FF, 0xFFFF6020, 0xFFC0E8D0,
                    0xFFA0B0A0, 0xFFC060FF};
                fx.push_back({e.p, .6f, KO[k], r});
                const char*q = k == PW_LOD ? "MFX_ICESPELL_COLLIDE" : k == PW_SEN ? "MFX_SLEEP_ORIGIN"
                    : k == PW_STRAZ ? "MFX_TELEPORT_CAST" : 0;
                if (q)
                    for (int i = 0; i<13; i++) {
                        float a = i*2.4f, d = r*sqrtf(i/13.f);
                        pfx(q, {e.p.x+cosf(a)*d, e.p.z+sinf(a)*d}, 60, 1.8f);
                    }
                if (k == PW_LOD) pfx("MFX_ICEWAVE_WAVE", e.p, 80, 2);
                if (k == PW_WIATR) {
                    for (int i = 0; i<10; i++) pfx("MFX_WINDFIST_COLLIDE", {e.p.x+cosf(i*.628f)*r*.6f, e.p.z+sinf(i*.628f)*r*.6f}, 70, 1.6f);
                    fx.push_back({e.p, .35f, 0xFFE8FFF0, r*.6f});
                }
                if (k == PW_GROZA) pfx("MFX_FEAR_WAVE", e.p, 90, 2.5f), pfx("MFX_FEAR_FACE", e.p, 260, 2.5f);
                for (auto&u : W.U)
                    if (u.on && dist(u.p, e.p)<r) {
                        bool m = u.own == e.b;
                        if (m && k == PW_LECZ) pfx("MFX_HEAL_START", u.p, 100, 1.8f);
                        if (m && k == PW_LASKA) pfx("MFX_HEAL_START", u.p, 100, 1.8f);
                        if (!m && W.wr(u.own, e.b) && k == PW_PIRO) pfx("MFX_PYROKINESIS_TARGET", u.p, 90, 2.5f);
                        if (!m && W.wr(u.own, e.b) && k == PW_GROZA) pfx("MFX_CONTROL_TARGET", u.p, 120, 1.6f);
                        if (m && k == PW_SZAL && u.type != WORK) pfx("MFX_BERZERK_TARGET", u.p, 120, 2);
                        if (m && k == PW_KONTR && u.wyg >= 0) pfx("MFX_CONTROL_TARGET", u.p, 120, 2);
                    }
            }
            break;
        case EV_BUILT:
            if (e.b == SUP && !cfgSpec) {
                if (e.a == me) say("Kopiec rudy stoi i zbiera moc", 0xFF90C8FF);
                else {
                    say((stronaN(e.a)+TL(": powstał kopiec magicznej rudy!")).c_str(),
                        0xFFFF8070);
                    snd("MFX_FEAR_CAST", e.p, .5f, 1);
                }
            }
            break;
        case EV_SUPER:
            if (e.a == 0) {
                if (!cfgSpec)
                    say(!W.wr(e.b, me) ? "Magiczna ruda zaraz wybuchnie!"
                        : "Uwaga! Wróg odpala kopiec magicznej rudy!", !W.wr(e.b, me) ? 0xFF90C8FF : 0xFFFF5040);
                if (W.wr(e.b, me) && !cfgSpec) atkP = e.p, atkB = 1;
                snd("MFX_THUNDERBALL_INVEST4", e.p, 1.2f, 1);
                if (widac(e.p))
                    for (int i = 0; i<16; i++) {
                        float a = i*2.4f, d = PD[PW_SUPER].r*.7f*sqrtf(i/16.f);
                        pfx("MFX_THUNDERBALL_INVEST_L4", {e.p.x+cosf(a)*d, e.p.z+sinf(a)*d}, 70, SUPT);
                    }
            } else {
                bool w = widac(e.p) || e.b == me;
                float od = dist(e.p, {SCX, SCZ});
                if (w && od<zoom*2.2f) {
                    blysk = 1;
                    trzes = 1.6f;
                } else trzes = std::max(trzes, .3f);
                snd("MFX_FIRESTORM_COLLIDE", e.p, .9f, od>zoom*1.5f);
                snd("PILLAR_CRASH", e.p, .9f);
                snd("MFX_THUNDERBALL_COLLIDE4", e.p, .7f);
                const float R = PD[PW_SUPER].r;
                pfx("MFX_MASSDEATH_CAST", e.p, 80, 4);
                for (int i = 0; i<96; i++) {
                    float a = i*2.4f, q = (i+.3f)/96, d = R*.95f*sqrtf(q);
                    wyb.push_back({{e.p.x+cosf(a)*d, e.p.z+sinf(a)*d}, .05f+q*1.3f, i});
                }
                if (w)
                    for (int i = 0; i<34 && odl.size()<68; i++) {
                        float a = i*2.4f+(rand()%60)*.01f, d = R*(.35f+(rand()%95)*.01f);
                        V k{e.p.x+cosf(a)*d, e.p.z+sinf(a)*d};
                        odl.push_back({vob(i%3 ? "MIN_ORE_BIG_V1.3DS" : "MIN_LOB_STONE_V2_30.3DS", OX()+e.p.x, 100,
                            e.p.z, a, .45f+(rand()%50)*.01f), e.p, k, 0, 1.3f+(rand()%90)*.01f, 900.f+rand()%1100,
                            a});
                    }
                for (int i = 0; i<4; i++)
                    fx.push_back({e.p, .5f+i*.22f, i%2 ? 0xFFE8F4FFu : 0xFF60A8FFu, R*(.45f+i*.2f)});
            }
            break;
        case EV_METEOR:
            if (widac(e.p) && met.size()<40)
                met.push_back({pfxVob("MFX_FIREBALL_CAST_L4", OX()+e.p.x-700, 1300, e.p.z+500), e.p, MET});
            break;
        case EV_PIORUN:
            if (widac(e.p)) {
                pfx("MFX_THUNDERBOLT_COLLIDE", e.p, 60, 1.2f);
                pfx("MFX_LIGHTNING_TARGET", e.p, 100, 1.4f);
                pfx("MFX_THUNDERBALL_COLLIDE_SPARKS", e.p, 90, 1);
                fx.push_back({e.p, .25f, 0xFFC0D8FF, 240});
                for (int i = 1; i<5; i++) pfx("MFX_LIGHTNING_TARGET", e.p, 100+i*260.f, .7f);  // slup iskier z nieba
                snd("MFX_THUNDERBALL_COLLIDE3", e.p, .7f);
            }
            break;
        case EV_FURIA:
            if (widac(e.p) && rand()%3 == 0) pfx("MFX_BERZERK_TARGET", e.p, 130, .8f);
            break;
        case EV_ZIELE:
            if (e.a == me && !cfgSpec) {
                char b[120];
                sprintf(b, TL("Sprzedaż ziela: +%d rudy, +%d drewna"), ZIELR, ZIELD);
                say(b, 0xFFA0FF90);
            }
            break;
        case EV_WSTRZAS:
            if (widac(e.p)) {
                trzes = .45f;
                for (int i = 0; i<7; i++) {
                    float a = rand()%628*.01f, d = PD[PW_TRZES].r*sqrtf(rand()%100*.01f);
                    pfx(i<5 ? "STOMPERDUST" : "GOLEMDUST", {e.p.x+cosf(a)*d, e.p.z+sinf(a)*d}, 25, 1.6f);
                }
                snd("GOL_STEPBOOM", e.p, .8f);
            }
            break;
        case EV_RYK:
            {
                static const char*WR[9] = {"WOL_WARN", "SCA_WARN", "MOL_WARN", "WAR_WARN", "SNA_WARN", "LUR_WARN",
                    "SHA_WARN", "SWA_WARN", "BLO_WARN"};
                if (dziki(e.a)) snd(WR[e.a-WILK], e.p, .9f);
            }
            break;
        case EV_BDIE:
            for (int k = 0; k<5; k++) {
                V q{e.p.x+(rand()%700-350), e.p.z+(rand()%700-350)};
                pfx(k<2 ? "MFX_FIREBALL_COLLIDE4" : k<4 ? "STOMPERDUST" : "FIRE_SMOKE", q, 80, k<4 ? 2.5f : 7);
            }
            snd("PILLAR_CRASH", e.p, 1.5f);
            break;
        }
    W.E.clear();
}
