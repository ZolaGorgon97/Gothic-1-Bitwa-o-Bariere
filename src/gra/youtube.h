// ==========================================================================
// Odtwarzacz YouTube i tło menu
// Muzyka z linku w osobnym oknie przeglądarki.
// ==========================================================================
// adres do otwarcia w przegladarce; gra niczego nie pobiera
static std::string linT, linK, linG;
static bool linP = 0, linB = 0, linF = 0;  /*linG: skad gra muzyka; linP: trwa laczenie; linB: zostala przegladarka*/
static bool linSwiezy = 0;
static std::string linPopraw(std::string t) {
    while (!t.empty() && (u8)t.back() <= 32) t.pop_back();
    while (!t.empty() && (u8)t[0] <= 32) t.erase(0, 1);
    if (t.empty() || t.size()>900) return "";
    for (char c : t)
        if ((u8)c <= 32 || (u8)c>126 || strchr("\"<>\\^`{|}", c)) return "";
    std::string m = t;
    for (auto&c : m) c = (char)tolower(c);
    size_t i = m.find("://");
    if (i == std::string::npos) {
        t = "https://"+t;
        m = "https://"+m;
        i = 5;
    }
    if (m.compare(0, i, "http") && m.compare(0, i, "https")) return "";
    std::string h = m.substr(i+3, m.find_first_of("/?#", i+3)-i-3);
    if (h.find('.') == std::string::npos || h.find('@') != std::string::npos || h[0] == '.') return "";
    return t;
}

static std::string schowek() {
    std::string r;
    if (!OpenClipboard(hwnd())) return r;
    if (HANDLE h = GetClipboardData(CF_UNICODETEXT))
        if (const WCHAR*w = (const WCHAR*)GlobalLock(h)) {
            for (size_t n = GlobalSize(h)/2, i = 0; i<n && w[i] && i<1000; i++) r += w[i]<128 ? char(w[i]) : '?';
            GlobalUnlock(h);
        }
    CloseClipboard();
    return r;
}

static void linStart() {
    linO = 1;
    linK = "";
    char b[1000];
    GetPrivateProfileStringA("OPCJE", "link", "https://www.youtube.com/watch?v=WjVSZSD2ius", b, 1000,
        (SYS+OPLIK()).c_str());
    linT = b;
    linP = 0;
    linSwiezy = 1;
}

static std::string linHost(const std::string&a) {
    size_t i = a.find("://");
    i = i == std::string::npos ? 0 : i+3;
    std::string h = a.substr(i, a.find_first_of("/?#:", i)-i);
    for (auto&c : h) c = (char)tolower(c);
    return h.compare(0, 4, "www.") ? h : h.substr(4);
}

static bool linYT() {
    std::string h = linHost(linT);
    return h == "youtu.be" || h == "youtube.com" || h.size()>12 && h.compare(h.size()-12, 12, ".youtube.com") == 0;
}

// miejsce odtwarzacza: gora, obok minimapy (w menu: prawy gorny rog); 240x200 to prawie najmniejszy rozmiar dozwolony przez YouTube (200x200)
static void linZapisz(const std::string&a) {
    WritePrivateProfileStringA("OPCJE", "link", a.c_str(), (SYS+OPLIK()).c_str());
}
static DWORD linP0 = 0;
static float odtX() {return VW-(mode ? PW() : 0)-8*KB;}
/* linF: gra film z YouTube */
static void odtMiejsce() {
    HWND h = hwnd();
    RECT c;
    GetClientRect(h, &c);
    if (!c.right || !c.bottom || VW<1) return;
    POINT p = {LONG(odtX()*c.right/VW)-240, LONG(8*KB*c.bottom/VH)};
    ClientToScreen(h, &p);
    yt::rx = p.x;
    yt::ry = p.y;
}

static void linGraj() {
    std::string a = linPopraw(linT);
    if (a.empty()) {
        linK = "To nie wygląda na adres strony.";
        return;
    }
    linZapisz(a);
    linT = a;
    linK = "";
    linG = linHost(a);
    linP = 1;
    std::string v;
    if (linYT() && yt::numer(a, v)) {
        str::cisza();
        linF = 1;
        linP0 = GetTickCount();
        std::wstring k(SYS.size()+1, 0);
        k.resize(MultiByteToWideChar(CP_ACP, 0, SYS.c_str(), -1, &k[0], (int)k.size())-1);
        odtMiejsce();
        if (!wOknie() || !yt::graj(hwnd(), v, k+L"GothicRTS_yt")) yt::stan = 3;
    } else {
        if (linF) yt::zamknij();
        linF = 0;
        str::graj(a);
    }
}

