// ==========================================================================
// Postacie, opcje gracza i lista utworów
// Tworzenie postaci z wyposażeniem, zapis opcji, wybór i kopiowanie muzyki.
// ==========================================================================
static const char*imieU(const Unit&u) {return u.type >= HERO0 ? HN[u.type-HERO0] : dowI(u.kto).n;}
// oddzial nosi tylko bron, ktorej uzywa: wojownik bez luku na plecach, strzelec bez miecza, mag i kopacz bez obu
static void zdejmijZbedna(void*n, int wm) {
    for (int dal = 0; dal<2; dal++) {
        if (dal ? wm == 5 || wm == 6 || wm == 8 : wm == 3 || wm == 4) continue;
        for (int k = 0; k<3; k++) {
            void*it = T_<void*>(dal ? 0x694690 : 0x694580, n);
            if (!it) break;
            T_<>(0x68FBC0, n, it);
            T_<void*>(0x6A5260, n, it, 1);
        }
    }
}

// zniewolony troll orkow: kajdany na skorze (wariant V1 z kajdany.py); dzikie trolle bez nich
static void zakuj(void*n) {
    ZS b("Tro_Body"), g("");
    T_<>(0x694EF0, n, &b, 1, 0, &g, 0, 0, -1);
}

static const char*mieszN = 0;  // mieszkaniec obozu (zycie.h): postac wprost z nazwy, bez broni
static void*mkNpc(int fac, int type, float x, float z, float dir, int*wm, int kto = 0, int wz = 0) {
    ND d = type == HARP ? HARPN : type<0 ? NL[fac] : type == SZKIEL || type == ZOMBI ? NU[type-SZKIEL] : dziki(type)
        ? NW[type-WILK] : type >= HERO0 ? NH[type-HERO0] : type >= KATA ? NX[type-KATA] : NI[fac][type];
    if (type == ELITA && inst(EL[wz%3]) >= 0) d.n = EL[wz%3];
    if (type == GOLEM) {
        static const char*GR[3] = {"STONEGOLEM", "FIREGOLEM", "ICEGOLEM"};
        d = NI[fac][type];
        d.n = GR[rodzG(wz)];
    }
    if (type == HERO0 && upW&2) d.wm = 4, d.w = "MYTHRILKLINGE02";
    if (!kto && type >= 0 && type<HERO0 && !dziki(type) && type != SZKIEL && type != ZOMBI && type != GOLEM) {
        int c = 0;
        while (c<16 && OM[fac][type][c]) c++;
        if (c>1 && inst(OM[fac][type][wz%c]) >= 0) d.n = OM[fac][type][wz%c];
    }
    if (kto>0 && inst(dowI(kto).i) >= 0) d.n = dowI(kto).i;
    else if (kto>0) lg("BRAK DOWODCY %s", dowI(kto).i);
    if (kto == -2) d.n = "MINECRAWLERQUEEN";
    if (kto == -4) d.n = "FIREWARAN";
    if (kto == -10 && mieszN) d = {mieszN, 0, 0};
    int i = inst(d.n);
    if (i<0) {
        lg("BRAK INSTANCJI %s", d.n);
        i = inst("WOLF");
    }
    void*n = T_<void*>(0x6C8560, G(void*, 0x873F88), i);
    if (!n) return 0;
    V3 p{x, 100, z};
    T_<>(0x6A2000, n, &p);
    *wm = d.wm;
    if (type == HERO0 && upW&1 && inst("ORE_ARMOR_H") >= 0) {
        ZS s("ORE_ARMOR_H");
        void*it = T_<void*>(0x6A5230, n, &s, 1);
        if (it) T_<>(0x697080, n, it);
    }
    zdejmijZbedna(n, d.wm);
    if (d.wm >= 3 && d.wm <= 6) {
        void*it = type == HERO0 && upW&2 ? 0 : T_<void*>(d.wm<5 ? 0x694580 : 0x694690, n);
        if (!it && d.w) {
            if (inst(d.w) >= 0) {
                ZS s(d.w);
                it = T_<void*>(0x6A5230, n, &s, 1);
                if (it) T_<>(d.wm<5 ? 0x696C20 : 0x696F00, n, it);
            } else lg("BRAK BRONI %s", d.w);
        }
        if (it && d.wm >= 5 && fac != 3) {
            int mf = F(it, 0x138, int);
            *wm = mf&0x100000 ? 6 : mf&0x80000 ? 5 : d.wm;
            d.wm = *wm;
        }  /* luk albo kusza, zaleznie od tego, co postac ma */
        if (it && d.wm<5 && fac != 3) {
            *wm = d.wm = F(it, 0x138, int)&(1<<16|1<<17) ? 4 : 3;
        }  /* styl walki do prawdziwej broni: jednoreczna w stylu dwurecznym nie trafiala do reki */
    }
    const char*narz = type<0 ? fac == 3 ? "ITMW2HORCAXE01" : "ITMW_1H_AXE_OLD_01" : "ITMWPICKAXE";  // type<0: lesniczy
    if ((type == WORK || type<0) && !d.wm && inst(narz) >= 0) {
        ZS s(narz);
        void*it = T_<void*>(0x6A5230, n, &s, 1);
        if (it) {
            ZS r("ZS_RIGHTHAND");
            if (!T_<int>(0x6A5870, n, &r)) T_<>(0x6A5480, n, &r);
            T_<>(0x6A5940, n, &r, it, 1);
        }
        static int l = 0;
        if (TST && (type<0 || l++<4)) {
            ZS r("ZS_RIGHTHAND");
            lg("narzedzie %s: %p, w rece %p", narz, it, T_<void*>(0x68F450, n, &r));
        }
    }  // kilof albo topor w rece
    if (kto<0 && type == BEAST) {  // przewodnik stada: ten sam model z szara (wilk) albo czarna (pies) siercia (wariant V1 tekstury z archiwum moda)
        ZS b(fac == 3 ? "Dog_Body" : "Wol_Body"), g("");
        T_<>(0x694EF0, n, &b, 1, 0, &g, 0, 0, -1);
    }
    if (d.wm) T_<>(0x695A60, n, d.wm);
    if (d.wm == 3 || d.wm == 4) {  // druga sztuka tej samej broni zostawala w pochwie (szkielet)
        for (const char*q : {"ZS_SWORD", "ZS_LONGSWORD"}) {
            ZS r(q);
            if (T_<void*>(0x68F450, n, &r)) T_<void*>(0x6A5E80, n, &r, 1);
        }
    }
    {
        float k = usc(type)*(kto == -3 ? 1.8f : kto == -4 ? 1.75f : kto == -10 ? 1.f : kto<0 ? 1.4f : kto ? 1.1f : type >= HERO0 ? 1 : 1+((wz*37)%11-5)*(type == BEAST || fac == 3 ? .018f
            : .008f));
        V3 q{k, k, k};
        T_<>(0x68B230, n, &q);
    }
    T_<>(0x5D3730, n, (void*)0);
    T_<>(0x5EFC20, n, 0);
    colOff(n);
    T_<>(0x68ACD0, n, 1);
    T_<>(0x5D7250, n, 0);
    if (!F(n, 0xA8, void*)) T_<void*>(0x5F6340, world(), n);
    return n;
}

