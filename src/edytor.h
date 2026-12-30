// Edytor map: ekran w menu glownym. Mapy leza w folderze gry "Edytor map RTS" (mapy/mapa1-6.json); bez niego edytora
// nie ma w menu.
static std::string EDK;  // ustawia DllMain
static const int WLM = 6;  // tyle wlasnych map miesci sie w grze
static bool jestEd() {
    static const bool j = GetFileAttributesA((EDK+"wlasne.py").c_str()) != INVALID_FILE_ATTRIBUTES;
    return j;
}
struct EdP{float x, z, r;};
// o: bazy, ruda, posterunki, lasy
struct EdM {
    std::string naz = "Moja mapa";
    int styl = 0, S = 20000;
    std::vector<u8>t;
    std::vector<EdP>o[4];
    std::vector<std::vector<EdP>>dr;
    bool aut = 1;
    int bok() const {return S/200;}
};

static EdM eM;
static std::vector<EdM>eU, eR;
static int eSl = 0, eN = 0, eP = 5, eUs = 0;
static bool eSy = 0, eBr = 0, ePis = 0, eMal = 0, eSpr = 1, eGot = 0;
static std::vector<EdP>eTor;
static std::vector<std::string>eUw;
static std::string eNaz[WLM], eKom;
static DWORD eKl = 0;
static float eD(EdP a, EdP b) {return len(a.x-b.x, a.z-b.z);}
static EdM eNowa(int S = 20000) {
    EdM m;
    m.S = S;
    m.t.assign(m.bok()*m.bok(), 0);
    m.o[0] = {{S*.18f, S*.18f, 0}, {S*.82f, S*.82f, 0}};
    m.o[1] = {{S*.5f, S*.5f, 0}};
    return m;
}

static std::string ePlik(int i) {
    return EDK+"mapy\\mapa"+std::to_string(i+1)+".json";
}

static std::string eCzyt(const std::string&p) {
    std::string s;
    if (FILE*f = fopen(p.c_str(), "rb")) {
        char b[4096];
        size_t n;
        while ((n = fread(b, 1, 4096, f))>0) s.append(b, n);
        fclose(f);
    }
    return s;
}

// lista punktow; glebokosc 3 oznacza liste lamanych
static std::string ePole(const std::string&s, const char*k) {
    size_t i = s.find(std::string("\"")+k+"\":\"");
    if (i == std::string::npos) return "";
    i += strlen(k)+4;
    size_t j = s.find('"', i);
    return j == std::string::npos ? "" : s.substr(i, j-i);
}

static std::vector<std::vector<EdP>>eLista(const std::string&s, const char*k) {
    std::vector<std::vector<EdP>>w(1);
    size_t i = s.find(std::string("\"")+k+"\":[");
    if (i == std::string::npos) return w;
    i += strlen(k)+3;
    int g = 0;
    std::vector<float>q;
    for (; i<s.size();) {
        char c = s[i];
        if (c == '[') {
            g++;
            q.clear();
            i++;
        } else if (c == ']') {
            if (q.size()>1) w.back().push_back({q[0], q[1], q.size()>2 ? q[2] : 0});
            else if (g == 2 && !w.back().empty()) w.emplace_back();
            q.clear();
            i++;
            if (!--g) break;
        } else if (c == ',' || c == ' ') i++;
        else {
            char*e;
            float f = strtof(s.c_str()+i, &e);
            if (e == s.c_str()+i) break;
            q.push_back(f);
            i = e-s.c_str();
        }
    }
    return w;
}

static bool eZTekstu(const std::string&s, EdM&m) {
    if (s.empty()) return 0;
    EdM n;
    n.naz = ePole(s, "nazwa");
    std::string t = ePole(s, "teren");
    auto L = [&](const char*k) {
        size_t j = s.find(std::string("\"")+k+"\":");
        return j == std::string::npos ? 0 : atoi(s.c_str()+j+strlen(k)+3);
    };
    n.S = L("S");
    n.styl = L("styl")&3;
    n.aut = L("auto");
    if (n.S<20000 || n.S>44000 || n.S%2000 || (int)t.size() != n.bok()*n.bok()) return 0;
    for (char c : t) n.t.push_back(u8((c-'0')&3));
    static const char*N[4] = {"bazy", "ruda", "flagi", "drzewa"};
    for (int k = 0; k<4; k++) n.o[k] = eLista(s, N[k])[0];
    for (auto&l : eLista(s, "drogi"))
        if (l.size()>1) n.dr.push_back(l);
    m = n;
    return 1;
}

