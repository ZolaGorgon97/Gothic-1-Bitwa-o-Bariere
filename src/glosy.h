// Kwestie jednostek z nagran gry (Speech.vdf/sound.VDF uzytkownika; mod nie zawiera nagran).
// '*' = SVM_<glos postaci>_, '!' = odglos stworzenia ze skryptu SFX, reszta = nazwa pliku dialogu
struct Glos{int v; const char*sel, *ord, *atk, *nowy;};
#define SV "*WHATDOYOUWANT,*ISAIDWHATDOYOUWANT,*FRIENDLYGREETINGS"
#define AT "*DIEMORTALENEMY,*YOUASKEDFORIT,*DIEMONSTER"
static const Glos GU[3][7] = {  // INF ARCH (BEAST) GUARD LORD MAGE
    {{0, 0, 0, 0, 0}, {10, SV, "*ALGREETINGS,*MAKEWAY", AT, 0},
    {7, SV, "*ALGREETINGS,INFO_EXIT_INFO_07_02,DIA_MUD_SHUTUP_07_01", AT, 0}, {0, 0, 0, 0, 0},
    {13, SV, "*ALGREETINGS,GRD_205_SCORPIO_CROSSBOW_OK_13_02", AT, 0},
    {13, "DIA_ARTO_HELLO_13_01,DIA_ARTO_WHAT_13_01,*WHATDOYOUWANT", "*ALGREETINGS,GRD_205_SCORPIO_CROSSBOW_OK_13_02",
    AT ",*NOWWAIT", 0}, {14, SV, "*MAGEGREETINGS,*YESYES", AT, 0}},
    {{0, 0, 0, 0, 0}, {6, SV ",DIA_FLETCHER_WEGENNEK_06_01", "*MAKEWAY,DIA_FLETCHER_WEGENNEK_06_01", AT, 0},
    {13, SV, "INFO_BAALLUKOR_HELP_13_03,GRD_205_SCORPIO_CROSSBOW_OK_13_02", AT, 0}, {0, 0, 0, 0, 0},
    {11, SV, "INFO_DIEGO_EXIT_11_01,ORG_801_LARES_BRINGLISTANTEIL_11_03", AT, 0},
    {14, SV, "*YESYES,INFO_XARDAS_RETURN_14_04", AT, 0}, {10, SV, "*MAGEGREETINGS,*MAKEWAY", AT, 0}},
    {{0, 0, 0, 0, 0}, {5, SV, "INFO_LESTER_EXIT_05_01,*SECTGREETINGS", AT, 0},
    {3, SV, "DIA_SLD_761_SOELDNER_EXIT_2_INFO_03_02,*SECTGREETINGS", AT, 0}, {0, 0, 0, 0, 0},
    {13, SV, "INFO_BAALLUKOR_HELP_13_03,*SECTGREETINGS", AT, 0}, {8, SV, "*SECTGREETINGS,DIA_LEE_GREET_08_01",
    AT ",*NOWWAIT", 0}, {2, SV, "*SECTGREETINGS,INFO_BAALNAMIB_BROTHERHOOD_OK_02_02", AT, 0}}};