// proba: co kazda postac z odmian trzyma w rece i co nosi, z calej tabeli OM (tylko w tescie, walka=98)
static void przegladBroni() {
    for (int f = 0; f<4; f++)
        for (int t = 0; t<HERO0; t++)
            for (int k = 0; k<17; k++) {
                if (k && !OM[f][t][k]) break;
                int wm = 0;
                void*n = mkNpc(f, t, OX()+3000, 3000, 0, &wm, 0, k);
                if (!n) continue;
                const char*SL[5] = {"ZS_RIGHTHAND", "ZS_LEFTHAND", "ZS_SWORD", "ZS_LONGSWORD", "ZS_BOW"};
                char b[300];
                int w = 0;
                for (int q = 0; q<6; q++) {
                    ZS r(q<5 ? SL[q] : "ZS_CROSSBOW");
                    void*v = T_<void*>(0x68F450, n, &r);
                    w += sprintf(b+w, "%s=%s ", q<5 ? SL[q]+3 : "CROSSBOW", v ? F(v, 0x104+8, const char*) : "-");
                }
                lg("BRON f%d t%d k%d wm%d %s| %s", f, t, k, wm, OM[f][t][k] ? OM[f][t][k] : NI[f][t].n, b);
                rmVob(n);
            }
}

static const char*PRE[9] = {"", "FIST", "1H", "1H", "2H", "BOW", "CBOW", "MAG", "CBOW"};  // 8: kusza orka
static void anSt(char*b, int pre) {
    if (pre == 8) strcpy(b, "S_CBOW");
    else sprintf(b, "S_%sRUN", PRE[pre]);
}