static bool eWczyt(int i, EdM&m) {return eZTekstu(eCzyt(ePlik(i)), m);}
static void eSprawdz();
static bool eZapisz() {
    if (!eBr) return 1;
    eSprawdz();
    CreateDirectoryA((EDK+"mapy").c_str(), 0);
    FILE*f = fopen(ePlik(eSl).c_str(), "wb");
    if (!f) {
        eKom = "Nie udało się zapisać mapy.";
        return 0;
    }
    fprintf(f, "{\"nazwa\":\"%s\",\"styl\":%d,\"S\":%d,\"auto\":%d,\"gotowa\":%d,\"teren\":\"", eM.naz.empty()
        ? "Moja mapa" : eM.naz.c_str(), eM.styl, eM.S, (int)eM.aut, (int)eGot);
    for (u8 c : eM.t) fputc('0'+c, f);
    fputc('"', f);
    static const char*N[4] = {"bazy", "ruda", "flagi", "drzewa"};
    for (int k = 0; k<4; k++) {
        fprintf(f, ",\"%s\":[", N[k]);
        for (size_t i = 0; i<eM.o[k].size(); i++) {
            auto&p = eM.o[k][i];
            fprintf(f, k == 3 ? "%s[%.0f,%.0f,%.0f]" : "%s[%.0f,%.0f]", i ? "," : "", p.x, p.z, p.r);
        }
        fputc(']', f);
    }
    fprintf(f, ",\"drogi\":[");
    for (size_t i = 0; i<eM.dr.size(); i++) {
        fprintf(f, i ? ",[" : "[");
        for (size_t j = 0; j<eM.dr[i].size(); j++)
            fprintf(f, "%s[%.0f,%.0f]", j ? "," : "", eM.dr[i][j].x, eM.dr[i][j].z);
        fputc(']', f);
    }
    fprintf(f, "]}");
    bool ok = !ferror(f);
    ok &= !fclose(f);
    eBr = !ok;
    if (ok) eNaz[eSl] = eM.naz;
    lg("edytor: zapis %d ok %d gotowa %d", eSl+1, ok, eGot);
    return ok;
}

static void eOtworz(int i) {
    eSl = i;
    if (!eWczyt(i, eM)) eM = eNowa();
    eU.clear();
    eR.clear();
    eTor.clear();
    eBr = ePis = eMal = 0;
    eSpr = 1;
    eUs = 0;
    eKom = "";
}

static void eStart() {
    for (int i = 0; i<WLM; i++) {
        EdM m;
        eNaz[i] = eWczyt(i, m) ? m.naz : "";
    }
    eOtworz(eSl);
}

static void eZapam() {
    eU.push_back(eM);
    if (eU.size()>40) eU.erase(eU.begin());
    eR.clear();
    eBr = eSpr = 1;
    eKom = "";
    eUs = 0;
}

static void eCofnij(std::vector<EdM>&a, std::vector<EdM>&b) {
    if (!eTor.empty()) {
        eTor.pop_back();
        return;
    }
    if (a.empty()) return;
    b.push_back(eM);
    eM = a.back();
    a.pop_back();
    eBr = eSpr = 1;
}

static EdP eOdb(EdP p) {return {eM.S-p.x, eM.S-p.z, p.r};}
static float eOdc(EdP p, EdP a, EdP b) {
    float x = b.x-a.x, z = b.z-a.z,
        t = std::max(0.f, std::min(1.f, ((p.x-a.x)*x+(p.z-a.z)*z)/std::max(1.f, x*x+z*z)));
    return len(p.x-a.x-t*x, p.z-a.z-t*z);
}

