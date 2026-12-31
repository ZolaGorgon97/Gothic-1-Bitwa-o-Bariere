// ==========================================================================
// Wlasne skroty klawiszowe
// Kazda czynnosc ma jeden klawisz; zajety klawisz zamienia sie miejscami.
// ==========================================================================
enum{SK_GORA, SK_DOL, SK_LEWO, SK_PRAWO, SK_Z1, SK_Z2, SK_Z3, SK_Z4, SK_WOJSKO, SK_BOH, SK_ODDZ, SK_ZADANIA, SK_KOSZ, SK_WIEZA,
    SK_TWIER, SK_WALKA, SK_STOJ, SK_PATROL, SK_KOLEJKA, SK_POZYCJA, SK_SWOBODA, SK_ZD1, SK_ZD2, SK_ZD3, SK_ULEPSZ, SK_ATAK, SK_PAUZA, SK_MUZ, SK_M1, SK_M2, SK_M3, SK_M4, SK_M5,
    SK_M6, NSK};
struct Skrot{const char*n, *id; int d;};
static const Skrot SKR[NSK] = {{"Kamera w górę", "gora", 'W'}, {"Kamera w dół", "dol", 'S'},
    {"Kamera w lewo", "lewo", 'A'}, {"Kamera w prawo", "prawo", 'D'}, {"Zakładka Budynki", "zakladka1", 'Z'},
    {"Zakładka Wojsko", "zakladka2", 'X'}, {"Zakładka Magia", "zakladka3", 'C'},
    {"Zakładka Bohaterowie", "zakladka4", 'V'}, {"Zaznacz całe wojsko", "wojsko", 'Q'},
    {"Zaznacz bohaterów", "bohaterowie", 'E'}, {"Następny oddział", "oddzial", 'J'}, {"Zadania", "zadania", VK_TAB},
    {"Następne koszary", "koszary", 'B'}, {"Następna wieża magów", "wieza", 'N'}, {"Pokaż twierdzę", "twierdza", 'H'},
    {"Idź i walcz", "walka", 'F'}, {"Zatrzymaj oddział", "stoj", 'G'}, {"Patrol", "patrol", 'K'},
    {"Kolejka rozkazów", "kolejka", 'I'}, {"Trzymaj pozycję", "pozycja", 'L'}, {"Walcz swobodnie", "swoboda", 'O'}, {"Pierwsza zdolność", "zdolnosc1", 'R'},
    {"Druga zdolność", "zdolnosc2", 'Y'}, {"Trzecia zdolność", "zdolnosc3", VK_F8}, {"Ulepsz budynek", "ulepsz", 'U'}, {"Pokaż miejsce ataku", "atak", 'T'},
    {"Zatrzymaj czas", "pauza", 'P'}, {"Muzyka", "muzyka", 'M'}, {"Moc 1", "moc1", VK_F1}, {"Moc 2", "moc2", VK_F2},
    {"Moc 3", "moc3", VK_F3}, {"Moc 4", "moc4", VK_F4}, {"Moc 5", "moc5", VK_F5}, {"Moc 6", "moc6", VK_F6}};
static int KLW[NSK];
static bool skrO = 0;  // otwarty ekran skrotow
static int skC = -1;  // czynnosc, ktora czeka na klawisz
static std::string skKom;

static bool sk(int a) {return hit(KLW[a]);}

// cyfry, Enter, Esc, spacja, strzalki, Shift, Ctrl i Alt maja stale zadania
static bool skWolno(int v) {
    return (v >= 'A' && v <= 'Z') || (v >= VK_F1 && v <= VK_F9) || v == VK_TAB || v == VK_XBUTTON1 || v == VK_XBUTTON2
        || v == VK_MBUTTON || (v >= VK_NUMPAD0 && v <= VK_NUMPAD9) || v == VK_INSERT || v == VK_DELETE || v == VK_HOME
        || v == VK_END || v == VK_OEM_COMMA || v == VK_OEM_PERIOD || v == VK_OEM_MINUS || v == VK_OEM_PLUS;
}