static void anBg(char*b, int pre) {
    if (pre == 8) strcpy(b, "S_2HRUNL");
    else sprintf(b, "S_%sRUNL", PRE[pre]);
}

static bool stopP = 0;  // pauza pod P: walka stoi, kamera i rozkazy dzialaja
static int tempoSel = 1, bezMur = 0, bezZad = 0, surSel = 0, limSel = 0, mnoSel = 0;  // bez murow, bez zadan dodatkowych: wybor przed meczem
/* OGOL: muzyka i film, suwak 100 to 16% pelnej glosnosci; ODZW: dzwieki i glosy postaci, suwak 100 to 9%;
   OWAL: dzwieki walki sa jeszcze cichsze */
static const float TV[3] = {.65f, 1, 1.5f};  // opcje gracza (0-100), zapisywane w system\\GothicRTS_opcje.ini
static const float OGOL = .16f, ODZW = .09f, OWAL = .45f;
static int gMus = 20, gDzw = 100, gGlos = 100, gPrz = 50, gKraw = 1;
static std::string SYS;
static int opcSel() {return opcZ({bezMur|bezZad<<1, surSel, limSel, mnoSel});}
struct Opc{const char*n; int*v; int mx;};
static void linStop();
static int gJez = 0;
static const char*TL(const char*);
static std::wstring TLW(const char*);
static float PW();  /*linC: muzyka gry milczy, bo gra cos w przegladarce; linO: okno z adresem*/
static bool musOn = 1, linC = 0, linO = 0;
static int musI = 1, gOkn = 0;  // gOkn: 0 pelny ekran, 1 okno z ramka, 2 okno bez ramki
// lista utworow: 0 nagranie z gry, 1 muzyka Gothica (DirectMusic), 2 plik gracza z folderu "Muzyka RTS", 3 dynamiczna
static Opc OPC[] = {{"muzyka", &gMus, 100}, {"dzwieki", &gDzw, 100}, {"glosy", &gGlos, 100},
    {"przewijanie", &gPrz, 100}, {"krawedzie", &gKraw, 1}, {"tempo", &tempoSel, 2}, {"bez_murow", &bezMur, 1}, {"bez_zadan", &bezZad, 1},
    {"surowce_na_start", &surSel, SURN-1}, {"limit_populacji", &limSel, LIMN-1}, {"mnoznik_oddzialow", &mnoSel, MNON-1}, {"muzyka_wlaczona", &musI, 1},
    {"jezyk", &gJez, 4}, {"okno", &gOkn, 2}, {"wielkosc_ui", &gUi, 100}};
static const char*OPLIK() {return TST ? "GothicRTS_opcje_test.ini" : "GothicRTS_opcje.ini";}
struct Utw{int typ; std::string id, naz; std::wstring plik;};
static std::vector<Utw>UT;
static std::string gUtw = "AUTO";
static bool wybL = 0;
static int wybS = 0;
static std::string wybH;
// dodawanie wlasnych utworow: okno wyboru pliku w osobnym watku, plik kopiowany do folderu "Muzyka RTS"
static std::string doU8(const std::wstring&w) {
    char b[600];
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, b, 600, 0, 0);
    return n>0 ? b : "";
}