static EdP eAuto(EdP b) {
    float x = eM.S*.5f-b.x, z = eM.S*.5f-b.z, l = std::max(1.f, len(x, z));
    x /= l;
    z /= l;
    return {b.x+x*1700-z*1500, b.z+z*1700+x*1500, 0};
}

static void ePedzel(EdP p) {
    int g = eM.bok();
    float r = (float)eP;
    for (int k = 0; k<(eSy ? 2 : 1); k++) {
        EdP q = k ? eOdb(p) : p;
        float a = q.x/200, b = q.z/200;
        for (int z = std::max(0, int(b-r)); z <= std::min(g-1, int(b+r)); z++)
            for (int x = std::max(0, int(a-r)); x <= std::min(g-1, int(a+r)); x++)
                if (len(x+.5f-a, z+.5f-b) <= r) eM.t[z*g+x] = u8(eN);
    }
    eSpr = 1;
}

static void eKoniec() {
    std::vector<EdP>L;
    for (auto&p : eTor)
        if (L.empty() || eD(L.back(), p)>150) L.push_back(p);
    eTor.clear();
    if (L.size()<2) return;
    eZapam();
    eM.dr.push_back(L);
    if (eSy) {
        for (auto&p : L) p = eOdb(p);
        eM.dr.push_back(L);
    }
}

static void eUsun(EdP p) {
    float n = 700;
    int a = -1, b = 0;
    for (int k = 0; k<4; k++)
        for (size_t i = 0; i<eM.o[k].size(); i++) {
            float d = eD(p, eM.o[k][i]);
            if (d<n) n = d, a = k, b = (int)i;
        }
    if (a<0)
        for (size_t i = 0; i<eM.dr.size(); i++)
            for (size_t j = 1; j<eM.dr[i].size(); j++)
                if (eOdc(p, eM.dr[i][j-1], eM.dr[i][j])<350) a = 4, b = (int)i;
    if (a<0) return;
    eZapam();
    if (a == 4) eM.dr.erase(eM.dr.begin()+b);
    else eM.o[a].erase(eM.o[a].begin()+b);
}

static void eRozmiar(int S) {
    eZapam();
    int g = eM.bok(), h = S/200;
    std::vector<u8>t(h*h);
    for (int z = 0; z<h; z++)
        for (int x = 0; x<h; x++) t[z*h+x] = eM.t[z*g/h*g+x*g/h];
    float s = S/(float)eM.S;
    for (auto&L : eM.o)
        for (auto&p : L) p.x *= s, p.z *= s;
    for (auto&L : eM.dr)
        for (auto&p : L) p.x *= s, p.z *= s;
    eM.S = S;
    eM.t = t;
}