static void linStop() {
    str::cisza();
    if (linF) yt::zamknij();
    linF = 0;
    linG = "";
    linC = 0;
}

static bool linFilm() {
    std::string v;
    return linYT() && yt::numer(linT, v);
}

static void linRuch() {
    str::glos = yt::glos = musOn ? (int)ceilf(gMus*OGOL) : 0;
    if (linG.empty()) return;
    static int o = 0;
    int st = linF ? (int)yt::stan : (int)str::stan;
    if (linF) {
        odtMiejsce();
        if (st == 1 && GetTickCount()-linP0>30000) st = 3, yt::blad = 10;
        if (st == 4) st = 2;
    }
    if (st != o) lg("link: stan %d", st), o = st;
    if (st == 2) {
        linC = 1;
        if (linP) linP = 0, linO = 0;
    } else if (st == 3) {
        bool f = linF;
        int b = yt::blad;
        if (f) lg("odtwarzacz: blad %d", b);
        linStop();
        if (linP)
            linP = 0, linK = !f ? "Tego linku gra nie odtworzy." : b == 101 || b == 150
                ? "Autor nie pozwala grać tego filmu poza YouTube." : "Nie udało się włączyć odtwarzacza.", linB = 1;
        else say("Muzyka z linku się urwała", 0xFFFF8070);
    }
}

static void linOtworz() {
    std::string a = linPopraw(linT);
    if (a.empty()) {
        linK = "To nie wygląda na adres strony.";
        return;
    }
    HWND h = hwnd();
    RECT r;
    GetWindowRect(h, &r);
    MONITORINFO m = {sizeof m};
    GetMonitorInfoA(MonitorFromWindow(h, 2), &m);
    bool pelny = r.left <= m.rcMonitor.left && r.top <= m.rcMonitor.top && r.right >= m.rcMonitor.right
        && r.bottom >= m.rcMonitor.bottom;
    bool ok = (INT_PTR)ShellExecuteA(0, "open", a.c_str(), 0, 0, SW_SHOWNORMAL)>32;
    lg("link: otwarty %d pelny ekran %d", ok, pelny);
    if (!ok) {
        linK = "Nie udało się otworzyć przeglądarki.";
        return;
    }
    WritePrivateProfileStringA("OPCJE", "link", a.c_str(), (SYS+OPLIK()).c_str());
    linStop();
    linC = 1;
    linO = 0;
    if (pelny) ShowWindow(h, SW_MINIMIZE);
}