static void utwory() {
    UT.clear();
    UT.push_back({3, "AUTO", "Dynamiczna - zależna od frakcji i walki"});
    UT.push_back({0, "CS_INEXTREMO", "In Extremo - Herr Mannelig"});
    static const char*D[][2] = {{"SYS_MENU", "Gothic - menu"}, {"OW_DAY_STD", "Gothic - Kolonia"},
        {"OC_DAY_STD", "Gothic - Stary Obóz"}, {"NCI_DAY_STD", "Gothic - Nowy Obóz"},
        {"PSI_DAY_STD", "Gothic - Obóz na Bagnie"}, {"ORC_DAY_STD", "Gothic - Orkowie"},
        {"OLM_DAY_STD", "Gothic - Stara Kopalnia"}, {"CAM_DAY_STD", "Gothic - przy ognisku"},
        {"PSI_NGT_STD", "Gothic - noc na Bagnie"}, {"BAN_DAY_STD", "Gothic - bandyci"},
        {"FOC_DAY_STD", "Gothic - kamienny krąg"}, {"OGY_DAY_STD", "Gothic - orkowy cmentarz"},
        {"OC_DAY_FGT", "Gothic - walka"}, {"NCI_DAY_FGT", "Gothic - walka (Nowy Obóz)"},
        {"PSI_DAY_FGT", "Gothic - walka (Bagno)"}, {"OGY_DAY_FGT", "Gothic - walka (orkowie)"}};
    for (auto&d : D) UT.push_back({1, d[0], d[1]});
    wchar_t b[MAX_PATH];
    MultiByteToWideChar(CP_ACP, 0, SYS.c_str(), -1, b, MAX_PATH);
    std::wstring f = std::wstring(b)+L"..\\Muzyka RTS\\";
    WIN32_FIND_DATAW d;
    HANDLE h = FindFirstFileW((f+L"*").c_str(), &d);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        std::wstring n = d.cFileName;
        size_t k = n.rfind(L'.');
        if (k == std::wstring::npos || (d.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)) continue;
        std::wstring e = n.substr(k);
        if (_wcsicmp(e.c_str(), L".mp3") && _wcsicmp(e.c_str(), L".wav") && _wcsicmp(e.c_str(), L".wma")) continue;
        std::string u = doU8(n.substr(0, k));
        bool ma = 0;
        for (auto&x : UT)
            if (x.typ == 2 && !_stricmp(x.id.c_str(), u.c_str())) {
                if (x.plik.empty()) x.plik = f+n;
                ma = 1;
            }
        if (!ma && UT.size()<200) UT.push_back({2, u, u, f+n});
    }
    while (FindNextFileW(h, &d));
    FindClose(h);
}

static volatile LONG dodSt = 0;
static int dodN = 0, dodZ = 0;
static std::string dodId;
static bool dodMin = 0;
static wchar_t dodB[32768];
static std::wstring folderM() {
    wchar_t b[MAX_PATH];
    MultiByteToWideChar(CP_ACP, 0, SYS.c_str(), -1, b, MAX_PATH);
    return std::wstring(b)+L"..\\Muzyka RTS\\";
}

static LONGLONG rozm(const std::wstring&f) {
    WIN32_FILE_ATTRIBUTE_DATA a;
    return GetFileAttributesExW(f.c_str(), GetFileExInfoStandard, &a)
        && !(a.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY) ? ((LONGLONG)a.nFileSizeHigh<<32)+a.nFileSizeLow : -1;
}

static void kopiuj(const std::wstring&z) {
    size_t b = z.find_last_of(L"\\/"), k = z.rfind(L'.');
    if (b == std::wstring::npos || k == std::wstring::npos || k<b) {
        dodZ++;
        return;
    }
    std::wstring e = z.substr(k), n = z.substr(b+1, k-b-1);
    LONGLONG r = rozm(z);
    if (r <= 0 || (_wcsicmp(e.c_str(), L".mp3") && _wcsicmp(e.c_str(), L".wav") && _wcsicmp(e.c_str(), L".wma"))) {
        dodZ++;
        return;
    }
    std::wstring f = folderM(), m = n;
    CreateDirectoryW(f.c_str(), 0);
    for (int i = 2; i<100; i++) {
        bool zaj = 0;
        LONGLONG q = -1;
        for (auto x : {L".mp3", L".wav", L".wma"}) {
            LONGLONG w = rozm(f+m+x);
            if (w >= 0) {
                zaj = 1;
                if (!_wcsicmp(x, e.c_str())) q = w;
            }
        }
        if (q == r || (!zaj && CopyFileW(z.c_str(), (f+m+e).c_str(), 1))) {
            dodN++;
            dodId = doU8(m);
            return;
        }
        if (!zaj) break;
        m = n+L" ("+std::to_wstring(i)+L")";
    }
    dodZ++;
}

static void rozdziel(int of) {
    const wchar_t*p = dodB+of;
    if (of && !dodB[of-1]) {
        std::wstring k = dodB;
        if (k.back() != L'\\') k += L'\\';
        for (; *p; p += wcslen(p)+1) kopiuj(k+p);
    } else kopiuj(dodB);
}

static UINT_PTR CALLBACK dodHak(HWND d, UINT m, WPARAM, LPARAM) {
    if (m == WM_INITDIALOG) {
        HWND p = GetParent(d);
        SetWindowPos(p, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE);
        SetForegroundWindow(p);
    }
    return 0;
}