static std::string skNaz(int v) {
    if (v >= 'A' && v <= 'Z') return std::string(1, (char)v);
    if (v >= VK_F1 && v <= VK_F9) return "F"+std::to_string(v-VK_F1+1);
    if (v >= VK_NUMPAD0 && v <= VK_NUMPAD9) return "Num "+std::to_string(v-VK_NUMPAD0);
    switch (v) {
    case VK_TAB: return "Tab";
    case VK_MBUTTON: return std::string(TL("Mysz"))+" 3";
    case VK_XBUTTON1: return std::string(TL("Mysz"))+" 4";
    case VK_XBUTTON2: return std::string(TL("Mysz"))+" 5";
    case VK_INSERT: return "Ins";
    case VK_DELETE: return "Del";
    case VK_HOME: return "Home";
    case VK_END: return "End";
    case VK_OEM_COMMA: return ",";
    case VK_OEM_PERIOD: return ".";
    case VK_OEM_MINUS: return "-";
    case VK_OEM_PLUS: return "=";
    }
    return "?";
}

static void skZapisz(int a) {
    WritePrivateProfileStringA("SKROTY", SKR[a].id, std::to_string(KLW[a]).c_str(), (SYS+OPLIK()).c_str());
}

static void skCzytaj() {
    std::string f = SYS+OPLIK();
    bool zle = 0;
    for (int a = 0; a<NSK; a++) {
        KLW[a] = GetPrivateProfileIntA("SKROTY", SKR[a].id, SKR[a].d, f.c_str());
        zle |= !skWolno(KLW[a]);
        for (int b = 0; b<a; b++) zle |= KLW[a] == KLW[b];
    }
    // nowa czynnosc moze trafic na klawisz, ktory gracz dal juz innej: dostaje wtedy pierwszy wolny
    if (zle)
        for (int a = 0; a<NSK; a++) {
            auto zaj = [&](int v) {
                for (int b = 0; b<NSK; b++)
                    if (b != a && KLW[b] == v && (b<a || GetPrivateProfileIntA("SKROTY", SKR[b].id, 0, f.c_str()))) return 1;
                return 0;
            };
            if (skWolno(KLW[a]) && !zaj(KLW[a])) continue;
            KLW[a] = skWolno(SKR[a].d) ? SKR[a].d : 'A';
            for (int v = 'A'; zaj(KLW[a]) && v <= VK_F9; v++)
                if (skWolno(v) && !zaj(v)) KLW[a] = v;
        }
}

static void skUstaw(int a, int v) {
    skKom = "";
    for (int b = 0; b<NSK; b++)
        if (b != a && KLW[b] == v) {
            KLW[b] = KLW[a];
            skZapisz(b);
            skKom = std::string(TL("Zamieniono klawisze z:"))+" "+TL(SKR[b].n);
        }
    KLW[a] = v;
    skZapisz(a);
    lg("skrot %s: %s", SKR[a].id, skNaz(v).c_str());
}

// czekanie na nowy klawisz; zwraca 1, gdy przejmuje klawiature
static bool skLapie() {
    if (!skrO || skC<0) return 0;
    if (hit(VK_ESCAPE)) skC = -1;
    else
        for (int v = 1; v<256; v++)
            if (hit(v) && v != VK_LBUTTON && v != VK_RBUTTON) {
                if (skWolno(v)) {
                    skUstaw(skC, v);
                    skC = -1;
                    break;
                }
                skKom = TL("Ten klawisz ma stałe zadanie. Wybierz inny.");
            }
    return 1;
}

// tekst z %s w miejscu klawiszy
static std::string skTekst(const char*t, std::initializer_list<int>a) {
    std::string s = TL(t);
    for (int k : a) {
        size_t i = s.find("%s");
        if (i == std::string::npos) break;
        s.replace(i, 2, skNaz(KLW[k]));
    }
    return s;
}
