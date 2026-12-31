// ==========================================================================
// Stan wtyczki
// Ustawienia meczu, zaznaczenie, kamera, klawisze i mgła wojny.
// ==========================================================================
static World W;
static bool active = 0, inited = 0;
static int mode = 0;  // 0 menu 1 gra 2 pauza 3 koniec
static int me = 0;
static net::Sesja S;  /* gra sieciowa */
static net::Przebieg PRZ;  // mecz z komputerem od poczatku: ustawienia i rozkazy
static float zapS = 0;  // czas gry czekajacy na nastepny krok zasad
static bool powt = 0, powM = 0;  // ogladana powtorka; powM: bez mgly
static net::Przebieg&prz() {return S.mecz ? S.prz : PRZ;}  // kazdy rozkaz gracza idzie tedy; w powtorce nie ma nowych
static bool zlec(const net::Roz&r) {
    if (powt) return 0;
    if (S.mecz) {
        if (r.typ == net::R_KOD) return 0;
        S.rozkaz(r);
        return 1;
    }
    PRZ.zapisz(me, r);
    net::Rowno rowne;
    return net::wykonaj(W, me, r);
}

static bool zlecA(int typ, int a = 0, int b = 0, int c = 0, V p = V{}) {
    net::Roz r;
    r.typ = typ;
    r.a = a;
    r.b = b;
    r.c = c;
    r.p = p;
    return zlec(r);
}

static int OX() {return W.map*60000;}
static float SCX = 10000, SCZ = 10000, zoom = 2300;
static int VW = 1366, VH = 768;
static V3 cp, cr, cu, ca;
static float K = 1, KB = 1, KH = 1;
static int gUi = 60;  /* KB: menu, KH: panel i pasek mocy wedlug suwaka */
struct UV {
    const char*zach = 0;
    float zT = 1;
    void*kat = 0, *ram = 0;
    int zbr = 0;
    void*npc = 0;
    void*glaz = 0;  // skala w dloni trolla
    V gP{};
    float gY = 0, gS = 0;
    void*ban = 0;
    int wy = -1;
    int gen = -1;
    int an = -1;
    int pre = 0;
    bool scho = 0, nies = 0;  // bron schowana poza walka; niesie skrzynie oburacz
    void*lap[4] = {};  // lapki i stopy bestii ZOLA
    float wal = 0, dob = 0;  // czas od walki; ile do przelozenia broni
    bool lewa = 0;  // luk trzymany w lewej rece
    int kf = -1;
    float chw = 0, traf = 0, trafT = 0;  // zachwianie i lekkie drgniecie po trafieniu
    int st = 0;  // zestaw animacji walki: 0 nowicjusz, 1 wyszkolony, 2 mistrz
    float t = 0;
    bool dead = 0;
    float dt = 0;
    V p{};
    float dir = 0;
    float sp = 0, hold = 0, lf = -1, run = 0;
    bool fores = 0, prz = 0;  // prz: model przewodnika stada
    float chk = 0, zle = 0;
    int cs = 0, krS = 0;
    float kr = 0;
};

static int zleN = 0, zleSt = 0;
static float zleMax = 0;
static UV uv[4100];
static const int NOG = 6;  // ile miejsc w budynku moze plonac
struct BV {
    float h = 0;
    void*v = 0;
    bool up = 0;
    void*cz[3] = {0, 0, 0};
    void*flag = 0;
    void*fire[NOG] = {};
    int st = 0, typ = -1, frk = 0;  // stopien zniszczenia, rodzaj i frakcja: budynek znika z zasad, zanim sie zawali
    float kat = 0, wiek = 0, ogT = 0;
    V p{};
    int gen = -1;
    bool seen = 0;
    int wl = -1;
    void*str[4] = {0, 0, 0, 0};
    int stP = 0, stM = 0;
    float stT[4] = {0, 0, 0, 0}, stD[4] = {.8f, 2.9f, 5.f, 3.93f};
    int stF[4] = {0, 0, 0, 0};
    float stC[4] = {0, 0, 0, 0};
};