static DWORD WINAPI dodWatek(void*h) {
    CoInitializeEx(0, COINIT_APARTMENTTHREADED);
    OPENFILENAMEW o = {sizeof o};
    dodB[0] = 0;
    o.lpstrFile = dodB;
    o.nMaxFile = 32768;
    static std::wstring tyt;
    tyt = TLW("Bitwa o Barierę: wybierz utwory");
    o.lpstrFilter = L"mp3, wav, wma\0*.mp3;*.wav;*.wma\0";
    o.lpstrTitle = tyt.c_str();
    o.Flags = OFN_EXPLORER|OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR|OFN_ALLOWMULTISELECT|OFN_HIDEREADONLY|OFN_ENABLEHOOK;
    o.lpfnHook = dodHak;
    if (GetOpenFileNameW(&o)) rozdziel(o.nFileOffset);
    else if (CommDlgExtendedError()) dodZ = -1;
    CoUninitialize();
    if (dodMin) ShowWindowAsync((HWND)h, SW_RESTORE);
    SetForegroundWindow((HWND)h);
    InterlockedExchange(&dodSt, 2);
    return 0;
}

static void dodaj() {
    if (dodSt) return;
    dodN = dodZ = 0;
    dodId = "";
    HWND h = hwnd();
    RECT a;
    GetWindowRect(h, &a);
    MONITORINFO m = {sizeof m};
    GetMonitorInfoA(MonitorFromWindow(h, 2), &m);
    dodMin = a.left <= m.rcMonitor.left && a.top <= m.rcMonitor.top && a.right >= m.rcMonitor.right
        && a.bottom >= m.rcMonitor.bottom;
    wybL = 1;
    wybH = "Wybierz pliki w otwartym oknie";
    dodSt = 1;
    if (dodMin) ShowWindow(h, SW_MINIMIZE);
    HANDLE t = CreateThread(0, 0, dodWatek, h, 0, 0);
    if (t) CloseHandle(t);
    else {
        dodSt = 0;
        wybH = "Nie udało się otworzyć okna wyboru";
    }
}

static void dodKoniec() {
    if (dodSt != 2) return;
    dodSt = 0;
    utwory();
    for (size_t i = 0; i<UT.size(); i++)
        if (dodN && UT[i].typ == 2 && UT[i].id == dodId) {
            gUtw = dodId;
            musOn = 1;
            linStop();
            wybS = (int)i/9;
        }
    wybH = dodZ<0 ? "Nie udało się otworzyć okna wyboru" : dodN == 1 && !dodZ ? TL("Dodano: ")+dodId : dodN
        ? TL("Dodano utwory: ")+std::to_string(dodN)+(dodZ ? TL(", pominięto: ")+std::to_string(dodZ)
        : std::string()) : dodZ ? "Nie udało się dodać. Pasują tylko pliki mp3, wav i wma" : "";
    lg("dodawanie muzyki: dodane %d, pominiete %d, pelny ekran %d", dodN, dodZ, dodMin);
}

/* kolory do wyboru w lobby */
static const Utw*utwor() {
    for (auto&u : UT)
        if (u.id == gUtw && (u.typ != 2 || !u.plik.empty())) return &u;
    return UT.empty() ? 0 : &UT[0];
}

static const unsigned PAL[] = {0xFFE04030, 0xFF4080FF, 0xFF30C848, 0xFFF8D028, 0xFFA050F0, 0xFFFF8018, 0xFF30D8D8,
    0xFFFFA0D0, 0xFFF4F4F4, 0xFF96582C, 0xFFE81898, 0xFF1E7840, 0xFF3038B8, 0xFFB8F838};
static unsigned PC[GRM+1] = {PAL[0], PAL[1], PAL[2], PAL[3], PAL[4], PAL[5], PAL[6], PAL[7], 0xFFB8A888};
static int kolG[GRM] = {0, 1, 2, 3, 4, 5, 6, 7};
static int kolSel[GRM] = {0, 1, 2, 3, 4, 5, 6, 7}, mojK = 0;  /* kolSel[0]: gracz, bez powtorzen */
static void kolZmien(int i, int k) {
    int s = kolSel[i];
    for (int&o : kolSel)
        if (o == k) o = s;
    kolSel[i] = k;
    if (!i) mojK = k;
}