static void eSprawdz() {
    eSpr = 0;
    eUw.clear();
    char b[300];
    int g = eM.bok();
    float S = (float)eM.S;
    auto&B = eM.o[0];
    if (B.size()<2) eUw.push_back("Dodaj co najmniej 2 bazy.");
    for (size_t i = 0; i<B.size(); i++) {
        if (std::min(std::min(B[i].x, B[i].z), std::min(S-B[i].x, S-B[i].z))<2400) {
            sprintf(b, TL("Baza %d jest za blisko krawędzi."), (int)i+1);
            eUw.push_back(b);
        }
        for (size_t j = i+1; j<B.size(); j++)
            if (eD(B[i], B[j])<7000) {
                sprintf(b, TL("Bazy %d i %d są za blisko siebie."), (int)i+1, (int)j+1);
                eUw.push_back(b);
            }
    }
    size_t bl = eUw.size();
    if (!B.empty()) {
        std::vector<u8>ok(g*g), w(g*g);
        for (int z = 0; z<g; z++)
            for (int x = 0; x<g; x++) {
                bool k = eM.t[z*g+x]<2;
                for (auto&q : B) k |= eD(q, {x*200+100.f, z*200+100.f, 0})<2900;
                ok[z*g+x] = k;
            }
        auto in = [&](float v) {return std::max(0, std::min(g-1, int(v/200)));};
        for (auto&L : eM.dr)
            for (size_t j = 1; j<L.size(); j++) {
                int n = int(eD(L[j-1], L[j])/60)+1;
                for (int i = 0; i <= n; i++) {
                    float x = L[j-1].x+(L[j].x-L[j-1].x)*i/n, z = L[j-1].z+(L[j].z-L[j-1].z)*i/n;
                    for (int d = -1; d<2; d++) ok[in(z)*g+in(x+d*150)] = ok[in(z+d*150)*g+in(x)] = 1;
                }
            }
        std::vector<int>q{in(B[0].z)*g+in(B[0].x)};
        w[q[0]] = 1;
        for (size_t i = 0; i<q.size(); i++) {
            int x = q[i]%g, z = q[i]/g;
            static const int X[4] = {1, -1, 0, 0}, Z4[4] = {0, 0, 1, -1};
            for (int k = 0; k<4; k++) {
                int a = x+X[k], c = z+Z4[k];
                if (a>0 && c>0 && a<g-1 && c<g-1 && ok[c*g+a] && !w[c*g+a]) w[c*g+a] = 1, q.push_back(c*g+a);
            }
        }
        auto od = [&](EdP p) {return !w[in(p.z)*g+in(p.x)];};
        for (size_t i = 1; i<B.size(); i++)
            if (od(B[i])) {
                sprintf(b, TL("Do bazy %d nie da się dojść. Zrób przejście albo drogę."), (int)i+1);
                eUw.push_back(b);
            }
        for (auto&o : eM.o[1])
            if (od(o)) {
                eUw.push_back("Do którejś bryły rudy nie da się dojść.");
                break;
            }
        bl = eUw.size();
        for (auto&f : eM.o[2]) {
            bool zle = od(f);
            int x = in(f.x), z = in(f.z);
            for (int c = z-3; c<z+3; c++)
                for (int a = x-3; a<x+3; a++)
                    zle |= a<3 || c<3 || a>g-4 || c>g-4
                        || eM.t[std::max(0, std::min(g-1, c))*g+std::max(0, std::min(g-1, a))];
            if (zle) {
                eUw.push_back("Któryś posterunek nie stoi na lądzie. Gra go pominie.");
                break;
            }
        }
    }
    eGot = !bl;
}

static void eKolo(float x, float y, float r, unsigned c) {
    int n = std::max(4, std::min(26, int(r/2)));
    float h = 2*r/n;
    for (int i = 0; i<n; i++) {
        float d = (i+.5f)*h-r, w = sqrtf(std::max(0.f, r*r-d*d));
        rect(x-w, y-r+i*h, 2*w, h, c);
    }
}

static void eObr(float x, float y, float r, unsigned c) {
    int n = std::max(16, std::min(48, int(r/3)));
    for (int i = 0; i<n; i++) {
        float a = i*6.28319f/n, b = (i+1)*6.28319f/n;
        line(x+cosf(a)*r, y+sinf(a)*r, x+cosf(b)*r, y+sinf(b)*r, c);
    }
}

static float eAkapit(float x, float y, float w, float z, const std::string&s0, unsigned c) {
    std::string s = TL(s0.c_str());
    std::string l, k;
    auto pisz = [&]{if (!l.empty()) {text(x, y, l.c_str(), z, c); y += z*1.2f;}};
    for (size_t i = 0; i <= s.size(); i++)
        if (i == s.size() || s[i] == ' ') {
            std::string n = l.empty() ? k : l+" "+k;
            if (tw(n.c_str(), z)>w && !l.empty()) {
                pisz();
                l = k;
            } else l = n;
            k = "";
        } else k += s[i];
    pisz();
    return y;
}

