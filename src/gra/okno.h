// ==========================================================================
// Rozdzielczość i okno gry
// Zmiana trybu, okno bez ramki i zwykłe okno.
// ==========================================================================
// rozdzielczosc: tryby z silnika, zmiana ta sama funkcja co w menu Gothica (zCView::SetMode); bez potwierdzenia w 15
// s wraca poprzednia
static std::vector<std::pair<int, int>>TR;
static int resW = -1, resZ = -1, resX = 0, resY = 0;
static float resT = 0;
static void tryby() {
    TR.clear();
    void*r = rnd();
    void**vt = *(void***)r;
    int n = ((int(TC*)(void*))vt[0x100/4])(r);
    for (int i = 0; i<n; i++) {
        int q[4] = {};
        ((int(TC*)(void*, void*, int))vt[0x104/4])(r, q, i);
        if (q[2] == 32 && q[0] >= 1024 && q[1] >= 720 && q[0] >= q[1]*1.2f) TR.push_back({q[0], q[1]});
    }
    std::sort(TR.begin(), TR.end());
    TR.erase(std::unique(TR.begin(), TR.end()), TR.end());
    lg("tryby obrazu: %zu z %d", TR.size(), n);
}

// gra startuje w oknie (zStartupWindowed=1) i dostaje okno bez ramki na caly monitor: prawdziwy pelny ekran zaslanialby film z YouTube
static void ustawTryb(int w, int h) {
    lg("rozdzielczosc %dx%d", w, h);
    C_<void>(0x702180, w, h, 32, (void*)0);
    VW = F(rnd(), 0xC, int);
    VH = F(rnd(), 0x10, int);
    K = VH/900.f;
    resW = -1;
    lg("jest %dx%d", VW, VH);
}

static void zapiszTryb() {
    std::string f = SYS+OPLIK();
    WritePrivateProfileStringA("OPCJE", "ekran_x", std::to_string(VW).c_str(), f.c_str());
    WritePrivateProfileStringA("OPCJE", "ekran_y", std::to_string(VH).c_str(), f.c_str());
}

// opcja "W oknie": zwykle okno z ramka; obraz wiekszy od pulpitu jest pomniejszany z zachowaniem proporcji
static bool oknoT = 0;  /* -zwindow: okno do testow, z ramka */
static bool wOknie() {
    void*r = rnd();
    return ((int(TC*)(void*))(*(void***)r)[0x114/4])(r) == 1;
}

static void zRamka(HWND h, const MONITORINFO&m) {
    const DWORD S = WS_OVERLAPPEDWINDOW|WS_VISIBLE;
    RECT a = {0, 0, 0, 0};
    AdjustWindowRectEx(&a, S, 0, WS_EX_APPWINDOW);
    int rw = a.right-a.left, rh = a.bottom-a.top, W0 = m.rcWork.right-m.rcWork.left,
        H0 = m.rcWork.bottom-m.rcWork.top;
    float q = std::min((W0-rw)/(float)VW, (H0-rh)/(float)VH);
    q = q >= 1 ? 1 : q*.94f;
    int w = int(VW*q)+rw, k = int(VH*q)+rh;
    SetWindowLongA(h, GWL_STYLE, S);
    SetWindowLongA(h, GWL_EXSTYLE, WS_EX_APPWINDOW);
    SetWindowPos(h, HWND_NOTOPMOST, m.rcWork.left+(W0-w)/2, m.rcWork.top+(H0-k)/2, w, k,
        SWP_FRAMECHANGED|SWP_SHOWWINDOW);
    RECT r;
    GetClientRect(h, &r);
    lg("okno z ramka %ldx%ld, obraz %dx%d", r.right, r.bottom, VW, VH);
}