// --- nick w grze przez siec
static bool nikP = 0;  // trwa wpisywanie
static std::string nikT;
static std::string nikS(int i) {return S.rola && i >= 0 && i<GRM ? S.nikG[i] : std::string();}
// gracz numer i: nick albo "Gracz 2"
static std::string nikGr(int i) {
    char b[60];
    sprintf(b, TL("Gracz %d"), i+1);
    return nikS(i).empty() ? std::string(b) : nikS(i);
}
// nazwa strony w komunikatach meczu: nick czlowieka z sieci albo frakcja
static std::string stronaN(int i) {return nikS(i).empty() ? std::string(TL(FN[W.pl[i].fac])) : nikS(i);}
// w pliku znaki spoza ASCII sa zapisane jako %XX, zeby nie zalezaly od strony kodowej Windows
static void nikUstaw(const std::string&t) {
    nikP = 0;
    S.nik = net::nikO(t);
    std::string z;
    char b[4];
    for (char c : S.nik) (u8)c<128 ? z += c : z += (sprintf(b, "%%%02X", (u8)c), b);
    WritePrivateProfileStringA("OPCJE", "nick", z.c_str(), (SYS+OPLIK()).c_str());
}
static void nikCzytaj() {
    char b[300];
    GetPrivateProfileStringA("OPCJE", "nick", "", b, sizeof b, (SYS+OPLIK()).c_str());
    std::string t;
    for (char*c = b; *c; c++) {
        int v = 0;
        if (*c == '%' && sscanf(c+1, "%2x", &v) == 1) t += (char)v, c += 2;
        else t += *c;
    }
    S.nik = net::nikO(t);
}

static void opcjeCzytaj() {
    nikCzytaj();
    if (GetFileAttributesA((SYS+OPLIK()).c_str()) == INVALID_FILE_ATTRIBUTES) {
        int l = GetUserDefaultUILanguage()&0x3FF;
        gJez = l == LANG_POLISH ? 0 : l == LANG_GERMAN ? 2 : l == LANG_RUSSIAN ? 3 : l == LANG_UKRAINIAN ? 4 : 1;
    }
    {
        char b[600];
        // do 4.6 domyslne bylo jedno nagranie; kto go nie zmienial, dostaje muzyke dynamiczna
        GetPrivateProfileStringA("OPCJE", "utwor", "AUTO", b, 600, (SYS+OPLIK()).c_str());
        gUtw = strcmp(b, "CS_INEXTREMO") ? b : "AUTO";
        GetPrivateProfileStringA("OPCJE", "utwor47", gUtw.c_str(), b, 600, (SYS+OPLIK()).c_str());
        gUtw = b;
        utwory();
    }
    std::string f = SYS+OPLIK();
    for (auto&o : OPC) *o.v = std::max(0, std::min(o.mx, (int)GetPrivateProfileIntA("OPCJE", o.n, *o.v, f.c_str())));
    musOn = musI != 0;
    mojK = std::max(0, std::min((int)(sizeof PAL/4)-1, (int)GetPrivateProfileIntA("OPCJE", "kolor", 0, f.c_str())));
    kolZmien(0, mojK);
}

static void opcjeZapisz() {
    static int st[10];
    static bool ma = 0;
    musI = musOn;
    bool zm = 0;
    for (int i = 0; i<10; i++) {
        if (ma && st[i] != *OPC[i].v) {
            zm = 1;
            WritePrivateProfileStringA("OPCJE", OPC[i].n, std::to_string(*OPC[i].v).c_str(), (SYS+OPLIK()).c_str());
        }
        st[i] = *OPC[i].v;
    }
    ma = 1;
    {
        static std::string o;
        static bool m2 = 0;
        if (m2 && o != gUtw) WritePrivateProfileStringA("OPCJE", "utwor47", gUtw.c_str(), (SYS+OPLIK()).c_str());
        o = gUtw;
        m2 = 1;
    }
    if (zm && TST)
        lg("opcje zapisane: muzyka %d dzwieki %d glosy %d przewijanie %d krawedzie %d tempo %d", gMus, gDzw, gGlos,
            gPrz, gKraw, tempoSel);
}

static float krok(int f, int type, int pre) {
    static const float KW[9] = {495, 551, 293, 505, 617, 345, 774, 330, 450};
    if (dziki(type)) return KW[type-WILK];
    if (type == ZOMBI) return 150;
    if (type == SZKIEL) return 345;
    if (type == BEAST) return 495;
    if (type == GOLEM) return 390;
    if (type == DEMON) return 502;
    if (type == TROLL) return 520;
    if (type == GOBL) return 330;
    if (type == ORKN) return 443;
    if (type == PELZ || type == PELW) return 501;
    if (type == BRZY) return 617;
    if (type == SNI) return 375;
    if (f == 3 || type == HERO0+3) return pre == 4 || pre == 8 ? 408 : pre == 7 ? 441 : pre == 1 ? 557 : 443;
    return 345;
}

static double mStr[NT], mDis[NT];