static const Glos GH[NHE] =
    {{15, "INFO_CORANGAR_TELEPORT_15_02,DIA_RAVEN_SPYSECT_15_00,INFO_GRD_212_FIRSTWARN_INFO_15_02",
    "INFO_THORUS_MORDRAGKO_OFFER_15_02,NOV_1300_TALAS_HELP_OK_15_01,INFO_DIEGO_IANPASSWORD_INFO_15_03,INFO_THORUS_MORDRAGKO_ANALYZE_BACK_15_00,DIA_HARLOK_FETCHHARLOK_BACK_15_00,DIA_DUSTY_LETSGO_15_03", "DIA_SLD_753_BALORO_SC_WILLS_WISSEN_INFO_15_01,INFO_TPL_1455_GORBOBA1_15_04", "DIA_DUSTY_LETSGO_15_03"}, {2, "INFO_MILTEN_LOADSWORD1_02_02,*WHATDOYOUWANT,*FRIENDLYGREETINGS", "DIA_MILTEN_EXIT_02_00,INFO_MILTEN_SHNEWSCROLL_02_03,INFO_MILTEN_LOADSWORD1_02_04", AT, "INFO_MILTEN_SHCONTINUE_02_02"}, {9, "DIA_GORN_FIRST_09_00,*ISAIDWHATDOYOUWANT,*WHATDOYOUWANT", "INFO_GORN_REJOINFORFM_09_03,INFO_GORN_WOLF_09_05,INFO_GORN_TAKEBACK_09_10", "INFO_GORN_EXIT_09_01,INFO_GORNFM_EXIT_09_01,INFO_GORN_REJOINFORFM_09_02,*YOUASKEDFORIT", "INFO_GORN_EXIT_09_01"}, {17, "INFO_ORCSHAMAN_WHO_17_02,INFO_ORCSHAMAN_FRIENDLYHELLO_17_02,INFO_ORCSHAMAN_ORCCITY_17_01", "INFO_ORCSHAMAN_OTHERWAY_17_02,INFO_ORCSHAMAN_ORCCITY_17_02,INFO_ORCSHAMAN_THX_17_01", "INFO_ORCSHAMAN_THX_17_03,INFO_ORCSHAMAN_THX_17_02,INFO_ORCSHAMAN_WHY_17_04", "INFO_ORCSHAMAN_ORCCITY_17_01"}, {5, "PC_PSIONIC_FOLLOWME_INFO_05_01,DIA_LESTER_CAMPINFO_05_01,*WHATDOYOUWANT", "INFO_LESTER_EXIT_05_01,PC_PSIONIC_COMEAGAIN_INFO_05_02,PC_PSIONIC_COMEWITHME_INFO_05_02", AT, "INFO_LESTER_EXIT_05_02"}, {11, "DIA_GOMEZ_HELLO_KONTAKTE_BAALS_11_01,DIA_GOMEZ_HELLO_KONTAKTE_KALOM_11_01,DIA_GOMEZ_HELLO_11_01", "DIA_GOMEZ_HELLO_KONTAKTE_THATSALL_11_02,DIA_GOMEZ_HELLO_KONTAKTE_THATSALL_11_01", "DIA_EBR_100_GOMEZ_WAIT4SC_11_05,DIA_GOMEZ_HELLO_KONTAKTE_YBERION_11_04,*DIEMORTALENEMY", "DIA_GOMEZ_DABEI_11_01"}, {8, "DIA_SCAR_HELLO_08_01,DIA_SCAR_FRAU_08_01,*WHATDOYOUWANT", "*ALGREETINGS,*MAKEWAY", AT ",*NOWWAIT", "DIA_SCAR_HELLO_08_01"}, {10, "DIA_RAVEN_FIRSTIN_10_00,DIA_RAVEN_SPYBERICHT_10_06", "DIA_RAVEN_SPYSECT_10_06,*ALGREETINGS", AT ",*NOWWAIT", "DIA_RAVEN_SPYBERICHT_10_04"}, {12, "DIA_YBERION_KENNEN_12_01,*WHATDOYOUWANT,*FRIENDLYGREETINGS", "*ALGREETINGS,DIA_YBERION_KENNEN_12_03", "*DIEMORTALENEMY,*DIEMONSTER", "DIA_YBERION_WACHE_12_00"}, {0, "!SLE_AMBIENT", "!SLE_AMBIENT", "!SLE_HURT", "!SLE_AMBIENT"}, {14, "INFO_SATURAS_OFFER_14_03,INFO_SATURAS_NEWS_14_02,*WHATDOYOUWANT", "*MAGEGREETINGS,INFO_SATURAS_EXIT_14_01,*YESYES", AT, "INFO_SATURAS_XARDASGO_14_02"}, {8, "DIA_LEE_GREET_08_01,DIA_LEE_DEFINE_08_01,*WHATDOYOUWANT", "*ALGREETINGS,DIA_LEE_MITMACHEN_08_01", AT, "DIA_LEE_GREET_08_01"}};
static const Glos GO = {17, "SVM_17_ORCSOUND01,SVM_17_ORCSOUND02,SVM_17_ORCSOUND03,!ORC_AMBIENT_SHORT",
    "!ORC_AMBIENT_SHORT,!ORC_HAPPY,SVM_17_ORCSOUND02", "!ORC_ATTACK,!ORC_WARN,!ORC_ANGRY", 0},
    GW = {0, "!WOL_AMBIENT_SHORT,!WOL_GROWL", "!WOL_AMBIENT_SHORT", "!WOL_WARN,!WOL_ATTACK", 0},
    GC = {0, "!CRW_AMBIENT_SHORT,!CRW_WARN", "!CRW_AMBIENT_SHORT", "!CRW_WARN,!CRW_ATTACK", 0},
    GR = {0, "!SNA_AMBIENT_SHORT", "!SNA_AMBIENT_SHORT", "!SNA_WARN,!SNA_ATTACK", 0},
    GS = {0, "!SKE_AMBIENT", "!SKE_AMBIENT", "!SKE_HURT", 0}, GZ = {0, "!ZOM_AMBIENT", "!ZOM_AMBIENT",
    "!ZOM_WARN,!ZOM_ATTACK", 0}, GG = {0, "!GOL_AMBIENT", "!GOL_AMBIENT", "!GOL_WARN,!GOL_ATTACK", 0},
    GT = {0, "!TRO_AMBIENT", "!TRO_GROWL", "!TRO_WARN,!TRO_ATTACK", 0}, GK = {0, 0, 0, 0, 0},
    GD = {0, "!DEM_AMBIENT", "!DEM_AMBIENT", "!DEM_WARN,!DEM_ATTACK", 0};