static const size_t NBV = 1600;  // z murami osmiu twierdz
static BV bv[NBV];
static std::vector<void*>ov;
struct TreeV{void*v = 0; int gen = 0; float fall = -1; bool dirty = 0;};
static std::vector<TreeV>tv;
struct Corpse{void*npc; float t;};
static std::vector<Corpse>corpses;
struct ChTrup {
    void*c[5];
    V p;
    float dir, t;
};
static std::vector<ChTrup>chT;
struct Sel{int r;};
static std::vector<int>sel;
static std::vector<int>grp[10];
struct Msg{std::string s; float t; unsigned c;};
static std::vector<Msg>msgs;
struct Fx{V p; float t; unsigned c; float r;};
static std::vector<Fx>fx;
static int mx = 0, my = 0, wheel = 0;
static bool lb = 0, rb = 0, plb = 0, prb = 0, drag = 0;
static int dx0, dy0;
static bool placing = 0;
static int amoveMode = 0;  // 1 idz i walcz, 2 patrol
static int tab = 0;
static int mapSel = 0, facSel = 0, diffSel = 1, enemySel[7] = {3, 1, 2, 0, 3, 1, 2};
static bool keyD[256], keyP[256];
static bool cfgAuto = 0, cfgSpec = 0;
static int cfgMap = 0, cfgFac = 0, cfgWalka = 0;
static float cfgSpeed = 1;
static double fps = 0;
static float atkMsg = 0;
static V atkP{};
static bool atkB = 0;  // mgla wojny: co widzi gracz (w trybie widza wszystko)
static bool widac(V p) {return cfgSpec || powM || cfgWalka == 41 || cfgWalka == 37 || W.fogAt(p) == 2;}
static bool odkryte(V p) {return cfgSpec || powM || cfgWalka == 41 || cfgWalka == 37 || W.fogAt(p)>0;}
static bool widU(const Unit&u) {return u.own == me || widac(u.p);}
static bool widB(size_t i) {
    const Bld&b = W.B[i];
    return b.own == me || cfgSpec || powM || (i<NBV && bv[i].seen && bv[i].gen == b.gen);
}

static int ufac(const Unit&u) {return u.wyg >= 0 ? u.wyg : W.pl[u.own].fac;}
static int mocS = -1;
static float trzes = 0, blysk = 0;  // wybrana moc; drganie kamery
static bool conO = 0;
static std::string conT, conH;
static std::vector<std::string>conL;
static bool hit(int k) {return keyD[k] && !keyP[k];}
// jak hit, ale przytrzymany klawisz po chwili sam sie powtarza (kasowanie tekstu)
static bool hitR(int k) {
    static int kl = 0;
    static DWORD nast = 0;
    DWORD t = GetTickCount();
    if (hit(k)) {
        kl = k;
        nast = t+400;
        return 1;
    }
    if (!keyD[k] || kl != k || (int)(t-nast)<0) return 0;
    nast = t+35;
    return 1;
}
static int menuT = 0;  // ekran menu: 0 glowny, 1 opcje, 2 nowa gra, 4-5 siec, 6-8 listy plikow
static int zdS = -1;  // zdolnosc bohatera czekajaca na wskazanie miejsca
struct Znak{V p; int typ, kto; float t;};
static std::vector<Znak>znV;  // sygnaly sojusznikow na mapie
static void sygnal(V p, int typ);
static void znakiMapy();
static void samDalej();
static void zapiszPowtorke();
static void doMenu();
static void lobbyZapisu();
static void otworzPliki(int t);
static bool oknoPlikow(float cx, float cy);
static void startSamouczka();
static void probaZapisu();
static void kampania();
static void kampKoniec(bool win);
static const char*wynikK();
static void kampGosc();
static void wrocKampania();
static int kaWyn = 0;
static void*tMapa;  // mapa Kolonii z gry
static bool zadO = 0;  // otwarte okno zadan