static void linOkno(float cx, float cy) {
    float w = 640*K, x = cx-w/2, y = cy-140*K;
    board(x-40*K, y-10*K, w+80*K, 300*K);
    naglowek(cx, y+16*K, w, "Otwórz link", 34*K);
    y += 70*K;
    bool film = linFilm(), prz = linB || linYT() && !film;
    const char*op = film && !prz ? "Film zagra w małym okienku w rogu gry." : prz
        ? "Ten adres otworzy się w przeglądarce, a muzyka gry ucichnie."
        : "Plik mp3 albo radio internetowe zagra w samej grze.";
    text(cx, y, op, mies(op, 19*K, w), 0xFFD8C8A0, 1);
    y += 34*K;
    if (linSwiezy) linSwiezy = 0;
    else if (linP) {
        if (hit(VK_ESCAPE)) {
            linStop();
            linO = linP = 0;
            return;
        }
    } else {
        if (hit(VK_ESCAPE)) {
            if (linP) linStop();
            linO = linP = 0;
            return;
        }
        if (hit(VK_RETURN) && !linP) {
            if (linB || linYT() && !linFilm()) linOtworz();
            else linGraj();
            return;
        }
        if (keyD[VK_CONTROL]) {
            if (hit('V')) linT = schowek(), linK = "", linB = 0;
        } else {
            if (hitR(VK_BACK) && !linT.empty()) linT.pop_back(), linK = "", linB = 0;
            BYTE st[256] = {};
            if (keyD[VK_SHIFT]) st[VK_SHIFT] = 0x80;
            for (int v = 0x20; v<0xE0; v++)
                if (hit(v)) {
                    WCHAR u[4];
                    if (ToUnicode(v, MapVirtualKeyA(v, 0), st, u, 4, 0) == 1 && u[0]>32 && u[0]<127
                        && linT.size()<900)
                        linT += char(u[0]), linK = "", linB = 0;
                }
        }
    }
    for (auto&c : linT)
        if ((u8)c<32 || (u8)c>126) c = ' ';
    rect(x, y, w, 42*K, 0xE0100C09);
    frame(x, y, w, 42*K, 0xFFC08838);
    {
        std::string t = linT;
        while (t.size()>1 && tw(t.c_str(), 20*K)>w-40*K) t.erase(0, 1);
        text(x+12*K, y+9*K, (t+((GetTickCount()/400&1) ? "_" : "")).c_str(), 20*K, 0xFFFFF0C0);
    }
    y += 50*K;
    std::string muz = skTekst("Muzykę gry włączysz z powrotem klawiszem %s.", {SK_MUZ});
    text(cx, y, linP ? "Łączę..." : linK.empty() ? muz.c_str() : linK.c_str(), 18*K,
        linK.empty() ? 0xFFA89880 : 0xFFFFB48A, 1);
    y += 42*K;
    float b = (w-24*K)/3;
    if (button(x, y, b, 48*K, "Wklej") && !linP) linT = schowek(), linK = "", linB = 0;
    if (button(x+b+12*K, y, b, 48*K, prz ? "Przeglądarka" : "Graj") && !linP) {
        if (prz) linOtworz();
        else linGraj();
    } else if (button(x+2*b+24*K, y, b, 48*K, "Anuluj")) {
        if (linP) linStop();
        linO = linP = 0;
    }
}