// opcja "Bez ramki": samo okno w wybranej rozdzielczosci na srodku monitora, bez paska tytulu i obramowania
static void samoOkno(HWND h, const MONITORINFO&m) {
    int W0 = m.rcMonitor.right-m.rcMonitor.left, H0 = m.rcMonitor.bottom-m.rcMonitor.top;
    float q = std::min(1.f, std::min(W0/(float)VW, H0/(float)VH));
    int w = int(VW*q+.5f), k = int(VH*q+.5f);
    SetWindowLongA(h, GWL_STYLE, WS_POPUP|WS_VISIBLE);
    SetWindowLongA(h, GWL_EXSTYLE, WS_EX_APPWINDOW);
    SetWindowPos(h, HWND_NOTOPMOST, m.rcMonitor.left+(W0-w)/2, m.rcMonitor.top+(H0-k)/2, w, k, SWP_FRAMECHANGED|SWP_SHOWWINDOW);
    RECT r;
    GetClientRect(h, &r);
    lg("samo okno %ldx%ld, obraz %dx%d", r.right, r.bottom, VW, VH);
}

static void bezRamki() {
    static int n = 0, sO = -1, sW = 0, sH = 0;
    HWND h = hwnd();
    if (oknoT || (n++%20 && sO == gOkn) || !h || IsIconic(h) || !wOknie()) return;
    MONITORINFO m = {sizeof m};
    GetMonitorInfoA(MonitorFromWindow(h, 2), &m);
    RECT r;
    GetWindowRect(h, &r);
    LONG st = GetWindowLongA(h, GWL_STYLE);
    if (gOkn) {
        if (sO != gOkn || sW != VW || sH != VH || !(st&WS_THICKFRAME) != (gOkn == 2)) gOkn == 2 ? samoOkno(h, m) : zRamka(h, m);
        sO = gOkn;
        sW = VW;
        sH = VH;
        return;
    }
    sO = 0;
    if (!(st&(WS_CAPTION|WS_THICKFRAME)) && EqualRect(&r, &m.rcMonitor)) return;
    SetWindowLongA(h, GWL_STYLE, WS_POPUP|WS_VISIBLE);
    SetWindowLongA(h, GWL_EXSTYLE, WS_EX_APPWINDOW);
    SetWindowPos(h, HWND_NOTOPMOST, m.rcMonitor.left, m.rcMonitor.top, m.rcMonitor.right-m.rcMonitor.left,
        m.rcMonitor.bottom-m.rcMonitor.top, SWP_FRAMECHANGED|SWP_SHOWWINDOW);
    GetClientRect(h, &r);
    lg("okno bez ramki %ldx%ld, obraz %dx%d", r.right, r.bottom, F(rnd(), 0xC, int), F(rnd(), 0x10, int));
}

static void trybKrok(float dt) {
    bezRamki();
    static bool st = 0;
    if (!st) {
        st = 1;
        std::string f = SYS+OPLIK();
        int w = GetPrivateProfileIntA("OPCJE", "ekran_x", 0, f.c_str()), h = GetPrivateProfileIntA("OPCJE", "ekran_y",
            0, f.c_str());
        if (w && h && (w != F(rnd(), 0xC, int) || h != F(rnd(), 0x10, int))) {
            tryby();
            if (std::find(TR.begin(), TR.end(), std::make_pair(w, h)) != TR.end()) ustawTryb(w, h);
        }
    }
    if (resZ >= 0) {
        auto t = TR[resZ];
        resZ = -1;
        ustawTryb(t.first, t.second);
        if (VW == resX && VH == resY) resT = 0;
        return;
    }
    if (resT>0 && (resT -= std::min(dt, .1f)) <= 0) {
        resT = 0;
        ustawTryb(resX, resY);
    }
}

static void resPyt() {
    float cx = VW*.5f, cy = VH*.5f;
    board(cx-300*K, cy-130*K, 600*K, 260*K);
    textf(cx, cy-100*K, 30*K, 0xFFFFE0A0, 1, "Zostawić %d x %d?", VW, VH);
    textf(cx, cy-46*K, 20*K, 0xFFD8C8A0, 1, "Za %d s wróci poprzednia rozdzielczość", (int)ceilf(resT));
    if (button(cx-260*K, cy+20*K, 250*K, 56*K, "Zostaw")) {
        resT = 0;
        zapiszTryb();
        lg("tryb zostaje");
    } else if (button(cx+10*K, cy+20*K, 250*K, 56*K, "Przywróć")) {
        resT = .0001f;
        lg("tryb cofniety przyciskiem");
    }
}