#undef SV
#undef AT
static const Glos&glos(int f, int t) {
    return t >= HERO0 ? GH[t-HERO0] : t == SZKIEL ? GS : t == ZOMBI ? GZ : t == BEAST || dziki(t) ? GW : t == GOLEM
        ? GG : t == DEMON ? GD : t == TROLL ? GT : t == KATA ? GK : t == ELITA ? GU[2][4] : t == GOBL ? GW
        : t == ORKN ? GO : t == PELZ || t == PELW ? GC : t == BRZY ? GR : f == 3 ? GO : GU[f][t];
}

static std::vector<std::string>kwestie(const Glos&g, int k) {
    const char*l = k == 0 ? g.sel : k == 1 ? g.ord : k == 2 ? g.atk : g.nowy;
    std::vector<std::string>r;
    if (!l) return r;
    std::string s = l;
    size_t i = 0;
    while (i <= s.size()) {
        size_t e = s.find(',', i);
        if (e == std::string::npos) e = s.size();
        std::string x = s.substr(i, e-i);
        if (x[0] == '*') {
            char b[16];
            sprintf(b, "SVM_%d_", g.v);
            x = b+x.substr(1);
        }
        r.push_back(x);
        i = e+1;
    }
    return r;
}

// jedna kwestia naraz; nowy rozkaz przerywa poprzednia, ale nie czesciej niz co 0,5 s
static void*nagranie(const std::string&n) {
    static std::vector<std::pair<std::string, void*>>c;
    for (auto&x : c)
        if (x.first == n) return x.second;
    void*s = G(void*, 0x8CEE4C);
    void*f;
    if (n[0] == '!') {
        ZS z(n.c_str()+1);
        f = T_<void*>(0x4E0B50, s, &z);
    } else {
        ZS z((n+".WAV").c_str());
        f = T_<void*>(0x4E0370, s, &z);
    }
    if (!f) lg("BRAK GLOSU %s", n.c_str());
    c.push_back({n, f});
    return f;
}

static int glH;
static DWORD glT;
static std::string glOst;
static const int ZOLHZ = 32000;  // bestia ZOLA: ryki trolla (22050 Hz) puszczone szybciej, wiec wyzszym tonem
static void powiedz(int f, int t, int k, int hz = -1) {
    if (!sndOk() || t == WORK || (!gGlos && !TST)) return;
    DWORD n = GetTickCount();
    void*s = G(void*, 0x8CEE4C);
    bool gra = glH && T_<int>(0x4E5E90, s, &glH);
    if (n-glT<500 || (gra && k == 3)) return;
    auto l = kwestie(glos(f, t), k);
    if (l.empty()) return;
    size_t i = rand()%l.size();
    if (l.size()>1 && l[i] == glOst) i = (i+1)%l.size();
    void*q = nagranie(l[i]);
    if (!q) return;
    if (gra) T_<>(0x4E4610, s, &glH);
    glOst = l[i];
    glT = n;
    glH = T_<int>(0x4E3220, s, q, 0, hz, gGlos*.01f*ODZW, 0.f);
    if (TST) lg("glos %d/%d/%d %s hz %d gra %d", f, t, k, l[i].c_str(), hz, T_<int>(0x4E5E90, s, &glH));
}

static void powiedzSel(int k) {
    std::vector<Unit*>v;
    Unit*h = 0;
    for (int r : sel)
        if (auto*u = W.gu(r))
            if (u->own == me && u->type != WORK) {
                v.push_back(u);
                if (u->type >= HERO0) h = u;
            }
    if (v.empty()) return;
    Unit*u = h && rand()%3 ? h : v[rand()%v.size()];
    powiedz(W.pl[me].fac, u->type, k, u->ogn == 2 ? ZOLHZ : -1);
}

static void sprawdzGlosy() {
    int n = 0, b = 0;
    for (int f = 0; f<4; f++)
        for (int t = INF; t<NT; t++)
            for (int k = 0; k<4; k++)
                for (auto&x : kwestie(glos(f, t), k)) {
                    n++;
                    b += !nagranie(x);
                }
    for (int v : {2, 3, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15}) b += !nagranie("SVM_"+std::to_string(v)+"_DEAD");
    lg("glosy: sprawdzono %d, brakuje %d", n, b);
}