static void opcjeBlok(float x, float&y, float w) {
    etyk(x, y+8*K, "Twój nick", 22*K, 0xFFFFE8B0, 182*K);
    {
        bool byl = nikP;
        std::string t = byl ? nikT+(GetTickCount()/450&1 ? "_" : " ") : S.nik.empty() ? "Kliknij i wpisz nick" : S.nik;
        if (byl && lb && !plb && !over(x+190*K, y, 450*K, 42*K)) nikUstaw(nikT);
        if (button(x+190*K, y, 450*K, 42*K, t.c_str(), byl) && !byl) nikP = 1, nikT = S.nik;
    }
    y += 48*K;
    etyk(x, y+8*K, "Utwór", 22*K, 0xFFFFE8B0, 182*K);
    {
        const Utw*u = utwor();
        if (button(x+530*K, y, 110*K, 42*K, "Dodaj")) dodaj();
        if (button(x+190*K, y, 332*K, 42*K, skroc(u ? TL(u->naz.c_str()) : "-", 262*K, 22*K).c_str())) {
            utwory();
            wybL = 1;
            wybH = "";
            for (size_t i = 0; i<UT.size(); i++)
                if (&UT[i] == utwor()) wybS = int(i)/9;
        }
    }
    y += 48*K;
    etyk(x, y+8*K, "Z internetu", 22*K, 0xFFFFE8B0, 182*K);
    {
        bool g = !linG.empty() && !linP;
        std::string t = g ? std::string(TL("Zatrzymaj: "))+linG : std::string("Otwórz link");
        if (button(x+190*K, y, 450*K, 42*K, t.c_str(), g)) {
            if (g) linStop();
            else linStart();
        }
    }
    y += 54*K;
    suwak(0, x, y, w, "Głośność muzyki", gMus);
    if (suwA == 0) {
        musOn = 1;
        if (linG.empty()) linC = 0;
    }
    y += 44*K;
    if (suwak(1, x, y, w, "Dźwięki", gDzw)) snd("BOWSHOOT", {0, 0}, .6f, 1);
    y += 44*K;
    if (suwak(2, x, y, w, "Głosy postaci", gGlos) && gGlos) powiedz(W.pl[me].fac, INF, 0);
    {
        const char*o = TL("Język głosów zmienisz w Steam: Gothic, Właściwości, Język");
        text(x+190*K, y+28*K, o, mies(o, 15*K, 450*K), 0xFFA89880);
    }
    y += 44*K;
    suwak(3, x, y, w, "Szybkość kamery", gPrz);
    y += 42*K;
    suwak(4, x, y, w, "Wielkość panelu", gUi);
    y += 44*K;
    etyk(x, y+8*K, "Krawędzie ekranu", 22*K, 0xFFFFE8B0, 182*K);
    if (button(x+190*K, y, 450*K, 42*K, gKraw ? "Przesuwają kamerę" : "Nie przesuwają kamery", gKraw)) gKraw = !gKraw;
    y += 52*K;
    etyk(x, y+8*K, "Tempo gry", 22*K, 0xFFFFE8B0, 182*K);
    static const char*TT[3] = {"Wolne", "Normalne", "Szybkie"};
    for (int i = 0; i<3; i++)
        if (button(x+190*K+i*152*K, y, 146*K, 42*K, TT[i], tempoSel == i)) tempoSel = i;
    y += 52*K;
    etyk(x, y+8*K, "Język", 22*K, 0xFFFFE8B0, 182*K);
    {
        static const char*JN[5] = {"Polski", "English", "Deutsch", "Русский", "Українська"};
        if (button(x+190*K, y, 56*K, 42*K, "<")) gJez = (gJez+4)%5;
        if (button(x+584*K, y, 56*K, 42*K, ">")) gJez = (gJez+1)%5;
        text(x+415*K, y+8*K, JN[gJez], 22*K, 0xFFFFF0C8, 1);
    }
    y += 52*K;
    if (TR.empty()) tryby();
    etyk(x, y+8*K, "Rozdzielczość", 22*K, 0xFFFFE8B0, 182*K);
    {
        int n = (int)TR.size();
        if (resW<0 || resW >= n) {
            resW = 0;
            for (int i = 0; i<n; i++)
                if (TR[i].first == VW && TR[i].second == VH) resW = i;
        }
        if (n) {
            if (button(x+190*K, y, 56*K, 42*K, "<")) resW = (resW+n-1)%n;
            if (button(x+434*K, y, 56*K, 42*K, ">")) resW = (resW+1)%n;
            bool in = TR[resW].first != VW || TR[resW].second != VH;
            textf(x+340*K, y+8*K, 22*K, in ? 0xFFFFFFFF : 0xFFD8C8A0, 1, "%d x %d", TR[resW].first, TR[resW].second);
            if (in) {
                if (button(x+498*K, y, 142*K, 42*K, "Zastosuj")) {
                    resX = VW;
                    resY = VH;
                    resZ = resW;
                    resT = 15;
                }
            } else text(x+569*K, y+10*K, "obecna", 18*K, 0xFFA89880, 1);
        }
    }
    y += 48*K;
    etyk(x, y+8*K, "Obraz", 22*K, 0xFFFFE8B0, 182*K);
    if (button(x+190*K, y, 146*K, 42*K, "Pełny ekran", !gOkn)) gOkn = 0;
    if (button(x+342*K, y, 146*K, 42*K, "W oknie", gOkn == 1)) gOkn = 1;
    if (button(x+494*K, y, 146*K, 42*K, "Bez ramki", gOkn == 2)) gOkn = 2;
    y += 56*K;
}

// okno opcji, wspolne dla menu glownego i pauzy; zwraca 1, gdy gracz wraca
static bool opcjeOkno(float cx, float cy) {
    float w = 640*K, x = cx-w/2, y = cy-384*K;
    board(x-50*K, y-20*K, w+100*K, 792*K);
    maska(cx, y-78*K, 150*K);
    naglowek(cx, y+18*K, w, "Opcje", 38*K);
    y += 78*K;
    opcjeBlok(x, y, w);
    if (pozycja(cx+170*K, cy+322*K, "Skróty klawiszowe", 30*K, 60)) skrO = 1;
    if (!pozycja(cx-210*K, cy+322*K, "Wróć", 30*K, 4)) return 0;
    if (nikP) nikUstaw(nikT);
    suwA = -1;
    return 1;
}

static void tloMenu(unsigned cien) {
    // obraz 16:9 z tlo_menu.py zawsze wypelnia ekran, a na wezszym obcinaja sie boki
    float w = std::max((float)VW, VH*16/9.f), h = w*9/16, x = (VW-w)/2, y = -(h-VH)*.35f;
    rect(0, 0, (float)VW, (float)VH, 0xFF000000);
    tile(tStart, x, y, w, h, 0, 0, 1, 1, 0xFFFFFFFF);
    if (cien) rect(0, 0, (float)VW, (float)VH, cien);
}