// uruchamia edytor.py: czeka na zamkniecie gry, buduje mapy, instaluje i wlacza gre z powrotem
static void eKlaw() {
    if (hit(VK_RETURN) || hit(VK_ESCAPE)) {
        ePis = 0;
        return;
    }
    if (hitR(VK_BACK) && !eM.naz.empty()) {
        do {
            u8 c = eM.naz.back();
            eM.naz.pop_back();
            if ((c&0xC0) != 0x80) break;
        }
        while (!eM.naz.empty());
        eBr = 1;
    }
    BYTE st[256] = {};
    if (keyD[VK_SHIFT]) st[VK_SHIFT] = 0x80;
    if (keyD[VK_CONTROL]) st[VK_CONTROL] = 0x80;
    if (keyD[VK_MENU]) st[VK_MENU] = 0x80;
    if (GetKeyState(VK_CAPITAL)&1) st[VK_CAPITAL] = 1;
    for (int v = 0x20; v<0xE0; v++)
        if (hit(v)) {
            WCHAR u[4];
            if (ToUnicode(v, MapVirtualKeyA(v, 0), st, u, 4, 0) != 1) continue;
            if (!(iswalnum(u[0]) || wcschr(L"ąćęłńóśźżĄĆĘŁŃÓŚŹŻ -", u[0])) || eM.naz.size() >= 22) continue;
            char o[8] = {};
            WideCharToMultiByte(CP_UTF8, 0, u, 1, o, 7, 0, 0);
            eM.naz += o;
            eBr = 1;
            eKom = "";
        }
}

// zwraca: 0 zostan, 1 wroc do menu, 2 zamknij gre (trwa budowanie)
static bool eBuduj() {
    std::string c = "\""+EDK+"python\\python.exe\" -E -s \""+EDK+"wlasne.py\" JEZ="+std::to_string(gJez);
    STARTUPINFOA a{};
    a.cb = sizeof a;
    PROCESS_INFORMATION q{};
    bool ok = CreateProcessA(0, &c[0], 0, 0, 0, CREATE_NEW_CONSOLE, 0, EDK.c_str(), &a, &q);
    lg("edytor: budowanie %d", ok);
    if (ok) {
        CloseHandle(q.hThread);
        CloseHandle(q.hProcess);
    } else eKom = "Nie udało się uruchomić budowania.";
    return ok;
}

// mapa od zakladajacego gre: trafia na wolne miejsce w edytorze, a sprawdzenie i ponowny zapis usuwaja z niej wszystko poza mapa
static int ePrzyjmij(const std::string&s) {  // 1 zapisana, 0 brak wolnego miejsca, -1 zla
    EdM m;
    if (s.size()>120000 || !eZTekstu(s, m)) return -1;
    std::string n;
    for (char c : m.naz)
        if ((u8)c>=32 && c != '"' && c != '\\' && n.size()<40) n += c;
    m.naz = n;
    for (int k = 0; k<4; k++)
        if (m.o[k].size()>128) return -1;
    if (m.dr.size()>200) return -1;
    for (auto&l : m.dr)
        if (l.size()>400) return -1;
    int w = -1;
    for (int i = WLM; i--;) {
        std::string t = eCzyt(ePlik(i));
        if (t == s) return 1;  // juz jest, brakuje tylko budowania
        if (t.empty()) w = i;
    }
    if (w<0) return 0;
    eM = m;
    eSl = w;
    eBr = 1;
    return eZapisz() && eGot ? 1 : -1;
}

