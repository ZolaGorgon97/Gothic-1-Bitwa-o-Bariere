// ==========================================================================
// Muzyka
// Nagranie z gry, muzyka Gothica i własne utwory.
// ==========================================================================

// sciezka dzwiekowa: nagranie koncertu z sound.VDF gry, w petli, glosnosc 50%
static void setup() {
    void*p = G(void*, 0x8DBBB0);
    if (p) {
        T_<>(0x5D3730, p, (void*)0);
        T_<>(0x5EFC20, p, 0);
        colOff(p);
        setPos(p, -30000, -3000, -30000, 0);
        T_<>(0x5D7250, p, 1);
    }
    T_<>(0x638BE0, ogame(), 0);
    T_<>(0x6CF7F0, F(ogame(), 0x134, void*), 0);
    void*in = G(void*, 0x86CCA0);
    if (in) T_<>(0x4C8710, in, 2, 0);
    oldWP = (WNDPROC)SetWindowLongA(hwnd(), GWL_WNDPROC, (LONG)wp);
    W.map = 0;
    W.S = MS[0];
    if (cfgAuto) {
        mapSel = cfgMap;
        facSel = cfgFac;
        startGame();
    }
    ((void(__cdecl*)(int))0x6B8980)(1);
    {
        HMODULE h = 0;
        GetModuleHandleExA(6, (LPCSTR)&wheelThread, &h);
        CloseHandle(CreateThread(0, 0, wheelThread, h, 0, 0));
    }
    if (TST) sprawdzGlosy();
    inited = 1;
}

// DirectMusic gry; 0 gdy muzyka jest wylaczona w systemie
static bool mci(const std::wstring&c) {
    DWORD e = mciSendStringW(c.c_str(), 0, 0, 0);
    if (e) {
        static int n = 0;
        if (n++<8) {
            char t[200] = "";
            mciGetErrorStringA(e, t, 200);
            lg("mci blad %lu %s", e, t);
        }
    }
    return !e;
}

// skala DirectMusic jest w decybelach (3334 = 33 dB) i gra duzo ciszej niz nagrania; tu wyrownanie
static void*dmus() {
    void*m = G(void*, 0x86D47C);
    return m && (*(unsigned**)m)[2] == 0x4DBA20 ? m : 0;
}

static float dmGl(float g) {
    return g <= .001f ? 0.f : std::max(0.f, 1+(12.6f*log10f(g/OGOL)+20*log10f(OGOL))*100/3334);
}  // dzwieki, ktore silnik gra sam (kilofy, kroki, odglosy animacji), tez sluchaja suwaka
static int TC hkSnd3D(void*t, void*fx, void*vob, int slot, float*p) {
    if (!gDzw || !fx) return 0;
    if (TST) {
        static std::vector<std::string>z;
        const char*c = F(fx, 0x18, const char*);
        std::string k = c ? c : "?";
        if (z.size()<40 && std::find(z.begin(), z.end(), k) == z.end()) {
            z.push_back(k);
            lg("dzwiek silnika: %s", k.c_str());
        }
    }
    float q[8];
    if (p) memcpy(q, p, 32);
    else T_<>(0x5E6020, (void*)q);
    q[1] *= gDzw*.01f*ODZW;
    return T_<int>(0x4E37D0, t, fx, vob, slot, (float*)q);
}

static void patch(unsigned a, const void*d, int n);
static void hakDzwiek() {
    static bool ok = 0;
    if (ok || !sndOk()) return;
    ok = 1;
    unsigned*v = *(unsigned**)G(void*, 0x8CEE4C);
    if (v[12] == 0x4E37D0) {
        unsigned a = (unsigned)hkSnd3D;
        patch((unsigned)&v[12], &a, 4);
    } else lg("inny system dzwieku");
}

static void music(float dt) {
    hakDzwiek();
    static float t = 0;
    static void*f = 0;
    static int h = 0;
    static std::string cur = "-", co;
    static int typ = -1, gl0 = -1;
    static bool cisza = 0;
    dodKoniec();
    linRuch();
    const Utw*u = utwor();
    bool gra = musOn && !linC && gMus>0 && u;
    std::string chce = gra ? u->id : "";
    t -= dt;
    if (t>0 && chce == cur && gMus == gl0) return;
    t = 1;
    if (!sndOk()) return;
    void*s = G(void*, 0x8CEE4C), *d = dmus();
    float gv = gMus*.01f*OGOL;
    if (!cisza) {
        cisza = 1;
        if (d) T_<>(0x4DCBF0, d);
        else lg("brak DirectMusic");
    }
    if (chce != cur) {
        if (typ == 0 && h) {
            T_<>(0x4E4610, s, &h);
            h = 0;
        }
        if (typ == 1 && d) T_<>(0x4DCBF0, d);
        if (typ == 2) {
            mci(L"close rtsmuz");
        }
        typ = -1;
        cur = chce;
        if (gra) {
            typ = u->typ;
            DWORD t0 = GetTickCount();
            if (typ == 1) {
                if (d) {
                    T_<>(0x4DCC80, d, dmGl(gv));
                    ZS z(u->id.c_str());
                    int ok = 0;
                    T_<>(0x4DB850, d, &z, 0, &ok);
                }
            }
            if (typ == 2) {
                if (!mci(L"open \""+u->plik+L"\" type mpegvideo alias rtsmuz")) typ = -1;
                else {
                    mci(L"setaudio rtsmuz volume to "+std::to_wstring(int(gMus*10*OGOL)));
                    mci(L"play rtsmuz repeat");
                }
            }
            lg("muzyka: %s (%lu ms)", u->naz.c_str(), GetTickCount()-t0);
        } else lg("muzyka wylaczona");
    } else if (gra && gl0 != gMus) {
        if (typ == 0 && h) T_<>(0x4E5A20, s, &h, -1, gv, 0.f);
        if (typ == 1 && d) T_<>(0x4DCC80, d, dmGl(gv));
        if (typ == 2) mci(L"setaudio rtsmuz volume to "+std::to_wstring(int(gMus*10*OGOL)));
    }
    gl0 = gMus;
    if (typ == 0) {
        if (!f) {
            ZS z("CS_INEXTREMO.WAV");
            f = T_<void*>(0x4E0370, s, &z);
            if (!f) {
                typ = -1;
                lg("brak nagrania");
            }
        }
        if (f && !(h && T_<int>(0x4E5E90, s, &h))) h = T_<int>(0x4E3220, s, f, 0, -1, gv, 0.f);
    }
}