static int edytor() {
    static const unsigned KT[4] = {0xFF5D7040, 0xFF6BA3B5, 0xFF23527E, 0xFF8B857C};
    tloMenu(0xD0000000);
    float pl = 246*K, pp = 300*K, mg = 14*K, s = std::min(VH-2*mg-24*K, VW-pl-pp-4*mg-24*K),
        x0 = pl+2*mg+(VW-pl-pp-4*mg-s)/2, y0 = (VH-s)/2;
    int g = eM.bok();
    float k = s/eM.S, cs = s/g;
    board(mg, mg, pl, VH-2*mg);
    board(VW-pp-mg, mg, pp, VH-2*mg);
    nine(tBack, x0-10*K, y0-10*K, s+20*K, s+20*K, .105f, 22*K);
    auto X = [&](EdP p) {return x0+p.x*k;};
    auto Y = [&](EdP p) {return y0+s-p.z*k;};
    bool nad = over(x0, y0, s, s);
    EdP m{(mx-x0)/k, (y0+s-my)/k, 0};  // plan
    for (int z = 0; z<g; z++)
        for (int x = 0; x<g;) {
            int c = eM.t[z*g+x], b = x;
            while (x<g && eM.t[z*g+x] == c) x++;
            float a = floorf(x0+b*cs), e = floorf(x0+x*cs), u = floorf(y0+s-(z+1)*cs), d = floorf(y0+s-z*cs);
            rect(a, u, e-a, d-u, KT[c]);
        }
    for (auto&p : eM.o[3]) eKolo(X(p), Y(p), p.r*k, 0xC0264A1A);
    auto droga = [&](const std::vector<EdP>&L) {
        for (size_t i = 1; i<L.size(); i++)
            for (int d = -1; d<2; d++) line(X(L[i-1])+d*2*K, Y(L[i-1]), X(L[i])+d*2*K, Y(L[i]), 0xFFD3B06E);
    };
    for (auto&L : eM.dr) droga(L);
    if (!eTor.empty()) {
        auto L = eTor;
        if (nad) L.push_back(m);
        droga(L);
        eKolo(X(eTor[0]), Y(eTor[0]), 6*K, 0xFFFFE8B0);
    }
    for (size_t i = 0; i<eM.o[0].size(); i++) {
        EdP p = eM.o[0][i];
        eObr(X(p), Y(p), 2900*k, 0x90FFF0C8);
        eKolo(X(p), Y(p), 1000*k, 0xFFB23A24);
        char b[8];
        sprintf(b, "%d", (int)i+1);
        text(X(p), Y(p)-11*K, i ? b : "Ty", 20*K, 0xFFFFFFFF, 1);
        EdP r = eAuto(p);
        eKolo(X(r), Y(r), 300*k, 0xFFB9B9FF);
    }
    for (auto&p : eM.o[1]) {
        eKolo(X(p), Y(p), 520*k, 0xFFFFFFFF);
        eKolo(X(p), Y(p), 420*k, 0xFF5C5CF0);
    }
    for (auto&p : eM.o[2]) {
        float a = X(p), b = Y(p);
        rect(a-K, b-16*K, 3*K, 26*K, 0xFFFFFFFF);
        rect(a+2*K, b-16*K, 16*K, 11*K, 0xFFFFFFFF);
    }
    float pr = eN<4 ? eP*200.f : eN == 8 ? eP*150.f+150 : 0;
    if (nad && pr>0) eObr((float)mx, (float)my, pr*k, 0xFFFFFFFF);  // mysz na planie
    bool kl = lb && !plb && nad;
    if (kl && ePis) ePis = 0;
    if (!lb) eMal = 0;
    if (kl) {
        if (eN<4) {
            eZapam();
            eMal = 1;
        } else if (eN == 4) {
            DWORD t = GetTickCount();
            bool dw = t-eKl<350 && !eTor.empty() && eD(eTor.back(), m)<400;
            eKl = t;
            if (dw) eKoniec();
            else eTor.push_back(m);
        } else if (eN == 9) eUsun(m);
        else {
            int t = eN-5;
            m.r = pr;
            if (t == 0 && eM.o[0].size()+(eSy ? 2 : 1)>GRM) {
                eKom = "Mapa może mieć najwyżej 8 baz.";
                snd("INV_CHANGE", {0, 0}, .5f, 1);
            } else if (eM.o[t].size()<(t == 3 ? 118 : t == 2 ? 17 : 27)) {
                eZapam();
                eM.o[t].push_back(m);
                if (eSy) eM.o[t].push_back(eOdb(m));
            }
        }
    }
    static EdP os;
    if (eMal && nad) {
        if (kl) os = m;
        int n = int(eD(os, m)/100)+1;
        for (int i = 1; i <= n; i++) ePedzel({os.x+(m.x-os.x)*i/n, os.z+(m.z-os.z)*i/n, 0});
        os = m;
    }
    if (rb && !prb && nad) {
        if (!eTor.empty()) eKoniec();
        else eUsun(m);
    }  // lewa strona: narzedzia
    {
        float x = mg+18*K, w = pl-36*K, y = mg+16*K;
        static const char*N[10] = {"Ląd", "Płytka woda", "Głęboka woda", "Góra", "Droga", "Baza", "Bryła rudy",
            "Posterunek", "Las", "Usuń obiekt"};
        static const unsigned C[10] = {KT[0], KT[1], KT[2], KT[3], 0xFFD3B06E, 0xFFB23A24, 0xFF5C5CF0, 0xFFFFFFFF,
            0xFF2F5A22, 0xFF504840};
        text(mg+pl/2, y, "Edytor map", 28*K, 0xFFE8C890, 1);
        y += 42*K;
        for (int i = 0; i<10; i++) {
            if (i == 4) y += 8*K;
            if (button(x, y, w, 38*K, "", eN == i)) {
                if (!eTor.empty()) eKoniec();
                eN = i;
                ePis = 0;
            }
            rect(x+20*K, y+12*K, 14*K, 14*K, C[i]);
            etyk(x+46*K, y+8*K, N[i], 20*K, eN == i ? 0xFFFFF0C0 : 0xFFD8C8A0, w-68*K);
            y += 41*K;
        }
        y += 8*K;
        textf(x, y+7*K, 19*K, 0xFFC8B48C, 0, "Pędzel: %d", eP);
        if (button(x+w-88*K, y, 42*K, 36*K, "-")) eP = std::max(1, eP-1);
        if (button(x+w-42*K, y, 42*K, 36*K, "+")) eP = std::min(14, eP+1);
        if (nad && wheel) eP = std::max(1, std::min(14, eP+(wheel>0 ? 1 : -1)));
        y += 42*K;
        if (button(x, y, w, 38*K, eSy ? "Odbicie: tak" : "Odbicie: nie", eSy)) eSy = !eSy;
        y += 42*K;
        if (button(x, y, w/2-3*K, 38*K, "Cofnij")) eCofnij(eU, eR);
        if (button(x+w/2+3*K, y, w/2-3*K, 38*K, "Ponów")) eCofnij(eR, eU);
        y += 48*K;
        static const char*H[10] = {"Maluj, trzymając lewy przycisk. Kółko zmienia pędzel.",
            "Płytką wodę można przejść, ale wolniej.", "Głębokiej wody nie da się przejść bez mostu.",
            "Gór nie da się przejść.",
            "Klikaj kolejne punkty. Prawy przycisk albo Enter kończy drogę. Na głębokiej wodzie powstanie most.",
            "Od 2 do 8 baz. Ziemia w okręgu zostanie wyrównana.",
            "Każda baza ma już jedną bryłę (jasna kropka). Tu dodajesz kolejne.",
            "Bez własnych posterunków gra rozstawi je sama.",
            "Pędzel ustala wielkość lasu. Bez własnych lasów gra posadzi je sama.",
            "Kliknij obiekt albo drogę. Prawy przycisk usuwa też przy innych narzędziach."};
        eAkapit(x, y, w, 17*K, H[eN], 0xFFA89880);
    }  // prawa strona: mapa
    int wyn = 0;
    {
        float x = VW-pp-mg+20*K, w = pp-40*K, y = mg+26*K;
        text(x, y, "Twoje mapy", 19*K, 0xFFC8B48C);
        y += 26*K;
        for (int i = 0; i<WLM; i++) {
            std::string n = i == eSl ? eM.naz : eNaz[i];
            if (n.empty()) n = "(pusta)";
            float q = w/2-3*K;
            if (button(x+i%2*(q+6*K), y, q, 38*K, skroc(n, q-26*K, 19*K).c_str(), eSl == i) && i != eSl && eZapisz())
                eOtworz(i);
            if (i%2) y += 41*K;
        }
        y += 6*K;
        text(x, y, "Nazwa", 19*K, 0xFFC8B48C);
        y += 25*K;
        rect(x, y, w, 36*K, ePis ? 0xFF34240F : 0xE0100C09);
        frame(x, y, w, 36*K, ePis ? 0xFFC08838 : 0xFF5C4B36);
        text(x+10*K, y+7*K, (eM.naz+(ePis && (GetTickCount()/400&1) ? "_" : " ")).c_str(), 20*K, 0xFFFFF0C0);
        if (lb && !plb) ePis = over(x, y, w, 36*K);
        y += 44*K;
        static const char*R[4] = {"Mała", "Średnia", "Duża", "Ogromna"},
            *T[4] = {"Wygląd: zielona dolina", "Wygląd: bagno", "Wygląd: leśna kraina", "Wygląd: sucha równina"};
        static const int RS[4] = {20000, 24000, 30000, 40000};
        text(x, y, "Rozmiar", 19*K, 0xFFC8B48C);
        y += 25*K;
        for (int i = 0; i<4; i++) {
            float a = x+i*(w+5*K)/4, q = (w-15*K)/4;
            bool on = RS[i] == eM.S, o = over(a, y, q, 34*K);
            rect(a, y, q, 34*K, on ? 0xFF5C1C10 : o ? 0xFF34240F : 0xE0100C09);
            frame(a, y, q, 34*K, on || o ? 0xFFC08838 : 0xFF5C4B36);
            text(a+q/2, y+6*K, R[i], mies(R[i], 20*K, q-8*K), on || o ? 0xFFFFF0C0 : 0xFFD8C8A0, 1);
            if (click(a, y, q, 34*K) && !on) eRozmiar(RS[i]);
        }
        y += 42*K;
        if (button(x, y, w, 38*K, T[eM.styl])) {
            eZapam();
            eM.styl = (eM.styl+1)%4;
        }
        y += 41*K;
        if (button(x, y, w, 38*K, eM.aut ? "Drogi do rudy: tak" : "Drogi do rudy: nie", eM.aut)) {
            eZapam();
            eM.aut = !eM.aut;
        }
        y += 41*K;
        if (button(x, y, w, 38*K, eUs ? "Na pewno wyczyścić?" : "Wyczyść mapę", eUs)) {
            if (!eUs) eUs = 1;
            else {
                std::string d = EDK+"mapy\\usuniete";
                CreateDirectoryA(d.c_str(), 0);
                d += "\\mapa"+std::to_string(eSl+1)+"_"+std::to_string((unsigned)::time(0))+".json";
                MoveFileA(ePlik(eSl).c_str(), d.c_str());
                eNaz[eSl] = "";
                eOtworz(eSl);
            }
        }
        y += 50*K;
        if (eSpr) eSprawdz();
        text(x, y, "Sprawdzenie", 19*K, 0xFFC8B48C);
        y += 26*K;
        if (eUw.empty()) y = eAkapit(x, y, w, 18*K, "Wszystko w porządku.", 0xFFA9D68C);
        else
            for (size_t i = 0; i<eUw.size() && i<4; i++) y = eAkapit(x, y, w, 18*K, eUw[i], 0xFFFFB48A)+4*K;
        if (!eKom.empty()) eAkapit(x, y+4*K, w, 18*K, eKom, 0xFFFFE070);
        y = VH-mg-190*K;
        eAkapit(x, y, w, 17*K, "Budowanie na chwilę zamknie grę. Potem gra włączy się sama z Twoją mapą.",
            0xFFA89880);
        y += 72*K;
        if (button(x, y, w, 48*K, "Zbuduj mapę", eGot)) {
            if (!eGot) eKom = "Najpierw popraw uwagi powyżej.";
            else if (eZapisz() && eBuduj()) wyn = 2;
        }
        y += 54*K;
        if (button(x, y, w, 40*K, "Wróć do menu") && eZapisz()) wyn = 1;
    }
    if (ePis) eKlaw();
    else {
        if (hit(VK_RETURN) && !eTor.empty()) eKoniec();
        if (keyD[VK_CONTROL] && hit('Z')) eCofnij(eU, eR);
        if (keyD[VK_CONTROL] && hit('Y')) eCofnij(eR, eU);
        if (hit(VK_ESCAPE)) {
            if (!eTor.empty()) eTor.clear();
            else if (eZapisz()) wyn = 1;
        }
    }
    return wyn;
}
