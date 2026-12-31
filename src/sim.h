// Rdzen RTS niezalezny od silnika. Jednostki: cm. Pozycje lokalne mapy 0..S.
#pragma once
#include <cmath>
#include <cstring>
#include <map>
#include <emmintrin.h>
#include <vector>
#include <algorithm>
#include <queue>
namespace sim {

// ==========================================================================
// Rodzaje budynków, jednostek i rozkazów
// ==========================================================================
enum{HQ, DOM, KOP, KOS, MAG, LES, WIE, FLA, SUP, XAR, GNI, KUZ, MUR, BRA, BAS, NB};  // MUR, BRA, BAS: mur, brama i baszta z ulepszenia twierdzy
enum{WORK, INF, ARCH, BEAST, GUARD, LORD, MAGE, GOLEM, DEMON, WILK, SCIER, KRETO, JASZ, ZEB, TOPI, CIEN, WAZ, KRWIO,
    SZKIEL, ZOMBI, KATA, TROLL, ELITA, GOBL, ORKN, PELZ, PELW, BRZY, HERO0, NT = HERO0+12};
enum{NHE = 12, GOMEZ = HERO0+5, YBER = HERO0+8, SNI = HERO0+9, SATUR = HERO0+10, LEE = HERO0+11};
inline bool lider(int t) {return t == GOMEZ || t >= YBER;}  // przywodcy frakcji: najpotezniejsi, z ulepszonego kopca
inline bool flaga(int b) {return b == FLA || b == XAR;}  // budowle, ktore sie zajmuje, a nie niszczy
inline bool duzy(int t) {return t == GOLEM || t == DEMON || t == KATA || t == TROLL || t == SNI;}
enum{IDLE, MOVE, AMOVE, ATTACK, GORE, GWOOD, RET, PLANT};
const int CELL = 200, MAXG = 224;

// ==========================================================================
// Dane budynków i jednostek
// ==========================================================================
struct BDef {
    const char*name;
    int hp, size, ore, wood;
    float time;
    int icon;
    const char*desc;
};

static const BDef BD[NB] = {{"Kwatera główna", 3200, 10, 900, 700, 60, 0, "Rafineria, strefa budowy, bohaterowie"},
    {"Dom", 700, 4, 40, 120, 14, 1, "+10 do limitu populacji"},
    {"Kopalnia", 1200, 6, 100, 150, 18, 2, "3 kopaczy wydobywa rudę w strefie"},
    {"Koszary", 1500, 6, 180, 220, 25, 3, "Piechota, łucznicy, bestie, straż"},
    {"Wieża magów", 1000, 4, 350, 250, 32, 4, "Magowie, golemy i moce"}, {"Chata leśniczego", 700, 5, 80, 0, 14, 5,
    "Jedyne źródło drewna: 3 leśników"}, {"Wieża strażnicza", 850, 3, 120, 160, 18, 6, "Strzela do 3 wrogów naraz"},
    {"Posterunek", 1000, 4, 0, 0, 0, 7, "Strefa budowy wokół flagi"}, {"Kopiec rudy", 1500, 6, 700, 400, 45, 8,
    "Superbroń: eksplozja magicznej rudy"}, {"Wieża Xardasa", 5000, 6, 0, 0, 0, 9, "Utrzymaj ją 8 minut"},
    {"Legowisko", 1000, 5, 0, 0, 0, 9, "Zniszcz je, a stwory przestaną tu wracać"},
    {"Kuźnia", 1100, 5, 220, 200, 24, 10, "Lepsza broń, pancerze i ulepszenie frakcji"},
    {"Mur", 1100, 3, 0, 0, 0, 9, "Zatrzymuje wrogów"}, {"Brama", 1400, 3, 0, 0, 0, 9, "Przepuszcza tylko swoich i sojuszników"},
    {"Baszta", 1200, 3, 0, 0, 0, 6, "Strzela do wrogów"}};
inline bool murow(int b) {return b >= MUR;}
static float WYTM = .75f;  // mury, bramy, baszty i wieze straznicze: ulamek obrazen od wszystkiego poza katapultami
// ulepszenia chat, kopalni i chat lesniczego kupuje sie raz: dzialaja na wszystkie takie budynki gracza, takze nowe
inline bool ogolny(int b) {return b == DOM || b == KOP || b == LES;}

struct UDef {
    int hp, dmg;
    float range, cd, speed;
    int ore, wood;
    float time;
    int pop, from, icon;
    bool rng;
};

static const UDef UD[NT] = {{70, 5, 130, 1.2f, 330, 50, 0, 8, 1, KOP, 5, 0}, {130, 14, 150, 1.1f, 340, 60, 20, 9, 1,
    KOS, 6, 0}, {85, 12, 1500, 1.6f, 340, 50, 45, 10, 1, KOS, 7, 1}, {95, 13, 150, .8f, 520, 75, 0, 8, 1, KOS, 8, 0},
    {240, 24, 160, 1.1f, 320, 140, 40, 16, 2, KOS, 9, 0}, {360, 38, 170, 1.1f, 330, 260, 60, 24, 3, KOS, 10, 0},
    {190, 64, 1450, 2.2f, 310, 400, 100, 28, 2, MAG, 11, 1}, {620, 46, 200, 1.9f, 230, 320, 80, 30, 4, MAG, 13, 0},
    {1100, 85, 240, 1.5f, 390, 420, 60, 36, 5, MAG, 14, 0},  // dzikie stwory (wlasciciel NEU), poza limitem populacji
    {95, 14, 150, .9f, 500, 0, 0, 1, 0, HQ, 0, 0}, {85, 11, 150, 1.f, 420, 0, 0, 1, 0, HQ, 0, 0},
    {75, 10, 140, 1.1f, 310, 0, 0, 1, 0, HQ, 0, 0}, {190, 18, 160, 1.2f, 330, 0, 0, 1, 0, HQ, 0, 0},
    {210, 24, 160, 1.f, 470, 0, 0, 1, 0, HQ, 0, 0}, {180, 22, 160, 1.1f, 400, 0, 0, 1, 0, HQ, 0, 0},
    {1600, 95, 220, 1.4f, 430, 0, 0, 1, 0, HQ, 0, 0}, {420, 53, 220, 2.05f, 300, 0, 0, 1, 0, HQ, 0, 0},
    {70, 19, 150, 1.2f, 450, 0, 0, 1, 0, HQ, 0, 0}, {190, 20, 160, 1.1f, 340, 0, 0, 1, 0, HQ, 0, 0},
    {280, 26, 160, 1.5f, 210, 0, 0, 1, 0, HQ, 0, 0}, {340, 100, 3000, 4.5f, 210, 280, 260, 34, 4, KOS, 0, 1},
    {1500, 115, 240, 2.2f, 270, 520, 220, 45, 7, HQ, 0, 0}, {750, 62, 190, 1.1f, 340, 0, 0, 1, 0, MAG, 0, 0},
    {110, 14, 150, .9f, 400, 0, 0, 1, 0, HQ, 0, 0}, {380, 36, 180, 1.1f, 330, 0, 0, 1, 0, HQ, 0, 0},
    {230, 26, 170, 1.1f, 370, 0, 0, 1, 0, HQ, 0, 0}, {330, 34, 175, 1.f, 390, 0, 0, 1, 0, HQ, 0, 0},
    {280, 36, 165, .9f, 490, 0, 0, 1, 0, HQ, 0, 0}, {700, 55, 170, .9f, 390, 500, 100, 40, 3, HQ, 15, 0},
    {480, 75, 1500, 1.8f, 350, 500, 100, 40, 3, HQ, 15, 1}, {850, 60, 180, 1.1f, 350, 500, 100, 40, 3, HQ, 15, 0},
    {520, 70, 1500, 1.8f, 340, 500, 100, 40, 3, HQ, 15, 1}, {560, 62, 1300, 1.6f, 370, 450, 100, 36, 3, HQ, 15, 1},
    {2400, 105, 180, 1.f, 360, 1200, 500, 70, 8, SUP, 15, 0}, {720, 64, 170, .9f, 360, 500, 100, 40, 3, HQ, 15, 0},
    {680, 60, 170, .9f, 370, 480, 100, 38, 3, HQ, 15, 0}, {1500, 95, 1500, 1.8f, 350, 1200, 600, 70, 8, SUP, 15, 1},
    {2600, 90, 1500, 3.f, 300, 1300, 700, 75, 8, SUP, 15, 0}, {1300, 130, 1500, 1.8f, 340, 1300, 600, 70, 4, SUP, 15,
    1}, {2100, 110, 180, .9f, 370, 0, 0, 70, 4, SUP, 15, 0}};

static const char*FN[4] = {"Stary Obóz", "Nowy Obóz", "Obóz na Bagnie", "Orkowie"};
static const char*UN[4][HERO0] = {{"Kopacz", "Cień", "Łucznik", "Wilk", "Strażnik", "Magnat", "Mag Ognia", "Golemy",
    "Demon"}, {"Kret", "Szkodnik", "Łucznik", "Wilk", "Najemnik", "Dowódca najemników", "Mag Wody", "Golemy",
    "Demon"}, {"Zbieracz", "Nowicjusz", "Łucznik", "Wilk", "Strażnik Świątynny", "Mistrz straży", "Guru", "Golemy",
    "Demon"}, {"Ork robotnik", "Ork zwiadowca", "Ork kusznik", "Orczy pies", "Orkowy wojownik", "Ork elitarny",
    "Szaman", "Golemy", "Demon"}};

static const char*HN[NHE] = {"Bezimienny", "Milten", "Gorn", "Ur-Shak", "Lester", "Gomez", "Blizna", "Kruk",
    "Y'Berion", "Śniący", "Saturas", "Lee"};
static const int HF[NHE] = {1, 1, 1, 3, 2, 0, 0, 0, 2, 3, 1, 1};
// zasieg widzenia: zwiadowcy (lekka piechota kazdej frakcji) i psy/wilki widza najdalej
static const char*BN[4][NB] = {{"Zamek", "Dom", "Kopalnia", "Koszary", "Wieża Magów Ognia", "Chata leśniczego",
    "Wieża strażnicza", "Posterunek", "Kopiec rudy", "Wieża Xardasa", "Legowisko", "Kuźnia", "Mur", "Brama", "Baszta"}, {"Twierdza", "Chata", "Kopalnia", "Koszary",
    "Komnata Magów", "Chata leśniczego", "Wieża strażnicza", "Posterunek", "Kopiec rudy", "Wieża Xardasa", "Legowisko", "Kuźnia", "Mur", "Brama", "Baszta"},
    {"Świątynia", "Chata", "Kopalnia", "Koszary", "Chata Guru", "Chata leśniczego", "Wieża strażnicza", "Posterunek",
    "Kopiec rudy", "Wieża Xardasa", "Legowisko", "Kuźnia", "Mur", "Brama", "Baszta"}, {"Kwatera wodza", "Jurta", "Kopalnia", "Koszary", "Chata Szamanów",
    "Chata leśniczego", "Wieża strażnicza", "Posterunek", "Kopiec rudy", "Wieża Xardasa", "Legowisko", "Kuźnia", "Mur", "Brama", "Baszta"}};
// legowiska dzikich stworow, w kolejnosci od WILK: nazwa, wytrzymalosc, ruda dla niszczacego
static const char*GNN[9] = {"Wilcza nora", "Gniazdo ścierwojadów", "Nora kretoszczurów", "Gniazdo jaszczurów",
    "Gniazdo zębaczy", "Gniazdo topielców", "Legowisko cieniostwora", "Gniazdo węży błotnych", "Ul krwiopijców"};
static const int GNH[9] = {1000, 700, 700, 1000, 1200, 1100, 2600, 1600, 800},
    GNO[9] = {200, 150, 150, 220, 280, 250, 800, 400, 240};

static const float SI[NT] = {1400, 2900, 2000, 3200, 1900, 1900, 2000, 1900, 1900, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1900,
    1900, 2400, 2000, 2000, 1900, 1900, 1900, 1900, 1900, 2200, 2200, 2200, 2200, 2200, 2200, 2200, 2200, 2400, 2400,
    2400, 2400};
static const float SB[NB] = {3600, 2000, 2000, 2000, 2000, 2000, 2900, 2400, 2000, 2600, 0, 2000, 1500, 1500, 2300};
static const int GRM = 8, NEU = GRM;  /* najwyzej graczy; NEU: niczyje */
static inline int druzyn(int np) {return np<3 ? 1 : std::min(np, 5);}  /* ile numerow druzyn, z zerem */
static const char*WN[9] = {"Wilk", "Ścierwojad", "Kretoszczur", "Jaszczur", "Zębacz", "Topielec", "Cieniostwór",
    "Wąż błotny", "Krwiopijca"};
inline bool dziki(int t) {return t >= WILK && t <= KRWIO;}  // moce graczy: pierwsze trzy wspolne, dwie wlasne frakcji

// ==========================================================================
// Moce graczy i badania
// ==========================================================================
enum{PW_OGIEN, PW_DEMON, PW_NIEUM, PW_STRAZ, PW_DOSTAWA, PW_LOD, PW_LECZ, PW_SEN, PW_KONTR, PW_SZAL, PW_TRZES,
    PW_WEZW, PW_SUPER, PW_GWARD, PW_OSTRZ, PW_LASKA, PW_PIOR, PW_LODG, PW_PIRO, PW_WIATR, PW_PRZOD, PW_GROZA, NPW};
struct PDef{const char*n, *d; float cd, r; int fac; bool cel;};
// ulepszenia jednostek: kupuje sie je raz, zostaja do konca meczu; typ: kto musi sluzyc przy zakupie
static const PDef PD[NPW] = {{"Deszcz ognia", "", 190, 1560, -2, 1},
    {"Przyzwanie demona", "Potężny demon pali wrogów wokół siebie przez 60 sekund", 210, 300, -1, 1},
    {"Armia nieumarłych", "", 250, 500, -2, 1},
    {"Straż zamkowa", "Od razu przybywa oddział strażników", 240, 400, 0, 1},
    {"Dostawa zza Bariery", "+400 rudy i +300 drewna", 170, 0, 0, 0},
    {"Lodowa fala", "Rani wrogów i zamraża ich na 6 sekund", 170, 750, 1, 1},
    {"Uzdrowienie", "Leczy Twoje jednostki o 60% zdrowia", 130, 800, 1, 1},
    {"Sen", "Usypia wrogów na 10 sekund, cios ich budzi", 160, 800, 2, 1},
    {"Kontrola umysłu", "Na stałe przejmuje oddział wroga, bez bohaterów", 260, 500, 2, 1},
    {"Szał bojowy", "Twoje jednostki: +60% siły, +35% prędkości, 15 s", 140, 900, 3, 1},
    {"Trzęsienie ziemi", "Przez 5 sekund niszczy budynki wroga", 230, 1000, 3, 1},
    {"Wielkie Przyzwanie", "Wszyscy Twoi wojownicy: +35% siły i mniejsze rany, 25 s", 220, 0, 2, 0},
    {"Wybuch magicznej rudy", "Wielka eksplozja niszczy wojsko i budynki wroga", 240, 2000, -1, 1},
    {"Straż Y'Beriona", "4 elitarnych strażników na stałe, najwyżej 12", 420, 0, 2, 0},
    // po dwie moce tylko dla jednej frakcji, w miejsce wspolnego deszczu ognia i armii nieumarlych (te dwie, z fac -2,
    // zostaja w spisie, bo korzystaja z nich zdolnosci bohaterow i demona)
    {"Ostrzał z zamku", "Głazy z katapult przez 5 s kruszą budynki i wojsko", 190, 1100, 0, 1},
    {"Łaska Innosa", "Twoje wojsko przez 15 s otrzymuje połowę obrażeń", 170, 1000, 0, 1},
    {"Burza piorunów", "Przez 6 sekund pioruny same trafiają we wrogów", 190, 1300, 1, 1},
    {"Lodowe golemy", "3 lodowe golemy na 60 sekund, spowalniają wrogów", 230, 400, 1, 1},
    {"Pirokineza", "Wrogowie stają w płomieniach na 8 sekund", 180, 900, 2, 1},
    {"Pięść burzy", "Rani wrogów, odrzuca ich i spowalnia", 150, 900, 2, 1},
    {"Zew przodków", "6 nieumarłych orków walczy przez 60 sekund", 230, 400, 3, 1},
    {"Groza Śniącego", "Wrogowie uciekają w popłochu i zwalniają", 170, 950, 3, 1}};
inline bool mocFr(int k, int f) {return PD[k].fac == -1 || PD[k].fac == f;}

enum{UP_RUNY, UP_URI, UP_MAGN, UP_AMUN, UP_BRON, UP_PANC = UP_BRON+3, UP_HARACZ = UP_PANC+3, UP_RUNB, UP_ZIELE, UP_FURIA, UP_GLAZY, UP_WYTRW, NUP};
// fac: -1 wszyscy oprocz orkow, -2 wszyscy; typ -1: robi je kuznia, a po = ktore ulepszenie musi byc przedtem
struct UpD{const char*n, *d; int ore, wood; float time; int fac, typ, po = -1;};
static const UpD UPS[NUP] = {{"Pancerz runiczny", "Bezimienny otrzymuje połowę obrażeń", 500, 150, 30, 1, HERO0},
    {"Uriziel", "Bezimienny: +60% siły, zabójca bohaterów", 700, 200, 40, 1, HERO0},
    {"Cios magnatów", "Ataki magnatów ranią wszystkich wokół celu", 600, 200, 35, 0, GOMEZ},
    {"Kule z magicznej rudy", "Katapulty mocno ranią także wojsko", 600, 250, 40, -1, KATA},
    {"Ostra stal", "Całe wojsko: +10% obrażeń", 250, 100, 30, -2, -1}, {"Hartowana stal", "Całe wojsko: +20% obrażeń", 450, 200, 45, -2, -1, UP_BRON},
    {"Ostrza z magicznej rudy", "Całe wojsko: +30% obrażeń", 700, 300, 60, -2, -1, UP_BRON+1},
    {"Skórzane pancerze", "Całe wojsko: 8% mniejsze rany", 250, 100, 30, -2, -1}, {"Kolczugi", "Całe wojsko: 16% mniejsze rany", 450, 200, 45, -2, -1, UP_PANC},
    {"Płyty z magicznej rudy", "Całe wojsko: 24% mniejsze rany", 700, 300, 60, -2, -1, UP_PANC+1},
    {"Haracz dla Gomeza", "Za każdego pokonanego dostajesz 50% jego wartości w rudzie", 450, 250, 45, 0, -1},
    {"Runiczna broń", "Piechota, najemnicy i ich dowódcy: +35% obrażeń", 500, 250, 45, 1, -1},
    {"Sprzedaż bagiennego ziela", "Co 30 sekund +60 rudy i +40 drewna", 450, 250, 45, 2, -1},
    {"Furia", "Każdy cios ma 8% szansy na podwójne obrażenia", 500, 250, 45, 3, -1},
    {"Ciskanie głazów", "Trolle rzucają głazami w budynki z daleka", 550, 250, 45, 3, -1},
    {"Wytrwałość", "Orkowi wojownicy: strzały ranią ich o 40% słabiej", 400, 200, 40, 3, GUARD}};
static float WYTRW = .6f;  // ulamek obrazen od strzal, ktory przyjmuje wytrwaly wojownik
static constexpr float GLAZR = 1500, GLAZO = .75f, GLAZZ = .22f;  // zasieg rzutu, sila wzgledem ciosu, zamach
static constexpr int UPB = 10, UPP = 8, HARACZ = 50, RUNB = 35, FURIA = 8, ZIELR = 60, ZIELD = 40;
static constexpr float ZIELT = 30;

// zdolnosci bohaterow: ZD od 2. poziomu, ZD2 (potezna) od 5.; val: obrazenia, procent leczenia albo sekundy, rosnie z
// poziomem; zas>0: rzucana w miejsce
enum{Z_CIOS, Z_KULA, Z_SZAL, Z_LECZ, Z_SEN, Z_LOD, Z_STRAZ, Z_STRACH, Z_TRZES, Z_OGIEN, Z_TRANS, Z_NIEUM, Z_KONTR,
    Z_MAGN, Z_ZGROZA, Z_DEMON, Z_ZIMA, Z_GEN};
struct ZDef{const char*n, *d; int typ; float r, val, cd, zas; int ik;};
static const ZDef ZD[NHE] = {{"Zamaszyste cięcie", "Rani wszystkich wrogów wokół i odrzuca ich", Z_CIOS, 380, 90, 40, 0, 98},
    {"Wielka kula ognia", "Wybucha w grupie wrogów i podpala ich", Z_KULA, 380, 110, 40, 1700, 89},
    {"Okrzyk Gorna", "Wojsko w pobliżu wpada w szał", Z_SZAL, 900, 10, 55, 0, 98},
    {"Krew przodków", "Leczy wojsko w pobliżu", Z_LECZ, 900, 30, 50, 0, 95},
    {"Bagienne ziele", "Usypia wrogów we wskazanym miejscu", Z_SEN, 420, 6, 50, 1500, 96},
    {"Straż Gomeza", "Przyzywa oddział strażników na 45 sekund", Z_STRAZ, 300, 45, 80, 0, 92},
    {"Podstępny cios", "Rani wszystkich wrogów wokół i odrzuca ich", Z_CIOS, 330, 100, 40, 0, 98},
    {"Groza", "Odpycha i spowalnia wrogów wokół", Z_STRACH, 550, 6, 45, 0, 97},
    {"Modlitwa", "Leczy wojsko w pobliżu", Z_LECZ, 1000, 40, 55, 0, 95},
    {"Gniew Śniącego", "Trzęsienie ziemi rani wrogów i kruszy budynki", Z_TRZES, 700, 90, 55, 0, 99},
    {"Tchnienie Adanosa", "Zamraża wrogów we wskazanym miejscu", Z_LOD, 450, 4, 50, 1600, 94},
    {"Szarża najemników", "Wojsko w pobliżu wpada w szał", Z_SZAL, 900, 11, 55, 0, 98}};

static const ZDef ZD2[NHE] = {{"Furia Uriziela", "Potężny cios wokół bohatera, rozrzuca całe oddziały", Z_CIOS, 650, 260, 100, 0, 98},
    {"Burza ognia", "Przez kilka sekund pali wskazane miejsce", Z_OGIEN, 745, 5, 110, 1900, 89},
    {"Niezłomni", "Wojsko w pobliżu: +35% siły i mniejsze rany", Z_TRANS, 1300, 25, 110, 0, 100},
    {"Duchy przodków", "Przyzywa 8 szkieletów i 4 zombie na 45 sekund", Z_NIEUM, 1000, 45, 110, 0, 91},
    {"Głos Śniącego", "Na stałe przejmuje do 8 wrogów we wskazanym miejscu", Z_KONTR, 450, 8, 130, 1500, 97},
    {"Gwardia magnatów", "Przyzywa oddział magnatów na 60 sekund", Z_MAGN, 1000, 60, 120, 0, 92},
    {"Wir ostrzy", "Potężny cios wokół bohatera, rozrzuca całe oddziały", Z_CIOS, 600, 240, 95, 0, 98},
    {"Cień śmierci", "Rani, odpycha i spowalnia wrogów wokół", Z_ZGROZA, 700, 190, 100, 0, 97},
    {"Przebudzenie", "W pełni leczy wojsko w dużym promieniu", Z_LECZ, 1700, 100, 120, 0, 95},
    {"Zew demonów", "Przyzywa trzy demony na 45 sekund", Z_DEMON, 1000, 45, 130, 0, 90},
    {"Zima Adanosa", "Rani i zamraża wrogów na dużym obszarze", Z_ZIMA, 850, 5, 110, 1800, 94},
    {"Generał króla", "Wojsko w pobliżu: szał, siła i mniejsze rany", Z_GEN, 1500, 18, 120, 0, 100}};

// trzecia zdolnosc ma tylko Sniacy, od pierwszego poziomu; duze stwory licza sie za trzy
static const ZDef ZD3 = {"Władza nad umysłami", "Na stałe przejmuje do 8 wrogów we wskazanym miejscu, bez bohaterów", Z_KONTR, 450, 8, 40, 1600, 97};
inline const ZDef&zdef(int t, int nr) {return nr == 2 ? ZD3 : (nr ? ZD2 : ZD)[t-HERO0];}
inline bool maZd(int t, int nr) {return t >= HERO0 && nr >= 0 && (nr<2 || (nr == 2 && t == SNI));}
// opcje przed meczem w jednej liczbie: 1 bez murow, 2 bez zadan, potem numer surowcow, limitu i mnoznika oddzialow
struct Opcje{int bez = 0, sur = 0, lim = 0, mno = 0;};
static const int SURN = 4, SURR[SURN] = {600, 300, 1500, 4000}, SURD[SURN] = {500, 250, 1200, 3000};
static const int LIMN = 6, LIMV[LIMN] = {300, 100, 150, 200, 400, 500};
static const int MNON = 5;
inline int opcZ(const Opcje&o) {return o.bez|o.sur<<2|o.lim<<4|o.mno<<7;}
inline Opcje opcO(int k) {
    return {k&3, k>>2&3, std::min(k>>4&7, LIMN-1), std::min(k>>7&7, MNON-1)};
}
static const float SUPT = 4;
static const int SUPU = 420, SUPB = 1400;  // superbron: opoznienie wybuchu, obrazenia w srodku (na skraju 35%)
inline const char*uname(int f, int t) {
    return t == SZKIEL ? "Szkielet" : t == ZOMBI ? "Zombie" : t == KATA ? "Katapulta" : t == TROLL
        ? "Zniewolony troll" : t == ELITA ? "Elitarny strażnik" : t == GOBL ? "Goblin" : t == ORKN ? "Nieumarły ork"
        : t == PELZ ? "Pełzacz" : t == PELW ? "Pełzacz wojownik" : t == BRZY ? "Brzytwa" : dziki(t) ? WN[t-WILK]
        : t >= HERO0 ? HN[t-HERO0] : UN[f][t];
}

// ==========================================================================
// Matematyka taka sama na każdym komputerze
// ==========================================================================
struct V{float x, z;};
inline float len(float x, float z) {return sqrtf(x*x+z*z);}
inline float dist(V a, V b) {return len(a.x-b.x, a.z-b.z);}
// nx_: 1 superbron juz wybuchla, jeszcze odslania teren; 2 mniejsza burza Sniacego
struct Burza{int typ, own; V p; float t, nx; int nx_ = 0;};
// wlasny sinus, cosinus i arcus tangens: systemowe daja na roznych komputerach inne ostatnie cyfry, a w grze
// sieciowej wynik ma byc co do bitu ten sam
static double sinR(double x) {
    const double P = 3.14159265358979323846;
    double k = x/(2*P);
    long long n = (long long)(k<0 ? k-.5 : k+.5);
    x -= n*2*P;
    if (x>P/2) x = P-x;
    else if (x<-P/2) x = -P-x;
    double y = x*x;
    return x*(1+y*(-1/6.+y*(1/120.+y*(-1/5040.+y*(1/362880.+y*(-1/39916800.+y/6227020800.))))));
}

static float sinD(float x) {return (float)sinR(x);}
static float cosD(float x) {return (float)sinR((double)x+1.57079632679489661923);}
static float atanD(float b, float a) {
    double y = b, x = a, ay = y<0 ? -y : y, ax = x<0 ? -x : x;
    if (ax == 0 && ay == 0) return 0;
    bool z = ay>ax;
    double t = z ? ax/ay : ay/ax, o = 0;
    if (t>.41421356237309503) {
        t = (t-1)/(t+1);
        o = .78539816339744830962;
    }
    double w = t*t, s = 0;
    for (int k = 21; k >= 1; k -= 2) s = 1./k-w*s;
    double r = o+t*s;
    if (z) r = 1.57079632679489661923-r;
    if (x<0) r = 3.14159265358979323846-r;
    return (float)(y<0 ? -r : r);
}

// dowodcy oddzialow: imie i postac z gry; ta sama nie dowodzi naraz dwoma oddzialami gracza
struct Rng {
    unsigned s;
    unsigned n() {
        s ^= s<<13;
        s ^= s>>17;
        s ^= s<<5;
        return s;
    }
    float f() {return (n()&0xFFFFFF)/16777216.f;}
    float r(float a, float b) {return a+(b-a)*f();}
};

// ==========================================================================
// Dowódcy oddziałów
// ==========================================================================
struct Dow{const char*n, *i;};
static const Dow DW[4][6][4] =
    {{{{"Bloodwyn", "GRD_233_BLOODWYN"}, {"Fletcher", "GRD_255_FLETCHER"}, {"Whistler", "STT_309_WHISTLER"},
    {"Dexter", "STT_329_DEXTER"}}, {{"Cavalorn", "STT_336_CAVALORN"}, {"Skorpion", "GRD_205_SCORPIO"},
    {"Stone", "GRD_219_STONE"}, {"Skip", "GRD_211_SKIP"}}, {{"Aaron", "GRD_262_AARON"}, {"Drake", "GRD_260_DRAKE"},
    {"Asghan", "GRD_263_ASGHAN"}, {"Ulbert", "GRD_271_ULBERT"}},
    {{"Thorus", "GRD_200_THORUS"}, {"Szakal", "GRD_201_JACKAL"}, {"Cutter", "GRD_208_CUTTER"},
    {"Pacho", "GRD_224_PACHO"}}, {{"Arto", "EBR_102_ARTO"}, {"Bartholo", "EBR_106_BARTHOLO"}},
    {{"Corristo", "KDF_402_CORRISTO"}, {"Torrez", "KDF_405_TORREZ"}, {"Drago", "KDF_403_DRAGO"},
    {"Rodriguez", "KDF_400_RODRIGUEZ"}}},
    {{{"Lares", "ORG_801_LARES"}, {"Mordrag", "ORG_826_MORDRAG"}, {"Buster", "ORG_833_BUSTER"},
    {"Roscoe", "ORG_840_ROSCOE"}}, {{"Wilk", "ORG_855_WOLF"}, {"Ratford", "ORG_818_RATFORD"},
    {"Drax", "ORG_819_DRAX"}, {"Aidan", "ORG_859_AIDAN"}}, {{"Butch", "ORG_851_BUTCH"}, {"Shrike", "ORG_842_SHRIKE"},
    {"Silas", "ORG_841_SILAS"}, {"Quentin", "ORG_858_QUENTIN"}},
    {{"Orik", "SLD_701_ORIK"}, {"Jarvis", "SLD_728_JARVIS"}, {"Torlof", "SLD_737_TORLOF"},
    {"Blade", "SLD_704_BLADE"}}, {{"Cord", "SLD_709_CORD"}, {"Okyl", "SLD_752_OKYL"}},
    {{"Cronos", "KDW_604_CRONOS"}, {"Riordian", "KDW_605_RIORDIAN"}, {"Merdarion", "KDW_602_MERDARION"}}},
    {{{"Fortuno", "NOV_1357_FORTUNO"}, {"Joru", "NOV_1305_JORU"}, {"Darrion", "NOV_1312_DARRION"},
    {"Ghorim", "NOV_1310_GHORIM"}}, {{"Viran", "NOV_1302_VIRAN"}, {"Balor", "NOV_1304_BALOR"},
    {"Caine", "NOV_1301_CAINE"}, {"Shrat", "NOV_1356_SHRAT"}},
    {{"Talas", "NOV_1300_TALAS"}, {"Harlok", "NOV_1358_HARLOK"}, {"Baal Isidro", "NOV_1333_BAALISIDRO"},
    {"Baal Kagan", "NOV_1332_BAALKAGAN"}},
    {{"Gor Na Toth", "TPL_1402_GORNATOTH"}, {"Gor Na Bar", "TPL_1400_GORNABAR"}, {"Gor Na Vid", "TPL_1433_GORNAVID"},
    {"Gor Na Kosh", "TPL_1401_GORNAKOSH"}}, {{"Cor Angar", "GUR_1202_CORANGAR"}, {"Gor Hanis", "TPL_1422_GORHANIS"},
    {"Gor Na Ran", "TPL_1405_GORNARAN"}}, {{"Cor Kalom", "GUR_1201_CORKALOM"}, {"Baal Orun", "GUR_1209_BAALORUN"},
    {"Baal Namib", "GUR_1204_BAALNAMIB"}}},
    {{{"Rakh-Dur", "ORCWARRIOR3"}, {"Mogash", "ORCWARRIOR3"}, {"Urzok", "ORCWARRIOR3"}, {"Ghar-Tok", "ORCWARRIOR3"}},
    {{"Shurgat", "ORCWARRIOR3"}, {"Narzug", "ORCWARRIOR3"}, {"Bol-Khar", "ORCWARRIOR3"}, {"Dregash", "ORCWARRIOR3"}},
    {{"Hurg-Nar", "ORCWARRIOR1"}, {"Zagrok", "ORCWARRIOR1"}, {"Tar-Mush", "ORCWARRIOR1"}, {"Kurzad", "ORCWARRIOR1"}},
    {{"Grom-Tash", "ORCWARRIOR4"}, {"Azgul", "ORCWARRIOR4"}, {"Hrok-Dan", "ORCWARRIOR4"}, {"Morgash", "ORCWARRIOR4"}},
    {{"Kharg-Ur", "ORCWARRIOR2"}, {"Vrag-Thol", "ORCWARRIOR2"}, {"Ushgarn", "ORCWARRIOR2"}},
    {{"Varrag-Hashor", "ORC_PRIEST_1"}, {"Varrag-Kasorg", "ORC_PRIEST_2"}, {"Varrag-Unhilqt", "ORC_PRIEST_3"},
    {"Varrag-Ruushk", "ORC_PRIEST_4"}}}};

static const Dow&dowI(int k) {
    k--;
    return DW[k/24][k/4%6][k%4];
}

// ==========================================================================
// Jednostka
// ==========================================================================
// wal: cel, przy ktorym jednostka ma miejsce w zwarciu; kom: ktory z trzech ciosow; dom: mieszkaniec chaty (nikt nim nie steruje); okr: krazy w lewo/prawo; blok: wlasnie paruje; og*: plonie; zycie: przywolani znikaja; sen: 1 lod, 2 uspienie; wyg: frakcja wygladu po przejeciu
struct Unit {
    V nap{0, 0};
    int poMur = 0;  // cel, do ktorego wraca po przebiciu muru
    int kto = 0, wz = 0;
    bool on = 0;
    int gen = 0, type = 0, own = 0, hp = 0, maxhp = 0;
    V p{}, goal{};
    float dir = 0, cd = 0, scan = 0, work = 0, stuck = 0, atk = 0, hurt = 0;
    int ord = 0, tgt = 0, res = -1, carry = 0, ctype = 0, lastRes = -1, lastOrd = 0;
    bool moving = 0;
    std::vector<V>path;
    size_t pi = 0;
    float repath = 0;
    V home{};
    int mine = 0;
    float back = 0;
    bool fores = 0;
    int lastJob = 0;
    float zycie = 0, sen = 0, szal = 0, trans = 0, las = 0, bar = 0, barT = 0, lecT = 0;
    int stan = 0, wyg = -1, od = 0;
    float face = 9;
    bool dow = 0, tren = 0, fala = 0;
    float utkS = 0;
    V utkP{};
    int aA = 0, aO = 0;
    V kn{};
    float knT = 0;
    int cel = 0, wal = 0, kom = 0, cios = 0, dom = 0, okr = 0;
    bool bieg = 0;
    float blok = 0, ogT = 0, ogN = 0, czeka = 0, zim = 0;
    // zwarcie: man -1 seria skonczona, 1 krok w tyl, 2 odskok, 3 mierzy sie z daleka; ser ile ciosow w serii, cof ruch w tym kroku
    int man = 0, manS = 1, ser = 0, cof = 0;
    bool rozs = 0;  // walka rozbila szyk: po niej oddzial zbiera sie na nowo
    float manT = 0;
    V manK{};
    int ogO = 0;
    int xp = 0, poz = 0;  // doswiadczenie i awanse (0 = swiezy); oddzial ma je wspolne
    float zdT = 0, zd2T = 0, zd3T = 0;
    int odM = 0;  // ilu zolnierzy liczyl oddzial na poczatku; poza walka wraca do tej liczby
    float odr = 0;  // ile z nastepnego zolnierza juz wrocilo
    float walT = 0;  // ile jeszcze sekund jednostka jest w walce (od ostatniego zadanego albo otrzymanego ciosu)
    float spok = 0;  // od ilu sekund nie walczy; bohaterowie i doswiadczone oddzialy lecza sie wtedy same
    int zad = 0;  // zadanie na mapie: 1 tragarz konwoju, 2 jego straz, 3 wielki potwor
    int ogn = 0;  // 1 ognisty jaszczur pilnujacy zloza, 2 bestia z kodu ZOLA
    int kol = 0;  // kolejka rozkazow albo patrol, do ktorego nalezy
    // zachwianie po ciosie: ile jeszcze trwa, ile jednostka jest odporna na nastepne, czy cios padl z tylu, dokad ja cofa
    float chw = 0, chwO = 0;
    bool chwT = 0, chwP = 0;  // chwP: olbrzym trafiony w trakcie zamachu zachwieje sie dopiero po nim
    V chwK{};
    bool trz = 0;  // trzyma pozycje: bije tylko tych, ktorych dosiega
};

// rozkazy po kolei: grupa rusza dalej, gdy skonczy poprzedni; patrol chodzi w kolko
struct Krok{int ord = 0; V g{}; int tgt = 0;};
struct Kol{int id = 0, own = 0, n = 0, i = 0; bool pat = 0; Krok k[8];};
// opuszczona osada: garnizon, nagroda dla zwyciezcy i miejsce do obrony; stan: 0 garnizon, 1 wybor nagrody, 2 zdobyta
struct Osa{V p{}; float kat = 0; int typ = 0, leg = 0, fl = 0, stan = 0, kto = -1; float t = 0, dan = 0;};

// ==========================================================================
// Balans: liczebność, koszty i siła oddziałów
// ==========================================================================
// oddzialy: liczebnosc, szerokosc szeregu i wartosc w dawnych pojedynczych zolnierzach (koszt, populacja, sila)
inline int ile(int t) {
    static const int Q[] = {1, 15, 12, 9, 10, 6, 6};
    return t <= MAGE ? Q[t] : t == GOLEM ? 3 : 1;
}

// Nowy Oboz: zaprawieni w walce, oddzialy maja wiecej zdrowia i sily (dobrane w balans.sh)
inline int szer(int t) {
    static const int Q[] = {1, 5, 6, 3, 5, 3, 3};
    return t <= MAGE ? Q[t] : t == GOLEM ? 3 : 4;
}

// ulepszenia twierdzy po 3 poziomy: Nowy Oboz +UND obrazen calego wojska, Stary Oboz stale dostawy od krola
static float HARTD = 1.20f, HARTH = .76f;  // szklana armata: obrazenia i zdrowie
static float LECZ = 60;
static const float WALT = 5;  // tyle sekund po ciosie trwa walka: magowie wtedy nie lecza ani nie sa leczeni
static const float LECT = 8, LECR = 1000;  // leczenie: zdrowie na maga (razy jego sila), co ile sekund, zasieg
static float BARP = .13f;
static const float BARC = 6, BARN = 8;
// Bagno: bariera BARP zdrowia za poziom; wraca po BARC s bez ciosow, pelna w BARN s
static const int UBR[3] = {300, 500, 750}, UBW[3] = {200, 350, 500};
static float UND = .10f;
static const int ULP = 3, UNR[3] = {300, 500, 800}, UNW[3] = {200, 350, 550}, USR[3] = {250, 450, 700},
    USW[3] = {200, 350, 500};
static int KROLR = 200, KROLD = 130;
static float KROLS = .06f;  // KROLS: o ile szybciej szkoli Stary Oboz za kazdy poziom dostaw
// Orkowie: mniej liczne oddzialy, ale kazdy wojownik duzo potezniejszy (mnoznik zdrowia i sily)
static const float UPT = 35, KROLT = 60;
// Bagno: najliczniejsze oddzialy w grze, pojedynczy wojownik troche slabszy
static float ORKS = 2.04f, ORKH = 1.45f;  // sila, zdrowie
static float KBM = 3.f, KLM = 2.6f, KLP = .9f;  // kontry: bestie na magow, lucznicy na magnatow, magnaci na piechote i bestie
static float BAGS = 1.03f, STAS = 1.61f;
inline int ileF(int f, int t) {
    static const int Q[2][7] = {{1, 22, 17, 13, 15, 9, 9}, {1, 9, 7, 5, 6, 4, 4}};
    return f>1 && f<4 && t <= MAGE ? Q[f-2][t] : ile(t);
}

inline int szerF(int f, int t) {
    static const int Q[2][7] = {{1, 6, 6, 4, 5, 4, 4}, {1, 4, 3, 2, 5, 3, 3}};
    return f>1 && f<4 && t <= MAGE ? Q[f-2][t] : szer(t);
}

/* oddzial golemow: kamienny (twardszy), ognisty (podpala), lodowy (spowalnia); rodzaj z numeru w oddziale */
static float GOLW = 2.f;
static const float ZIMT = 3;
inline int rodzG(int wz) {return ((wz%3)+3)%3;}
inline float wart(int t) {
    static const float Q[] = {1, 6, 6, 4.5f, 4.5f, 3, 3};
    return t <= MAGE ? Q[t] : t == GOLEM ? GOLW : 1;
}

inline float silaU(int t) {return wart(t)/ile(t);}
inline int kosR(int t) {return ile(t)>1 ? int(UD[t].ore*wart(t)*.085f+.5f)*10 : UD[t].ore;}
inline int kosD(int t) {return ile(t)>1 ? int(UD[t].wood*wart(t)*.085f+.5f)*10 : UD[t].wood;}
inline float czasS(int t) {return UD[t].time*(ile(t)>1 ? wart(t)*.75f : 1);}
inline int popS(int t) {return int(UD[t].pop*wart(t)+.5f);}
inline float popJ(int t) {return popS(t)/(float)ile(t);}
// doswiadczenie: tyle, ile kosztowal pokonany; progi sa wielokrotnosciami wlasnej ceny
// oddzial: poziomy 1-5 po 8%; bohater: poziomy 1-10 po 7%, od 5. poziomu bije obszarowo (poz = poziom-1)
static const int POZO = 4, POZH = 9, POZ2 = 4;
static const float OBSH = 260;
inline int pozM(int t) {return t<HERO0 ? POZO : POZH;}
inline float pozB(int t) {return t<HERO0 ? .08f : .07f;}
inline int progX(int t, int p) {
    static const float A[POZO] = {1, 2.2f, 4, 6.5f}, H[POZH] = {.4f, .9f, 1.6f, 2.4f, 3.4f, 4.7f, 6.3f, 8.2f, 10.5f};
    int c = kosR(t)+kosD(t);
    return t<HERO0 ? int(c*A[p]) : int(std::min(c, 700)*H[p]);
}

// aura bohatera w procentach: atak z jego obrazen na sekunde, obrona z jego zdrowia; aury roznych bohaterow sie sumuja
inline float popF(int f, int t) {return popS(t)/(float)ileF(f, t);}
static const float AUR = 1200;
static float AURK[4] = {1, 1, 1, 1};  // mnoznik frakcji: kto ma jednego bohatera, ma mocniejsza aure
inline int auraA(int t) {return t<HERO0 ? 0 : lider(t) ? 25 : int(UD[t].dmg/UD[t].cd/4*AURK[HF[t-HERO0]]+.5f);}
inline int auraO(int t) {return t<HERO0 ? 0 : lider(t) ? 25 : int(UD[t].hp/50.f*AURK[HF[t-HERO0]]+.5f);}
struct Job{int type; float t;};

// ==========================================================================
// Budynek, ulepszenia, drzewa, pociski i gracz
// ==========================================================================
// chata: lvl 1 = ulepszona, ul = postep ulepszania
struct Bld {
    float recS = 0;  // straz: kiedy przyjdzie nastepny
    bool pelna = 0;
    std::vector<Job>q;
    int bJob = -1;
    float bT = 0;
    bool bReady = 0;  /* q: szkolenie; bJob: kazda kwatera stawia wlasny budynek */
    bool on = 0;
    int gen = 0, type = 0, own = 0, hp = 0, maxhp = 0, cx = 0, cz = 0;
    V p{}, rally{};
    bool hasRally = 0;
    float hurt = 0, age = 0, rec = 0, cd = 0;
    int var = 0;
    int lvl = 0;
    float ul = -1;
    int ulk = 0, dod = 0;  // ktore ulepszenie trwa (0 poziom, 1-2 dodatkowe) i bity gotowych dodatkowych
    float zaj = 0;
    int zajO = -1;
    bool sporny = 0;
    float mcd = 0;
    float kat = 0;  // mury: kierunek na zewnatrz
    int hq = 0;  // mury: twierdza, do ktorej naleza
    float murT = -1;  // twierdza: trwa budowa murow
    float murA = 0;  // twierdza: czas do samoczynnej odbudowy kolejnego odcinka
};

static const int ULR = 250, ULD = 450, DOMP = 10;  // ulepszenie chat dziala na wszystkie chaty gracza
// straznicy budynkow: koszary, wieza magow, twierdza orkow (zamiast murow)
static int STRK = 4, STRM = 3, STRO = 8;
static const int UTR = 900, UTD = 700;
static const float UTT = 45;  // ulepszenie twierdzy orkow: koszt, czas
static const int WMR = 250, WMD = 100;
// ulepszenie kopalni: wieksze worki, potem skrzynie na rude; o ile procent wiecej rudy z kursu za kazdy poziom, wedlug frakcji
static const int KOPU = 2, WORKI_R[KOPU] = {300, 600}, WORKI_D[KOPU] = {200, 400};
static int WORP[4] = {25, 15, 15, 25};
static const int SKR_R[KOPU] = {200, 400}, SKR_D[KOPU] = {200, 500};  // chata lesniczego: skrzynie na drewno
// dodatkowe ulepszenia: kopalnia 1 dwaj kopacze, 2 lepsze kilofy; chata lesniczego 1 szkolka lesna
static const int KOPD_ = 2, DKO_R = 600, DKO_D = 400, DKI_R = 400, DKI_D = 200, DSZ_R = 200, DSZ_D = 300;
static float KILOF = .5f, SZKOL = 2;  // czas uderzenia lepszym kilofem, o ile szybciej rosna sadzonki szkolki
// cechy kopalni kazdej frakcji, od razu i za darmo: Stary Oboz dwaj straznicy z kuszami, Nowy Oboz porcja rudy od magow
// wody co minute, Bagno ziele (szybszy marsz z ruda), orkowie dwaj niewolnicy
static int CECHN = 20, CECHO = 2;
static float CECHB = 1.3f;
static const float WMT = 15, WMCD = 2.8f;  // mag na wiezy: koszt, czas, odstep strzalow
static const int KOPR = 800, KOPD = 500;
static const float KOPT = 40;  // ulepszenie kopca: przywodcy
static const float ULT = 20;  // ulepszenie: koszt, czas; limit z chaty x3
struct Tree {
    V p;
    int wood;
    int vis;
    float hit;
    float grow = 1;
    int gen = 0;
    float dead = 0, fdir = 0;
};

static const int TWOOD = 150;
struct Ore{V p; float t; int left;};
/* kind: 0 strzala, 1 magia, 2 glaz, 3 glaz z rudy */
struct Proj {
    V a;
    int tgt;
    V b;
    float t, T;
    int dmg, kind, own, src;
    int id = 0;
    float h = 0;
    int typ = ARCH;
    bool kr = 0;  // strzal krytyczny
};

struct Ev{int k; V p; int a, b;};
// premie kampanii w procentach albo sztukach; w zwyklym meczu same zera
enum{M_SILA, M_ZDROW, M_RUDA, M_DREW, M_SZK, M_BUD, M_MUR, M_BOH, M_POZ, M_NAUKA, M_MOC, M_ZDOL, M_LUPY, M_REG, M_POP,
    M_STARTR, M_STARTD, M_PIECH, M_LUCZ, M_GOL, NMO};
struct Player {
    int mo[NMO] = {};
    bool on = 0, human = 0, alive = 0;
    bool bezTw = 0;  // stracil ostatnia twierdze, ale trzyma jeszcze inne bazy
    int fac = 0, ore = 0, wood = 0, pop = 0, cap = 0, kills = 0, lost = 0, zeb = 0;
    V start{};
    int bJob = -1;
    bool bReady = 0;  /* tylko w scenach probnych */
    float upT[NUP];
    float murN = 0;  // komputer: kiedy znow moze naprawic mury
    Player() {std::fill(upT, upT+NUP, -1.f);}
    bool upM[NUP] = {};
    int lvlG[NB] = {}, dodG[NB] = {};  // wspolny poziom i dodatki budynkow, patrz ogolny()
    int hPoz[NHE] = {}, hXp[NHE] = {};  // poziom bohatera z chwili smierci
    float think = 0, wave = 0;
    int waveN = 0, capB = 0, domN = 0, ulv = 0;
    float krol = 0, flT = 0;
    int zadZ = 0;  // numer zadania, o ktorym komputer juz zdecydowal
    float widz[GOLEM+1] = {};  // komputer: ile wojska wroga danego rodzaju ostatnio widzial (w populacji)
    int chr = 0;  // charakter komputera: 0 napastnik, 1 budowniczy, 2 lowca posterunkow
    float osT = 0;
    float pcd[NPW] = {};
};

enum{EV_DIE = 1, EV_BDIE, EV_HIT, EV_SHOT, EV_READY, EV_BUILT, EV_NEW, EV_NOMONEY, EV_ATTACKED, EV_OUT, EV_ORE,
    EV_POP, EV_FELL, EV_CHOP, EV_RYK, EV_MOC, EV_METEOR, EV_WSTRZAS, EV_ULEP, EV_KROL, EV_LECZ, EV_FLAGA, EV_SUPER,
    EV_OGNJ, EV_BADANIE, EV_PRZEJ, EV_GLAZ, EV_WALNIE, EV_FALA, EV_BLOK, EV_OBSZAR, EV_AWANS, EV_ZDOL,
    EV_ZAD, EV_GNI, EV_OSADA, EV_PIORUN, EV_FURIA, EV_ZIELE, EV_BEZTW};
enum{NAPASTNIK, BUDOWNICZY, LOWCA};
#include "teren.h"

// legowisko dzikich stworow; jas = jaskinia, ktora wypuszcza nowe wilki
// gn: budynek legowiska; dopoki stoi, stwory wracaja
struct Leg{V p; int typ, ile; bool jas; float t; int gn = 0;};

// ==========================================================================
// Świat gry: cały stan meczu i jego zasady
// ==========================================================================
struct World {
    // odcisk stanu gry: na wszystkich komputerach musi byc ten sam
    int moG[2][NMO] = {};  /* kampania: premie gracza 0 i jego przeciwnikow */
    bool nauka = 0;  /* samouczek: komputer nie buduje i nie atakuje */
    int ludzie = 0;  /* gra sieciowa: bity graczy bedacych ludzmi */

    // ---------- Zgodność w sieci i widoczność (mgła wojny) ----------
    unsigned odcisk() const {
        unsigned h = 2166136261u;
        auto I = [&](int v) {
            for (int k = 0; k<4; k++) h = (h^(v>>k*8&255))*16777619u;
        };
        auto F = [&](float f) {
            int v;
            memcpy(&v, &f, 4);
            I(v);
        };
        I((int)rng.s);
        F(time);
        I(over);
        I(winner);
        I(odN);
        F(xarT);
        for (int i = 0; i<np; i++) {
            auto&p = pl[i];
            I(p.ore);
            I(p.wood);
            I(p.pop);
            I(p.cap);
            I(p.alive);
            I(p.bezTw);
            I(p.human);
            I(p.kills);
            F(p.think);
            F(p.wave);
            for (float x : p.pcd) F(x);
            for (float x : p.upT) F(x);
            for (float x : p.widz) F(x);
            for (int b = 0; b<NB; b++) I(p.lvlG[b]*8+p.dodG[b]);
            for (int h = 0; h<NHE; h++) I(p.hPoz[h]), I(p.hXp[h]);
        }
        for (auto&u : U) {
            I(u.on);
            if (!u.on) continue;
            I(u.type);
            I(u.own);
            I(u.hp);
            F(u.p.x);
            F(u.p.z);
            F(u.dir);
            F(u.cd);
            F(u.scan);
            F(u.work);
            I(u.ord);
            I(u.tgt);
            I(u.od);
            I(u.carry);
            F(u.goal.x);
            F(u.goal.z);
            I((int)u.path.size());
            I(u.wal);
            I(u.cel);
            I(u.kom);
            I(u.dom);
            F(u.blok);
            I(u.man);
            I(u.rozs);
            I(u.ser);
            F(u.manT);
            F(u.ogT);
            F(u.czeka);
            F(u.zim);
            F(u.las);
            I(u.wz);
            I(u.xp);
            I(u.poz);
            F(u.zdT);
            F(u.zd2T);
            F(u.zd3T);
            I(u.odM);
            F(u.odr);
            F(u.nap.x);
            F(u.nap.z);
            I(u.zad);
            I(u.ogn);
            I(u.kol);
            I(u.trz);
            F(u.chw);
            F(u.chwO);
            F(u.spok);
            I(u.chwP);
        }
        for (auto&k : KO_) I(k.id), I(k.n), I(k.i);
        for (auto&o : OS) I(o.stan), I(o.kto), F(o.t);
        for (auto&b : B) {
            I(b.on);
            if (!b.on) continue;
            I(b.type);
            I(b.own);
            I(b.hp);
            I(b.cx);
            I(b.cz);
            I(b.lvl);
            F(b.ul);
            I(b.dod*4+b.ulk);
            F(b.mcd);
            F(b.zaj);
            I(b.bJob);
            F(b.bT);
            F(b.rally.x);
            F(b.rally.z);
            for (auto&j : b.q) I(j.type), F(j.t);
        }
        I((int)T.size());
        for (auto&t : T) I(t.wood), F(t.grow);
        for (auto&o : O) I(o.left);
        I((int)P.size());
        for (auto&q : P) F(q.t), I(q.tgt);
        return h;
    }
    int tm[GRM] = {};  /* druzyny: 0 = sam, ten sam numer = sojusznicy */
    /* czy to wrogowie */
    bool wr(int a, int b) const {return a != b && !(a >= 0 && b >= 0 && a<GRM && b<GRM && tm[a] && tm[a] == tm[b]);}
    int tryb = 0, xar = -1, xarL = -1, snO[NEU+1][NT];
    float xarT = 0;
    static constexpr float XHOLD = 480, XR = 1500;  /* tryb 1: wladca wiezy */
    int map = 0, S = 0, G = 0, np = 0, winner = -1, odN = 0;
    float time = 0;
    Rng rng{12345};
    bool over = 0, wolna = 0;
    int diff = 1;
    std::vector<Unit>U;
    std::vector<Bld>B;
    std::vector<Tree>T;
    std::vector<Ore>O;
    std::vector<Proj>P;
    std::vector<Ev>E;
    Player pl[NEU+1];
    std::vector<Leg>L;
    std::vector<Burza>Z;
    // mgla wojny gracza fogP: 0 nieznane, 1 odkryte, 2 widoczne teraz; budynek wroga raz zobaczony zostaje na mapie
    std::vector<std::vector<V>>R;  // R: drogi
    unsigned char fog[MAXG][MAXG];
    void see(V p, float R) {
        int cx = int(p.x/CELL), cz = int(p.z/CELL), n = int(R/CELL)+1;
        for (int z = std::max(0, cz-n); z <= std::min(G-1, cz+n); z++)
            for (int x = std::max(0, cx-n); x <= std::min(G-1, cx+n); x++)
                if (dist({(x+.5f)*CELL, (z+.5f)*CELL}, p) <= R) fog[z][x] = 2;
    }
    void vision(int own) {
        for (int z = 0; z<G; z++)
            for (int x = 0; x<G; x++)
                if (fog[z][x] == 2) fog[z][x] = 1;
        for (auto&u : U)
            if (u.on && !wr(u.own, own)) see(u.p, SI[u.type]);
        for (auto&b : B)
            if (b.on && !wr(b.own, own)) see(b.p, SB[b.type]);
        for (auto&z : Z)
            if (z.typ == PW_SUPER && !wr(z.own, own)) see(z.p, PD[PW_SUPER].r+500);
    }
    int fogAt(V p) {
        int x = int(p.x/CELL), z = int(p.z/CELL);
        return in(x, z) ? fog[z][x] : 0;
    }
    bool fogB(const Bld&b) {
        int s = BD[b.type].size;
        for (int z = b.cz; z<b.cz+s; z++)
            for (int x = b.cx; x<b.cx+s; x++)
                if (in(x, z) && fog[z][x] == 2) return 1;
        return 0;
    }  // teren: 0 lad, 1 plytka woda, 2 glebia, 3 gora, 4 most (uklad z mapa.py)
    unsigned char nad[MAXG][MAXG];
    std::vector<V>GR_;
    bool wyspa = 0;  /* tryb 1 na jeziorze: kamienna wyspa i groble (klasa 4 na wodzie) */

    // ---------- Teren, uchwyty do obiektów i siatka pól ----------
    int ter(int x, int z) {return in(x, z) && nad[z][x] ? 4 : in(x, z) ? TK[map][z*G+x]-'0' : 3;}
    int terP(V p) {return ter(int(p.x/CELL), int(p.z/CELL));}
    float dh[MAXG/2+2][MAXG/2+2];  /* wyrownany teren pod budynkami: poprawka wysokosci w wezlach siatki 400 */
    float dhP(V p) {
        float x = std::max(0.f, std::min(S-1.f, p.x))/400, z = std::max(0.f, std::min(S-1.f, p.z))/400;
        int i = int(x), j = int(z);
        float u = x-i, v = z-j, a = dh[j][i], c = dh[j+1][i+1];
        if (u >= v) {
            float b = dh[j][i+1];
            return a+(b-a)*u+(c-b)*v;
        }
        float d = dh[j+1][i];
        return a+(d-a)*v+(c-d)*u;
    }
    float wys(V p) {return terP(p) == 4 ? 35 : wys0(p)+dhP(p);}
    float wys0(V p) {
        const short*h = HT[map];
        int n = G+1;
        float x = std::max(0.f, std::min(S-1.f, p.x))/CELL, z = std::max(0.f, std::min(S-1.f, p.z))/CELL;
        int i = int(x), j = int(z);
        float u = x-i, v = z-j, a = h[j*n+i], c = h[(j+1)*n+i+1];
        if (u >= v) {
            float b = h[j*n+i+1];
            return a+(b-a)*u+(c-b)*v;
        }
        float d = h[(j+1)*n+i];
        return a+(d-a)*v+(c-d)*u;
    }
    bool lad(V p, float r) {
        int x0 = int((p.x-r)/CELL), x1 = int((p.x+r)/CELL), z0 = int((p.z-r)/CELL), z1 = int((p.z+r)/CELL);
        for (int z = z0; z <= z1; z++)
            for (int x = x0; x <= x1; x++)
                if (ter(x, z)) return 0;
        return 1;
    }
    unsigned char blk[MAXG][MAXG];  // 1 drzewo, 2 budynek, 3 ruda, 4 mur, 5 brama, 9 przeszkoda
    short mur[MAXG][MAXG];  // numer budynku muru + 1
    int chO = -1;  // kto wlasnie idzie: swoim i sojusznikom bramy sa otwarte
    int pathBudget = 0;  // odnosniki: 0 brak; jednostka 1<<28|gen<<12|i ; budynek 2<<28|...
    static int ref(int k, int g, int i) {return k<<28|(g&0xFFFF)<<12|i;}
    int uref(int i) {return ref(1, U[i].gen, i);}
    int bref(int i) {return ref(2, B[i].gen, i);}
    Unit*gu(int r) {
        if (r>>28 != 1) return 0;
        size_t i = r&0xFFF;
        if (i >= U.size() || !U[i].on || (U[i].gen&0xFFFF) != ((r>>12)&0xFFFF)) return 0;
        return &U[i];
    }
    Bld*gb(int r) {
        if (r>>28 != 2) return 0;
        size_t i = r&0xFFF;
        if (i >= B.size() || !B[i].on || (B[i].gen&0xFFFF) != ((r>>12)&0xFFFF)) return 0;
        return &B[i];
    }
    Tree*gt(int r) {
        if (r>>28 != 3) return 0;
        size_t i = r&0xFFF;
        if (i >= T.size() || T[i].wood <= 0 || (T[i].gen&0xFFFF) != ((r>>12)&0xFFFF)) return 0;
        return &T[i];
    }
    int tref(int i) {return ref(3, T[i].gen, i);}
    bool tinfo(int r, V&p, int&own, float&rad) {
        if (auto*u = gu(r)) {
            p = u->p;
            own = u->own;
            rad = 40;
            return 1;
        }
        if (auto*b = gb(r)) {
            p = b->p;
            own = b->own;
            rad = BD[b->type].size*CELL*.5f;
            return 1;
        }
        if (auto*t = gt(r)) {
            p = t->p;
            own = -1;
            rad = 130;
            return 1;
        }
        return 0;
    }  // odleglosc od krawedzi celu (budynek = kwadrat)
    float edge(V a, int r) {
        V p;
        int o;
        float R;
        if (!tinfo(r, p, o, R)) return 1e9f;
        if (r>>28 != 2) return std::max(0.f, dist(a, p)-R);
        float dx = std::max(0.f, fabsf(a.x-p.x)-R), dz = std::max(0.f, fabsf(a.z-p.z)-R);
        return len(dx, dz);
    }
    bool in(int x, int z) {return x >= 0 && z >= 0 && x<G && z<G;}
    bool fr(int x, int z) {
        return in(x, z) && (!blk[z][x] || (blk[z][x] == 5 && chO >= 0 && mur[z][x] && !wr(B[mur[z][x]-1].own, chO)));
    }
    // pole wrogiego muru albo bramy: wojsko przebija sie przez nie, gdy nie ma innej drogi
    bool wrogiMur(int x, int z) {
        return in(x, z) && (blk[z][x] == 4 || blk[z][x] == 5) && mur[z][x] && chO >= 0 && wr(B[mur[z][x]-1].own, chO);
    }
    static bool szturm(const Unit&u) {return u.type != WORK && (u.own != NEU || u.fala);}
    bool jestMurem(int r) {
        Bld*b = gb(r);
        return b && murow(b->type);
    }
    void zwolnij(int i) {  // miejsce po zburzonym budynku
        Bld&b = B[i];
        if (!murow(b.type)) return mark(b.cx, b.cz, BD[b.type].size, 0);
        for (int z = std::max(0, b.cz-4); z<std::min(G, b.cz+8); z++)
            for (int x = std::max(0, b.cx-4); x<std::min(G, b.cx+8); x++)
                if (mur[z][x] == i+1) mur[z][x] = blk[z][x] = 0;
    }
    void ev(int k, V p, int a = 0, int b = 0) {if (E.size()<400)E.push_back({k, p, a, b});}
    void mark(int cx, int cz, int s, int v) {
        for (int z = cz; z<cz+s; z++)
            for (int x = cx; x<cx+s; x++)
                if (in(x, z)) blk[z][x] = v;
    }

    // ---------- Dodawanie budynków i jednostek ----------
    int addB(int own, int type, int cx, int cz) {
        int i = 0;
        while (i<(int)B.size() && B[i].on) i++;
        if (i == (int)B.size()) B.emplace_back();
        Bld&b = B[i];
        int g = b.gen+1;
        b = Bld();
        b.gen = g;
        b.on = 1;
        b.type = type;
        b.own = own;
        b.hp = b.maxhp = BD[type].hp+(own >= 0 && own<NEU ? BD[type].hp/100*pl[own].mo[M_MUR] : 0);
        b.cx = cx;
        b.cz = cz;
        if (type == DOM) b.var = pl[own].domN++%3;
        if (ogolny(type) && own >= 0 && own<np) {
            b.lvl = pl[own].lvlG[type], b.dod = pl[own].dodG[type];
            if (type == DOM && b.lvl) b.hp = b.maxhp *= 2;
        }
        int s = BD[type].size;
        b.p = {(cx+s*.5f)*CELL, (cz+s*.5f)*CELL};
        mark(cx, cz, s, 2);
        // oddzial, ktoremu budynek zajal miejsce, odsuwa sie w calosci
        for (auto&u : U)
            if (u.on && !fr(int(u.p.x/CELL), int(u.p.z/CELL))) u.p = freeNear(u.p, u.p);
        std::vector<int>od;
        for (auto&u : U)
            if (u.on && u.od && !u.tgt && u.own != NEU && (u.ord == IDLE || u.ord == MOVE || u.ord == AMOVE)) {
                V q = u.ord == IDLE ? u.home : u.goal;
                if (!fr(int(q.x/CELL), int(q.z/CELL)) && std::find(od.begin(), od.end(), u.od) == od.end())
                    od.push_back(u.od);
            }
        for (int o : od) {
            int f = -1;
            for (size_t k = 0; k<U.size() && f<0; k++)
                if (U[k].on && U[k].od == o) f = (int)k;
            auto id = sklad(f);
            V g{};
            for (int k : id) {
                V q = U[k].ord == IDLE ? U[k].home : U[k].goal;
                g.x += q.x/id.size();
                g.z += q.z/id.size();
            }
            rozkaz(id, U[f].ord == AMOVE ? AMOVE : MOVE, g);
        }
        return i;
    }
    float ulObr(int o, int) {
        if (o<0 || o >= np) return 1;
        const Player&p = pl[o];
        return p.fac == 1 ? 1+UND*p.ulv : 1.f;
    }  // ulepszenia obrazen z twierdzy
    float hart(int own, int t, bool zdr = 0) {
        return own >= 0 && own<np && t >= INF && t <= MAGE ? pl[own].fac == 1 ? (zdr ? HARTH : HARTD)
            : pl[own].fac == 3 ? (zdr ? ORKH : ORKS) : pl[own].fac == 2 ? BAGS : zdr ? 1.f : STAS : 1.f;
    }
    float premia(int own, int t, int k) {
        return own<0 || own >= NEU || t == WORK ? 1.f : 1+.01f*(pl[own].mo[k]+(t >= HERO0 ? pl[own].mo[M_BOH] : 0));
    }
    int addU(int own, int type, V p) {
        int i = 0;
        while (i<(int)U.size() && U[i].on) i++;
        if (i == (int)U.size()) {
            if (i >= 4000) return -1;
            U.emplace_back();
        }
        Unit&u = U[i];
        int g = u.gen+1;
        u = Unit();
        u.gen = g;
        u.on = 1;
        u.type = type;
        u.own = own;
        u.hp = u.maxhp = std::max(1, int(UD[type].hp*silaU(type)*hart(own, type, 1)*premia(own, type, M_ZDROW)));
        u.p = freeNear(p, p);
        u.goal = u.home = u.p;
        u.scan = rng.f();
        if (type >= HERO0 && own >= 0 && own<NEU) {
            const int hp = pl[own].hPoz[type-HERO0];  // polegly bohater wraca z tym poziomem, ktory mial
            for (int k = std::max(hp, pl[own].mo[M_POZ]); k-->0 && u.poz<POZH;) {
                u.xp = progX(type, u.poz++);
                u.hp = u.maxhp += int(u.maxhp*pozB(type)/(1+pozB(type)*(u.poz-1))+.5f);
            }
            u.xp = std::max(u.xp, pl[own].hXp[type-HERO0]);
        }
        return i;
    }
    V freeNear(V p, V from) {
        int cx = int(p.x/CELL), cz = int(p.z/CELL);
        if (fr(cx, cz)) return p;
        for (int r = 1; r<G; r++) {
            float bd = 1e18f;
            V b{};
            bool ok = 0;
            for (int z = cz-r; z <= cz+r; z++)
                for (int x = cx-r; x <= cx+r; x++) {
                    if (std::max(abs(x-cx), abs(z-cz)) != r || !fr(x, z)) continue;
                    V q{(x+.5f)*CELL, (z+.5f)*CELL};
                    float d = dist(q, from)+dist(q, p);
                    if (d<bd) bd = d, b = q, ok = 1;
                }
            if (ok) return b;
        }
        return p;
    }

    // ---------- Natura: drzewa, ruda, drogi i legowiska ----------
    void tree(float x, float z) {
        int cx = int(x/CELL), cz = int(z/CELL);
        if (!in(cx, cz) || cx<1 || cz<1 || cx>G-2 || cz>G-2 || blk[cz][cx] || ter(cx, cz)) return;
        if (odDrogi({x, z})<330 || wOsadzie({x, z}, 350)) return;
        for (auto&g : GR_)
            if (dist(g, {x, z})<560) return;
        for (auto&b : B)
            if (b.on && flaga(b.type) && dist(b.p, {x, z})<1700) return;
        for (auto&l : L)
            if (l.jas && dist(l.p, {x+500, z+500})<1300) return;
        for (auto&o : O)
            if (dist(o.p, {x, z})<900) return;
        for (int i = 0; i<np; i++)
            if (dist(pl[i].start, {x, z})<1500) return;
        blk[cz][cx] = 1;
        T.push_back({{(cx+.5f)*CELL, (cz+.5f)*CELL}, TWOOD, int(rng.n()%5), 0});
    }
    // ---------- Biomy i osady ----------
    enum{ORKOWY = 1, BAGNISTY, LESNY, CMENTARZ, OBOZOWY};
    static constexpr float OSR = 1200;  // promien palisady
    // biom w tym miejscu, 0 gdy zwykla ziemia mapy
    int biom(V p) const {
        for (int i = 0; i<NB_[map]; i++) {
            const float*q = KBI[map]+i*5;
            if (dist({q[0], q[1]}, p)<q[2]) return int(q[3]);
        }
        return 0;
    }
    bool wOsadzie(V p, float m) const {
        for (int i = 0; i<NB_[map]; i++) {
            const float*q = KBI[map]+i*5;
            if (q[4]>-9 && dist({q[0], q[1]}, p)<OSR+m) return 1;
        }
        return 0;
    }
    // osada: palisada z dwiema bramami (jedna od strony drogi), dwa budynki i wolna droga przez srodek
    void osady() {
        for (int i = 0; i<NB_[map]; i++) {
            const float*q = KBI[map]+i*5;
            if (q[4]<-9) continue;
            V c{q[0], q[1]};
            bool ork = int(q[3]) == ORKOWY;
            OS.push_back({c, q[4], ork});
            auto P0 = [&](float a, float r) {return V{c.x+sinD(a)*r, c.z+cosD(a)*r};};
            auto zajmij = [&](V p, int r) {
                int x = int(p.x/CELL), z = int(p.z/CELL);
                for (int b = -r; b <= r; b++)
                    for (int a = -r; a <= r; a++)
                        if (in(x+a, z+b)) blk[z+b][x+a] = 9;
            };
            for (int s = 0; s<2; s++)
                for (int k = 0; k<5; k++) {
                    float a = q[4]+s*3.14159f+.42f+.46f*(k+.5f);
                    V p = P0(a, OSR), t{cosD(a), -sinD(a)};
                    OZ.push_back({p, ork ? OZ_PALO : OZ_PAL, a, 1});
                    for (float u = -290; u <= 290; u += 40) zajmij({p.x+t.x*u, p.z+t.z*u}, 0);
                }
            V a = P0(q[4]+1.5708f, 660), b = P0(q[4]-1.5708f, 660);
            OZ.push_back({a, ork ? OZ_ORKD : OZ_CHATA, q[4]-1.5708f, ork ? .85f : .95f});
            OZ.push_back({b, ork ? OZ_POSAG : OZ_CHATA+1, q[4]+1.5708f, ork ? .8f : .62f});
            zajmij(a, 1);
            zajmij(b, 1);
            if (!ork) {
                V w = P0(q[4]+2.45f, 830);
                OZ.push_back({w, OZ_WIEZA, q[4], .5f});
                zajmij(w, 0);
            }
            for (int s = 0; s<4; s++)  // przy bramach
                OZ.push_back({P0(q[4]+(s>1 ? 3.14159f : 0)+(s&1 ? .37f : -.37f), OSR+40), ork ? 26 : 28, q[4], ork ? 2.1f : .8f});
            const int W0[2][6] = {{12, 15, 12, 15, 13, 11}, {27, 26, 27, 31, 26, 14}};
            for (int k = 0; k<6; k++) {
                int t = W0[ork][k];
                OZ.push_back({P0(q[4]+(k&1 ? 1.5708f : -1.5708f)+(k-2.5f)*.33f, k<2 ? 330.f : 960.f), t, k*1.3f,
                    t == 14 ? .4f : t == 11 ? 1.f : t>25 ? 1.9f : .65f});
            }
        }
    }
    void grove(V c, float R, int n) {
        for (int i = 0; i<n; i++) {
            float a = rng.r(0, 6.283f), r = R*sqrtf(rng.f());
            tree(c.x+cosD(a)*r, c.z+sinD(a)*r);
        }
    }
    void ore(V p) {
        int cx = int(p.x/CELL), cz = int(p.z/CELL);
        O.push_back({{(cx+.5f)*CELL, (cz+.5f)*CELL}, rng.r(0, 3), 1<<30});
        mark(cx-1, cz-1, 3, 3);
    }
    void drogi() {
        const float*q = KR[map];
        while (int n = int(*q)) {
            q++;
            std::vector<V>r;
            for (int i = 0; i<n; i++, q += 2) r.push_back({q[0], q[1]});
            R.push_back(r);
        }
    }
    float odDrogi(V p) {
        float b = 1e9f;
        for (auto&r : R)
            for (auto&q : r) b = std::min(b, dist(p, q));
        return b;
    }  // legowiska: kazde ma odbicia dla pozostalych graczy, zeby bylo uczciwie
    bool legOk(V p, bool j) {
        if (p.x<1400 || p.z<1400 || p.x>S-1400 || p.z>S-1400) return 0;
        for (int i = 0; i<np; i++)
            if (dist(p, pl[i].start)<5400) return 0;
        for (auto&o : O)
            if (dist(o.p, p)<2100) return 0;
        for (auto&b : B)
            if (b.on && flaga(b.type) && dist(b.p, p)<2600) return 0;
        for (auto&l : L)
            if (dist(l.p, p)<2300) return 0;
        if (wOsadzie(p, 1100)) return 0;
        if (!lad({p.x+(j ? 400.f : 0.f), p.z+(j ? 400.f : 0.f)}, j ? 1000.f : 500.f)) return 0;
        return !j || odDrogi({p.x+500, p.z+500})>950;
    }
    void legowisko(int typ, int ile, bool jas) {
        for (int pr = 0; pr<900; pr++) {
            V c{rng.r(.08f, .92f)*S, rng.r(.08f, .92f)*S};
            V q[GRM] = {c};
            float h = S*.5f;
            if (np == 2) q[1] = {S-c.x, S-c.z};
            else if (np == 4) q[1] = {S-c.x, c.z}, q[2] = {c.x, S-c.z}, q[3] = {S-c.x, S-c.z};
            else
                for (int k = 1; k<np; k++) {
                    float a = k*6.2831853f/np, x = c.x-h, z = c.z-h;
                    q[k] = {h+x*cosD(a)-z*sinD(a), h+x*sinD(a)+z*cosD(a)};
                }
            bool ok = 1;
            size_t n0 = L.size();
            for (int k = 0; k<(map == 4 ? 1 : np) && ok; k++) {
                ok = legOk(q[k], jas);
                if (ok) L.push_back({q[k], typ, ile, jas, 90});
            }
            if (!ok) {
                L.resize(n0);
                continue;
            }
            for (size_t k = n0; k<L.size(); k++) {
                gniazdo((int)k);
                for (int i = 0; i<ile; i++) stwor((int)k);
            }
            return;
        }
    }
    // srodek modelu; wylot patrzy na legowisko
    V jaskinia(const Leg&l) {return {(int(l.p.x/CELL)+3.5f)*CELL, (int(l.p.z/CELL)+3.5f)*CELL};}
    // budynek legowiska: jaskinia wilkow ma stale miejsce, reszta staje na najblizszym wolnym placu
    void gniazdo(int k) {
        int x0 = int(L[k].p.x/CELL), z0 = int(L[k].p.z/CELL), s = BD[GNI].size, bx = -1, bz = -1, bd = 1<<30;
        if (L[k].jas) bx = x0+1, bz = z0+1;
        else
            for (int dz = -10; dz <= 5; dz++)
                for (int dx = -10; dx <= 5; dx++) {
                    int d = (2*dx+s)*(2*dx+s)+(2*dz+s)*(2*dz+s);
                    if (d<64 || d >= bd) continue;
                    bool ok = 1;
                    for (int z = -1; z <= s && ok; z++)
                        for (int x = -1; x <= s && ok; x++) ok = in(x0+dx+x, z0+dz+z) && fr(x0+dx+x, z0+dz+z);
                    if (ok) bd = d, bx = x0+dx, bz = z0+dz;
                }
        if (bx<0) return;
        int b = addB(NEU, GNI, bx, bz);
        B[b].var = k;
        B[b].hp = B[b].maxhp = GNH[L[k].typ-WILK];
        L[k].gn = bref(b);
    }
    void stwor(int k) {
        Leg&l = L[k];
        int u = addU(NEU, l.typ, {l.p.x+rng.r(-260, 200), l.p.z+rng.r(-260, 200)});
        if (u >= 0) U[u].mine = k, U[u].home = U[u].p, U[u].work = rng.r(2, 12), U[u].dir = rng.r(0, 6.28f);
    }
    // ---------- Ognisty jaszczur: pilnuje zloz najdalszych od wszystkich obozow ----------
    static constexpr int OGNH = 2400, OGNN = 500;  // zdrowie, ruda dla pogromcy
    static constexpr float OGNS = 1.5f, OGNR = 240, OGNZ = 330;  // sila wobec zwyklego jaszczura, promien plomieni, zasieg
    bool pilnowane(V p) {
        for (auto&u : U)
            if (u.on && u.ogn == 1 && dist(u.home, p)<1700) return 1;
        return 0;
    }
    void jaszczury() {
        if (tryb == 2) return;
        std::vector<std::pair<float, int>>q;
        for (size_t k = 0; k<O.size(); k++) {
            float d = 1e9f;
            for (int i = 0; i<np; i++) d = std::min(d, dist(O[k].p, pl[i].start));
            bool zaj = 0;  // zloze w osadzie albo przy wiezy Xardasa ma juz swoja straz
            for (auto&b : B) zaj |= b.on && b.type == XAR && dist(b.p, O[k].p)<2200;
            if (d>6500 && !zaj && !wOsadzie(O[k].p, 900)) q.push_back({-d, (int)k});
        }
        std::sort(q.begin(), q.end());
        int n = 0;
        for (auto&x : q) {  // odbicia tego samego zloza sa rownie daleko: wszystkie dostaja straznika, zeby bylo uczciwie
            if (n >= std::max(1, np) || x.first>q[0].first*.92f) break;
            const V o = O[x.second].p;
            const float dx = S*.5f-o.x, dz = S*.5f-o.z, l = std::max(1.f, len(dx, dz));
            const V c = freeNear({o.x+dx/l*480, o.z+dz/l*480}, o);
            const int k = (int)L.size(), u = addU(NEU, JASZ, c);
            if (u<0) return;
            L.push_back({c, JASZ, 0, 0, 90});
            U[u].mine = k, U[u].ogn = 1, U[u].home = U[u].p, U[u].work = 5;
            U[u].hp = U[u].maxhp = OGNH;
            U[u].dir = atan2f(dx, dz);
            n++;
        }
    }
    static constexpr int ZOLH = 15000;  // bestia z kodu ZOLA: zdrowie i sila wobec trolla
    static constexpr float ZOLS = 4;
    int zola(int o) {  // staje przy twierdzy gracza, a bez twierdzy przy jego wojsku
        V p = pl[o].start;
        bool jest = 0;
        for (auto&b : B) if (!jest && b.on && b.own == o && b.type == HQ) p = b.p, jest = 1;
        for (auto&u : U) if (!jest && u.on && u.own == o) p = u.p, jest = 1;
        const float dx = S*.5f-p.x, dz = S*.5f-p.z, l = std::max(1.f, len(dx, dz));
        const int i = addU(o, TROLL, {p.x+dx/l*1500, p.z+dz/l*1500});
        if (i<0) return -1;
        U[i].ogn = 2;
        U[i].hp = U[i].maxhp = ZOLH;
        U[i].dir = atan2f(dx, dz);
        return i;
    }
    void natura() {
        static const int T0[4][3] = {{SCIER, ZEB, KRETO}, {KRETO, JASZ, SCIER}, {SCIER, JASZ, CIEN},
            {KRETO, ZEB, CIEN}};
        static const int WT[3] = {TOPI, WAZ, KRWIO}, WI[3] = {3, 2, 4};
        for (int i = 0; i<NL_[map]; i++) {
            const float*q = KL[map]+i*3;
            int t = int(q[2]);
            L.push_back({{q[0], q[1]}, WT[t], WI[t], 0, 90});
            gniazdo((int)L.size()-1);
            for (int k = 0; k<WI[t]; k++) stwor((int)L.size()-1);
        }
        if (map == 4) {
            static const int TK4[] = {WILK, WILK, WILK, WILK, SCIER, SCIER, SCIER, KRETO, KRETO, KRETO, ZEB, ZEB,
                JASZ, JASZ, CIEN, CIEN};
            for (int t : TK4) legowisko(t, t == CIEN ? 1 : t == ZEB || t == JASZ ? 3 : 4, 0);
            return;
        }
        legowisko(WILK, 4, 1);
        for (int t : T0[map<4 ? map : MW[map]&3]) legowisko(t, t == CIEN ? 1 : t == SCIER || t == KRETO ? 4 : 3, 0);
    }  // --- posterunki: flagi, ktore przejmuje sie wojskiem; daja strefe budowy i mozna z nich zrobic twierdze ---
    static constexpr float OZONE = 3600, FLR = 950, FLT = 10;
    // strefa budowy, zasieg i czas przejmowania, odstep w polach zostawiony na twierdze
    static constexpr int FLM = 5;
    static bool wPlacu(const Bld&b, int x, int z) {
        return b.type == FLA && x >= b.cx-3-1 && x<b.cx+7+1 && z >= b.cz-3-1 && z<b.cz+7+1;
    }

    // ---------- Posterunki, Wieża Xardasa, flagi i twierdze ----------
    void posterunki() {
        // pola, do ktorych da sie dojsc od pierwszego gracza
        std::vector<char>d(G*G, 0);
        std::vector<int>q;
        {
            int a = int(pl[0].start.z/CELL)*G+int(pl[0].start.x/CELL);
            d[a] = 1;
            q.push_back(a);
        }
        for (size_t i = 0; i<q.size(); i++) {
            int x = q[i]%G, z = q[i]/G;
            static const int X[4] = {1, -1, 0, 0}, Z4[4] = {0, 0, 1, -1};
            for (int k = 0; k<4; k++) {
                int a = x+X[k], b = z+Z4[k];
                if (in(a, b) && !d[b*G+a] && !blk[b][a]) {
                    d[b*G+a] = 1;
                    q.push_back(b*G+a);
                }
            }
        }
        struct Kand{int x, z; V p; float w;};
        std::vector<Kand>K;
        for (int z = 8; z<G-8; z++)
            for (int x = 8; x<G-8; x++) {
                V p{x*CELL*1.f, z*CELL*1.f};
                bool ok = 1;
                for (int i = 0; i<np; i++) ok &= dist(p, pl[i].start) >= 6000;
                for (auto&o : O) ok &= dist(p, o.p) >= 1500;
                if (!ok) continue;
                for (int b = z-6; b<z+6 && ok; b++)
                    for (int a = x-6; a<x+6 && ok; a++) ok = !ter(a, b) && !blk[b][a] && d[b*G+a];
                if (!ok) continue;
                float lo = 1e9f, hi = -1e9f;
                for (int b = -5; b <= 5; b++)
                    for (int a = -5; a <= 5; a++) {
                        float h = wys({p.x+a*CELL, p.z+b*CELL});
                        lo = std::min(lo, h);
                        hi = std::max(hi, h);
                    }
                if (hi-lo>170) continue;
                float r = 1e9f;
                for (auto&o : O) r = std::min(r, dist(p, o.p));
                K.push_back({x, z, p, (hi-lo)*8+std::max(0.f, r-2600)*.6f+std::max(0.f, 900-odDrogi(p))});
            }
        for (int i = 0; i<NF_[map]; i++) {
            const float*q = KF[map]+i*2;
            int x = int(q[0]/CELL)-2, z = int(q[1]/CELL)-2;
            bool ok = x>4 && z>4 && x<G-8 && z<G-8;
            for (int b = z-1; b<z+5 && ok; b++)
                for (int a = x-1; a<x+5 && ok; a++) ok = !ter(a, b) && !blk[b][a];
            if (ok) addB(NEU, FLA, x, z);
        }  // flagi z edytora
        auto daj = [&](auto cena) {
            int bi = -1;
            float bd = 1e9f;
            for (size_t i = 0; i<K.size(); i++) {
                bool ok = 1;
                for (auto&b : B) ok &= dist(b.p, K[i].p) >= (b.type == XAR ? 3800 : 5200);
                if (!ok) continue;
                float c = cena(K[i].p);
                if (c >= 1e8f) continue;
                c += K[i].w;
                if (c<bd) bd = c, bi = (int)i;
            }
            if (bi<0) return false;
            addB(NEU, FLA, K[bi].x-2, K[bi].z-2);
            return true;
        };
        if (!NF_[map])
            for (int i = 0; i<np; i++)
                daj([&](V p) {
                    float a = dist(p, pl[i].start), w = 1e9f;
                    for (int k = 0; k<np; k++)
                        if (k != i) w = std::min(w, dist(p, pl[k].start));
                    return w<a+900 ? 1e9f : fabsf(a-6800)*1.5f;
                });  // blizszy kazdemu graczowi
        // kazda flaga ma bryle rudy w zasiegu przyszlej twierdzy i kopalni: gdy brakuje, dostawiamy ja obok placu
        if (!NF_[map])
            for (int k = 0, n = map == 4 ? 4 : np == 2 ? 1 : np>4 ? np/2 : 2; k<n; k++)
                daj([&](V p) {
                    float a = 1e9f, b = 1e9f;
                    for (int i = 0; i<np; i++) {
                        float d = dist(p, pl[i].start);
                        if (d<a) b = a, a = d;
                        else b = std::min(b, d);
                    }
                    return (b-a)*1.5f;
                });  // sporne, po rowno od dwoch graczy
        for (size_t f = 0; f<B.size(); f++) {
            if (B[f].type != FLA) continue;
            V c = B[f].p;
            float r = 1e9f;
            for (auto&o : O) r = std::min(r, dist(o.p, c));
            if (r <= 2400) continue;
            int bx = -1, bz = 0;
            float bd = 1e9f;
            for (int z = int(c.z/CELL)-12; z <= int(c.z/CELL)+12; z++)
                for (int x = int(c.x/CELL)-12; x <= int(c.x/CELL)+12; x++) {
                    V p{(x+.5f)*CELL, (z+.5f)*CELL};
                    float e = dist(p, c);
                    if (e<1700 || e>2350 || x<6 || z<6 || x >= G-6 || z >= G-6) continue;
                    bool ok = 1;
                    for (int b = z-3; b <= z+3 && ok; b++)
                        for (int a = x-3; a <= x+3 && ok; a++) ok = !ter(a, b) && !blk[b][a] && d[b*G+a];
                    for (auto&b : B)
                        ok &= !wPlacu(b, x-2, z-2) && !wPlacu(b, x+2, z-2) && !wPlacu(b, x-2, z+2)
                            && !wPlacu(b, x+2, z+2);
                    if (!ok) continue;
                    float lo = 1e9f, hi = -1e9f;
                    for (int b = -2; b <= 2; b++)
                        for (int a = -2; a <= 2; a++) {
                            float h = wys({p.x+a*CELL, p.z+b*CELL});
                            lo = std::min(lo, h);
                            hi = std::max(hi, h);
                        }
                    float q = (hi-lo)*6+fabsf(e-2000)+std::max(0.f, 650-odDrogi(p))*2;
                    if (q<bd) bd = q, bx = x, bz = z;
                }
            if (bx >= 0) ore({(bx+.5f)*CELL, (bz+.5f)*CELL});
        }
    }  // wieza stoi na rownym, dostepnym miejscu najblizej srodka mapy, podobnie daleko od wszystkich graczy
    void grobla(V a, V b) {
        float L = dist(a, b);
        int n = std::max(1, (int)ceilf(L/400));
        for (int i = 0; i<n; i++) GR_.push_back({a.x+(b.x-a.x)*(i+.5f)/n, a.z+(b.z-a.z)*(i+.5f)/n});
        for (float t = 0; t <= L; t += 60) {
            V p{a.x+(b.x-a.x)*t/L, a.z+(b.z-a.z)*t/L};
            for (int k = -1; k <= 1; k++) {
                int x = int((p.x+(b.z-a.z)/L*k*110)/CELL), z = int((p.z-(b.x-a.x)/L*k*110)/CELL);
                if (in(x, z) && ter(x, z) && ter(x, z) != 3) nad[z][x] = 1, blk[z][x] = 0;
            }
        }
    }
    void zrobWyspe() {
        V c{floorf(S*.5f/CELL)*CELL, floorf(S*.5f/CELL)*CELL};
        int wo = 0, ws = 0;
        for (int z = -5; z<5; z++)
            for (int x = -5; x<5; x++) {
                int t = ter(int(c.x/CELL)+x, int(c.z/CELL)+z);
                ws++;
                wo += t == 1 || t == 2;
            }
        if (wo*10<ws*7) return;
        wyspa = 1;
        for (int k = 0; k<4; k++) {
            V d{k == 0 ? 1.f : k == 1 ? -1.f : 0.f, k == 2 ? 1.f : k == 3 ? -1.f : 0.f};
            float e = 800;
            while (e<S*.45f && terP({c.x+d.x*e, c.z+d.z*e})%3) e += 100;
            grobla({c.x+d.x*800, c.z+d.z*800}, {c.x+d.x*(e+100), c.z+d.z*(e+100)});
        }
        for (int z = -10; z<10; z++)
            for (int x = -10; x<10; x++) {
                float a = (x+.5f)*CELL, b = (z+.5f)*CELL;
                if (a*a+b*b<950*950) {
                    int X = int(c.x/CELL)+x, Z = int(c.z/CELL)+z;
                    nad[Z][X] = 1;
                    blk[Z][X] = 0;
                }
            }
    }
    void wieza() {
        xar = xarL = -1;
        xarT = 0;
        if (tryb != 1) return;
        zrobWyspe();
        std::vector<char>d(G*G, 0);
        std::vector<int>q;
        {
            int a = int(pl[0].start.z/CELL)*G+int(pl[0].start.x/CELL);
            d[a] = 1;
            q.push_back(a);
        }
        for (size_t i = 0; i<q.size(); i++) {
            int x = q[i]%G, z = q[i]/G;
            static const int X[4] = {1, -1, 0, 0}, Z4[4] = {0, 0, 1, -1};
            for (int k = 0; k<4; k++) {
                int a = x+X[k], b = z+Z4[k];
                if (in(a, b) && !d[b*G+a] && !blk[b][a]) {
                    d[b*G+a] = 1;
                    q.push_back(b*G+a);
                }
            }
        }
        int bx = -1, bz = 0;
        float bd = 1e9f;
        for (int pr = 0; pr<2 && bx<0; pr++)
            for (int z = 8; z<G-8; z++)
                for (int x = 8; x<G-8; x++) {
                    V p{x*CELL*1.f, z*CELL*1.f};
                    bool ok = 1;
                    for (auto&o : O) ok &= dist(p, o.p) >= 1200;
                    for (int b = z-(pr ? 3 : 5); b<z+(pr ? 3 : 5) && ok; b++)
                        for (int a = x-(pr ? 3 : 5); a<x+(pr ? 3 : 5) && ok; a++)
                            ok = !ter(a, b) && !blk[b][a] && d[b*G+a];
                    if (!ok) continue;
                    float lo = 1e9f, hi = -1e9f, a = 1e9f, c = 0;
                    for (int b = -3; b <= 3; b++)
                        for (int e = -3; e <= 3; e++) {
                            float h = wys({p.x+e*CELL, p.z+b*CELL});
                            lo = std::min(lo, h);
                            hi = std::max(hi, h);
                        }
                    for (int i = 0; i<np; i++) {
                        float e = dist(p, pl[i].start);
                        a = std::min(a, e);
                        c = std::max(c, e);
                    }
                    float w = dist(p, {S*.5f, S*.5f})+(c-a)*1.5f+(hi-lo)*6;
                    if (w<bd) bd = w, bx = x, bz = z;
                }
        if (wyspa) bx = bz = int(S*.5f/CELL);
        if (bx<0) return;
        xar = addB(NEU, XAR, bx-3, bz-3);
        V p = B[xar].p;
        xarL = (int)L.size();
        L.push_back({freeNear({p.x-900, p.z-900}, p), GOLEM, 0, 0, 90});
        for (int i = 0; i<5; i++) {
            float a = i*1.2566f+3.4f;
            int u = addU(NEU, i<3 ? GOLEM : DEMON, {p.x+sinD(a)*1050, p.z+cosD(a)*1050});
            if (u >= 0)
                U[u].mine = xarL, U[u].home = U[u].p, U[u].work = rng.r(2, 12), U[u].wz = i, U[u].hp = U[u].maxhp =
                    U[u].maxhp*(i<3 ? 12 : 8)/5;
        }
    }
    int straz() {
        int n = 0;
        for (auto&u : U) n += u.on && u.own == NEU && u.mine == xarL;
        return xarL<0 ? 0 : n;
    }
    void przejmij(Bld&b, int o) {
        int st = b.own;
        if (b.type == XAR) xarT = 0;
        b.own = o;
        b.zaj = 0;
        b.zajO = -1;
        b.sporny = 0;
        b.ul = -1;
        b.hasRally = 0;
        b.hp = b.maxhp;
        ev(EV_FLAGA, b.p, o, st);
    }
    // z posterunku powstaje kwatera glowna; miejsce wokol flagi jest dla niej zarezerwowane, wiec zawadzac moga tylko drzewa
    void flagi(float dt) {
        for (size_t i = 0; i<B.size(); i++) {
            Bld&b = B[i];
            if (!b.on || !flaga(b.type)) continue;
            bool xa = b.type == XAR;
            if (xa && b.own == NEU && straz()) continue;
            if (!xa && b.var && b.own == NEU && osadaZ((int)i)) continue;
            const float FR = xa ? XR : FLR, FC = xa ? 15 : FLT;
            int n[GRM] = {};
            for (auto&u : U)
                if (u.on && u.own<np && u.type != WORK && u.zycie <= 0 && !u.dom && dist(u.p, b.p)<FR) n[u.own]++;
            int k = -1, ile = 0;
            for (int o = 0; o<np; o++)
                if (n[o]) {
                    if (k<0) ile = 1;
                    else if (wr(k, o)) ile = 2;
                    if (k<0 || n[o]>n[k]) k = o;
                }
            if (ile == 1 && b.own<np && !wr(k, b.own)) k = b.own;
            b.sporny = ile>1;  // sojusznicy nie odbieraja sobie miejsc
            if (ile == 1 && k != b.own) {
                if (b.zajO != k) b.zajO = k, b.zaj = 0;
                if ((b.zaj += dt/FC) >= 1) przejmij(b, k);
            } else if ((ile<2 || k == b.own) && !b.sporny && b.zaj>0 && (b.zaj -= dt/FC) <= 0) b.zaj = 0, b.zajO = -1;
            if (xa && b.own<np && !b.sporny && b.zaj <= 0 && !wolna && (xarT += dt) >= XHOLD) {
                over = 1;
                winner = b.own;
                return;
            }
        }
    }
    void twierdza(int i) {
        int o = B[i].own, x = B[i].cx-3, z = B[i].cz-3;
        B[i].on = 0;
        mark(B[i].cx, B[i].cz, BD[FLA].size, 0);
        for (auto&t : T) {
            int a = int(t.p.x/CELL), b = int(t.p.z/CELL);
            if ((t.wood>0 || t.grow<1) && a >= x && a<x+10 && b >= z && b<z+10)
                cut(t, 9999, {(x+5)*CELL*1.f, (z+5)*CELL*1.f});
        }
        int k = addB(o, HQ, x, z);
        if (pl[o].fac<3) B[k].lvl = pl[o].ulv;
        if (pl[o].bezTw) pl[o].start = B[k].p;
        pl[o].bezTw = 0;
        recount(o);
        ev(EV_BUILT, B[k].p, o, HQ);
    }
    void init(int m, const int*fac, int human, unsigned seed, int difficulty = 1) {
        map = m;
        S = MS[m];
        G = S/CELL;
        np = MP[m];
        winner = -1;
        over = wolna = 0;
        time = 0;
        odN = 0;
        diff = difficulty;
        rng.s = seed|1;
        U.clear();
        B.clear();
        T.clear();
        O.clear();
        P.clear();
        E.clear();
        memset(blk, 0, sizeof blk);
        memset(mur, 0, sizeof mur);
        murP.clear();
        chO = -1;
        memset(nad, 0, sizeof nad);
        memset(dh, 0, sizeof dh);
        GR_.clear();
        wyspa = 0;
        for (int z = 0; z<G; z++)
            for (int x = 0; x<G; x++) {
                int t = ter(x, z);
                if (t == 2 || t == 3) blk[z][x] = 9;
            }
        memset(fog, 0, sizeof fog);
        memset(snO, 0, sizeof snO);
        V c{S*.5f, S*.5f};
        for (int i = 0; i <= NEU; i++) pl[i] = Player();
        L.clear();
        R.clear();
        Z.clear();
        KO_.clear();
        OS.clear();
        kolN = 0;
        kolT = 0;
        for (int i = 0; i<np; i++) {
            Player&p = pl[i];
            p.on = p.alive = tryb != 2 || !i || (ludzie>>i&1);
            p.fac = fac[i];
            p.human = i == human || (ludzie>>i&1);
            {
                int k = i;
                if (m == 4) {
                    static const int KR4[4] = {2, 3, 1, 0};
                    static bool za[4];
                    if (!i)
                        for (bool&b : za) b = 0;
                    k = KR4[fac[i]&3];
                    if (za[k])
                        for (k = 0; k<4 && (za[k] || [&]{for (int j = i+1; j<np; j++)if (KR4[fac[j]&3] == k)return 1;
                            return 0;}()); k++)
                            ;
                    if (k>3)
                        for (k = 0; za[k]; k++) ;
                    za[k] = 1;
                }
                p.start = {KS[m][k*2], KS[m][k*2+1]};
            }
            for (int k = 0; k<NMO; k++) p.mo[k] = moG[i && !(ludzie>>i&1)][k];  // premie kampanii maja wszyscy ludzie
            p.ore = STR+p.mo[M_STARTR];
            p.wood = STD+p.mo[M_STARTD];
            for (int k = 0; k<NPW; k++) p.pcd[k] = 0;
            p.wave = (diff == 0 ? 720 : diff == 1 ? 510 : 330)+rng.r(0, 60);
            p.chr = ((seed*2654435761u>>16)+i)%3;
            p.wave *= p.chr == NAPASTNIK ? .75f : p.chr == BUDOWNICZY ? 1.25f : 1.f;
            p.osT = rng.r(0, 60);
        }
        for (int i = 0; i<NO[m]; i++) ore({KO[m][i*2], KO[m][i*2+1]});
        drogi();
        OZ.clear();
        osady();
        wieza();
        posterunki();
        garnizony();
        natura();
        jaszczury();
        for (int i = 0; i<np; i++) {
            V s = pl[i].start;
            float dx = c.x-s.x, dz = c.z-s.z, l = len(dx, dz);
            dx /= l;
            dz /= l;
            grove({s.x+dz*3300+dx*400, s.z-dx*3300+dz*400}, 1000, 34);
            grove({s.x-dx*900-dz*3200, s.z-dz*900+dx*3200}, 900, 24);
        }
        for (int i = 0; i<NG_[m]; i++) {
            const float*q = KG[m]+i*3;
            grove({q[0], q[1]}, q[2], int(q[2]*q[2]/42000)+3);
        }
        int n = NG_[m] ? 0 : m == 4 ? 34 : np == 2 ? 9 : np>4 ? int(S*(S/4.2e7f)) : np*4;
        for (int i = 0; i<n; i++) {
            V g{rng.r(.1f, .9f)*S, rng.r(.1f, .9f)*S};
            bool ok = 1;
            for (int k = 0; k<np; k++)
                if (dist(g, pl[k].start)<3800) ok = 0;
            for (auto&l : L)
                if (dist(g, l.p)<900) ok = 0;
            if (ok) grove(g, rng.r(500, 1000), 14);
        }
        for (int i = 0; i<NB_[m] && !NG_[m]; i++) {  // las gestszy, na bagnie i cmentarzu pojedyncze drzewa
            const float*q = KBI[m]+i*5;
            int t = int(q[3]);
            if (t == LESNY)
                for (int k = 0; k<3; k++) grove({q[0]+cosD(k*2.09f)*q[2]*.5f, q[1]+sinD(k*2.09f)*q[2]*.5f}, 800, 15);
            else if (t == BAGNISTY || t == CMENTARZ) grove({q[0], q[1]}, q[2]*.8f, t == BAGNISTY ? 12 : 8);
        }
        for (int i = 0; i<np; i++) {
            if (!pl[i].alive) continue;
            V s = pl[i].start;
            addB(i, HQ, int(s.x/CELL)-5, int(s.z/CELL)-5);
            float dx = c.x-s.x, dz = c.z-s.z, l = len(dx, dz);
            for (int k = 0; k<3; k++) addU(i, WORK, {s.x+dx/l*1500+(k-1)*160, s.z+dz/l*1500});
            oddzial(i, INF, {s.x+dx/l*1800, s.z+dz/l*1800});
            const int*mo = pl[i].mo;
            for (int k = 0; k<mo[M_PIECH]+mo[M_LUCZ]+mo[M_GOL]; k++) {
                float b = (k+1)/2*(k%2 ? 650.f : -650.f);
                if (!k) b = 650;
                oddzial(i, k<mo[M_PIECH] ? INF : k<mo[M_PIECH]+mo[M_LUCZ] ? ARCH : GOLEM,
                    {s.x+dx/l*2300-dz/l*b, s.z+dz/l*2300+dx/l*b});
            }
            recount(i);
        }
        faP.clear();
        falaN = 0;
        falaT = 150;
        zadT = zadK = zadN = 0;
        zadC = ZAD1;
        zadF = -1;
        if (tryb == 2) {
            int lu = 0;
            for (int i = 0; i<np; i++)
                if (pl[i].alive) lu = i+1;
                else faP.push_back(pl[i].start);
            if (faP.empty()) {  // kazde miejsce ma gracza: fale ida z rogow najdalszych od wszystkich
                static std::vector<unsigned char>w;
                zadZasieg(pl[0].start, w);
                float bd = 0;
                V b{S*.5f, S*.5f};
                for (int z = 4; z<G-4; z += 3)
                    for (int x = 4; x<G-4; x += 3) {
                        if (!w[z*G+x]) continue;
                        V q{(x+.5f)*CELL, (z+.5f)*CELL};
                        float d = 1e9f;
                        for (int i = 0; i<np; i++) d = std::min(d, dist(q, pl[i].start));
                        if (d>bd) bd = d, b = q;
                    }
                faP.push_back(b);
                V c{S-b.x, S-b.z};
                int x = int(c.x/CELL), z = int(c.z/CELL);
                bool ok = in(x, z) && w[z*G+x];
                for (int i = 0; i<np; i++) ok &= dist(c, pl[i].start)>bd*.7f;
                if (ok) faP.push_back(c);
            }
            falaL = (int)L.size();
            L.push_back({faP[0], KRETO, 0, 0, 90});
            np = lu;
        }
        ozdoby();
    }

    // ---------- Populacja, wymagania i ulepszenia ----------
    void recount(int i) {
        int c = 0;
        float p = 0;
        for (auto&b : B)
            if (b.on && b.own == i) c += b.type == HQ ? 20 : b.type == DOM ? (b.lvl ? DOMP*3 : DOMP) : 0;
        for (auto&u : U)
            if (u.on && u.own == i && u.zycie <= 0 && u.type != ELITA && u.type != WORK && !u.dom && u.ogn != 2) p += popW(pl[i].fac, u.type);
        c += pl[i].mo[M_POP];
        /* gracz najwyzej 300, komputer MAXP */
        pl[i].cap = pl[i].human ? std::min(c+pl[i].capB, LIMP) : std::min(c, MAXP)+pl[i].capB;
        pl[i].pop = (int)ceilf(p-.01f);
    }
    int qpop(int i) {
        int n = 0;
        for (auto&b : B)
            if (b.on && b.own == i)
                for (auto&j : b.q) n += popS(j.type)+(j.type == SATUR ? popS(LEE) : 0);
        return n;
    }
    int count(int own, int type, bool bld) {
        int n = 0;
        if (bld) {
            for (auto&b : B) n += b.on && b.own == own && b.type == type;
        } else
            for (auto&u : U) n += u.on && u.own == own && u.type == type;
        return n;
    }
    int prod(int own, int t) {
        int f = UD[t].from;
        return (f == KOS || f == MAG) && pl[own].fac == 3 ? HQ : f;
    }  // orkowie: kwatera = koszary i chata szamanow
    bool has(int own, int b) {return count(own, b, 1)>0;}
    // ---------- Mury twierdzy: pierscien tuz za kolem budowy, szesc bram, przy kazdej dwie baszty ----------
    static constexpr float MURR = 4990;
    static const int MURN = 54, MURK = 1200, MURD = 900;  // odcinki, koszt calosci: ruda i drewno
    static constexpr float MURC = 50;  // czas budowy calosci
    template<class F>void polaMuru(int t, V p, float a, F f) {
        V n{sinD(a), cosD(a)}, k{cosD(a), -sinD(a)};
        if (t == BAS) {
            for (float u = -150; u <= 150; u += 75)
                for (float v = -150; v <= 150; v += 75) f(int((p.x+k.x*u+n.x*v)/CELL), int((p.z+k.z*u+n.z*v)/CELL));
        } else
            for (float u = -300; u <= 300; u += 40)
                for (float v = -50; v <= 60; v += 55) f(int((p.x+k.x*u+n.x*v)/CELL), int((p.z+k.z*u+n.z*v)/CELL));
    }
    // Trasa muru: 54 wierzcholki wokol twierdzy. Kazdy moze odsunac sie od okregu, zeby ominac flagi, rude, osady i budynki;
    // programowanie dynamiczne wybiera najtansza zamknieta linie. Pol zajetych przez skaly i budynki i tak nikt nie przejdzie.
    // zaplanowana czesc muru; b: stojacy budynek albo 0; z: domkniecie rogu ze wspolnym obrysem twierdzy z; pom: lezy w kole
    // zaprzyjaznionej twierdzy z murami, wiec sie jej nie stawia
    struct MurP{int hq, t; V p; float a; int var, b, z = 0, pom = 0;};
    std::vector<MurP>murP;
    bool polMur(int x, int z) {return in(x, z) && blk[z][x] <= 1;}
    template<class F>void przejscie(const MurP&b, F f) {  // wolne pole po obu stronach bramy
        for (int u = -200; u <= 200; u += 100)
            for (int v = -600; v <= 600; v += 100)
                f(int((b.p.x+cosD(b.a)*u+sinD(b.a)*v)/CELL), int((b.p.z-sinD(b.a)*u+cosD(b.a)*v)/CELL));
    }
    // czesc muru wchodzi na stojacy mur wrogiej twierdzy albo zastawia przejscie przez jej brame: takiej sie nie stawia
    bool nachodzi(const MurP&m) {
        int cx[160], cz[160], n = 0;
        auto wez = [&](int x, int z) {if (n<160) cx[n] = x, cz[n++] = z;};
        polaMuru(m.t, m.p, m.a, wez);
        if (m.t == BRA) przejscie(m, wez);
        for (auto&q : murP) {
            if (q.hq == m.hq || dist(q.p, m.p)>1400 || !gb(q.b) || !gb(m.hq) || !wr(gb(q.b)->own, gb(m.hq)->own)) continue;
            bool tak = 0;
            auto pole = [&](int x, int z) {for (int i = 0; i<n && !tak; i++) tak = cx[i] == x && cz[i] == z;};
            polaMuru(q.t, q.p, q.a, pole);
            if (q.t == BRA) przejscie(q, pole);
            if (tak) return 1;
        }
        return 0;
    }
    void planMuru(int h) {
        // Mur zostaje po swojej stronie linii w polowie drogi do twierdzy wroga i omija jego stojace mury,
        // wiec oba pierscienie sa cale, a miedzy nimi zostaje przejscie szerokosci okolo ODSM.
        static const int NR = 32, NS = 25, SK = 3;
        static constexpr float ODSM = 1100;
        const V c = B[h].p;
        const int r0 = bref(h);
        const float a0 = atan2f(S*.5f-c.x, S*.5f-c.z), K = 6.28319f/MURN;
        auto pkt = [&](int k, int r) {
            float a = a0+(k-.5f)*K, R = MURR+(r-NS)*150;
            return V{c.x+sinD(a)*R, c.z+cosD(a)*R};
        };
        std::vector<int>fl;
        std::vector<V>wrg, wrm, fz;  // wrogie twierdze, stojace kawalki ich murow, flagi na przyszle twierdze wroga
        for (size_t i = 0; i<B.size(); i++) {
            const Bld&b = B[i];
            if (!b.on || dist(b.p, c)>13000) continue;
            if (flaga(b.type) || b.type == HQ) fl.push_back((int)i);
            if (b.type == FLA && !b.var && (b.own<0 || b.own >= np || wr(b.own, B[h].own))) fz.push_back(b.p);
            if (b.own<0 || !wr(b.own, B[h].own)) continue;
            if (b.type == HQ) wrg.push_back(b.p);
            if (murow(b.type) && dist(b.p, c)<7500) wrm.push_back(b.p);
        }
        auto kosztP = [&](V p) {
            int x = int(floorf(p.x/CELL)), z = int(floorf(p.z/CELL));
            if (!in(x, z)) return 0.f;
            float w = blk[z][x] == 2 ? 12.f : blk[z][x] == 3 ? 6.f : blk[z][x] == 4 || blk[z][x] == 5 ? 4.f : blk[z][x] == 9 ? .5f : 0.f;
            bool przy = 0;  // mur nie przylega do budynku, gdy moze przejsc dalej
            for (int b = -2; b <= 2 && w<12; b++)
                for (int a = -2; a <= 2; a++) przy |= in(x+a, z+b) && blk[z+b][x+a] == 2;
            if (przy) w += 5;
            for (int i : fl)
                if (dist(B[i].p, p)<(B[i].type == HQ ? 1700.f : 1000.f)) w += 40;
            for (V e : fz)
                if (dist(p, e)<2650) w += 300;
            const float d = dist(p, c);
            for (V e : wrg)
                if (dist(p, e)-d<ODSM) w += 1000;
            for (V e : wrm)
                if (float q = dist(p, e); q<ODSM) w += q<450 ? 1e5f : q<750 ? 5000 : 1000;
            for (auto&o : OS)
                if (dist(o.p, p)<OSR+250) w += 40;
            for (auto&o : O)
                if (dist(o.p, p)<450) w += 6;
            return w;
        };
        std::vector<float>kr(MURN*NR*(2*SK+1), 1e9f);
        for (int k = 0; k<MURN; k++)
            for (int r = 0; r<NR; r++)
                for (int d = -SK; d <= SK; d++) {
                    int q = r+d;
                    if (q<0 || q >= NR) continue;
                    V a = pkt(k, r), b = pkt(k+1, q);
                    float w = fabsf(float(q-NS))+1.5f*abs(d);
                    for (int i = 0; i<6; i++) w += kosztP({a.x+(b.x-a.x)*i/6, a.z+(b.z-a.z)*i/6});
                    kr[(k*NR+r)*(2*SK+1)+d+SK] = w;
                }
        std::vector<int>naj(MURN+1, NS);
        float nk = 1e18f;
        for (int s0 = 0; s0<NR; s0++) {
            std::vector<float>w(NR, 1e9f);
            std::vector<int>od((MURN+1)*NR, 0);
            w[s0] = 0;
            for (int k = 0; k<MURN; k++) {
                std::vector<float>v(NR, 1e9f);
                for (int r = 0; r<NR; r++)
                    for (int d = -SK; d <= SK; d++) {
                        int q = r+d;
                        if (q<0 || q >= NR) continue;
                        float e = w[r]+kr[(k*NR+r)*(2*SK+1)+d+SK];
                        if (e<v[q]) v[q] = e, od[(k+1)*NR+q] = r;
                    }
                w = v;
            }
            if (w[s0]<nk) {
                nk = w[s0];
                for (int k = MURN, r = s0; k >= 0; k--) naj[k] = r, r = od[k*NR+r];
            }
        }
        std::vector<V>pw;  // rogi pierscienia; blisko twierdzy sa gesto, wiec czesc wypada
        for (int k = 0; k<MURN; k++) {
            V q = pkt(k, naj[k]);
            if (pw.empty() || dist(pw.back(), q)>380) pw.push_back(q);
        }
        if (pw.size()>8 && dist(pw.back(), pw[0])<380) pw.pop_back();
        const int N = (int)pw.size();
        // bramy: w kazdej szostej czesci pierscienia najblizszy srodkowi odcinek z wolnym przejsciem po obu stronach
        std::vector<char>br(N, 0);
        auto odc = [&](int k, V&p, float&a, float&l) {
            V u = pw[k], v = pw[(k+1)%N];
            l = dist(u, v);
            p = {(u.x+v.x)*.5f, (u.z+v.z)*.5f};
            a = atan2f(-(v.z-u.z), v.x-u.x);  // na zewnatrz
        };
        for (int g = 0; g<6; g++)
            for (int q = 0; q<N/6; q++) {
                int k = (g*N/6+(q&1 ? (q+1)/2 : -q/2)+N)%N;
                V p;
                float a, l;
                odc(k, p, a, l);
                bool ok = l<680 && !br[(k+1)%N] && !br[(k+N-1)%N];
                V n{sinD(a), cosD(a)}, t{cosD(a), -sinD(a)};
                for (int u = -1; u<2; u++)
                    for (int v = -4; v<5; v++) {
                        V e{p.x+t.x*u*180+n.x*v*150, p.z+t.z*u*180+n.z*v*150};
                        ok = ok && polMur(int(floorf(e.x/CELL)), int(floorf(e.z/CELL)));
                    }
                ok = ok && !nachodzi({r0, BRA, p, a, 0, 0});  // brama z basztami omija mury sasiedniej twierdzy
                for (int s = -1; s<2; s += 2)
                    ok = ok && !nachodzi({r0, BAS, {p.x+t.x*s*590-n.x*70, p.z+t.z*s*590-n.z*70}, a, 0, 0});
                if (!ok) continue;
                br[k] = 1;
                break;
            }
        for (int k = 0; k<N; k++) {
            V p;
            float a, l;
            odc(k, p, a, l);
            V n{sinD(a), cosD(a)}, t{cosD(a), -sinD(a)};
            if (br[k]) {
                murP.push_back({r0, BRA, p, a, 0, 0});
                for (int s = -1; s<2; s += 2)
                    murP.push_back({r0, BAS, {p.x+t.x*s*590-n.x*70, p.z+t.z*s*590-n.z*70}, a, 0, 0});
            }
            int m = br[k] ? 0 : std::max(1, (int)ceilf((l-30)/600));
            for (int i = 0; i<m; i++) {
                float u = m<2 ? 0 : -l*.5f+300+(l-600)*i/(m-1);
                murP.push_back({r0, MUR, {p.x+t.x*u, p.z+t.z*u}, a, i == 0 && k%3 == 2, 0});
            }
            if (br[k] && l>600)  // skosna brama: krotki mur domyka rogi
                for (int s = -1; s<2; s += 2)
                    murP.push_back({r0, MUR, {p.x+t.x*s*l*.5f, p.z+t.z*s*l*.5f}, a, 0, 0});
        }
        for (size_t i = 0; i<murP.size();) {  // poza mapa i w skalach nie ma czego stawiac
            int w = 0;
            if (murP[i].hq == r0) polaMuru(murP[i].t, murP[i].p, murP[i].a, [&](int x, int z) {w += polMur(x, z);});
            else w = 1;
            if (w) i++;
            else murP.erase(murP.begin()+i);
        }
    }
    // czy punkt lezy wewnatrz zaplanowanego pierscienia twierdzy y
    bool wPierscieniu(int y, V p) {
        Bld*b = gb(y);
        if (!b) return 0;
        float a = atan2f(p.x-b->p.x, p.z-b->p.z), naj = 9, R = MURR;
        for (auto&m : murP) {
            if (m.hq != y || m.z || m.t == BAS) continue;
            float c = atan2f(m.p.x-b->p.x, m.p.z-b->p.z)-a;
            c = fabsf(c>3.14159f ? c-6.28319f : c<-3.14159f ? c+6.28319f : c);
            if (c >= naj) continue;
            naj = c;
            float n = sinD(m.a)*sinD(a)+cosD(m.a)*cosD(a);
            R = c<.12f && n>.3f ? ((m.p.x-b->p.x)*sinD(m.a)+(m.p.z-b->p.z)*cosD(m.a))/n : MURR;
        }
        return dist(p, b->p)<R;
    }
    void rozbierz(int r) {
        if (Bld*b = gb(r)) b->on = 0, zwolnij(int(b-&B[0]));
    }
    // Wspolny obrys: mury zaprzyjaznionych twierdz znikaja tam, gdzie ich kola nachodza na siebie, a na przecieciach
    // odcinki dosuwaja sie do rogu. Zwraca liczbe czesci sprzed dodania nowych rogow.
    size_t wspolnyObrys() {
        std::vector<int>H;
        for (auto&m : murP)
            if (std::find(H.begin(), H.end(), m.hq) == H.end()) H.push_back(m.hq);
        const size_t n = murP.size();
        for (auto&m : murP) m.pom = 0;
        std::vector<MurP>nowe;
        for (int x : H)
            for (int y : H) {
                Bld*bx = gb(x), *by = gb(y);
                if (x == y || !bx || !by || wr(bx->own, by->own) || dist(bx->p, by->p)>2*MURR+3000) continue;
                auto odcinek = [&](const MurP&m) {  // 0: caly na zewnatrz, 1: przeciety albo wewnatrz
                    V k{cosD(m.a), -sinD(m.a)};
                    auto pkt = [&](float u) {return V{m.p.x+k.x*u, m.p.z+k.z*u};};
                    bool a = wPierscieniu(y, pkt(-300)), b = wPierscieniu(y, pkt(300));
                    if (!a && !b && m.t == MUR) return 0;
                    if (a && b) return 1;
                    MurP r = m;
                    r.t = MUR, r.b = r.pom = r.var = 0, r.z = y;
                    if (a != b) {
                        float zew = a ? 300 : -300, wew = -zew;
                        for (int i = 0; i<12; i++) {
                            float s = (zew+wew)*.5f;
                            (wPierscieniu(y, pkt(s)) ? wew : zew) = s;
                        }
                        r.p = pkt(zew+(a ? 280 : -280));
                    }
                    nowe.push_back(r);
                    return 1;
                };
                for (size_t i = 0; i<n; i++) {
                    MurP&m = murP[i];
                    if (m.hq != x || m.z || m.t == BAS) continue;
                    if (m.t == MUR) {
                        m.pom |= odcinek(m);
                        continue;
                    }
                    bool w = 0;  // brama razem z basztami i wolnym przejsciem musi zmiescic sie poza cudzym kolem
                    for (int u = -900; u <= 900; u += 300)
                        for (int v = -600; v <= 600; v += 300)
                            w |= wPierscieniu(y, {m.p.x+cosD(m.a)*u+sinD(m.a)*v, m.p.z-sinD(m.a)*u+cosD(m.a)*v});
                    if (!w) continue;
                    m.pom = 1;
                    odcinek(m);
                    for (auto&q : murP)
                        if (q.hq == x && q.t == BAS && dist(q.p, m.p)<650) q.pom = 1;
                }
            }
        for (auto&r : nowe) {
            bool jest = 0;
            for (auto&m : murP) jest |= m.hq == r.hq && m.z && dist(m.p, r.p)<30;
            if (!jest) murP.push_back(r);
        }
        for (auto&m : murP)
            if (m.z)
                for (int y : H)
                    if (y != m.hq && y != m.z && gb(y) && gb(m.hq) && !wr(gb(y)->own, gb(m.hq)->own) && wPierscieniu(y, m.p)) m.pom = 1;
        for (auto&m : murP)
            if (m.pom) rozbierz(m.b), m.b = 0;
        return n;
    }
    void murKoszt(int h, int&r, int&d) {
        int c = 0, b = 0, q = bref(h);
        for (auto&m : murP)
            if (m.hq == q) c++, b += !m.pom && !gb(m.b) && !nachodzi(m);
        if (!c) b = c = 1;
        r = (MURK*b+c-1)/c;
        d = (MURD*b+c-1)/c;
    }
    static constexpr float MURSP = 2500, MURSC = 10;  // samoczynna odbudowa: promien bez wrogow, sekundy na odcinek
    bool spokojnie(V p, int o) {
        for (auto&u : U)
            if (u.on && u.own<np && wr(u.own, o) && dist(u.p, p)<MURSP) return 0;
        return 1;
    }
    void budujMury(int h, bool sam = 0) {  // sam: jeden brakujacy odcinek, za darmo i tylko z dala od wrogow
        const int q = bref(h);
        const V c = B[h].p;
        bool byl = 0;
        for (auto&m : murP) byl |= m.hq == q;
        if (!byl && sam) return;
        if (!byl) planMuru(h);
        const size_t stare = wspolnyObrys();
        bool dosc = 0;
        for (int bramy = 1; bramy >= 0; bramy--)  // najpierw bramy, zeby zaden mur nie zajal przejscia
            for (size_t j = 0; j<murP.size(); j++) {
                MurP&m = murP[j];
                if (dosc || (m.hq != q && (sam || j<stare)) || m.pom || !gb(m.hq) || gb(m.b) || (m.t == BRA) != bramy || nachodzi(m)) continue;
                const int o = gb(m.hq)->own;
                if (sam && !spokojnie(m.p, o)) continue;
                dosc = sam;
                int i = 0;
                while (i<(int)B.size() && B[i].on) i++;
                if (i >= 4000) return;
                if (i == (int)B.size()) B.emplace_back();
                Bld&b = B[i];
                int g = b.gen+1;
                b = Bld();
                b.gen = g;
                b.on = 1;
                b.type = m.t;
                b.own = o;
                b.hp = b.maxhp = BD[m.t].hp+BD[m.t].hp/100*pl[o].mo[M_MUR];
                if (sam) b.hp = b.maxhp/3;  // reszte zdrowia odzyska z czasem
                b.p = m.p;
                b.cx = int(floorf(m.p.x/CELL))-1;
                b.cz = int(floorf(m.p.z/CELL))-1;
                b.kat = m.a;
                b.hq = m.hq;
                b.var = m.var;
                m.b = bref(i);
                polaMuru(m.t, m.p, m.a, [&](int x, int z) {
                    if (!polMur(x, z)) return;
                    blk[z][x] = m.t == BRA ? 5 : 4;
                    mur[z][x] = short(i+1);
                });
            }
        for (auto&m : murP)  // pola po rozebranych odcinkach zajmuja sasiednie, ktore dalej na nich stoja
            if (Bld*b = gb(m.b)) {
                int i = int(b-&B[0]);
                polaMuru(m.t, m.p, m.a, [&](int x, int z) {if (polMur(x, z)) blk[z][x] = m.t == BRA ? 5 : 4, mur[z][x] = short(i+1);});
            }
        for (auto&t : T) {
            int x = int(t.p.x/CELL), z = int(t.p.z/CELL);
            if ((t.wood>0 || t.grow<1) && in(x, z) && mur[z][x]) {
                int m = mur[z][x], v = blk[z][x];
                cut(t, 9999, c);
                mur[z][x] = short(m), blk[z][x] = v;  // sciete drzewo zwalnia pole, ale stoi tu juz mur
            }
        }
        for (auto&u : U) {
            if (!u.on) continue;
            chO = u.own;
            if (!fr(int(u.p.x/CELL), int(u.p.z/CELL))) u.p = freeNear(u.p, u.p), u.path.clear();
        }
        chO = -1;
    }
    bool stawMury(int own, int h) {
        if (BEZM || pl[own].fac == 3) return 0;  // twierdzy orkow bronia wojownicy, nie mury
        if (h<0 || h >= (int)B.size() || !B[h].on || B[h].own != own || B[h].type != HQ || !pl[own].alive || B[h].murT >= 0) return 0;
        int r, d;
        murKoszt(h, r, d);
        if (r+d <= 0) return 0;
        Player&p = pl[own];
        if (p.ore<r || p.wood<d) {
            ev(EV_NOMONEY, p.start, own);
            return 0;
        }
        p.ore -= r;
        p.wood -= d;
        B[h].murT = 0;
        B[h].mcd = std::max(8.f, MURC*r/MURK);
        return 1;
    }
    // ---------- odcinek muru zamieniony w brame: oba sasiednie odcinki w ciagu staja sie basztami ----------
    static const int BRMR = 120, BRMD = 100;  // koszt: ruda i drewno
    // 0: mozna, 1: brak odcinkow muru po obu stronach, 2: przejscie zastawione, 3: to nie jest wlasny mur; m: srodek, lewy, prawy
    int mozeBrama(int own, int i, int m[3]) {
        if (i<0 || i >= (int)B.size() || !B[i].on || B[i].type != MUR || B[i].own != own) return 3;
        const int r = bref(i);
        m[0] = m[1] = m[2] = -1;
        for (size_t j = 0; j<murP.size(); j++) if (murP[j].b == r) m[0] = (int)j;
        if (m[0]<0) return 3;
        const MurP s = murP[m[0]];
        const V n{sinD(s.a), cosD(s.a)}, t{cosD(s.a), -sinD(s.a)};
        float naj[2] = {1e9f, 1e9f};
        for (size_t j = 0; j<murP.size(); j++) {
            const MurP&q = murP[j];
            const Bld*b = gb(q.b);
            if ((int)j == m[0] || !b || b->own != own || q.hq != s.hq) continue;
            const float x = (q.p.x-s.p.x)*t.x+(q.p.z-s.p.z)*t.z, y = (q.p.x-s.p.x)*n.x+(q.p.z-s.p.z)*n.z;
            if (fabsf(x)>760 || fabsf(y)>420) continue;
            if (fabsf(x)<440) return 1;  // krotki odcinek na zakladke: brama by go zasypala
            const int k = x>0;
            if (q.t == BAS) m[1+k] = -2;  // baszta juz tam stoi
            else if (m[1+k] != -2 && q.t == MUR && fabsf(x)<naj[k] && sinD(q.a)*n.x+cosD(q.a)*n.z>.6f) naj[k] = fabsf(x), m[1+k] = (int)j;
        }
        if (m[1] == -1 || m[2] == -1) return 1;
        const MurP g{s.hq, BRA, s.p, s.a, 0, 0};
        for (int u = -1; u<2; u++)
            for (int v = -4; v<5; v++) {
                V e{s.p.x+t.x*u*180+n.x*v*150, s.p.z+t.z*u*180+n.z*v*150};
                const int x = int(floorf(e.x/CELL)), z = int(floorf(e.z/CELL));
                bool swoj = 0;
                if (in(x, z) && mur[z][x]) for (int k = 0; k<3; k++) swoj |= m[k] >= 0 && mur[z][x]-1 == (murP[m[k]].b&0xFFF);
                if (!swoj && !polMur(x, z)) return 2;
            }
        return nachodzi(g) ? 2 : 0;
    }
    bool wBrame(int own, int i) {
        int m[3];
        if (own<0 || own >= np || BEZM || !pl[own].alive || mozeBrama(own, i, m)) return 0;
        Player&p = pl[own];
        if (p.ore<BRMR || p.wood<BRMD) {
            ev(EV_NOMONEY, p.start, own);
            return 0;
        }
        p.ore -= BRMR;
        p.wood -= BRMD;
        for (int k = 0; k<3; k++) {
            if (m[k]<0) continue;
            MurP&q = murP[m[k]];
            const int j = q.b&0xFFF;
            const float zd = B[j].hp/(float)B[j].maxhp;  // uszkodzony mur daje tak samo uszkodzona brame
            std::vector<std::pair<int, int>>pola;
            for (int z = std::max(0, B[j].cz-4); z<std::min(G, B[j].cz+8); z++)
                for (int x = std::max(0, B[j].cx-4); x<std::min(G, B[j].cx+8); x++)
                    if (mur[z][x] == j+1) pola.push_back({x, z});
            const Bld s = B[j];
            Bld&b = B[j];
            b = Bld();
            b.gen = s.gen+1;
            b.on = 1;
            b.type = q.t = k ? BAS : BRA;
            b.own = own;
            b.hp = b.maxhp = BD[b.type].hp+BD[b.type].hp/100*p.mo[M_MUR];
            b.hp = std::max(1, int(b.maxhp*zd));
            if (k) q.p = {q.p.x-sinD(q.a)*70, q.p.z-cosD(q.a)*70};
            b.p = q.p;
            b.cx = int(floorf(b.p.x/CELL))-1;
            b.cz = int(floorf(b.p.z/CELL))-1;
            b.kat = q.a;
            b.hq = q.hq;
            b.var = q.var = 0;
            q.b = bref(j);
            for (auto&c : pola) blk[c.second][c.first] = k ? 4 : 5;  // te same pola, wiec mur dalej jest szczelny
            polaMuru(q.t, q.p, q.a, [&](int x, int z) {
                if (!polMur(x, z)) return;
                blk[z][x] = k ? 4 : 5;
                mur[z][x] = short(j+1);
            });
        }
        for (auto&u : U) {
            if (!u.on) continue;
            chO = u.own;
            if (!fr(int(u.p.x/CELL), int(u.p.z/CELL))) u.p = freeNear(u.p, u.p), u.path.clear();
        }
        chO = -1;
        ev(EV_ULEP, B[i].p, own, BRA);
        return 1;
    }
    void muryKrok(float dt) {
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].type == HQ && B[i].murT >= 0 && (B[i].murT += dt) >= B[i].mcd) {
                B[i].murT = -1;
                budujMury((int)i);
                ev(EV_ULEP, B[i].p, B[i].own, MUR);
            }
        if (BEZM) return;  // komputer odbudowuje tylko do 25. minuty, zeby oblezenia sie konczyly
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].type == HQ && B[i].murT<0 && B[i].own>=0 && B[i].own<np && pl[B[i].own].fac != 3 && (pl[B[i].own].human || time<1500) && (B[i].murA += dt) >= MURSC) {
                B[i].murA = 0;
                int r, d, q = bref((int)i);
                bool sa = 0;
                for (auto&m : murP) sa |= m.hq == q;
                if (!sa) continue;
                murKoszt((int)i, r, d);
                if (r+d>0) budujMury((int)i, 1);
            }
    }
    // twierdza pada: mury rozsypuja sie razem z nia
    void muryPrecz(int r) {
        for (size_t i = 0; i<murP.size();)
            if (murP[i].hq == r) murP.erase(murP.begin()+i);
            else if (murP[i].z == r) {  // rog przy tej twierdzy traci sens; sasiad domknie swoj pierscien naprawa
                rozbierz(murP[i].b);
                murP.erase(murP.begin()+i);
            } else i++;
        for (auto&m : murP) m.pom = 0;
        wspolnyObrys();
        int n = 0;
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && murow(B[i].type) && B[i].hq == r) {
                B[i].on = 0;
                zwolnij((int)i);
                if (n++%6 == 0) ev(EV_BDIE, B[i].p, (int)i, B[i].own);  // caly pierscien naraz: co szosty kurz wystarczy
            }
    }
    // Baza to twierdza albo zajeta flaga z wlasnym budynkiem obok. Gracz odpada dopiero po utracie wszystkich baz.
    bool baza(const Bld&b) {
        if (!b.on || b.own<0 || b.own >= np) return 0;
        if (b.type == HQ) return 1;
        if (b.type != FLA) return 0;
        if (b.ul >= 0) return 1;  // z tej flagi powstaje twierdza
        for (auto&q : B)
            if (q.on && q.own == b.own && !flaga(q.type) && !murow(q.type) && dist(q.p, b.p)<OZONE) return 1;
        return 0;
    }
    int bazy(int o) {
        int n = 0;
        for (auto&b : B) n += b.own == o && baza(b);
        return n;
    }
    bool drop(const Bld&b) {return b.type == KOP || b.type == HQ;}  // kazda kwatera jest tez rafineria
    bool heroOk(int own, int t) {
        return t<HERO0 || (t != LEE && HF[t-HERO0] == pl[own].fac && !count(own, t, 0) && !queued(own, t)
            && (t != SATUR || !count(own, LEE, 0)));
    }  // Saturas i Lee przychodza razem
    int queued(int own, int t) {
        int n = 0;
        for (auto&b : B)
            if (b.on && b.own == own)
                for (auto&j : b.q) n += j.type == t;
        return n;
    }
    // --- polecenia gracza ---
    bool canBld(int own, int b) {return b != HQ && b != GNI && !murow(b) && !flaga(b) && !(pl[own].fac == 3 && (b == KOS || b == MAG));}
    // kazdy budynek ma wlasna kolejke; pref: zaznaczony budynek, inaczej ten z najkrotsza kolejka
    int slots(int own, int b) {return pl[own].fac == 3 && b == HQ ? 2 : 1;}  // orkowie szkola dwa oddzialy naraz
    bool uczy(const Bld&b, int own, int t) {
        return b.on && b.own == own && b.type == prod(own, t) && (!lider(t) || b.lvl>0);
    }
    int szkola(int own, int t, int pref = -1) {
        if (pref >= 0 && pref<(int)B.size() && uczy(B[pref], own, t)) return pref;
        int k = -1;
        for (size_t i = 0; i<B.size(); i++)
            if (uczy(B[i], own, t) && (k<0 || B[i].q.size()<B[k].q.size())) k = (int)i;
        return k;
    }
    bool siege(int own, int t) {return (t != KATA || pl[own].fac != 3) && (t != TROLL || pl[own].fac == 3);}
    bool train(int own, int t, int pref = -1) {
        if (t == WORK || t == ELITA || (t >= DEMON && t<KATA) || !siege(own, t)) return 0;
        Player&p = pl[own];
        int b = szkola(own, t, pref);
        if (!p.alive || b<0 || !heroOk(own, t) || B[b].q.size() >= 8) return 0;
        if (p.pop+qpop(own)+popS(t)>p.cap) {
            ev(EV_POP, p.start, own);
            return 0;
        }
        if (p.ore<kosR(t) || p.wood<kosD(t)) {
            ev(EV_NOMONEY, p.start, own);
            return 0;
        }
        p.ore -= kosR(t);
        p.wood -= kosD(t);
        B[b].q.push_back({t, 0});
        return 1;
    }
    bool untrain(int own, int t, int pref = -1) {
        Player&p = pl[own];
        int k = -1;
        auto ma = [&](Bld&b) {for (auto&j : b.q)if (j.type == t)return 1; return 0;};
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].own == own && ma(B[i])
                && (k<0 || (int)i == pref || (k != pref && B[i].q.size()>B[k].q.size())))
                k = (int)i;
        if (k<0) return 0;
        auto&q = B[k].q;
        for (int i = (int)q.size()-1; i >= 0; i--)
            if (q[i].type == t) {
                q.erase(q.begin()+i);
                p.ore += kosR(t);
                p.wood += kosD(t);
                return 1;
            }
        return 0;
    }  // ulepszenia jednostek
    bool upMa(int o, int k) {return o >= 0 && o<np && pl[o].upM[k];}
    bool upFr(int o, int k) {return UPS[k].fac == -2 || (UPS[k].fac<0 ? pl[o].fac != 3 : UPS[k].fac == pl[o].fac);}
    // stopien broni (k = UP_BRON) albo pancerzy (UP_PANC): 0-3
    int upSt(int o, int k) {return upMa(o, k)+upMa(o, k+1)+upMa(o, k+2);}
    // ktory stopien pokazac i kupowac jako nastepny
    int upNast(int o, int k) {return k+std::min(2, upSt(o, k));}
    bool upOk(int o, int k) {
        return pl[o].alive && upFr(o, k) && !pl[o].upM[k] && pl[o].upT[k]<0
            && (UPS[k].po<0 || pl[o].upM[UPS[k].po]) && (UPS[k].typ<0 ? has(o, KUZ) : k == UP_AMUN ? has(o, KOS) : k == UP_WYTRW ? has(o, HQ) : count(o, UPS[k].typ, 0)>0);
    }
    bool badaj(int o, int k) {
        if (!upOk(o, k)) return 0;
        Player&p = pl[o];
        if (p.ore<UPS[k].ore || p.wood<UPS[k].wood) {
            ev(EV_NOMONEY, p.start, o);
            return 0;
        }
        p.ore -= UPS[k].ore;
        p.wood -= UPS[k].wood;
        p.upT[k] = 0;
        return 1;
    }
    bool odbadaj(int o, int k) {
        Player&p = pl[o];
        if (p.upT[k]<0 || p.upM[k]) return 0;
        p.upT[k] = -1;
        p.ore += UPS[k].ore;
        p.wood += UPS[k].wood;
        return 1;
    }
    int MAXP = 100, LIMP = 300;  // limit populacji komputera i gracza
    int MNO = 1;  // ile razy liczniejsze sa oddzialy (opcja przed meczem); cena i miejsce w populacji bez zmian
    int STR = 600, STD = 500;  // surowce na start
    int ileW(int f, int t) {
        int n = ileF(f, t);
        return n>1 ? n*MNO : n;
    }
    void opcje(int k) {
        Opcje o = opcO(k);
        BEZM = o.bez&1, BEZZ = o.bez>>1&1;
        STR = SURR[o.sur], STD = SURD[o.sur];
        LIMP = LIMV[o.lim];
        MAXP = LIMP>300 ? LIMP/3 : 100;
        MNO = o.mno+1;
    }
    float popW(int f, int t) {return popS(t)/(float)ileW(f, t);}
    bool mozeUl(const Bld&b) {
        return b.type == DOM || b.type == HQ || b.type == KOP || b.type == LES || (b.type == FLA && !b.var) || b.type == SUP || b.type == WIE;
    }
    int ulMax(const Bld&b) {return b.type == KOP || b.type == LES ? KOPU : b.type == HQ && pl[b.own].fac<3 ? ULP : 1;}
    // dodatkowe ulepszenie k (1, 2): czy ten budynek takie ma, ile kosztuje
    bool jestDod(const Bld&b, int k) const {return b.type == KOP ? k == 1 || k == 2 : b.type == LES && k == 1;}
    int dodR(const Bld&b, int k) const {return b.type == LES ? DSZ_R : k == 1 ? DKO_R : DKI_R;}
    int dodD(const Bld&b, int k) const {return b.type == LES ? DSZ_D : k == 1 ? DKO_D : DKI_D;}
    // to samo wspolne ulepszenie trwa juz w innym takim budynku
    bool trwaUl(int own, int t, int k) const {
        for (auto&q : B) if (q.on && q.own == own && q.type == t && q.ul >= 0 && q.ulk == k) return 1;
        return 0;
    }
    void gotoweUl(Bld&b) {  // koniec wspolnego ulepszenia: dostaja je wszystkie takie budynki
        Player&p = pl[b.own];
        if (b.ulk) p.dodG[b.type] |= 1<<b.ulk;
        else p.lvlG[b.type] = std::max(p.lvlG[b.type], b.lvl+1);
        for (auto&q : B) {
            if (!q.on || q.own != b.own || q.type != b.type) continue;
            if (q.type == DOM && !q.lvl && p.lvlG[DOM]) q.hp += q.maxhp, q.maxhp *= 2;
            q.lvl = p.lvlG[q.type], q.dod = p.dodG[q.type];
        }
    }
    bool ulepszDod(int own, int i, int k) {
        if (i<0 || i >= (int)B.size() || k<1 || k>2) return 0;
        Bld&b = B[i];
        Player&p = pl[own];
        if (!p.alive || !b.on || b.own != own || !jestDod(b, k) || b.dod>>k&1 || b.ul >= 0 || trwaUl(own, b.type, k)) return 0;
        const int r = dodR(b, k), d = dodD(b, k);
        if (p.ore<r || p.wood<d) {
            ev(EV_NOMONEY, p.start, own);
            return 0;
        }
        p.ore -= r;
        p.wood -= d;
        b.ul = 0;
        b.ulk = k;
        return 1;
    }
    // o ile procent wiecej rudy albo drewna przynosza robotnicy tego budynku
    int worki(const Bld*b) {return b && (b->type == KOP || b->type == LES) && b->own >= 0 && b->own<np ? b->lvl*WORP[pl[b->own].fac&3] : 0;}
    int ulR(const Bld&b) {
        int f = pl[b.own].fac, l = std::min(b.lvl, ULP-1);
        if (b.type == KOP || b.type == LES) return (b.type == KOP ? WORKI_R : SKR_R)[std::min(b.lvl, KOPU-1)];
        return b.type == WIE ? WMR : b.type == SUP ? KOPR : b.type == FLA ? BD[HQ].ore : b.type != HQ ? ULR : f == 3
            ? UTR : f == 1 ? UNR[l] : f == 2 ? UBR[l] : USR[l];
    }
    int ulD(const Bld&b) {
        int f = pl[b.own].fac, l = std::min(b.lvl, ULP-1);
        if (b.type == KOP || b.type == LES) return (b.type == KOP ? WORKI_D : SKR_D)[std::min(b.lvl, KOPU-1)];
        return b.type == WIE ? WMD : b.type == SUP ? KOPD : b.type == FLA ? (pl[b.own].bezTw ? 0 : BD[HQ].wood) : b.type != HQ ? ULD : f == 3
            ? UTD : f == 1 ? UNW[l] : f == 2 ? UBW[l] : USW[l];
    }
    float ulT(const Bld&b) {
        return b.type == WIE ? WMT : b.type == SUP ? KOPT : b.type == FLA ? BD[HQ].time : b.type != HQ ? ULT
            : pl[b.own].fac == 3 ? UTT : UPT;
    }
    bool ulepsz(int own, int i) {
        Player&p = pl[own];
        if (i<0 || i >= (int)B.size()) return 0;
        Bld&b = B[i];
        if (!p.alive || !b.on || b.own != own || !mozeUl(b) || b.lvl >= ulMax(b) || b.ul >= 0) return 0;
        if (ogolny(b.type) && trwaUl(own, b.type, 0)) return 0;
        if (b.type == HQ && p.fac<3)
            for (auto&q : B)
                if (q.on && q.own == own && q.type == HQ && q.ul >= 0) return 0;
        int r = ulR(b), d = ulD(b);
        if (p.ore<r || p.wood<d) {
            ev(EV_NOMONEY, p.start, own);
            return 0;
        }
        p.ore -= r;
        p.wood -= d;
        b.ul = 0;
        b.ulk = 0;
        return 1;
    }
    int chata(int own) {
        if (trwaUl(own, DOM, 0)) return -1;
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].own == own && B[i].type == DOM && !B[i].lvl && B[i].ul<0) return (int)i;
        return -1;
    }
    int wBud(int o, int t) {
        int n = 0;
        for (auto&b : B) n += b.on && b.own == o && b.bJob == t;
        return n;
    }  // ile takich budynkow wlasnie powstaje
    // jeden kopiec na gracza, wymaga wiezy magow (orkowie: od poczatku)
    bool mozeSup(int o) {return mocWieza(o) && !has(o, SUP) && !wBud(o, SUP);}
    bool mozeKuz(int o) {return pl[o].fac == 3 || has(o, KOS);}  // kuznia wymaga koszar (orkowie: od poczatku)
    // kazda kwatera stawia jeden budynek naraz: dwie twierdze to dwie budowy jednoczesnie
    int wolnaHQ(int o, int pref = -1) {
        int k = -1;
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].own == o && B[i].type == HQ && B[i].bJob<0 && (k<0 || (int)i == pref)) k = (int)i;
        return k;
    }
    int gotowa(int o, int t = -1) {
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].own == o && B[i].bJob >= 0 && B[i].bReady && (t<0 || B[i].bJob == t)) return (int)i;
        return -1;
    }
    bool startB(int own, int b, int pref = -1) {
        Player&p = pl[own];
        int h = wolnaHQ(own, pref);
        if (!p.alive || h<0 || !canBld(own, b) || (b == SUP && !mozeSup(own)) || (b == KUZ && !mozeKuz(own))) return 0;
        if (p.ore<BD[b].ore || p.wood<BD[b].wood) {
            ev(EV_NOMONEY, p.start, own);
            return 0;
        }
        p.ore -= BD[b].ore;
        p.wood -= BD[b].wood;
        B[h].bJob = b;
        B[h].bT = 0;
        B[h].bReady = 0;
        return 1;
    }

    // ---------- Budowa i odwoływanie ----------
    void cancelH(int i) {
        Bld&h = B[i];
        if (h.bJob<0) return;
        pl[h.own].ore += BD[h.bJob].ore;
        pl[h.own].wood += BD[h.bJob].wood;
        h.bJob = -1;
        h.bReady = 0;
    }  // anuluje budowe tego typu, najpierw najmniej zaawansowana
    void cancelB(int own, int t) {
        int k = -1;
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].own == own && B[i].bJob == t && (k<0 || B[i].bT<B[k].bT)) k = (int)i;
        if (k >= 0) cancelH(k);
    }
    float AOE = 300, TRANGE = 2100, TCD = 1.5f;
    int TDMG = 16, TW = 1, MOCE = 1;
    bool BEZM = 0, BEZZ = 0;  // mecz bez murow, bez zadan dodatkowych
    static constexpr int TCEL = 3;  // magia obszarowa; wieza straznicza
    float ORKQ = 1.5f;  // kwatera orkow zastepuje koszary i chate szamanow, wiec szkoli szybciej
    static constexpr float ZONE = 4800, MZONE = 4100, OREZ = 2600;
    static constexpr float LZONE = 2600;
    static constexpr int CREW = 3, CREWU = 6, LTREES = 26;
    // strefa budowy; strefa kopalni; zasieg bryly rudy; kopaczy na kopalnie; dodatkowi po ulepszeniu twierdzy orkow
    static inline int LCREW = 3;
    float SUPAI = 720;  /* od kiedy komputer buduje kopiec */
    float UTAI = 240;  // od kiedy komputer ulepsza twierdze orkow
    float RUDR = 440, RUDT = 1.f;
    int RUDW = 5;  // kopanie: odleglosc od srodka bryly, czas uderzenia, ruda z uderzenia
    bool drz(int x, int z) const {return blk[z][x] == 1;}  // na polu rosnie drzewo albo sadzonka
    // Wokol kazdego budynku zostaje przejscie: 2 wolne pola do rudy i murow, 1 pole do innych budynkow i przeszkod terenu
    bool ciasno(int x, int z) const {
        for (int b = -2; b <= 2; b++)
            for (int a = -2; a <= 2; a++) {
                if (x+a<0 || z+b<0 || x+a >= G || z+b >= G) continue;
                int v = blk[z+b][x+a];
                if (v >= 2 && ((abs(a)<2 && abs(b)<2) || (v >= 3 && v <= 5))) return 1;
            }
        return 0;
    }
    bool cellOk(int own, int type, int x, int z) {
        if (x<1 || z<1 || x>G-2 || z>G-2 || (blk[z][x] && !drz(x, z)) || ter(x, z) || ciasno(x, z)) return 0;
        for (auto&b : B)
            if (b.on && (wPlacu(b, x, z) || (b.type == XAR && x >= b.cx-2 && x<b.cx+8 && z >= b.cz-2 && z<b.cz+8)))
                return 0;
        V c{(x+.5f)*CELL, (z+.5f)*CELL};
        if (type == HQ) {
            for (auto&b : B)
                if (b.on && wr(b.own, own) && dist(b.p, c)<3500) return 0;
            return 1;
        }
        for (auto&b : B)
            if (b.on && !wr(b.own, own) && (b.type == HQ ? dist(b.p, c)<ZONE : b.type == FLA && dist(b.p, c)<OZONE))
                return 1;  // takze wokol baz i posterunkow sojusznikow
        return 0;
    }
    bool canPlace(int own, int type, int cx, int cz) {
        int s = BD[type].size;
        for (int z = cz; z<cz+s; z++)
            for (int x = cx; x<cx+s; x++)
                if (!cellOk(own, type, x, z)) return 0;
        for (auto&u : U)
            if (u.on && u.own != own && u.p.x>cx*CELL && u.p.x<(cx+s)*CELL && u.p.z>cz*CELL && u.p.z<(cz+s)*CELL)
                return 0;
        return 1;
    }
    void wytnij(int cx, int cz, int s) {  // budynek niszczy drzewa i sadzonki, na ktorych staje, i te, ktore stykaja sie ze sciana
        V m{(cx+s*.5f)*CELL, (cz+s*.5f)*CELL};
        for (auto&t : T) {
            int x = int(t.p.x/CELL), z = int(t.p.z/CELL);
            if ((t.wood>0 || t.grow<1) && x >= cx-1 && x <= cx+s && z >= cz-1 && z <= cz+s) cut(t, t.wood, m);
        }
    }
    bool place(int own, int cx, int cz, int t = -1) {
        Player&p = pl[own];
        if (p.bJob >= 0 && p.bReady) {
            if (!canPlace(own, p.bJob, cx, cz)) return 0;
            wytnij(cx, cz, BD[p.bJob].size);
            addB(own, p.bJob, cx, cz);
            p.bJob = -1;
            recount(own);
            return 1;
        }
        int h = gotowa(own, t);
        if (h<0 || !canPlace(own, t = B[h].bJob, cx, cz)) return 0;
        B[h].bJob = -1;
        B[h].bReady = 0;
        wytnij(cx, cz, BD[t].size);
        int i = addB(own, t, cx, cz);
        ev(EV_BUILT, B[i].p, own, t);
        if (t == SUP) p.pcd[PW_SUPER] = PD[PW_SUPER].cd;
        recount(own);
        return 1;
    }
    // miejsce k w bloku n zolnierzy: x w bok, z do przodu (szereg 0 stoi z przodu, niepelny szereg jest wysrodkowany)
    void order(int i, int ord, V g, int tgt = 0, int res = -1) {
        Unit&u = U[i];
        u.ord = ord;
        u.goal = g;
        u.tgt = tgt;
        u.res = res;
        u.poMur = 0;
        u.path.clear();
        u.pi = 0;
        u.repath = 0;
        u.stuck = 0;
        u.work = 0;
        if (ord == MOVE || ord == AMOVE) u.home = g;
    }

    // ---------- Szyki i rozkazy marszu ----------
    static V wSzyku(int k, int n, int w, float dx, float dz) {
        int r = (n+w-1)/w, a = k/w, c = a == r-1 ? n-w*a : w;
        return {(k%w-(c-1)*.5f)*dx, ((r-1)*.5f-a)*dz};
    }
    static float odsX(int t) {return t == BEAST ? 175.f : t == KATA || t == TROLL ? 320.f : duzy(t) ? 230.f : 120.f;}
    // dowodca stoi przed frontem, reszta w rownych szeregach
    static float odsZ(int t) {return t == KATA || t == TROLL ? 340.f : t == BEAST || duzy(t) ? 230.f : 135.f;}
    V miejsce(int k, int n, int t, bool dow, int w = 0) {
        if (!w) w = szer(t);
        if (dow && !k) return {0, ((n-1+w-1)/w-1)*.5f*odsZ(t)+165};
        return wSzyku(k-dow, n-dow, w, odsX(t), odsZ(t));
    }  // szuka najblizszego miejsca, w ktorym caly szyk stoi na wolnym terenie; w ciasnocie zweza go do kolumny
    bool zmiesc(V&C, int&w, int n, int t, bool dow, V d, const std::vector<V>&zaj) {
        V s0 = freeNear(C, C);
        int w0 = w;
        auto pas = [&](V c, int ws, bool omijaj) {
            if (!fr(int(c.x/CELL), int(c.z/CELL))) return 0;
            for (int k = 0; k<n; k++) {
                V a = miejsce(k, n, t, dow, ws), e{c.x+d.z*a.x+d.x*a.z, c.z-d.x*a.x+d.z*a.z};
                if (e.x<150 || e.z<150 || e.x>S-150 || e.z>S-150 || !fr(int(e.x/CELL), int(e.z/CELL)) || !los(c, e))
                    return 0;
                if (omijaj)
                    for (auto&z : zaj)
                        if (dist(z, e)<95) return 0;
            }
            return 1;
        };
        struct Pr{int w; float r; bool om, wid;};
        int wk = std::min(w0, 3);
        const Pr PR[] = {{w0, 600, 1, 1}, {wk, 600, 1, 1}, {w0, 2000, 1, 1}, {wk, 2000, 1, 1}, {w0, 2000, 0, 1},
            {wk, 2000, 0, 1}, {w0, 2400, 0, 0}, {wk, 2400, 0, 0}};
        for (auto&q : PR)
            for (float r = 0; r <= q.r; r += 100) {
                int m = r<1 ? 1 : std::max(8, int(r*6.283f/160));
                for (int k = 0; k<m; k++) {
                    float a = k*6.2832f/m;
                    V c{(r<1 ? C.x : s0.x)+sinD(a)*r, (r<1 ? C.z : s0.z)+cosD(a)*r};
                    if (!pas(c, q.w, q.om) || (q.wid && r >= 1 && !los(s0, c))) continue;
                    C = c;
                    w = q.w;
                    return 1;
                }
            }
        return 0;
    }
    struct Gr {
        int od, t;
        std::vector<int>u;
        V c;
        float bok;
        int w = 0;
        V S0{};
        bool dow = 0;
    };
    // jednostki bez oddzialu tworza jedna grupe, a katapulty osobna, bo stoja z tylu
    static bool tyl(const Gr&q) {return q.t == ARCH || q.t == MAGE || q.t == KATA;}
    // szyk rozciagniety myszka od a do b: oddzialy wypelniaja linie, dluzsza linia to plytsze szeregi; przod jest po lewej stronie kierunku a-b
    std::vector<Gr>grupuj(const std::vector<int>&id, V&sr) {
        std::vector<Gr>o;
        sr = {0, 0};
        for (int i : id) {
            Unit&u = U[i];
            sr.x += u.p.x/id.size();
            sr.z += u.p.z/id.size();
            bool ka = !u.od && u.type == KATA;
            size_t j = 0;
            while (j<o.size() && !(o[j].od == u.od && (u.od || (o[j].t == KATA) == ka))) j++;
            if (j == o.size()) o.push_back({u.od, u.type, {}, {0, 0}, 0});
            o[j].u.push_back(i);
            if (!u.od && !ka && odsX(u.type)>odsX(o[j].t)) o[j].t = u.type;
        }
        for (auto&q : o)
            for (int i : q.u) q.c.x += U[i].p.x/q.u.size(), q.c.z += U[i].p.z/q.u.size();
        return o;
    }
    std::vector<Gr>linia(const std::vector<int>&id, V a, V b, V&d) {
        V sr;
        std::vector<Gr>o = grupuj(id, sr);
        float L = std::max(1.f, dist(a, b));
        V bok{(b.x-a.x)/L, (b.z-a.z)/L};
        d = {-bok.z, bok.x};
        for (auto&q : o) {
            q.bok = q.c.x*bok.x+q.c.z*bok.z;
            q.dow = q.od && [&]{for (int i : q.u)if (U[i].dow)return true; return false;}();
        }
        std::stable_sort(o.begin(), o.end(), [&](const Gr&x, const Gr&y) {return tyl(x) != tyl(y) ? tyl(y)
            : x.bok<y.bok;});
        size_t np0 = 0;
        while (np0<o.size() && !tyl(o[np0])) np0++;
        float gl = 0;
        for (int cz = 0; cz<2; cz++) {
            size_t p = cz ? np0 : 0, k = cz ? o.size() : np0;
            if (p == k) continue;
            int c = std::max(1, std::min(int(k-p), int(L/640)));
            for (; p<k; p += c) {
                int n = std::min(c, int(k-p));
                float W0 = std::max(300.f, L/n), mg = 0;
                for (int i = 0; i<n; i++) {
                    Gr&q = o[p+i];
                    int m = (int)q.u.size()-q.dow;
                    q.w = std::max(1, std::min(m, int((W0-130)/odsX(q.t))+1));
                    mg = std::max(mg, ((m+q.w-1)/q.w-1)*odsZ(q.t)+(q.dow ? 165.f : 0.f));
                }
                for (int i = 0; i<n; i++) {
                    Gr&q = o[p+i];
                    int m = (int)q.u.size()-q.dow;
                    float gq = ((m+q.w-1)/q.w-1)*odsZ(q.t)*.5f+(q.dow ? 165 : 0), x = L*(i+.5f)/n;
                    q.S0 = {a.x+bok.x*x-d.x*(gl+gq), a.z+bok.z*x-d.z*(gl+gq)};
                }
                gl += mg+230;
            }
        }
        return o;
    }
    V wLinii(const Gr&q, int k, V d) {
        V a = miejsce(k, (int)q.u.size(), q.t, q.dow, q.w);
        return {std::max(150.f, std::min(S-150.f, q.S0.x+d.z*a.x+d.x*a.z)),
            std::max(150.f, std::min(S-150.f, q.S0.z-d.x*a.x+d.z*a.z))};
    }
    void formacja(const std::vector<int>&id0, int ord, V a, V b) {
        auto id = bezM(id0);
        if (id.empty()) return;
        V d;
        for (auto&q : linia(id, a, b, d)) {
            ustaw(q, d);
            marsz(q, ord, d, 0);
        }
    }  // kto stoi gdzie: dowodca z przodu, dalej od najblizszych frontu, w szeregu od lewej
    void ustaw(Gr&q, V d) {
        int n = (int)q.u.size();
        auto przod = [&](int i) {return U[i].p.x*d.x+U[i].p.z*d.z;};
        auto wbok = [&](int i) {return U[i].p.x*d.z-U[i].p.z*d.x;};
        std::sort(q.u.begin(), q.u.end(), [&](int a, int b) {return U[a].dow != U[b].dow ? U[a].dow
            : przod(a)>przod(b);});
        q.dow = q.od && U[q.u[0]].dow;
        for (int a = q.dow; a<n; a += q.w)
            std::sort(q.u.begin()+a, q.u.begin()+std::min(n, a+q.w), [&](int x, int y) {return wbok(x)<wbok(y);});
    }  // jedna droga dla calego oddzialu, zolnierze ida nia rownolegle
    // rozkaz dla grupy: oddzialy obok siebie w linii, strzelcy i magowie z tylu, wszyscy zwroceni w kierunku marszu
    void marsz(Gr&q, int ord, V d, std::vector<V>*zaj) {
        float kat = atanD(d.x, d.z);
        std::vector<V>dr;
        if (q.od) {
            Unit t;
            t.p = q.c;
            pathBudget = std::max(pathBudget, 1);
            path(t, q.S0);
            dr = t.path;
        }
        for (size_t m = 0; m<q.u.size(); m++) {
            int i = q.u[m];
            V e = wLinii(q, (int)m, d), of{e.x-q.S0.x, e.z-q.S0.z};
            if (q.od && zaj) zaj->push_back(e);
            order(i, ord, e);
            Unit&u = U[i];
            u.face = kat;
            if (dr.empty() || !q.od) continue;
            V k = u.p, f = freeNear(e, u.p);
            std::vector<V>pp;
            bool ok = 1;
            for (size_t z = 0; z<dr.size() && ok; z++) {
                V x = z+1 == dr.size() ? f : V{dr[z].x+of.x, dr[z].z+of.z};
                if (z+1<dr.size())
                    for (float s : {1.f, .6f, .3f, 0.f}) {
                        x = {dr[z].x+of.x*s, dr[z].z+of.z*s};
                        if (fr(int(x.x/CELL), int(x.z/CELL)) && los(k, x)) break;
                    }
                ok = los(k, x);
                pp.push_back(x);
                k = x;
            }
            if (ok) u.path = pp, u.repath = .7f;
        }
    }
    std::vector<int>bezM(const std::vector<int>&v) {
        std::vector<int>r;
        for (int i : v)
            if (!U[i].dom) r.push_back(i);
        return r;
    }  // bez mieszkancow chat
    void rozkaz(const std::vector<int>&id0, int ord, V g, int tgt = 0) {
        auto id = bezM(id0);
        if (id.empty()) return;
        V sr{0, 0};
        std::vector<Gr>o = grupuj(id, sr);
        float dx = g.x-sr.x, dz = g.z-sr.z, l = len(dx, dz);
        if (l<150) {
            dx = sinD(U[id[0]].dir);
            dz = cosD(U[id[0]].dir);
        } else dx /= l, dz /= l;
        V bok{dz, -dx};
        for (auto&q : o) {
            q.bok = q.c.x*bok.x+q.c.z*bok.z;
        }
        std::stable_sort(o.begin(), o.end(), [&](const Gr&a, const Gr&b) {return tyl(a) != tyl(b) ? tyl(b)
            : a.bok<b.bok;});
        std::vector<int>cel;
        if (tgt) {
            Unit*e = gu(tgt);
            if (e && e->od)
                for (int i : sklad(int(e-&U[0]))) cel.push_back(uref(i));
            else cel.push_back(tgt);
        }
        int pr = 0;
        for (auto&q : o) pr += !tyl(q);
        int np0 = pr, nt = (int)o.size()-pr;
        std::vector<int>rz;
        for (int a : {np0, nt})
            while (a>0) {
                int w = a>4 ? (a+1)/2>4 ? 4 : (a+1)/2 : a;
                rz.push_back(w);
                a -= w;
            }  // miejsca zajete przez inne stojace oddzialy tego gracza
        std::vector<V>zaj;
        if (!tgt) {
            std::vector<char>w(U.size());
            for (int i : id) w[i] = 1;
            for (size_t i = 0; i<U.size(); i++)
                if (U[i].on && !w[i] && U[i].od && U[i].own == U[id[0]].own && dist(U[i].goal, g)<4500)
                    zaj.push_back(U[i].ord == IDLE ? U[i].home : U[i].goal);
        }
        size_t j = 0;
        for (size_t r = 0; r<rz.size(); r++)
            for (int c = 0; c<rz[r]; c++, j++) {
                Gr&q = o[j];
                V C{(c-(rz[r]-1)*.5f)*780, ((rz.size()-1)*.5f-r)*760};
                int n = (int)q.u.size();
                V S0{g.x+bok.x*C.x+dx*C.z, g.z+bok.z*C.x+dz*C.z};
                int ow = U[q.u[0]].own;
                q.S0 = S0;
                q.w = szerW(ow<np ? pl[ow].fac : 0, q.t);
                for (int i : q.u) q.dow |= q.od && U[i].dow;
                if (!tgt && q.od) zmiesc(q.S0, q.w, n, q.t, q.dow, {dx, dz}, zaj);
                ustaw(q, {dx, dz});
                if (tgt)
                    for (int m = 0; m<n; m++) {
                        int i = q.u[m];
                        order(i, ord, g, cel[m%cel.size()]);
                        U[i].face = 9;
                    }
                else marsz(q, ord, {dx, dz}, &zaj);
            }
    }

    // Walka rozsypuje szyk. Gdy caly oddzial stoi bez celu i od paru sekund nikt nie bije, wraca do rownych szeregow
    // (luki po poleglych sie zamykaja).
    void zbiorka() {
        std::map<std::pair<int, int>, int>M;  // oddzial -> 1 rozsypany, 2 jeszcze zajety
        for (auto&u : U) {
            if (!u.on || !u.od || u.own<0 || u.own >= np || u.dom || u.zad) continue;
            int&m = M[{u.own, u.od}];
            if (u.rozs) m |= 1;
            if (u.ord != IDLE || u.tgt || u.walT>WALT-2 || u.sen>0 || u.kol || u.knT>0) m |= 2;
        }
        for (auto&o : M) {
            if (o.second != 1) continue;
            std::vector<int>id;
            V c{0, 0};
            for (size_t i = 0; i<U.size(); i++)
                if (U[i].on && U[i].od == o.first.second && U[i].own == o.first.first)
                    id.push_back((int)i), c.x += U[i].home.x, c.z += U[i].home.z;
            for (size_t k = 1; k<id.size(); k++)
                if (U[id[k]].dow) std::swap(id[0], id[k]);
            c.x /= id.size(), c.z /= id.size();
            for (int i : id) U[i].rozs = 0;
            if (id.size()<2) continue;
            bool trz = U[id[0]].trz;
            if (U[id[0]].face<8) U[id[0]].dir = U[id[0]].face;
            rozkaz(id, AMOVE, c);
            for (int i : id) U[i].trz = trz;
        }
    }

    // ---------- Oddziały, dowódcy i szukanie drogi ----------
    int szerW(int f, int t) {return MNO<2 || t>GOLEM ? szerF(f, t) : int(szerF(f, t)*sqrtf((float)MNO)+.5f);}
    int oddzial(int own, int t, V p) {
        int fa = own<np ? pl[own].fac : 0, n = ileW(fa, t), od = n>1 ? ++odN : 0, f = -1;
        float dx = S*.5f-p.x, dz = S*.5f-p.z, l = std::max(1.f, len(dx, dz));
        dx /= l;
        dz /= l;
        for (int k = 0; k<n; k++) {
            V b = miejsce(k, n, t, n>1 && t != GOLEM, szerW(fa, t));
            int u = addU(own, t, {p.x+dz*b.x+dx*b.z, p.z-dx*b.x+dz*b.z});
            if (u<0) break;
            U[u].od = od;
            U[u].odM = n>1 && own<np ? n : 0;
            U[u].wz = k+od*5;
            U[u].dir = U[u].face = atanD(dx, dz);
            if (t == GOLEM && !rodzG(U[u].wz)) U[u].hp = U[u].maxhp = U[u].maxhp*7/5;
            if (!k) {
                f = u;
                if (n>1 && t != GOLEM) dowodca(u);
            }
        }
        return f;
    }
    void dowodca(int i) {
        Unit&u = U[i];
        u.dow = 1;
        u.hp += u.maxhp;
        u.maxhp *= 2;
        if (u.own<0 || u.own >= np || u.type<INF || u.type>MAGE || u.type == BEAST) return;  // stado prowadzi najwieksze zwierze, nie czlowiek
        int f = pl[u.own].fac;
        for (int k = 0; k<4 && DW[f][u.type-1][k].n; k++) {
            int id = 1+f*24+(u.type-1)*4+k;
            bool w = 1;
            for (auto&x : U)
                if (x.on && x.own == u.own && x.kto == id) w = 0;
            if (w) {
                u.kto = id;
                break;
            }
        }
    }
    std::vector<int>sklad(int i) {
        std::vector<int>r;
        for (size_t k = 0; k<U.size(); k++)
            if ((int)k == i || (U[i].od && U[k].on && U[k].od == U[i].od && U[k].own == U[i].own))
                r.push_back((int)k);
        return r;
    }  // --- A* ---
    struct Nd{float f; int i; bool operator<(const Nd&o) const {return f>o.f;}};
    bool los(V a, V b) {
        float d = dist(a, b);
        int n = int(d/60)+1;
        for (int i = 0; i <= n; i++) {
            float t = i/(float)n, x = a.x+(b.x-a.x)*t, z = a.z+(b.z-a.z)*t;
            if (!fr(int(x/CELL), int(z/CELL))) return 0;
        }
        return 1;
    }
    // Jednostka zamknieta miedzy budynkami, ruda i drzewami (stare zapisy, nowe mury) wychodzi na najblizsze pole poza ta pulapka.
    // cl: pola, do ktorych moze dojsc sama
    bool wyjdz(Unit&u, const int*cl, int stamp) {
        const int R = 14, x0 = int(u.p.x/CELL), z0 = int(u.p.z/CELL);
        std::vector<char>d((2*R+1)*(2*R+1), 0);
        std::vector<int>q{R*(2*R+1)+R};
        d[q[0]] = 1;
        for (size_t i = 0; i<q.size(); i++) {
            int a = q[i]%(2*R+1), b = q[i]/(2*R+1), x = x0+a-R, z = z0+b-R;
            if (fr(x, z) && cl[z*G+x] != stamp) {
                u.p = {(x+.5f)*CELL, (z+.5f)*CELL};
                return 1;
            }
            for (int k = 0; k<4; k++) {
                int na = a+(k == 0)-(k == 1), nb = b+(k == 2)-(k == 3), nx = x0+na-R, nz = z0+nb-R;
                if (na<0 || nb<0 || na>2*R || nb>2*R || d[nb*(2*R+1)+na] || !in(nx, nz)) continue;
                if (!fr(nx, nz) && (blk[nz][nx]>3 || !blk[nz][nx])) continue;  // nie przez mury i przeszkody terenu
                d[nb*(2*R+1)+na] = 1;
                q.push_back(nb*(2*R+1)+na);
            }
        }
        return 0;
    }
    bool path(Unit&u, V to) {
        if (pathBudget <= 0) return 0;
        pathBudget--;
        static float g[MAXG*MAXG];
        static int from[MAXG*MAXG], st[MAXG*MAXG], stamp = 0;
        stamp++;
        struct Kto{int&c, s; ~Kto() {c = s;}}kto{chO, chO};  // na czas szukania drogi bramy widac oczami tej jednostki
        chO = u.own;
        const bool szt = szturm(u);
        u.path.clear();
        u.pi = 0;
        V s = freeNear(u.p, u.p), e = freeNear(to, u.p);
        if (los(s, e)) {
            u.path.push_back(e);
            return 1;
        }
        int sx = int(s.x/CELL), sz = int(s.z/CELL), ex = int(e.x/CELL), ez = int(e.z/CELL), si = sz*G+sx,
            ei = ez*G+ex, best = si;
        float bh = 1e9f;
        std::priority_queue<Nd>q;
        g[si] = 0;
        from[si] = -1;
        st[si] = stamp;
        q.push({0, si});
        int it = 0;
        static int cl[MAXG*MAXG];
        while (!q.empty() && it++<9000) {
            int c = q.top().i;
            q.pop();
            if (cl[c] == stamp) continue;
            cl[c] = stamp;
            int x = c%G, z = c/G;
            float h = len(float(x-ex), float(z-ez));
            if (h<bh) bh = h, best = c;
            if (c == ei) break;
            for (int d = 0; d<8; d++) {
                static const int DX[] = {1, -1, 0, 0, 1, 1, -1, -1}, DZ[] = {0, 0, 1, -1, 1, -1, 1, -1};
                int nx = x+DX[d], nz = z+DZ[d];
                bool wm = 0;
                if (!fr(nx, nz)) {
                    if (d>3 || !szt || !wrogiMur(nx, nz)) continue;
                    wm = 1;
                }
                if (d>3 && (!fr(nx, z) || !fr(x, nz))) continue;
                int n = nz*G+nx;
                float ng = g[c]+(d>3 ? 1.414f : wm ? 22 : 1);
                if (st[n] != stamp || ng<g[n]-1e-4f) {
                    st[n] = stamp;
                    g[n] = ng;
                    from[n] = c;
                    q.push({ng+len(float(nx-ex), float(nz-ez)), n});
                }
            }
        }
        if (best != ei && it<300 && q.empty() && wyjdz(u, cl, stamp)) return 0;
        std::vector<V>r;
        for (int c = best; c != -1; c = from[c]) r.push_back({(c%G+.5f)*CELL, (c/G+.5f)*CELL});
        std::reverse(r.begin(), r.end());
        if (best == ei) r.back() = e;
        V a = s;
        size_t i = 0;
        while (i<r.size()) {
            size_t j = i;
            for (size_t k = i+1; k<r.size() && k<i+40; k++)
                if (los(a, r[k])) j = k;
                else if (k>j+6) break;
            u.path.push_back(r[j]);
            a = r[j];
            i = j+1;
        }
        return 1;
    }
    std::vector<float>odS;
    std::vector<int>odI;  // srednia odleglosc oddzialu od celu
    float aurT = 0;

    // ---------- Aury, tempo marszu i chodzenie ----------
    void aury() {
        aurT = .5f;
        std::vector<int>h;
        for (size_t i = 0; i<U.size(); i++) {
            U[i].aA = U[i].aO = 0;
            if (U[i].on && U[i].type >= HERO0) h.push_back((int)i);
        }
        if (h.empty()) return;
        for (size_t i = 0; i<U.size(); i++) {
            Unit&u = U[i];
            if (!u.on || u.type == WORK || u.own == NEU) continue;
            for (int k : h)
                if (k != (int)i && U[k].own == u.own && dist(U[k].p, u.p)<AUR)
                    u.aA += auraA(U[k].type), u.aO += auraO(U[k].type);
        }
    }
    void srednie() {
        odS.assign(odN+1, 0);
        odI.assign(odN+1, 0);
        for (auto&u : U)
            if (u.on && u.od && (u.ord == MOVE || u.ord == AMOVE) && !u.tgt)
                odS[u.od] += dist(u.p, u.goal), odI[u.od]++;
    }
    // Podejscie w szyku: oddzial, ktory zobaczyl wroga, idzie na niego cala formacja. Rozbija ja dopiero wtedy, gdy ktos
    // z oddzialu jest tuz przy wrogu (strzelcy: na odleglosc strzalu) albo juz walczy wrecz.
    static constexpr float ZWARC = 480;
    struct Podej{int lid = -1, n = 0; bool zw = 0;};
    std::vector<Podej>podO;
    void podejscia() {
        podO.assign(odN+1, Podej());
        for (size_t i = 0; i<U.size(); i++) {
            Unit&u = U[i];
            if (!u.on || !u.od || u.od >= (int)podO.size() || u.type == WORK) continue;
            Podej&o = podO[u.od];
            o.n++;
            if (u.tgt && (o.lid<0 || u.dow)) o.lid = (int)i;
            o.zw |= u.wal || (u.tgt && edge(u.p, u.tgt)<(UD[u.type].rng ? UD[u.type].range : ZWARC));
        }
        for (auto&u : U)  // wroga zauwazyl jeden: reszta idzie z nim, zamiast maszerowac dalej
            if (u.on && u.od && !u.tgt && !u.trz && u.od<(int)podO.size() && (u.ord == IDLE || u.ord == AMOVE)) {
                Podej&o = podO[u.od];
                if (!o.zw && o.lid >= 0 && dist(u.p, U[o.lid].p)<900) u.tgt = U[o.lid].tgt;
            }
    }
    bool podejdz(const Unit&u, V&q) {
        if (!u.od || u.od >= (int)podO.size()) return 0;
        const Podej&o = podO[u.od];
        if (o.zw || o.n<2 || o.lid<0) return 0;
        const Unit&l = U[o.lid];
        V p;
        int w;
        float R;
        if (!l.on || l.od != u.od || !tinfo(l.tgt, p, w, R) || dist(u.p, l.p)>900) return 0;
        q = {p.x+u.p.x-l.p.x, p.z+u.p.z-l.p.z};
        q = {std::max(200.f, std::min(S-200.f, q.x)), std::max(200.f, std::min(S-200.f, q.z))};
        return 1;
    }
    float tempoOd(const Unit&u) {
        if (!u.od || u.od >= (int)odI.size() || u.tgt || (u.ord != MOVE && u.ord != AMOVE) || odI[u.od]<2) return 1;
        return std::max(.8f, std::min(1.25f, 1+(dist(u.p, u.goal)-odS[u.od]/odI[u.od])/500));
    }
    // stworzenie w spokoju: chodzi krokiem, a nie biegiem; waz blotny zawsze pelznie powoli (CHOD: cm/s z animacji gry)
    static bool spokoj(const Unit&u) {
        return ((u.dom && !u.bieg) || (u.own == NEU && dziki(u.type) && !u.fala)) && !u.tgt && u.ord == IDLE
            && u.knT <= 0;
    }
    static float chod(int t) {
        static const float C[9] = {94, 70, 62, 122, 166, 171, 233, 89, 124};
        return dziki(t) ? C[t-WILK]*(t == CIEN || t == WAZ ? 1.15f : 1.4f) : 100;
    }
    bool ziele(const Unit&u) {  // Bagno: kopacze z kopalni ida z ruda szybciej
        if (u.ctype || u.own<0 || u.own >= np || pl[u.own].fac != 2) return 0;
        Bld*b = gb(u.mine);
        return b && b->type == KOP;
    }
    static bool niesie(const Unit&u) {return u.type == WORK && u.carry>0 && (u.ord == RET || u.zad);}  // wraca powoli z ladunkiem na plecach
    float NIESO = .75f;  // orkowie sa silniejsi i niosa szybciej
    float NIES = .45f;  // tempo z ladunkiem: krok S_WALKL z Gothica
    int LADR = 2, LADD = 4;  // premia rudy i drewna za kurs wyrownuje wolniejszy powrot (zmierzone w build/zarobek.cpp)
    // Chod i bieg jak w Gothicu: do walki, w odwrocie i na dalsza droge postac biegnie, a krotki odcinek i koniec marszu przechodzi.
    static constexpr float BIEGT = 1.2f, CHODT = .72f, CHODR = 600;
    static bool piechur(int t) {
        return t == WORK || t == INF || t == ARCH || t == GUARD || t == LORD || t == MAGE || t == ELITA || (t >= HERO0 && t != SNI);
    }
    static bool idzie(const Unit&u) {  // krokiem zamiast biegu
        if (!piechur(u.type) || u.type == WORK || u.tgt || u.walT>0 || u.szal>0 || u.cof || u.okr) return 0;
        if (u.ord == MOVE || u.ord == AMOVE) return dist(u.p, u.goal)<CHODR;
        return u.ord == IDLE && dist(u.p, u.home)<CHODR;
    }
    static float krokT(const Unit&u) {return !piechur(u.type) || niesie(u) || spokoj(u) ? 1 : idzie(u) ? CHODT : BIEGT;}
    bool walk(Unit&u, V to, float dt) {
        if (u.zad == 4) {  // krolowa nie chodzi: wrog poza zasiegiem przestaje ja zajmowac
            u.path.clear();
            u.tgt = 0;
            return 1;
        }
        u.repath -= dt;
        if (u.path.empty() || (u.repath <= 0 && dist(to, u.path.back())>300)) {
            if (!path(u, to)) return 0;
            u.repath = .7f;
        }
        if (u.pi >= u.path.size()) {
            u.path.clear();
            return 1;
        }
        V t = u.path[u.pi];
        float dx = t.x-u.p.x, dz = t.z-u.p.z, l = len(dx, dz), sp = (spokoj(u) ? chod(u.type) : u.type == WAZ ? 175.f
            : UD[u.type].speed)*dt*krokT(u)*(u.szal>0 ? 1.35f : 1)*(u.zim>0 ? .6f : 1)*tempoOd(u)*(niesie(u) ? pl[u.own].fac == 3 ? NIESO : NIES*(ziele(u) ? CECHB : 1) : 1)*(terP(u.p) == 1
            && u.type != TOPI && u.type != WAZ && u.type != KRWIO ? .65f : 1);
        // skret w tloku: duzej jednostce wystarczy byc blisko i widziec nastepny punkt drogi, inaczej duze odpychaja sie od niego nawzajem
        if (l <= sp+20 || (l<220 && duzy(u.type) && u.pi+1<u.path.size() && los(u.p, u.path[u.pi+1]))) {
            u.pi++;
            if (u.pi >= u.path.size()) {
                u.path.clear();
                return 1;
            }
            return 0;
        }
        V n{u.p.x+dx/l*sp, u.p.z+dz/l*sp};
        u.dir = atanD(dx, dz);
        u.moving = 1;
        if (fr(int(n.x/CELL), int(n.z/CELL)) || !fr(int(u.p.x/CELL), int(u.p.z/CELL)))
            u.p = n, u.stuck = std::max(0.f, u.stuck-dt*.5f);
        else if (int mx = int(n.x/CELL), mz = int(n.z/CELL); szturm(u) && wrogiMur(mx, mz)) {  // droga prowadzi przez wrogi mur: trzeba go zburzyc
            if (u.tgt && !jestMurem(u.tgt)) u.poMur = u.tgt;
            u.tgt = bref(mur[mz][mx]-1);
            u.path.clear();
            u.repath = 0;
            u.stuck = 0;
        } else {
            V sx{u.p.x+(dx>0 ? sp : -sp), u.p.z}, sz{u.p.x, u.p.z+(dz>0 ? sp : -sp)};
            bool ax = fabsf(dx)>30 && fr(int(sx.x/CELL), int(sx.z/CELL)), az = fabsf(dz)>30
                && fr(int(sz.x/CELL), int(sz.z/CELL));
            if (ax && (!az || fabsf(dx) >= fabsf(dz))) u.p = sx;
            else if (az) u.p = sz;
            u.stuck += dt;
            if (u.stuck>.4f) {
                u.path.clear();
                u.repath = 0;
                u.stuck = 0;
                V f = freeNear(u.p, u.p);
                u.p = {(floorf(f.x/CELL)+.5f)*CELL, (floorf(f.z/CELL)+.5f)*CELL};
            }
        }
        return 0;
    }  // --- walka ---

    // ---------- Obrażenia, bloki i leczenie ----------
    float maxBar(const Unit&u) {
        return u.own >= 0 && u.own<np && pl[u.own].fac == 2 && u.type != WORK && u.zycie <= 0
            ? u.maxhp*BARP*pl[u.own].ulv : 0;
    }  // kto na kogo jest dobry: mnoznik obrazen (o: wlasciciel atakujacego)
    // ---------- Obrazenia jak w Gothicu 1: bron + sila - ochrona, a cios krytyczny liczy bron podwojnie ----------
    // Ochrona to wartosci pancerzy i skory ze skryptow Gothica 1: [frakcja][wojsko], najpierw bron biala, potem strzaly
    static float ochrona(const Unit&c, int f, bool strzala) {
        static const float BB[4][9] = {{15, 30, 30, 20, 70, 80, 40, 75, 100}, {0, 40, 35, 20, 70, 70, 65, 75, 100},
            {30, 15, 15, 20, 55, 70, 71, 75, 100}, {50, 50, 70, 60, 60, 100, 50, 75, 100}},
            BS[4][9] = {{0, 5, 5, 10, 10, 8, 5, 75, 35}, {0, 5, 5, 10, 10, 10, 5, 75, 35},
            {0, 0, 0, 10, 10, 10, 7, 75, 35}, {25, 25, 35, 30, 30, 45, 25, 75, 35}};
        // dzikie i neutralne stwory od WILK do BRZY
        static const float DB[] = {20, 9, 8, 20, 40, 50, 100, 130, 15, 50, 130, 0, 150, 80, 15, 50, 50, 120, 100},
            DS[] = {10, 5, 5, 10, 20, 20, 50, 70, 8, 100, 100, 0, 100, 10, 8, 25, 15, 35, 30};
        static const float HB[NHE] = {55, 40, 55, 90, 30, 85, 80, 80, 82, 100, 70, 70},
            HS[NHE] = {10, 5, 10, 90, 0, 9, 8, 8, 8, 100, 10, 10};
        int t = c.type;
        if (t >= HERO0) return strzala ? HS[t-HERO0] : HB[t-HERO0];
        if (t >= WILK) return strzala ? DS[t-WILK] : DB[t-WILK];
        return strzala ? BS[f][t] : BB[f][t];
    }
    static constexpr float OCHS = .04f;  // punkt ochrony w skali moda (ciosy sa tu okolo 10 razy slabsze niz w Gothicu)
    static constexpr float OCHW = 1.22f, OCHP = 1.05f;  // wyrownanie sredniej: bron biala, strzaly
    static constexpr float OCHM = .3f;  // slaby cios w ciezki pancerz zawsze zadaje chociaz tyle
    static bool magia(int t) {return UD[t].rng && t != ARCH;}
    float poPancerzu(float d, int t, const Unit&c) {
        if (magia(t) || t == KATA) return d;  // pancerze Gothica prawie nie chronia przed magia
        bool s = t == ARCH;
        d *= s ? OCHP : OCHW;
        d = std::max(d*OCHM, d-OCHS*ochrona(c, c.own >= 0 && c.own<np ? pl[c.own].fac : 0, s));
        return s && c.type == GUARD && upMa(c.own, UP_WYTRW) ? d*WYTRW : d;
    }
    // Szansa na cios krytyczny zalezy od wyszkolenia. Zwierzeta i olbrzymy nigdy nie bija krytycznie.
    static float szKryt(const Unit&u) {
        static const float K[3] = {.1f, .2f, .35f};
        return u.type == ARCH || (szermierz(u.type) && u.type != SZKIEL) ? K[styl(u)] : 0.f;
    }
    // jaka czesc ciosu to bron, a nie sila (ze skryptow Gothica); luk to sama bron
    float udzBroni(const Unit&u) {
        static const float W[4] = {.3f, .32f, .45f, .47f};
        return u.type == ARCH ? 1.f : W[u.own >= 0 && u.own<np ? pl[u.own].fac : 0];
    }
    bool kryt = 0;  // czy wlasnie zadawany cios jest krytyczny
    // ---------- Zachwianie: trafiony przerywa cios i robi krok, dlugosc z animacji T_STUMBLE ----------
    static float czasCh(int t) {
        return t == ZOMBI ? 1.f : t == TROLL || t == DEMON ? .8f : t == BEAST || t == WILK ? .56f
            : t == KRETO ? .64f : t == GOBL ? .52f : t >= WILK && t<HERO0 && t != SZKIEL && t != ELITA && t != ORKN || t == GOLEM ? .6f : .32f;
    }
    // ile trwa cios: dlugosc animacji S_FISTATTACK z plikow Gothica
    static float czasAt(int t) {
        return t == TROLL || t == GOLEM ? 1.96f : t == WAZ ? 2.f : t == DEMON || t == ZOMBI || t == JASZ || t == KRWIO ? 1.16f
            : t == CIEN ? .76f : .9f;
    }
    static bool olbrzym(const Unit&u) {return duzy(u.type) || u.type == CIEN || u.type == WAZ || (u.zad >= 3 && u.type<HERO0) || u.ogn;}
    void zacznijCh(Unit&c) {
        c.chw = c.own >= 0 && c.own<np && pl[c.own].fac == 3 && c.type<HERO0 && !duzy(c.type) ? std::max(.6f, czasCh(c.type)) : czasCh(c.type);
        c.chwP = 0;
        c.atk = 0;
        c.man = 0;
        c.manT = 0;
        c.kom = 0;
        c.cd = std::max(c.cd, c.chw+.05f);
    }
    bool chwiej(Unit&c, V od, int t, int d) {
        if (!c.on || c.sen>0 || c.knT>0 || c.chwO>0 || c.type == SNI || c.type == KATA || c.zad == 4) return 0;
        if (UD[t].rng && !(t == ARCH && kryt)) return 0;  // ze strzal zatrzymuja tylko krytyczne
        // drobne ciosy nie zachwieja; u olbrzymow prog ma granice, bo w Gothicu chwieje sie nawet troll
        float prog = std::min(c.own == NEU ? 8.f : 14.f, c.maxhp*(duzy(c.type) || c.type >= HERO0 ? .03f : .015f));
        if (d<=std::max(1.f, prog) && !kryt) return 0;
        bool sz = szermierz(c.type), tw = c.type >= HERO0 || duzy(c.type) || c.zad >= 3 || c.ogn;
        bool poz = olbrzym(c) && c.atk>0;  // olbrzym konczy zamach
        if (!poz) zacznijCh(c);
        float tr = poz ? c.atk+czasCh(c.type) : c.chw;
        // dzikie stwory chwieja sie prawie po kazdym ciosie, jak w Gothicu; wojsko graczy rzadziej, bo walczy w tloku
        bool stw = c.own == NEU && c.type >= WILK && c.type<HERO0 && c.type != ELITA && c.type != ORKN;
        c.chwO = tr+(tw ? stw ? 1.8f : 3.f : stw ? .35f : sz ? 1.4f+.6f*styl(c) : 1.5f);
        c.chwT = strona(c, od)<0;
        float dx = c.p.x-od.x, dz = c.p.z-od.z, l = std::max(1.f, len(dx, dz)), s = (tw ? 15.f : 40.f)/czasCh(c.type);
        c.chwK = {dx/l*s, dz/l*s};
        c.chwP = poz;
        return !poz;
    }
    static constexpr float ELK = 1.5f;
    // bestie dopadaja magow, strzaly przebijaja pancerze magnatow, a magnaci gorzej radza sobie z tlumem piechoty i bestii
    float kontra(int t, int o, int c, bool bud) {
        bool he = !bud && c >= HERO0;
        // elity (magnaci i ich odpowiednicy oraz elitarna straz) sa dobre na wszystko oprocz bohaterow
        if (t == ELITA) return he ? 1.f : ELK;
        if (t == LORD) return he ? 1.f : !bud && (c == MAGE || c == GOLEM) ? 2.2f : bud ? 1.3f : c == INF || c == BEAST ? KLP : ELK;
        if (t == HERO0) {
            bool ur = upMa(o, UP_URI);
            return he ? (ur ? 4.f : 2.5f) : ur ? 1.6f : 1;
        }
        if (t == GOMEZ) return he ? 3.f : 1;
        if (bud) return t == KATA ? 4.f : t == TROLL ? 2.5f : t == GOLEM ? 2.2f : t == ARCH ? .5f : 1;
        if (t == KATA) return upMa(o, UP_AMUN) ? 1.2f : .3f;
        if (t == INF) return c == BEAST || c == GOBL || (c >= PELZ && c <= BRZY) || dziki(c) ? 2.f : 1;
        if (t == BEAST) return c == ARCH ? 2.f : c == MAGE ? KBM : 1;
        if (t == ARCH) return c == GUARD ? 2.4f : c == LORD ? KLM : c == ELITA ? 1.8f : 1;  // strzaly to tania kontra na pancerz
        if (t == GUARD) return c == INF ? 2.f : 1;
        return 1;
    }  // promien ataku obszarowego; reszta celow dostaje polowe obrazen
    static inline float OBST = 440, OBSK = 460;  // trolle i katapulty
    float obszar(int t, int o) {
        return t == TROLL ? OBST : t == SNI ? 330.f : t == KATA ? OBSK : t == GOLEM ? 250.f : t == ELITA ? 240.f
            : t == DEMON ? 520.f : t == LORD && upMa(o, UP_MAGN) ? 230.f : t == YBER || t == SATUR ? 320.f
            : t == MAGE || UD[t].rng && t != ARCH ? AOE : 0.f;
    }
    void odrzut(int r, V od, float s) {
        Unit*u = gu(r);
        if (!u || u->sen>0) return;
        if (duzy(u->type) || u->type >= HERO0) s *= .3f;
        float dx = u->p.x-od.x, dz = u->p.z-od.z, l = len(dx, dz);
        if (l<1) dx = 1, l = 1;
        u->kn = {dx/l*s/.35f, dz/l*s/.35f};
        u->knT = .35f;
    }  // cios w cel i, gdy atak jest obszarowy, w jego otoczenie; bz: obrazenia bez mnoznika
    static constexpr float OGT = 4;
    static constexpr int OGD = 4;  // ogien demona: czas, obrazenia co pol sekundy
    void podpal(int r, int own, float t = OGT) {if (Unit*u = gu(r))if (u->type != DEMON)u->ogT = std::max(u->ogT, t), u->ogO = own;}
    float ulBron(int o, int t) {
        if (o<0 || o >= np || t == WORK) return 1;
        return (1+.01f*UPB*upSt(o, UP_BRON))*((t == INF || t == GUARD || t == LORD) && upMa(o, UP_RUNB) ? 1+.01f*RUNB : 1.f);
    }
    void cios(int cel, V p, float bz, int t, int own, int src, V od) {
        Unit*c = gu(cel);
        Bld*b = gb(cel);
        float R = obszar(t, own);
        if (Unit*h = gu(src))
            if (h->type >= HERO0 && h->type == t && h->poz >= POZ2) R = std::max(R, OBSH);
        bool zar = 0;  // ognisty jaszczur zieje: plomien obejmuje wszystkich obok celu
        if (Unit*h = gu(src)) zar = h->ogn == 1;
        if (zar) R = OGNR;
        else if (R>0) ev(EV_OBSZAR, p, t, own);
        if (upMa(own, UP_FURIA))
            if (Unit*h = gu(src))
                if (h->type != WORK && rng.n()%100<FURIA) bz *= 2, ev(EV_FURIA, h->p, int(h-&U[0]), own);
        if (t == DEMON || t == SNI || zar) podpal(cel, own);
        if (t == GOLEM)
            if (Unit*g = gu(src)) {
                int r = rodzG(g->wz);
                if (r == 1) podpal(cel, own);
                if (r == 2 && c) c->zim = ZIMT;
            }
        float ob = bz*kontra(t, own, c ? c->type : 0, b != 0);
        if (c) ob = poPancerzu(ob, t, *c);
        int obi = std::max(1, int(ob+rng.f()));
        hurt(cel, obi, own, src);
        if (over) return;
        if (c && c->on && chwiej(*c, od, t, obi))
            if (Unit*a = gu(src))
                if (wrecz(t) && !duzy(t) && a->p.x == od.x && a->p.z == od.z) {  // cios naprzod: napastnik idzie za cofajacym sie
                    float dx = c->p.x-od.x, dz = c->p.z-od.z, l = len(dx, dz);
                    V n{od.x+dx/std::max(1.f, l)*30, od.z+dz/std::max(1.f, l)*30};
                    if (l>90 && fr(int(n.x/CELL), int(n.z/CELL))) a->p = n;
                }
        bool kop = t == TROLL || t == KATA;
        if (kop) odrzut(cel, od, 380);
        if (R <= 0) return;
        for (size_t k = 0; k<U.size() && !over; k++)
            if (U[k].on && wr(U[k].own, own) && uref((int)k) != cel) {
                float d = dist(U[k].p, p);
                if (d >= R) continue;
                int r = uref((int)k);
                hurt(r, std::max(1, int(poPancerzu(bz*kontra(t, own, U[k].type, 0)*(1-.5f*d/R)*(UD[t].rng ? 1.f : .6f), t, U[k]))), own,
                    src);
                if (t == DEMON || t == SNI || zar) podpal(r, own);
                if (kop) odrzut(r, t == KATA ? p : od, 380*(1-.4f*d/R));
            }
    }  // Sniacy: jednostki przechodza na jego strone na stale; bohaterowie sa odporni
    bool podatny(const Unit&u) {return u.zad<3 && !u.ogn && u.type<HERO0 && u.type != WORK && u.zycie <= 0;}
    void opetaj(int i, int o) {
        Unit&u = U[i];
        int st = u.own, od = u.od;
        bool dw = u.dow;
        int&g = snO[o][u.type], n = 0;
        for (auto&x : U) n += x.on && g && x.od == g && x.own == o;
        if (!g || n >= 10*MNO) g = ++odN;
        if (u.wyg<0) u.wyg = pl[st].fac;
        u.own = o;
        u.dom = 0;
        u.od = duzy(u.type) ? 0 : g;
        u.odM = 0;
        u.wz = n;
        u.dow = 0;
        u.kto = 0;
        u.mine = o == NEU && tryb == 2 ? falaL : 0;
        u.fala = o == NEU && tryb == 2;
        u.zad = 0;
        u.sen = 0;
        u.stan = 0;
        u.scan = 0;
        u.bar = 0;
        u.kol = 0;
        u.trz = 0;
        order(i, IDLE, u.p);
        u.home = u.p;
        if (dw && od) {
            int b = -1;
            float bd = 1e9f;
            for (size_t k = 0; k<U.size(); k++)
                if (U[k].on && U[k].od == od && U[k].own == st && dist(U[k].p, u.p)<bd)
                    bd = dist(U[k].p, u.p), b = (int)k;
            if (b >= 0) dowodca(b);
        }
        if (st<NEU) recount(st);
        recount(o);
        ev(EV_PRZEJ, u.p, i, o);
    }  // mag, guru, szaman: poza walka sam leczy najciezej rannego sojusznika w poblizu
    void leczMag(int i, float dt) {
        Unit&u = U[i];
        if ((u.lecT -= dt)>0) return;
        u.lecT = .5f+rng.f()*.3f;
        if (u.walT>0 || u.tgt) return;
        int b = -1;
        float bf = .8f;
        for (size_t k = 0; k<U.size(); k++) {
            Unit&q = U[k];
            if (!q.on || wr(q.own, u.own) || q.zycie>0 || q.walT>0 || q.hp >= q.maxhp*8/10 || dist(q.p, u.p)>LECR) continue;
            float f = q.hp/(float)q.maxhp;
            if (f<bf) bf = f, b = (int)k;
        }
        if (b<0) return;
        Unit&q = U[b];
        q.hp = std::min(q.maxhp, q.hp+std::max(1, int(LECZ*silaU(MAGE)*hart(u.own, MAGE)*(u.dow ? 1.5f : 1.f))));
        u.lecT = LECT*(.75f+.5f*rng.f());
        if (u.atk <= 0 && !u.moving && !u.tgt) u.atk = .9f;
        ev(EV_LECZ, q.p, b, i);
    }
    // o ile gracz ustepuje najsilniejszemu wrogowi: 0 gdy ma co najmniej 80% jego ludzi, 1 gdy 40% i mniej
    float slab(int o) const {
        if (tryb == 2 || o<0 || o >= np || !pl[o].alive) return 0;
        int m = 0;
        for (int i = 0; i<np; i++)
            if (pl[i].alive && wr(i, o)) m = std::max(m, pl[i].pop);
        return m<20 ? 0.f : std::max(0.f, std::min(1.f, (.8f-pl[o].pop/(float)m)/.4f));
    }
    static constexpr float SLSZ = .5f, SLRU = .35f, SLXP = .35f;  // slabszy: szybsze szkolenie, zwrot rudy za poleglych; silniejszy: mniej doswiadczenia
    int wartX(const Unit&u) {
        int k = kosR(u.type)+kosD(u.type);
        return std::max(1, k ? k/(u.own<np ? ileW(pl[u.own].fac, u.type) : ile(u.type)) : int(UD[u.type].hp*.08f));
    }
    void dosw(int src, int x) {
        Unit*z = gu(src);
        if (!z || z->own<0 || z->own >= np || z->type == WORK || z->zycie>0 || !(kosR(z->type)+kosD(z->type))) return;
        bool aw = 0;
        x += x*pl[z->own].mo[M_NAUKA]/100;
        for (int k : sklad(int(z-&U[0]))) {
            Unit&u = U[k];
            u.xp += x;
            while (u.poz<pozM(u.type) && u.xp >= progX(u.type, u.poz)) {
                float b = pozB(u.type);
                int m = int(u.maxhp*b/(1+b*u.poz)+.5f);
                u.poz++;
                u.maxhp += m;
                u.hp = std::min(u.maxhp, u.hp+m+u.maxhp/5);
                aw = 1;
            }
        }
        if (aw) ev(EV_AWANS, z->p, int(z-&U[0]), z->poz);
    }
    // ---------- Kolejki rozkazow i patrole ----------
    std::vector<Kol>KO_;
    int kolN = 0;
    float kolT = 0;
    void kolDodaj(const std::vector<int>&id, int o, Krok k, bool pat) {
        if (id.empty()) return;
        Kol*q = 0;
        for (int i : id)
            for (auto&x : KO_)
                if (!q && U[i].kol && x.id == U[i].kol && x.own == o && x.pat == pat) q = &x;
        if (!q) {
            KO_.push_back(Kol());
            q = &KO_.back();
            q->id = ++kolN;
            q->own = o;
            q->pat = pat;
            if (pat) {
                V c{};
                for (int i : id) c.x += U[i].p.x/id.size(), c.z += U[i].p.z/id.size();
                q->k[0] = {AMOVE, c, 0};
                q->k[1] = k;
                q->n = 2;
                q->i = 1;
                for (int i : id) U[i].kol = q->id;
                rozkaz(id, AMOVE, k.g);
                return;
            }
        }
        if (q->n<8) q->k[q->n++] = k;
        for (int i : id) U[i].kol = q->id;
    }
    void kolejki(float dt) {
        if ((kolT -= dt)>0) return;
        kolT = .25f;
        for (size_t j = 0; j<KO_.size();) {
            int id = KO_[j].id, wol = 0;
            bool bije = 0;
            std::vector<int>v;
            for (size_t i = 0; i<U.size(); i++)
                if (U[i].on && U[i].kol == id && U[i].own == KO_[j].own) {
                    v.push_back((int)i);
                    bije |= U[i].ord == IDLE && U[i].tgt;
                    wol += U[i].ord == IDLE && !U[i].tgt;
                }
            if (v.empty()) {
                KO_.erase(KO_.begin()+j);
                continue;
            }
            if (bije || wol*10<(int)v.size()*8) {
                j++;
                continue;
            }
            Kol&q = KO_[j];
            Krok k;
            if (q.pat) q.i = (q.i+1)%q.n, k = q.k[q.i];
            else {
                bool ok = 0;
                while (q.n && !ok) {
                    k = q.k[0];
                    q.n--;
                    for (int i = 0; i<q.n; i++) q.k[i] = q.k[i+1];
                    V c;
                    int o;
                    float R;
                    ok = !k.tgt || (tinfo(k.tgt, c, o, R) && (o<0 || wr(o, q.own)));
                    if (k.tgt && ok) k.g = c;
                }
                if (!q.n) {
                    for (int i : v) U[i].kol = 0;
                    KO_.erase(KO_.begin()+j);
                    if (!ok) continue;
                } else j++;
                rozkaz(v, k.ord, k.g, k.tgt);
                continue;
            }
            j++;
            rozkaz(v, k.ord, k.g, k.tgt);
        }
    }

    // ---------- Osady: garnizon, nagroda i dochód ----------
    static constexpr int OSR_ = 500, OSD_ = 250, OSDR = 15, OSDD = 10;  // skrzynia; dostawa co 15 s dla trzymajacego
    std::vector<Osa>OS;
    int osadaIle(const Osa&o) {
        int n = 0;
        for (auto&u : U) n += u.on && u.own == NEU && u.mine == o.leg;
        return n;
    }
    bool osadaZ(int b) {  // flagi osady pilnuje jeszcze garnizon
        for (auto&o : OS)
            if (o.fl && gb(o.fl) == &B[b]) return !o.stan;
        return 0;
    }
    void garnizony() {
        if (nauka) {
            OS.clear();
            return;
        }
        for (auto&o : OS) {
            for (int st = 0; st<2 && !o.fl; st++) {  // flaga stoi przy bramie, srodek osady zostaje przejezdny
                V f{o.p.x+sinD(o.kat+st*3.14159f)*620, o.p.z+cosD(o.kat+st*3.14159f)*620};
                int x = int(f.x/CELL+.5f)-2, z = int(f.z/CELL+.5f)-2;
                bool bl = 0;
                for (auto&b : B) bl |= b.on && flaga(b.type) && dist(b.p, f)<2300;
                for (int b = z; b<z+4; b++)
                    for (int a = x; a<x+4; a++) bl |= !fr(a, b);
                if (bl) continue;
                int b = addB(NEU, FLA, x, z);
                mark(x, z, 4, 0);
                mark(x+1, z+1, 2, 2);
                B[b].var = 1;
                o.fl = bref(b);
            }
            o.leg = (int)L.size();
            L.push_back({o.p, WILK, 0, 0, 90});
            for (int k = 0; k<13; k++) {  // wodz, wojownicy w srodku i strzelcy
                float a = k*.5236f, r = k ? 430 : 300;
                int u = addU(NEU, !k ? LORD : k%3 ? (o.typ ? GUARD : INF) : ARCH, {o.p.x+sinD(a)*r, o.p.z+cosD(a)*r});
                if (u<0) continue;
                U[u].mine = o.leg;
                U[u].wyg = o.typ ? 3 : 1;
                U[u].home = U[u].p;
                U[u].work = rng.r(2, 14);
                U[u].hp = U[u].maxhp = U[u].maxhp*(!k ? 6 : o.typ ? 2 : 3);
            }
        }
    }
    bool osadaNagroda(int o, int i, int co) {
        if (i<0 || i >= (int)OS.size() || OS[i].stan != 1 || OS[i].kto != o) return 0;
        Osa&s = OS[i];
        s.stan = 2;
        if (co) {
            int u = oddzial(o, GUARD, {s.p.x, s.p.z+420});
            if (u >= 0)
                for (int k : sklad(u)) {
                    U[k].wyg = s.typ ? 3 : 1;
                    awansuj(U[k]);
                }
            recount(o);
        } else pl[o].ore += OSR_, pl[o].wood += OSD_;
        ev(EV_OSADA, s.p, co ? 2 : 1, o);
        return 1;
    }
    // jeden poziom na start, taki sam jak z doswiadczenia
    void awansuj(Unit&u) {
        u.xp = progX(u.type, u.poz++);
        u.hp = u.maxhp += int(u.maxhp*pozB(u.type)/(1+pozB(u.type)*(u.poz-1))+.5f);
    }
    // Ten sam warunek i tempo co leczenie: oddzial od 2. poziomu, poza walka, 1% swojego stanu na sekunde.
    // Najpierw zdrowieja ranni, potem po kolei wracaja polegli, az do liczby z dnia wyszkolenia.
    float odrT = 0;
    void odrodz(float dt) {
        if ((odrT -= dt)>0) return;
        odrT = 1;
        if (tryb == 2) aiZdol(NEU);  // Sniacy z ostatniej fali obrony
        struct O{int n = 0, lid = -1; bool ok = 1;};
        static std::vector<O>o;
        o.assign(odN+1, O());
        for (size_t i = 0; i<U.size(); i++) {
            Unit&u = U[i];
            if (!u.on || !u.odM || !u.od || u.od>odN || u.own<0 || u.own >= np) continue;
            O&q = o[u.od];
            q.n++;
            if (q.lid<0 || u.dow) q.lid = (int)i;
            if (u.poz<1 || u.zycie>0 || u.spok<REGC-.1f || u.hp<u.maxhp || u.tgt || u.sen>0) q.ok = 0;
        }
        for (int d = 1; d<(int)o.size(); d++) {
            const O q = o[d];
            if (q.lid<0 || !q.ok || q.n >= U[q.lid].odM) continue;
            const int own = U[q.lid].own;
            const float po = popW(pl[own].fac, U[q.lid].type);
            for (U[q.lid].odr += U[q.lid].odM*REGU; U[q.lid].odr >= 1; U[q.lid].odr -= 1) {
                float zaj = 0;  // zwolnione miejsce mogl juz zajac inny oddzial
                for (auto&u : U)
                    if (u.on && u.own == own && u.zycie <= 0 && u.type != ELITA && u.type != WORK && !u.dom) zaj += popW(pl[own].fac, u.type);
                if (zaj+po+qpop(own)>pl[own].cap+.01f || !dolacz(q.lid)) {
                    U[q.lid].odr = 1;
                    break;
                }
            }
        }
    }
    bool dolacz(int l) {
        std::vector<int>id = sklad(l);
        const int M = U[l].odM, od = U[l].od, own = U[l].own, t = U[l].type;
        if ((int)id.size() >= M) return 0;
        int k = 0;
        for (; k<M; k++) {
            bool zaj = 0;
            for (int i : id) zaj |= U[i].wz == k+od*5;
            if (!zaj) break;
        }
        V p = U[l].p;
        const float a = rng.r(0, 6.283f);
        int n = addU(own, t, freeNear({p.x+sinD(a)*200, p.z+cosD(a)*200}, p));
        if (n<0) return 0;
        const Unit&w = U[l];
        Unit&u = U[n];
        u.od = od;
        u.odM = M;
        u.wz = k+od*5;
        u.wyg = w.wyg;
        u.dir = u.face = w.dir;
        if (t == GOLEM && !rodzG(u.wz)) u.hp = u.maxhp = u.maxhp*7/5;
        while (u.poz<w.poz) awansuj(u);
        u.xp = w.xp;
        order(n, w.ord == MOVE || w.ord == AMOVE ? w.ord : IDLE, w.ord == MOVE || w.ord == AMOVE ? w.goal : u.p);
        u.kol = w.kol;
        u.trz = w.trz;
        u.spok = REGC;
        u.rozs = 1;  // caly oddzial rowna szereg z nowym w srodku
        recount(own);
        ev(EV_LECZ, u.p, n, n);
        return 1;
    }
    float osT = 0;
    void osadyKrok(float dt) {
        if ((osT -= dt)>0) return;
        osT = .5f;
        for (size_t i = 0; i<OS.size(); i++) {
            Osa&o = OS[i];
            if (!o.stan) {
                if (osadaIle(o)) continue;
                if (o.kto<0 || !pl[o.kto].alive) {
                    o.stan = 2;
                    continue;
                }
                o.stan = 1;
                o.t = 45;
                ev(EV_OSADA, o.p, 0, o.kto);
            }
            if (o.stan == 1) {
                o.t -= .5f;
                if (!pl[o.kto].alive) o.stan = 2;
                else if (!pl[o.kto].human) osadaNagroda(o.kto, (int)i, pl[o.kto].chr != BUDOWNICZY);
                else if (o.t <= 0) osadaNagroda(o.kto, (int)i, 0);
            }
            Bld*b = gb(o.fl);
            if (!b || b->own >= np || b->sporny) continue;
            if ((o.dan += .5f)<15) continue;
            o.dan = 0;
            Player&p = pl[b->own];
            p.ore += OSDR;
            p.wood += OSDD;
            p.zeb += OSDR+OSDD;
        }
    }
    void hurt(int r, int d, int by, int src) {
        V p;
        int own;
        float R;
        if (!tinfo(r, p, own, R)) return;
        if (auto*f = gb(r))
            if (flaga(f->type)) return;
        if (auto*t = gt(r)) {
            V f = p;
            if (auto*u = gu(src)) f = u->p;
            t->hit = .3f;
            ev(EV_CHOP, p);
            cut(*t, d, f);
            return;
        }
        if (auto*a = gu(src)) a->walT = WALT;
        if (auto*u = gu(r)) {
            u->walT = WALT;
            if (int ob = u->aO+(u->trans>0 ? 35 : 0)) {
                float q = d*100.f/(100+ob);
                d = std::max(1, int(q+rng.f()));
            }
            if (u->type == HERO0 && upMa(own, UP_RUNY)) d = std::max(1, d/2);
            if (int st = u->type != WORK && own<np ? upSt(own, UP_PANC) : 0) d = std::max(1, int(d*(1-.01f*UPP*st)+rng.f()));
            if (u->las>0) d = std::max(1, d/2);
            u->barT = BARC;
            if (u->bar>0) {
                int q = std::min(d, (int)ceilf(u->bar));
                u->bar = std::max(0.f, u->bar-q);
                d -= q;
            }
            u->hp -= d;
            u->hurt = 2;
            if (u->stan == 2) u->sen = 0;
            if (u->type == SNI && src)
                if (auto*q = gu(src))
                    if (q->type >= HERO0) src = 0;
            if (own == NEU) {
                if (src)
                    for (auto&x : U)
                        if (x.on && x.own == NEU && x.mine == u->mine && !x.tgt && x.type != WORK) x.tgt = src;
            } else if (u->ord == IDLE && !u->trz && u->type != WORK && src && edge(u->p, src)<3500) {
                for (int k : sklad(int(u-&U[0])))
                    if (U[k].ord == IDLE && U[k].sen <= 0) {
                        V h = U[k].home;
                        order(k, AMOVE, h);
                        U[k].tgt = src;
                    }
            }
            if (own == NEU && by >= 0 && by<np)
                for (auto&x : OS)
                    if (!x.stan && x.leg == u->mine) x.kto = by;
            if (u->hp <= 0) {
                u->on = 0;
                if (u->type >= HERO0 && own<np && u->zycie <= 0) pl[own].hPoz[u->type-HERO0] = u->poz, pl[own].hXp[u->type-HERO0] = u->xp;
                if (u->od)
                    for (auto&x : U)
                        if (x.on && x.od == u->od && x.own == u->own) x.rozs = 1;
                if (src && wr(by, own)) dosw(src, int(wartX(*u)*(1-SLXP*slab(own))+.5f));
                if (u->zad) zadPadl(*u, by, src);
                if (u->ogn == 1 && by >= 0 && by<np) {
                    pl[by].ore += OGNN;
                    if (src) dosw(src, OGNN/2);
                    ev(EV_OGNJ, p, OGNN, by);
                }
                if (by >= 0 && by<np && wr(by, own)) pl[by].ore += wartX(*u)*(pl[by].mo[M_LUPY]+(upMa(by, UP_HARACZ) ? HARACZ : 0))/100;
                if (u->dow && u->od) {
                    int b = -1;
                    float bd = 1e9f;
                    for (size_t k = 0; k<U.size(); k++)
                        if (U[k].on && U[k].od == u->od && U[k].own == u->own && dist(U[k].p, u->p)<bd)
                            bd = dist(U[k].p, u->p), b = (int)k;
                    if (b >= 0) dowodca(b);
                }
                if (u->type != WORK && u->zycie <= 0 && own<np && by != own) pl[own].ore += int(wartX(*u)*SLRU*slab(own));
                pl[own].lost++;
                pl[by].kills++;
                ev(EV_DIE, p, int(u-&U[0]), own);
                recount(own);
            }
        } else if (auto*b = gb(r)) {
            if (murow(b->type) || b->type == WIE) {
                auto*a = gu(src);
                if (!a || a->type != KATA) d = std::max(1, int(d*WYTM+.5f));
            }
            b->hp -= d;
            b->hurt = 3;
            if (b->type == GNI && src)
                for (auto&x : U)
                    if (x.on && x.own == NEU && x.mine == b->var && dziki(x.type) && !x.tgt) x.tgt = src;
            if (b->hp <= 0) {
                b->on = 0;
                if (src && wr(by, own)) dosw(src, (BD[b->type].ore+BD[b->type].wood)/4);
                zwolnij(int(b-&B[0]));
                ev(EV_BDIE, p, int(b-&B[0]), own);
                pl[by].kills++;
                int t = b->type;
                if (t == GNI) {
                    int ty = L[b->var].typ-WILK;
                    if (by<np) pl[by].ore += GNO[ty];
                    if (src) dosw(src, GNO[ty]/2);
                    ev(EV_GNI, p, ty, by);
                }
                if (own<np) {
                    for (auto&j : b->q) pl[own].ore += kosR(j.type)/2;
                    if (b->bJob >= 0) pl[own].ore += BD[b->bJob].ore/2, pl[own].wood += BD[b->bJob].wood/2;
                }
                b->q.clear();
                b->bJob = -1;
                if (ogolny(t) && b->ul >= 0)  // wspolne ulepszenie konczy inny taki budynek
                    for (auto&q : B)
                        if (q.on && q.own == own && q.type == t && q.ul<0) {
                            q.ul = b->ul, q.ulk = b->ulk;
                            break;
                        }
                recount(own);
                if (t == HQ) {
                    int fx = b->cx+3, fz = b->cz+3;
                    muryPrecz(r);
                    if (!bazy(own)) elim(own);
                    else if (!has(own, HQ)) {
                        pl[own].bezTw = 1;
                        float bd = 1e9f;
                        V s = pl[own].start;
                        for (auto&q : B)
                            if (q.own == own && baza(q) && dist(q.p, p)<bd) bd = dist(q.p, p), s = q.p;
                        pl[own].start = s;
                        ev(EV_BEZTW, s, own, bazy(own));
                    } else
                        for (auto&q : B)
                            if (q.on && q.own == own && q.type == HQ) {
                                pl[own].start = q.p;
                                break;
                            }
                    addB(NEU, FLA, fx, fz);
                }
            }
        }
        if (pl[own].human) ev(EV_ATTACKED, p, own);
        for (int o = 0; o<np; o++)
            if (!wr(o, own) && !pl[o].human && pl[o].alive) defend(o, p, src);
    }
    void elim(int o) {
        pl[o].alive = 0;
        ev(EV_OUT, pl[o].start, o);
        for (size_t i = 0; i<U.size(); i++)
            if (U[i].on && U[i].own == o) {
                U[i].on = 0;
                ev(EV_DIE, U[i].p, (int)i, o);
            }
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].own == o && flaga(B[i].type)) przejmij(B[i], NEU);
            else if (B[i].on && B[i].own == o) {
                B[i].on = 0;
                zwolnij((int)i);
                ev(EV_BDIE, B[i].p, (int)i, o);
            }
        int w = -1;
        bool wal = 0;
        for (int i = 0; i<np; i++)
            if (pl[i].alive) {
                if (w<0) w = i;
                else wal |= wr(w, i);
            }
        if (!wal && !wolna && (tryb != 2 || w<0)) over = 1, winner = w;
    }  // --- zwarcie: najwyzej MAXA atakujacych wrecz na jednego, trzy ciosy, krazenie, slabe punkty i bloki ---
    static constexpr int MAXA = 3;
    // bohatera i olbrzyma da sie otoczyc
    static int maxA(int t) {return t >= HERO0 || duzy(t) ? 6 : MAXA;}
    static constexpr float NAPV = 55;
    std::vector<int>zaj, strazy;

    // ---------- Walka: ciosy, krążenie, przepychanie i wybór celu ----------
    static bool wrecz(int t) {return !UD[t].rng && t != WORK && t != SNI;}
    static bool szermierz(int t) {
        return t == INF || t == GUARD || t == LORD || t == SZKIEL || t == ELITA || t == ORKN
            || (t >= HERO0 && t != SNI && !UD[t].rng);
    }
    static float szBlok(int t) {
        return t == GOMEZ || t == LEE ? .45f : t == ELITA ? .42f : t == LORD ? .38f : t >= HERO0 && !UD[t].rng
            && t != SNI ? .35f : t == GUARD ? .2f : t == INF || t == ORKN || t == SZKIEL ? .1f : 0.f;
    }  // elita paruje najczesciej
    void miejscaZ() {
        zaj.assign(U.size(), 0);
        for (auto&u : U)
            if (u.on && u.wal) {
                Unit*c = gu(u.wal);
                if (!c || u.tgt != u.wal || dist(u.p, c->p)>560) u.wal = 0;
                else zaj[c-&U[0]]++;
            }
    }  // z ktorej strony pada cios: 1 przod, 0 bok, -1 plecy
    static int strona(const Unit&c, V a) {
        float dx = a.x-c.p.x, dz = a.z-c.p.z, l = std::max(1.f, len(dx, dz)), f = (sinD(c.dir)*dx+cosD(c.dir)*dz)/l;
        return f<-.35f ? -1 : f<.35f ? 0 : 1;
    }
    // napor: walczace formacje wchodza w siebie, a silniejsza spycha slabsza i idzie do przodu
    bool paruje(Unit&c, int t, int st) {
        float s = szBlok(c.type);
        if (st<0 || c.sen>0 || c.knT>0 || c.chw>0) return 0;
        if (c.man == 2 && c.manT>0) return 1;  // w odskoku zaden cios z przodu go nie siega, nawet trolla
        if (s <= 0 || duzy(t) || c.blok>0) return 0;
        if (!st) s *= .5f;
        size_t ja = &c-&U[0];
        if (ja<zaj.size() && zaj[ja]>1) s /= 1+.3f*(zaj[ja]-1);  // otoczony paruje rzadziej
        if (rng.f() >= s) return 0;
        bool zw = !szermierz(t);  // zebow i pazurow nie da sie sparowac bronia, mozna tylko odskoczyc
        if (c.man <= 0 && !c.trz && rng.f()<(zw ? .6f : .2f)+.15f*styl(c) && cofnij(c, 2)) {  // zamiast parowac odskakuje
            c.atk = 0;
            c.cd = std::max(c.cd, .6f);
            return 1;
        }
        if (zw) return 0;
        c.blok = .5f;
        c.cd = std::max(c.cd, .3f);
        ev(EV_BLOK, c.p, int(&c-&U[0]), t);
        return 1;
    }  // krok w bok wokol przeciwnika, w strone jego plecow (c) albo stale w jedna strone, gdy czeka na miejsce
    float napT = 0;
    static float masa(const Unit&u) {
        const UDef&d = UD[u.type];
        return sqrtf(std::max(1.f, (float)u.hp*d.dmg/std::max(.3f, d.cd)));
    }
    void napor(float dt) {
        if ((napT -= dt) <= 0) {
            napT = .25f;
            std::vector<int>E;
            for (size_t i = 0; i<U.size(); i++) {
                U[i].nap = {0, 0};
                if (U[i].on && U[i].type != WORK && U[i].sen <= 0 && U[i].own >= 0) E.push_back((int)i);
            }
            for (int i : E) {
                Unit&u = U[i];
                if (u.type == SNI || u.type == KATA || (!u.wal && !(i<(int)zaj.size() && zaj[i]))) continue;
                float A = 0, B = 0;
                V a{}, b{};
                for (int j : E) {
                    Unit&q = U[j];
                    float dx = q.p.x-u.p.x;
                    if (dx>650 || dx<-650) continue;
                    float dz = q.p.z-u.p.z;
                    if (dx*dx+dz*dz>650*650.f) continue;
                    float m = masa(q);
                    if (wr(q.own, u.own)) B += m, b.x += dx*m, b.z += dz*m;
                    else A += m, a.x += dx*m, a.z += dz*m;
                }
                if (B <= 0 || A <= 0) continue;
                float r = (A-B)/(A+B);
                if (r<.06f && r>-.06f) continue;
                float dx = b.x/B-a.x/A, dz = b.z/B-a.z/A, l = len(dx, dz);
                if (l<25) continue;
                float v = std::max(-NAPV, std::min(NAPV, r*NAPV*2.2f))*(r>0 ? 1.2f : duzy(u.type) || u.type >= HERO0
                    ? .5f : 1.3f);
                u.nap = {dx/l*v, dz/l*v};
            }
        }
        for (auto&u : U)
            if (u.on && (u.nap.x != 0 || u.nap.z != 0) && u.sen <= 0) {
                size_t k = &u-&U[0];
                if (k<zaj.size() && zaj[k] >= maxA(U[k].type)) {
                    u.nap = {0, 0};
                    continue;
                }  /* otoczony przez trzech: stoi */
                V n{u.p.x+u.nap.x*dt, u.p.z+u.nap.z*dt};
                if (fr(int(n.x/CELL), int(n.z/CELL))) u.p = n;
            }
    }
    // wyszkolenie jak w Gothicu: 0 nowicjusz, 1 wyszkolony, 2 mistrz; zalezy od rodzaju wojska i awansow
    static int styl(const Unit&u) {
        int t = u.type;
        int s = t == GOMEZ || t == LEE || t == ELITA ? 2 : t == GUARD || t == LORD || t == ORKN || t >= HERO0 ? 1 : 0;
        return std::min(2, s+(u.poz >= (t<HERO0 ? 2 : 3)));
    }
    // krok (1) albo odskok (2) w tyl, tylko gdy za plecami jest wolne miejsce
    bool cofnij(Unit&u, int jak) {
        float L = jak == 2 ? ODSKOK : KROKT;
        V k{-sinD(u.dir), -cosD(u.dir)}, q{u.p.x+k.x*L, u.p.z+k.z*L};
        if (!fr(int(q.x/CELL), int(q.z/CELL)) || !fr(int((u.p.x+q.x)/2/CELL), int((u.p.z+q.z)/2/CELL))) return 0;
        for (auto&x : U)
            if (x.on && &x != &u && fabsf(x.p.x-q.x)<55 && fabsf(x.p.z-q.z)<55) return 0;
        u.man = jak;
        u.manT = jak == 2 ? ODST : KROKC;
        u.manK = k;
        return 1;
    }
    // po serii ciosow: odskok, krok w tyl albo od razu krazenie; lepiej wyszkoleni czesciej odskakuja
    void manewr(Unit&u) {
        static const int J[3] = {15, 35, 55}, K[3] = {35, 30, 20};
        int s = styl(u), r = rng.n()%100;
        u.manS = rng.n()&1 ? 1 : -1;
        u.man = 0;
        if (u.trz) return;
        if (r<J[s]) cofnij(u, 2);
        else if (r<J[s]+K[s]) cofnij(u, 1);
    }
    // ruch w manewrze; 0 = pora nacierac
    bool wManewrze(Unit&u, V p, float e, float zas, float dt) {
        if (u.man<=0) return 0;
        u.path.clear();
        u.dir = atanD(p.x-u.p.x, p.z-u.p.z);
        if (u.man<3) {
            if (u.manT>0) {
                float f = 1-u.manT/ODST;  // tempo odskoku z animacji Gothica: wybicie, lot, ladowanie
                float v = u.man == 1 ? KROKT/KROKC : ODSKOK/ODST*(f<.25f ? 1.2f : f<.5f ? 2.12f : .34f);
                V n{u.p.x+u.manK.x*v*dt, u.p.z+u.manK.z*v*dt};
                if (fr(int(n.x/CELL), int(n.z/CELL))) u.p = n;
                u.cof = u.man;
                return 1;
            }
            u.man = 3;
        }
        if (e>zas+320 || u.cd <= std::max(0.f, e-zas)/UD[u.type].speed+.05f) {
            u.man = 0;
            return 0;
        }
        okraz(u, p, 0, dist(u.p, p), KRAZ, dt, u.manS);
        return 1;
    }
    static constexpr float ODSKOK = 150, ODST = .5f, KROKT = 85, KROKC = .65f, KRAZ = 250;
    // Jednostki nie stoja na sobie. Kazda para jest sprawdzana, wiec pozycje leza w ciasnych tablicach i procesor
    // odrzuca dalekie po cztery naraz. Kolejnosc par jest stala, bo od niej zalezy zgodnosc meczow w sieci.
    void rozepchnij(float dt) {
        static std::vector<float>X, Z_;
        static std::vector<int>I;
        X.clear(), Z_.clear(), I.clear();
        for (size_t i = 0; i<U.size(); i++)
            if (U[i].on) X.push_back(U[i].p.x), Z_.push_back(U[i].p.z), I.push_back((int)i);
        int n = (int)I.size();
        for (int k = 0; k<4; k++) X.push_back(1e9f), Z_.push_back(1e9f);  // dopelnienie ostatniej czworki
        const __m128 R = _mm_set1_ps(170), znak = _mm_set1_ps(-0.f);
        for (int a = 0; a<n; a++)
            for (int b = a+1; b<n; b += 4) {
                __m128 x = _mm_andnot_ps(znak, _mm_sub_ps(_mm_loadu_ps(&X[b]), _mm_set1_ps(X[a]))),
                    z = _mm_andnot_ps(znak, _mm_sub_ps(_mm_loadu_ps(&Z_[b]), _mm_set1_ps(Z_[a])));
                if (!_mm_movemask_ps(_mm_and_ps(_mm_cmple_ps(x, R), _mm_cmple_ps(z, R)))) continue;
                for (int c = b; c<b+4 && c<n; c++) {
                    Unit&u = U[I[a]], &q = U[I[c]];
                    if (!rozepchnij(u, q, dt)) continue;
                    X[a] = u.p.x, Z_[a] = u.p.z, X[c] = q.p.x, Z_[c] = q.p.z;
                }
            }
    }
    // odstep w zwarciu od wroga i od swoich: walczacy potrzebuja miejsca na krazenie i odskoki
    static constexpr float ZWW = 115, ZWS = 150;
    bool rozepchnij(Unit&a, Unit&b, float dt) {
        float dx = b.p.x-a.p.x, dz = b.p.z-a.p.z;
        if (dx>170 || dx<-170 || dz>170 || dz<-170) return 0;
        float mn = a.type == SNI || b.type == SNI ? 170 : duzy(a.type) || duzy(b.type) ? 165
            : (a.wal || b.wal) && wr(a.own, b.own) ? ZWW : a.wal || b.wal ? ZWS : 105, d = len(dx, dz);
        if (d >= mn) return 0;
        if (d<1) dx = rng.r(-1, 1), dz = rng.r(-1, 1), d = std::max(.1f, len(dx, dz));
        float k = (mn-d)*.5f*std::min(1.f, dt*8)/d;
        auto mv = [&](Unit&u, float s) {
            V n{u.p.x+dx*k*s, u.p.z+dz*k*s};
            if (fr(int(n.x/CELL), int(n.z/CELL))) u.p = n;
        };
        mv(a, -1);
        mv(b, 1);
        return 1;
    }
    void okraz(Unit&u, V p, const Unit*c, float R, float v, float dt, int str = 0) {
        float dx = u.p.x-p.x, dz = u.p.z-p.z, l = std::max(1.f, len(dx, dz));
        dx /= l;
        dz /= l;
        int s = str ? str : (int(&u-&U[0])&1) ? 1 : -1;
        if (c) {
            float b = c->dir+3.1415927f-atanD(dx, dz);
            while (b>3.1415927f) b -= 6.2831853f;
            while (b<-3.1415927f) b += 6.2831853f;
            if (fabsf(b)<.4f) return;
            s = b>0 ? 1 : -1;
        }
        float r = std::max(-60.f, std::min(60.f, R-l));
        V n{u.p.x+(dz*s*v+dx*r)*dt, u.p.z+(-dx*s*v+dz*r)*dt};
        if (!fr(int(n.x/CELL), int(n.z/CELL))) return;
        u.p = n;
        u.okr = s;
        u.dir = atanD(p.x-n.x, p.z-n.z);
    }
    int nearest(const Unit&u, float R) {
        int best = 0, peln = 0;
        R = std::max(R, UD[u.type].range+100);
        float bd = R, bp = R;
        bool zw = wrecz(u.type);
        bool obl = u.type == KATA && !upMa(u.own, UP_AMUN);
        auto bud = [&] {
            if (!best && (u.own != NEU || u.fala))
                for (size_t i = 0; i<B.size(); i++)
                    if (B[i].on && wr(B[i].own, u.own) && !flaga(B[i].type) && B[i].type != GNI
                        && (u.type == KATA || (B[i].type != MUR && B[i].type != BRA))) {
                        float d = edge(u.p, bref((int)i));
                        if (d<bd) bd = d, best = bref((int)i);
                    }
        };
        if (obl) {
            bud();
            if (best) return best;
        }
        for (size_t i = 0; i<U.size(); i++)
            if (U[i].on && wr(U[i].own, u.own)) {
                float d = dist(u.p, U[i].p);
                if (d>R || (u.type == SNI && U[i].type >= HERO0)) continue;
                d += (U[i].type == WORK ? 250 : 0)+(U[i].own == NEU ? 600 : 0)
                    -(kontra(u.type, u.own, U[i].type, 0)>1.7f ? 450 : 0);
                if (zw && i<zaj.size() && zaj[i] >= maxA(U[i].type) && u.wal != uref((int)i)) {
                    if (d<bp) bp = d, peln = uref((int)i);
                    continue;
                }
                if (d<bd) bd = d, best = uref((int)i);
            }
        bud();
        return best ? best : peln;
    }  // strzelcy z oddzialu: kazdy celuje w innego wroga; ten sam dopiero, gdy wrogow w zasiegu jest za malo
    int celStrz(int i) {
        Unit&u = U[i];
        Unit*g = gu(u.tgt);
        if (!u.od || !g) return u.tgt;
        static std::vector<int>ile;
        ile.assign(U.size(), 0);
        int kol = 0;
        for (size_t k = 0; k<U.size(); k++)
            if ((int)k != i && U[k].on && U[k].od == u.od && U[k].own == u.own && UD[U[k].type].rng) {
                kol++;
                if (Unit*c = gu(U[k].cel)) ile[c-&U[0]]++;
            }
        if (!kol) return u.tgt;
        float R = UD[u.type].range;
        auto ok = [&](const Unit&q) {
            return q.on && wr(q.own, u.own) && q.type != SNI && (q.own != NEU || g->own == NEU)
                && edge(u.p, uref(int(&q-&U[0]))) <= R;
        };
        if (Unit*c = gu(u.cel))
            if (ok(*c) && !ile[c-&U[0]]) return u.cel;
        int best = 0;
        float bd = 1e9f;
        for (size_t k = 0; k<U.size(); k++)
            if (ok(U[k])) {
                float d = dist(u.p, U[k].p)+ile[k]*10000.f+(U[k].type == WORK ? 250 : 0)
                    -(kontra(u.type, u.own, U[k].type, 0)>1.7f ? 450 : 0);
                if (d<bd) bd = d, best = uref((int)k);
            }
        return best ? best : u.tgt;
    }
    bool fight(int i, float dt) {
        Unit&u = U[i];
        UDef d = UD[u.type];
        if (u.zad >= 4) d.range = u.zad == 4 ? 420 : 300;
        if (u.ogn) d.range = OGNZ;
        const bool glaz = u.type == TROLL && !u.ogn && gb(u.tgt) && upMa(u.own, UP_GLAZY);
        if (glaz) d.range = GLAZR;
        V p;
        int o;
        float R;
        if (!tinfo(u.tgt, p, o, R) || !wr(o, u.own)) {
            u.tgt = 0;
            return 0;
        }
        if (u.type == SNI)
            if (auto*c = gu(u.tgt))
                if (c->type >= HERO0) {
                    u.tgt = 0;
                    if (u.ord == ATTACK) u.ord = IDLE, u.home = u.p;
                    return 0;
                }
        float e = edge(u.p, u.tgt);
        if (wrecz(u.type) && u.wal != u.tgt && e<d.range+240)
            if (Unit*c = gu(u.tgt)) {
                size_t k = c-&U[0];
                if (k<zaj.size() && zaj[k] >= maxA(U[k].type)) {
                    // komplet: krazy obok i wypatruje innego celu
                    if ((u.czeka += dt)>.9f) {
                        u.czeka = 0;
                        int t = nearest(u, 900);
                        if (t && t != u.tgt) {
                            Unit*q = gu(t);
                            if (!q || zaj[q-&U[0]]<maxA(q->type)) {
                                u.tgt = t;
                                return 1;
                            }
                        }
                    }
                    u.path.clear();
                    okraz(u, p, 0, d.range+200, 150, dt);
                    return 1;
                }
                u.wal = u.tgt;
                u.czeka = 0;
                if (k<zaj.size()) zaj[k]++;
            }
        bool sz = szermierz(u.type);
        if (sz && u.atk <= 0) {
            if (u.man<0) gu(u.tgt) ? manewr(u) : void(u.man = 0);
            if (wManewrze(u, p, e, d.range, dt)) return 1;
        }
        if (e <= d.range && u.cd>0 && u.blok <= 0 && u.atk <= 0 && wrecz(u.type) && !duzy(u.type))
            if (Unit*c = gu(u.tgt)) {
                u.path.clear();
                u.dir = atanD(p.x-u.p.x, p.z-u.p.z);
                okraz(u, p, c, 40+d.range*.75f, sz ? KRAZ : 170.f, dt);
                return 1;
            }  // miedzy ciosami obchodzi wroga
        if (e <= d.range) {
            int cl = u.tgt;
            if (d.rng && u.type != KATA) {
                V q;
                int oo;
                float rr;
                if (u.cd <= 0 || !tinfo(u.cel, q, oo, rr) || !wr(oo, u.own)) u.cel = celStrz(i);
                cl = u.cel;
                if (tinfo(cl, q, oo, rr)) p = q;
            }
            u.path.clear();
            u.dir = atanD(p.x-u.p.x, p.z-u.p.z);
            if (d.rng && u.type != KATA && u.cd<-1) {
                u.cd = .5f;
                u.kom = 1;
                return 1;
            }  /* pierwsza strzala: najpierw naciaga luk */
            if (u.cd <= 0) {
                float mk = 1;
                if (d.rng) u.kom = 1;
                if (sz) {
                    if (u.cd<-1) u.kom = 0;
                    // nowicjusz bije po dwa ciosy, wyszkolony po dwa albo trzy, mistrz po trzy albo cztery
                    static const float KM[4] = {1.05f, 1.12f, 1.3f, 1.4f}, KC[4] = {1, 1.8f, 2.4f, 2.9f};
                    if (!u.kom) {
                        int s = styl(u);
                        u.ser = s == 2 ? 3+(rng.f()<.35f) : s ? 2+(rng.f()<.6f) : 2;
                    }
                    mk = KM[u.kom];
                    bool kon = u.kom+1 >= u.ser;
                    u.cd = d.cd*(kon ? KC[u.kom] : .6f);
                    u.man = kon ? -1 : 0;
                    u.atk = std::min(d.cd*.6f, .7f);
                    u.cios = u.kom;
                    u.kom = kon ? 0 : u.kom+1;
                } else u.cd = d.cd, u.atk = std::min(d.cd, czasAt(u.type));
                float bz = d.dmg*silaU(u.type)*hart(u.own, u.type)*ulObr(u.own, u.type)*.6f*(u.dow ? 1.5f
                    : 1.f)*(1+u.aA*.01f)*(u.szal>0 ? 1.6f : 1.f)*(u.trans>0 ? 1.35f : 1.f)*(1+pozB(u.type)*u.poz)*(u.ogn == 2 ? ZOLS : u.ogn ? OGNS : u.zad == 5 ? CIES : u.zad >= 3 ? POTS : 1.f)*premia(u.own, u.type, M_SILA)
                    *mk*ulBron(u.own, u.type);
                {
                    float sk = szKryt(u), ud = udzBroni(u);
                    kryt = rng.f()<sk;
                    bz *= (1+ud*kryt)/(1+ud*sk);  // krytyczny liczy bron podwojnie, srednia zostaje bez zmian
                }
                int t = u.zad == 5 ? TROLL : u.type, ow = u.own, ja = uref(i), c = cl;
                V s0 = u.p;
                if (t == SNI) {
                    float L = std::max(1.f, dist(s0, p));
                    P.push_back({{s0.x+(p.x-s0.x)/L*330, s0.z+(p.z-s0.z)/L*330}, c, p, 0, std::max(.8f, L/1400),
                        std::max(1, int(bz)), 4, ow, ja});
                    P.back().typ = t;
                    P.back().h = 560;
                    ev(EV_SHOT, s0, t, i);
                    return 1;
                }  // glowa jak katapulta: ognisty pocisk, a po nim burza ognia
                if (glaz) {  // podnosi glaz i ciska go w budynek; pocisk leci dopiero po zamachu
                    P.push_back({s0, c, p, -GLAZZ, std::max(.8f, dist(s0, p)/1300), std::max(1, int(bz*GLAZO+rng.f())), 2, ow, ja});
                    P.back().typ = t;
                    P.back().kr = kryt;
                    P.back().h = 330;
                    kryt = 0;
                    ev(EV_SHOT, s0, t, i);
                } else if (d.rng) {
                    int k = t == ARCH ? 0 : t == KATA ? (upMa(ow, UP_AMUN) ? 3 : 2) : 1;
                    P.push_back({s0, c, p, 0, k>1 ? std::max(.9f, dist(s0, p)/1500)
                        : std::max(.15f, dist(s0, p)/2400), std::max(1, int(bz+rng.f())), k, ow, ja});
                    P.back().typ = t;
                    P.back().kr = kryt;
                    kryt = 0;
                    ev(EV_SHOT, s0, t, i);
                } else {
                    if (Unit*q = gu(c)) {
                        int st = strona(*q, s0);
                        if (paruje(*q, t, st)) {
                            kryt = 0;
                            return 1;
                        }
                        bz *= st<0 ? 1.5f : st ? 1.f : 1.2f;
                    }
                    ev(EV_HIT, p, t, i);
                    if ((t == TROLL || t == ELITA || t == GOLEM) && u.ogn != 2) ev(EV_WALNIE, p, t, ow);
                    cios(c, p, bz, t, ow, ja, s0);
                    kryt = 0;
                }
            }
            return 1;
        }
        if (u.atk>0 && olbrzym(u)) return 1;  // cel odszedl, ale zamach trwa do konca
        V szyk;
        walk(u, podejdz(u, szyk) ? szyk : p, dt);
        return 1;
    }  // --- zbieranie ---

    // ---------- Drwale, kopacze i zbieranie surowców ----------
    bool reach(V p) {
        int x = int(p.x/CELL), z = int(p.z/CELL);
        return fr(x+1, z) || fr(x-1, z) || fr(x, z+1) || fr(x, z-1);
    }  // drzewo traci drewno; puste upada w strone przeciwna do tnacego i zwalnia pole
    void cut(Tree&t, int w, V from) {
        if (t.grow >= 1 && t.wood <= 0) return;
        t.wood -= w;
        if (t.wood <= 0 || t.grow<1) {
            t.wood = 0;
            t.grow = 1;
            t.dead = 0;
            t.fdir = atanD(t.p.x-from.x, t.p.z-from.z);
            blk[int(t.p.z/CELL)][int(t.p.x/CELL)] = 0;
            ev(EV_FELL, t.p);
        }
    }
    int treesIn(V m, float R, bool young) {
        int n = 0;
        for (auto&t : T) n += (t.wood>0 || (young && t.grow<1)) && dist(t.p, m) <= R;
        return n;
    }
    bool plantOk(V q) {
        int cx = int(q.x/CELL), cz = int(q.z/CELL);
        if (cx<3 || cz<3 || cx>G-4 || cz>G-4 || ter(cx, cz)) return 0;
        for (auto&g : GR_)
            if (dist(g, q)<560) return 0;
        for (int z = -1; z<2; z++)
            for (int x = -1; x<2; x++)
                if (blk[cz+z][cx+x]) return 0;
        for (auto&t : T)
            if ((t.wood>0 || t.grow<1) && dist(t.p, q)<390) return 0;
        for (auto&o : O)
            if (dist(o.p, q)<1000) return 0;
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && edge(q, bref((int)i))<450) return 0;
        return 1;
    }
    bool spot(V m, V&q) {
        for (int k = 0; k<16; k++) {
            float a = rng.r(0, 6.283f), r = rng.r(700, LZONE-100);
            V c{(int((m.x+cosD(a)*r)/CELL)+.5f)*CELL, (int((m.z+sinD(a)*r)/CELL)+.5f)*CELL};
            if (plantOk(c)) {
                q = c;
                return 1;
            }
        }
        return 0;
    }
    bool plant(V q) {
        if (!plantOk(q)) return 0;
        for (auto&u : U)
            if (u.on && dist(u.p, q)<130) return 0;
        Tree t{q, 0, int(rng.n()%5), 0};
        t.grow = 0;
        size_t i = 0;
        while (i<T.size() && !(T[i].wood <= 0 && T[i].grow >= 1 && T[i].dead>9)) i++;
        if (i == T.size()) {
            if (i >= 4000) return 0;
            T.push_back(t);
        } else {
            t.gen = T[i].gen+1;
            T[i] = t;
        }
        blk[int(q.z/CELL)][int(q.x/CELL)] = 1;
        return 1;
    }
    bool crewed(const Bld&b) {return drop(b) || b.type == LES;}
    int cmax(const Bld&b) {
        if (b.type == KOP) return CREW+(b.dod>>1&1 ? KOPD_ : 0)+(b.own>=0 && b.own<np && pl[b.own].fac == 3 ? CECHO : 0);
        return b.type == LES ? LCREW : CREW+(b.type == HQ && b.lvl && pl[b.own].fac == 3 ? CREWU : 0);
    }
    float zoneR(const Bld&b) {return b.type == LES ? LZONE : MZONE;}
    int nearTree(V p, float R = 1e9f) {
        int b = -1;
        float bd = R;
        for (size_t i = 0; i<T.size(); i++)
            if (T[i].wood>0 && reach(T[i].p)) {
                float d = dist(p, T[i].p);
                if (d<bd) bd = d, b = (int)i;
            }
        return b;
    }
    int nearOre(V p) {
        int b = -1;
        float bd = 1e9f;
        for (size_t i = 0; i<O.size(); i++) {
            float d = dist(p, O[i].p);
            if (d<bd) bd = d, b = (int)i;
        }
        return b;
    }
    int zoneTree(V m, V p, float Z = MZONE) {
        int b = -1;
        float bd = 1e9f;
        for (size_t i = 0; i<T.size(); i++)
            if (T[i].wood>0 && dist(T[i].p, m) <= Z && reach(T[i].p)) {
                float d = dist(p, T[i].p);
                if (d<bd) bd = d, b = (int)i;
            }
        return b;
    }
    int zoneOre(V m) {
        int k = nearOre(m);
        return k >= 0 && dist(O[k].p, m) <= OREZ ? k : -1;
    }
    int crew(int m) {
        int n = 0;
        for (auto&u : U) n += u.on && u.type == WORK && u.mine == m;
        return n;
    }
    void gather(int i, float dt) {
        Unit&u = U[i];
        Bld*mb = gb(u.mine);
        if (!mb) {
            u.ord = IDLE;
            u.path.clear();
            return;
        }
        if (u.ord == RET) {
            int d = u.mine;
            if (edge(u.p, d)<170) {
                u.carry += u.ctype ? u.carry*LADD/42 : u.carry*LADR/(RUDW*4);
                u.carry += u.carry*pl[u.own].mo[u.ctype ? M_DREW : M_RUDA]/100;
                u.carry += u.carry*worki(gb(d))/100;
                (u.ctype ? pl[u.own].wood : pl[u.own].ore) += u.carry;
                pl[u.own].zeb += u.carry;
                u.carry = 0;
                int o = u.lastOrd, r = u.lastRes;
                if (o == GWOOD && (r<0 || r >= (int)T.size() || T[r].wood <= 0 || dist(T[r].p, gb(d)->p)>MZONE))
                    r = zoneTree(gb(d)->p, u.p);
                if (u.fores) u.ord = IDLE, u.path.clear();
                else order(i, o, u.p, 0, r);
            } else walk(u, gb(d)->p, dt);
            return;
        }
        if (u.ord == PLANT) {
            if (dist(u.p, u.goal)<290) {
                u.path.clear();
                u.dir = atanD(u.goal.x-u.p.x, u.goal.z-u.p.z);
                u.work += dt;
                u.atk = .3f;
                if (u.work>2.5f) {
                    plant(u.goal);
                    u.ord = IDLE;
                }
            } else if (walk(u, u.goal, dt) || (u.back += dt)>20) u.ord = IDLE, u.path.clear();
            return;
        }
        if (u.carry >= (u.ctype ? 42 : RUDW*4)) {
            u.lastOrd = u.ord;
            u.lastRes = u.res;
            int r = u.res;
            order(i, RET, u.p, 0, r);
            return;
        }
        if (u.ord == GWOOD) {
            if (u.res<0 || u.res >= (int)T.size() || T[u.res].wood <= 0 || dist(T[u.res].p, mb->p)>zoneR(*mb)) {
                if (u.fores && u.carry) {
                    int r = u.res;
                    order(i, RET, u.p, 0, r);
                    return;
                }
                u.res = zoneTree(mb->p, u.p, zoneR(*mb));
                u.path.clear();
                if (u.res<0) {
                    u.ord = IDLE;
                    return;
                }
            }
            Tree&t = T[u.res];
            if (dist(u.p, t.p)<290) {
                u.stuck = 0;
                u.path.clear();
                u.dir = atanD(t.p.x-u.p.x, t.p.z-u.p.z);
                u.work += dt;
                u.atk = .3f;
                if (u.work>1.0f) {
                    u.work = 0;
                    t.hit = .3f;
                    if (u.ctype != 1) u.carry = 0;
                    u.ctype = 1;
                    int w = std::min(14, t.wood);
                    u.carry += w;
                    ev(EV_CHOP, t.p);
                    cut(t, w, u.p);
                }
            } else if (walk(u, t.p, dt)) {
                u.work += 1;
                if (u.work>25) {
                    u.work = 0;
                    float a = rng.r(0, 6.283f), r = rng.r(0, zoneR(*mb));
                    u.res = zoneTree(mb->p, {mb->p.x+cosD(a)*r, mb->p.z+sinD(a)*r}, zoneR(*mb));
                }
            }
            return;
        }  // ruda: kopacz podchodzi do bryly na wlasne miejsce i odkuwa ja kilofem, uderzenie po uderzeniu
        if (u.res<0) u.res = zoneOre(mb->p);
        if (u.res<0) {
            u.ord = IDLE;
            return;
        }
        V o = O[u.res].p;
        float od = dist(u.p, o);
        if (od<RUDR+110 && (od<RUDR+40 || u.path.empty() || u.pi+1 >= u.path.size())) {
            u.stuck = 0;
            u.back = 0;
            u.path.clear();
            u.dir = atanD(o.x-u.p.x, o.z-u.p.z);
            u.work += dt;
            u.atk = .3f;
            if (u.work >= RUDT*(mb->dod>>2&1 ? KILOF : 1)) {
                u.work = 0;
                if (u.ctype != 0) u.carry = 0;
                u.ctype = 0;
                u.carry += RUDW;
                ev(EV_ORE, {o.x-sinD(u.dir)*250, o.z-cosD(u.dir)*250}, i);
            }
            return;
        }  // miejsce przy bryle: od strony kopalni, kazdy kopacz obok innego
        if (u.path.empty()) {
            V b = u.p;
            float bw = 1e9f;
            for (int k = 0; k<16; k++) {
                float a = k*.3927f;
                V q{o.x+sinD(a)*RUDR, o.z+cosD(a)*RUDR};
                if (!fr(int(q.x/CELL), int(q.z/CELL))) continue;
                float w = dist(q, u.p);
                for (size_t z = 0; z<U.size(); z++)
                    if ((int)z != i && U[z].on && U[z].type == WORK && U[z].ord == GORE && U[z].res == u.res
                        && dist(U[z].ord == GORE && !U[z].path.empty() ? U[z].goal : U[z].p, q)<130)
                        w += 3000;
                if (w<bw) bw = w, b = q;
            }
            u.goal = b;
        }
        if (walk(u, u.goal, dt) && dist(u.p, o) >= RUDR+110) u.back += 1;
    }  // --- tryb 2: obrona. Jeden gracz, szesnascie fal stworow; ostatnia prowadzi Sniacy ---
    struct Fal{int t, n;};
    static constexpr int FALE = 16;
    static constexpr float FALC = 95;
    int falaN = 0, falaL = 0, falaZ = 0;
    float falaT = 150, falaS = 0;
    std::vector<V>faP;

    // ---------- Obrona przed falami stworów ----------
    static const Fal&fal(int i) {
        static const Fal F[FALE] = {{KRETO, 12}, {KRETO, 22}, {SCIER, 20}, {SCIER, 32}, {GOBL, 26}, {GOBL, 40},
            {ZEB, 22}, {ZEB, 34}, {PELZ, 24}, {PELZ, 34}, {PELW, 22}, {PELW, 32}, {BRZY, 24}, {BRZY, 34}, {ORKN, 30},
            {ORKN, 40}};
        return F[std::max(0, std::min(FALE-1, i))];
    }
    void naJazda(int t, V p) {
        int u = addU(NEU, t, freeNear({p.x+rng.r(-600, 600), p.z+rng.r(-600, 600)}, p));
        if (u<0) return;
        U[u].mine = falaL;
        U[u].fala = 1;
        U[u].home = U[u].p;
    }
    void obrona(float dt) {
        if (tryb != 2 || wolna) return;
        falaT -= dt;
        if ((falaS -= dt)>0) return;
        falaS = .5f;
        falaZ = 0;
        for (auto&u : U) falaZ += u.on && u.fala;
        int zy = 0;
        while (zy<np-1 && !pl[zy].alive) zy++;
        if (falaN >= FALE && !falaZ && pl[zy].alive) {
            over = 1;
            winner = zy;
            return;
        }
        if (falaN>0 && falaN<FALE && !falaZ && falaT>20) falaT = 20;
        if (falaN<FALE && falaT <= 0) {
            const Fal&f = fal(falaN);
            int n = std::max(1, int(f.n*(diff == 0 ? .65f : diff == 1 ? 1.f : 1.45f)*(1+.8f*(np-1))+.5f));
            for (int i = 0; i<n; i++) naJazda(f.t, faP[i%faP.size()]);
            if (falaN == FALE-1) naJazda(SNI, faP[0]);
            falaN++;
            falaT = FALC;
            falaZ = n;
            ev(EV_FALA, faP[0], falaN, f.t);
        }
        for (size_t i = 0; i<U.size(); i++) {
            Unit&u = U[i];
            if (!u.on || !u.fala || u.sen>0) continue;
            if (u.cd>0 || dist(u.p, u.utkP)>250) u.utkP = u.p, u.utkS = 0;
            else if ((u.utkS += .5f)>25) {
                V s = pl[zy].start, c = faP[0];
                for (int k = 0; k<np; k++)
                    if (pl[k].alive && dist(pl[k].start, u.p)<dist(s, u.p)) s = pl[k].start;
                float l = std::max(1.f, dist(s, c));
                u.p = freeNear({s.x+(c.x-s.x)/l*2600, s.z+(c.z-s.z)/l*2600}, s);
                u.path.clear();
                u.tgt = 0;
                u.ord = IDLE;
                u.utkS = 0;
                u.home = u.p;
            }  // zaklinowany stwor wraca na droge do twierdzy
            if (u.ord != IDLE || u.tgt) continue;
            int b = -1;
            float bd = 1e9f;
            for (size_t k = 0; k<B.size(); k++)
                if (B[k].on && B[k].own<np && B[k].own >= 0) {
                    float d = dist(B[k].p, u.p)*(B[k].type == HQ ? .8f : 1);
                    if (d<bd) bd = d, b = (int)k;
                }
            if (b >= 0) order((int)i, AMOVE, freeNear(B[b].p, u.p));
        }
    }

    // ---------- Zadania na mapie: konwój z rudą i wielki potwór ----------
    static constexpr float ZAD1 = 240, ZADC = 210, POTS = 1.5f;  // pierwsze zadanie, przerwa, sila potwora
    static constexpr int KONR = 350, POTR = 1200, POTD = 500, POTX = 350, KROR = 1800, KROD = 800, KROX = 500, KROH = 8000,
        CIER = 1600, CIED = 700, CIEX = 600, CIEH = 11000;
    static constexpr float CIES = 4;  // cios cieniostwora: mocniejszy niz wielkiego trolla
    int zadR(int z) const {return z == 5 ? CIER : z == 4 ? KROR : POTR;}
    int zadD(int z) const {return z == 5 ? CIED : z == 4 ? KROD : POTD;}  // ruda za tragarza, nagroda za potwora
    int zadT = 0, zadK = 0, zadN = 0;  // rodzaj trwajacego zadania (1 konwoj, 2 troll, 3 krolowa pelzaczy, 4 cieniostwor), numer, ilu zostalo
    int zadF = -1;  // od ktorego rodzaju zaczyna sie kolejka zadan
    float zadC = ZAD1, zadS = 0, zadW = 0;
    V zadP{}, zadB{};
    bool zadOn = 1;
    bool zadDaleko(V p, float r) const {
        for (auto&b : B)
            if (b.on && !flaga(b.type) && dist(b.p, p)<(b.type == GNI ? 1500.f : r)) return 0;
        return 1;
    }
    // pola, do ktorych da sie dojsc od punktu
    void zadZasieg(V s, std::vector<unsigned char>&w) {
        w.assign(G*G, 0);
        s = freeNear(s, s);
        std::vector<int>k{int(s.z/CELL)*G+int(s.x/CELL)};
        w[k[0]] = 1;
        for (size_t i = 0; i<k.size(); i++) {
            int x = k[i]%G, z = k[i]/G;
            static const int DX[4] = {1, -1, 0, 0}, DZ[4] = {0, 0, 1, -1};
            for (int q = 0; q<4; q++) {
                int a = x+DX[q], b = z+DZ[q];
                if (fr(a, b) && !w[b*G+a]) w[b*G+a] = 1, k.push_back(b*G+a);
            }
        }
    }
    bool zadStart() {
        std::vector<int>g;
        for (int i = 0; i<np; i++)
            if (pl[i].alive) g.push_back(i);
        if (g.size()<2) return 0;
        static std::vector<unsigned char>w;
        zadZasieg({pl[g[0]].start.x, pl[g[0]].start.z}, w);
        auto da = [&](V p) {
            int x = int(p.x/CELL), z = int(p.z/CELL);
            return fr(x, z) && w[z*G+x] && zadDaleko(p, 3600);
        };
        if (zadF<0) zadF = rng.n()%4;
        int typ = 1+(zadK+zadF)%4;
        V a{}, b{};
        bool ok = 0;
        if (typ == 1)  // droga konwoju przechodzi przez srodek mapy, wiec obie strony maja do niej podobnie daleko
            for (int k = 0; k<120 && !ok; k++) {
                float f = rng.r(0, 6.283f), r = S*rng.r(.28f, .42f);
                a = {S*.5f+cosD(f)*r, S*.5f+sinD(f)*r};
                b = {S-a.x, S-a.z};
                ok = da(a) && da(b);
            }
        if (!ok) {  // potwor staje tam, gdzie dwaj najblizsi gracze maja po rowno
            typ = std::max(typ, 2);
            float bd = 1e9f;
            for (int k = 0; k<160; k++) {
                V p{S*rng.r(.12f, .88f), S*rng.r(.12f, .88f)};
                if (!da(p)) continue;
                float d1 = 1e9f, d2 = 1e9f;
                for (int i : g) {
                    float d = dist(p, pl[i].start);
                    if (d<d1) d2 = d1, d1 = d;
                    else d2 = std::min(d2, d);
                }
                if (d2-d1<bd) bd = d2-d1, a = p, ok = 1;
            }
            if (!ok) return 0;
        }
        int k = (int)L.size();
        L.push_back({a, WILK, 0, 0, 90});
        auto nowy = [&](int t, V p, int z) {
            int u = addU(NEU, t, p);
            if (u<0) return;
            U[u].mine = k;
            U[u].zad = z;
            U[u].home = U[u].p;
            if (z == 1) U[u].carry = 40;
            if (z == 3) U[u].hp = U[u].maxhp *= 5;
            if (z == 5) U[u].hp = U[u].maxhp = CIEH;
            if (z == 4) U[u].hp = U[u].maxhp = KROH, U[u].dir = rng.r(0, 6.283f);
        };
        if (typ == 1) {
            for (int i = 0; i<4; i++) nowy(WORK, {a.x+(i%2)*170.f, a.z+(i/2)*170.f}, 1);
            for (int i = 0; i<10; i++) {
                float f = i*.6283f;
                nowy(i%3 == 2 ? ARCH : GUARD, {a.x+cosD(f)*430, a.z+sinD(f)*430}, 2);
            }
            zadN = 4;
        } else if (typ == 3) {  // krolowa siedzi w gniezdzie, dookola niej dwa kregi pelzaczy
            nowy(TROLL, a, 4);
            for (auto&u : U)
                if (u.on && u.zad == 4) b = u.p;
            for (int i = 0; i<26; i++) {
                float f = i<10 ? i*.6283f : i*.3927f, r = i<10 ? 480 : 760;
                nowy(i<10 ? PELW : PELZ, freeNear({a.x+cosD(f)*r, a.z+sinD(f)*r}, a), 2);
            }
            zadN = 1;
        } else {
            nowy(typ == 4 ? CIEN : TROLL, a, typ == 4 ? 5 : 3);
            zadN = 1;
        }
        zadT = typ;
        zadW = 0;
        zadK++;
        zadP = a;
        zadB = b;
        ev(EV_ZAD, a, typ, -1);
        return 1;
    }
    void zadKoniec(int kto) {  // kto: gracz, ktory zabral ostatnia nagrode, -2 gdy konwoj uszedl
        ev(EV_ZAD, zadP, zadT+10, kto);
        zadT = 0;
        zadC = ZADC;
        for (auto&u : U)
            if (u.on && u.zad == 2) u.zad = 0, L[u.mine].p = zadP, u.home = u.p;
    }
    void zadPadl(const Unit&u, int by, int src) {
        bool g = by >= 0 && by<np;
        if (u.zad == 1) {
            zadN--;
            if (g) pl[by].ore += KONR, ev(EV_ZAD, u.p, 21, by);
            if (zadN <= 0) zadKoniec(g ? by : -1);
        } else if (u.zad >= 3) {
            zadN = 0;
            if (g) {
                pl[by].ore += zadR(u.zad);
                pl[by].wood += zadD(u.zad);
                if (src) dosw(src, u.zad == 5 ? CIEX : u.zad == 4 ? KROX : POTX);
            }
            zadKoniec(g ? by : -1);
        }
    }
    void zadania(float dt) {
        if (BEZZ) return;
        if (tryb == 2 || nauka || wolna || !zadOn) return;
        if (!zadT) {
            if ((zadC -= dt) <= 0 && !zadStart()) zadC = 60;
            return;
        }
        if ((zadS -= dt)>0) return;
        zadS = .5f;
        if ((zadW += .5f)>240) {  // potwor dalej zyje: komputery moga sprobowac jeszcze raz
            zadW = 0;
            for (auto&p : pl) p.zadZ = 0;
        }
        V c{};
        int n = 0;
        for (auto&u : U)
            if (u.on && (u.zad == 1 || u.zad >= 3)) c.x += u.p.x, c.z += u.p.z, n++;
        if (!n) {
            zadKoniec(-1);
            return;
        }
        c = {c.x/n, c.z/n};
        zadP = c;
        if (zadT != 1) return;
        if (dist(c, zadB)<450) {
            for (auto&u : U)
                if (u.on && u.zad) u.on = 0;
            zadKoniec(-2);
            return;
        }
        for (size_t i = 0; i<U.size(); i++) {
            Unit&u = U[i];
            if (!u.on || !u.zad || u.sen>0) continue;
            if (u.zad == 1) {
                if (u.ord != MOVE) order((int)i, MOVE, zadB);
                continue;
            }
            if (u.tgt) continue;
            float f = (i%10)*.6283f;
            V q{c.x+cosD(f)*380, c.z+sinD(f)*380};
            if (dist(u.p, q)>260) order((int)i, AMOVE, freeNear(q, u.p));
        }
    }  // --- ozdoby: krzaki, trawa, kwiaty, zlom i opuszczone chaty; tylko chaty zajmuja pola ---
    // 20-25 i wieza stoja na zajetych polach; reszta znika, gdy ktos postawi obok budynek
    enum{OZ_CHATA = 20, OZ_PAL = 23, OZ_PALO, OZ_POSAG, OZ_WIEZA = 33, OZ_ORKD = 35};
    static bool ozTwarda(int t) {return (t >= OZ_CHATA && t <= OZ_POSAG) || t == OZ_WIEZA || t == OZ_ORKD;}
    struct Oz{V p; int t; float dir, sc; bool off = 0;};
    std::vector<Oz>OZ;

    // ---------- Ozdoby mapy ----------
    bool ozWolne(V p, float ob, float dr) {
        int cx = int(p.x/CELL), cz = int(p.z/CELL);
        if (cx<2 || cz<2 || cx>G-3 || cz>G-3 || blk[cz][cx] || ter(cx, cz) || odDrogi(p)<dr) return 0;
        for (auto&b : B)
            if (b.on && dist(b.p, p)<BD[b.type].size*100+ob+(b.type == HQ ? 700 : b.type == XAR ? 900 : 0)) return 0;
        for (auto&o : O)
            if (dist(o.p, p)<ob+320) return 0;
        for (auto&g : GR_)
            if (dist(g, p)<500) return 0;
        for (auto&l : L)
            if (l.jas && dist(l.p, p)<ob+500) return 0;
        return 1;
    }
    void ozdoby() {
        unsigned rs = rng.s;
        auto R = [&](float a, float b) {return rng.r(a, b);};
        auto gdz = [&]{return V{R(500, S-500.f), R(500, S-500.f)};};
        auto dod = [&](V p, int t, float s, float dr = 230) {
            if (OZ.size()<900 && ozWolne(p, 60, dr)) OZ.push_back({p, t, R(0, 6.28f), s*R(.85f, 1.2f)});
        };
        auto wok = [&](V c, float r) {
            float a = R(0, 6.28f), q = R(.3f, 1)*r;
            return V{c.x+cosD(a)*q, c.z+sinD(a)*q};
        };
        int ch = 0, cel = S/7000+1;
        for (int pr = 0; pr<400 && ch<cel; pr++) {
            V c = gdz();
            int cx = int(c.x/CELL), cz = int(c.z/CELL);
            bool ok = ozWolne(c, 1500, 750);
            for (int z = -4; z <= 4 && ok; z++)
                for (int x = -4; x <= 4 && ok; x++) ok = in(cx+x, cz+z) && !blk[cz+z][cx+x] && !ter(cx+x, cz+z);
            if (!ok) continue;
            float lo = 1e9f, hi = -1e9f;
            for (int z = -3; z <= 3; z++)
                for (int x = -3; x <= 3; x++) {
                    float h = wys({c.x+x*CELL, c.z+z*CELL});
                    lo = std::min(lo, h);
                    hi = std::max(hi, h);
                }
            if (hi-lo>70) continue;
            for (auto&t : T)
                if (t.wood>0 && dist(t.p, c)<700) ok = 0;
            for (int i = 0; i<GRM && ok; i++)
                if (pl[i].start.x>0 && dist(pl[i].start, c)<4200) ok = 0;
            for (auto&o : OZ)
                if (o.t >= OZ_CHATA && dist(o.p, c)<4500) ok = 0;
            if (!ok) continue;
            c = {(cx+.5f)*CELL, (cz+.5f)*CELL};
            int t = OZ_CHATA+ch%3;
            static const float HS[3] = {1.15f, .62f, .7f};
            OZ.push_back({c, t, (rng.n()%4)*1.5708f+.785f, HS[t-OZ_CHATA]});
            for (int z = -2; z <= 2; z++)
                for (int x = -2; x <= 2; x++) blk[cz+z][cx+x] = 9;
            ch++;
            for (int k : {12, 15, 13, 13, 11, 2, 4, 9})
                dod({c.x+R(650, 1000)*(rng.n()&1 ? 1 : -1), c.z+R(-900, 900)}, k, k == 12 ? .7f : k == 15 ? .8f
                    : k == 9 ? .6f : 1);
        }
        int n = int(S*(float)S/5.5e6f);
        // ozdoby biomow
        static const struct {
            int t;
            float s;
        }BO[6][8] = {{}, {{26, 2.1f}, {27, 2}, {4, 1.1f}, {32, .9f}, {31, 1.3f}, {8, .8f}, {26, 1.8f}, {14, .5f}},
            {{7, .6f}, {34, .8f}, {3, 1}, {7, .6f}, {6, .5f}, {10, .6f}, {34, .7f}, {7, .55f}},
            {{0, 1}, {1, 1}, {9, .75f}, {16, 2.4f}, {2, 1.1f}, {10, .6f}, {5, 1}, {17, 2.2f}},
            {{29, 1.3f}, {30, 1.4f}, {31, 1.4f}, {27, 2}, {32, .9f}, {8, .9f}, {30, 1.3f}, {4, 1}},
            {{13, 1}, {12, .7f}, {15, .8f}, {5, 1}, {13, 1}, {11, 1}, {6, .45f}, {2, 1}}};
        for (int i = 0; i<NB_[map]; i++) {
            const float*q = KBI[map]+i*5;
            for (int j = std::min(26, 420/NB_[map]); j--;) {
                V p = wok({q[0], q[1]}, q[2]);
                auto&o = BO[int(q[3])][j&7];
                if (!wOsadzie(p, 200)) dod(p, o.t, o.s);
            }
        }
        for (int i = 0; i<n && OZ.size()<840; i++) {
            V c = gdz();
            int k = rng.n()%16;
            if (k<5) {
                for (int j = rng.n()%4+3; j--;) dod(wok(c, 480), k<2 ? 0 : k<4 ? 1 : 2, k == 4 ? 1.1f : 1);
                for (int j = 3; j--;) dod(wok(c, 600), 6, .4f);
            } else if (k<8)
                for (int j = rng.n()%5+4; j--;) dod(wok(c, 520), j&1 ? 5 : 6, j&1 ? 1 : .42f);
            else if (k<10) {
                dod(c, 3, 1.15f);
                if (rng.n()&1) dod(wok(c, 420), 3, .95f);
                for (int j = 3; j--;) dod(wok(c, 450), 6, .38f);
            } else if (k<12)
                for (int j = rng.n()%4+4; j--;) dod(wok(c, 380), j&1 ? 16 : 17, j&1 ? 2.4f : 2.1f);
            else if (k == 12) dod(c, 4, 1.1f), dod(wok(c, 400), 4, .9f), dod(wok(c, 350), 8, .7f);
            else if (k == 13) dod(c, 9, .75f), dod(wok(c, 380), 8, .7f), dod(wok(c, 380), 5, 1);
            else if (k == 14) dod(c, 10, .6f), dod(wok(c, 380), 6, .45f);
            else dod(c, rng.n()&1 ? 11 : 14, rng.n()&1 ? 1.1f : .5f);
        }
        for (int i = 0; i<n*5 && OZ.size()<900; i++) {
            V c = gdz();
            int cx = int(c.x/CELL), cz = int(c.z/CELL);
            if (!in(cx-2, cz-2) || !in(cx+2, cz+2) || ter(cx, cz)) continue;
            bool w = 0;
            for (int z = -1; z<2; z++)
                for (int x = -1; x<2; x++) w |= ter(cx+x, cz+z) == 1 || ter(cx+x, cz+z) == 2;
            if (w) dod(c, 7, .55f, 330);
        }
        rng.s = rs;
    }

    // ---------- Krok gry: wszystko, co dzieje się w jednej chwili ----------
    // mag na srodku pomostu: razi grupe wrogow tak jak mag w polu
    static constexpr float REGC = 5, REGU = .01f;
    void tick(float dt) {
        if (over) return;
        time += dt;
        pathBudget = 14;
        srednie();
        miejscaZ();
        podejscia();
        if ((aurT -= dt) <= 0) aury();
        szkL.clear();
        for (size_t i = 0; i<B.size(); i++) if (B[i].on && B[i].type == LES && B[i].dod>>1&1) szkL.push_back(B[i].p);
        for (auto&t : T) {
            if (t.hit>0) t.hit -= dt;
            if (t.grow<1) {
                t.grow += dt/70*(szkolka(t.p) ? SZKOL : 1);
                if (t.grow >= 1) t.grow = 1, t.wood = TWOOD;
            } else if (t.wood <= 0) t.dead += dt;
        }
        for (size_t i = 0; i<U.size(); i++) {
            Unit&u = U[i];
            if (!u.on) continue;
            chO = u.own;
            u.moving = 0;
            u.okr = u.cof = 0;
            if (u.blok>0) u.blok -= dt;
            if (u.manT>0) u.manT -= dt;
            if (u.ogT>0) {
                u.ogT -= dt;
                if ((u.ogN -= dt) <= 0) {
                    u.ogN = .5f;
                    hurt(uref((int)i), duzy(u.type) || u.type >= HERO0 ? OGD*2 : OGD, u.ogO, 0);
                    if (over) return;
                    if (!u.on) continue;
                }
            }
            if (u.zim>0) {
                u.zim -= dt;
                u.cd += dt*.35f;
            }
            if (u.walT>0 || u.ogT>0 || (u.poz<1 && u.type<HERO0) || u.type == WORK || u.own<0 || u.own >= np) u.spok = 0;
            else if ((u.spok += dt) >= REGC+1) {  // oddzialy od 2. poziomu, bohaterowie zawsze: 1% zdrowia na sekunde
                u.spok = REGC;
                if (u.hp<u.maxhp) u.hp = std::min(u.maxhp, u.hp+std::max(1, int(u.maxhp*REGU+.5f)));
            }
            if (u.szal>0) u.szal -= dt;
            if (u.zdT>0) u.zdT -= dt;
            if (u.zd2T>0) u.zd2T -= dt;
            if (u.zd3T>0) u.zd3T -= dt;
            if (u.trans>0) u.trans -= dt;
            if (u.las>0) u.las -= dt;
            if (u.barT>0) u.barT -= dt;
            if (float m = maxBar(u); m>0 || u.bar>0) u.bar = std::min(m, u.barT>0 ? u.bar : u.bar+m*dt/BARN);
            if (u.zycie>0 && (u.zycie -= dt) <= 0) {
                u.on = 0;
                ev(EV_DIE, u.p, (int)i, u.own);
                continue;
            }
            if (u.sen>0) {
                u.sen -= dt;
                u.atk = 0;
                u.stuck = 0;
                if (u.sen <= 0) u.stan = 0;
                continue;
            }
            u.cd -= dt;
            u.scan -= dt;
            if (u.knT>0) {
                u.knT -= dt;
                V n{u.p.x+u.kn.x*dt, u.p.z+u.kn.z*dt};
                if (n.x>200 && n.z>200 && n.x<S-200 && n.z<S-200 && fr(int(n.x/CELL), int(n.z/CELL))) u.p = n;
                else u.knT = 0;
                u.path.clear();
                continue;
            }
            if ((u.type == MAGE || u.type == YBER) && u.own<np && u.chw <= 0) leczMag((int)i, dt);
            if (u.type == SNI) strazy.push_back((int)i);
            if (u.atk>0) u.atk -= dt;
            if (u.hurt>0) u.hurt -= dt;
            if (u.walT>0) u.walT -= dt;
            if (u.chwO>0) u.chwO -= dt;
            if (u.chwP && u.atk <= 0) zacznijCh(u);
            if (u.chw>0) {  // zachwiany: nic nie robi, cofa sie o krok
                u.chw -= dt;
                V n{u.p.x+u.chwK.x*dt, u.p.z+u.chwK.z*dt};
                if (fr(int(n.x/CELL), int(n.z/CELL))) u.p = n;
                continue;
            }
            switch (u.ord) {
            case MOVE:
                {
                    u.man = 0;
                    if (u.tgt && jestMurem(u.tgt) && fight((int)i, dt)) break;
                    if (walk(u, u.goal, dt)) u.ord = IDLE, u.home = u.p, u.back = 0;
                    else if (dist(u.p, u.goal)<900 && (u.back += dt)>5)
                        u.ord = IDLE, u.home = u.od ? u.goal : u.p, u.back = 0, u.path.clear();
                    break;
                }
            case ATTACK:
                if (!fight((int)i, dt)) {
                    if (u.poMur && (gu(u.poMur) || gb(u.poMur))) {  // mur przebity: dalej na wlasciwy cel
                        u.tgt = u.poMur;
                        u.poMur = 0;
                        break;
                    }
                    u.ord = IDLE;
                    u.home = u.p;
                    u.rozs = u.od != 0;
                }
                break;
            case AMOVE:
            case IDLE:
                if (u.ord == AMOVE && u.od && !u.tgt && dist(u.p, u.goal)<900 && (u.back += dt)>6) {
                    u.ord = IDLE;
                    u.home = u.goal;
                    u.back = 0;
                    u.path.clear();
                    break;
                }
                if (u.type == WORK) {
                    if (u.ord == AMOVE && walk(u, u.goal, dt)) u.ord = IDLE;
                    break;
                }
                if (u.scan <= 0) {
                    u.scan = .45f;
                    if (!gb(u.tgt) || 1) {
                        int t = nearest(u, u.trz && u.ord == IDLE ? 0.f : u.own == NEU && !u.fala ? 1100.f : u.dom ? 1300.f : u.ord == AMOVE
                            ? 1900.f : 1500.f);
                        if (jestMurem(u.tgt) && wrecz(u.type)) {  // przebija mur, dopoki nikt nie stoi tuz obok
                            Unit*q = gu(t);
                            if (!q || dist(q->p, u.p)>420 || !los(u.p, q->p)) t = u.tgt;
                        }
                        if (t) {
                            if (!u.tgt && u.own == NEU) ev(EV_RYK, u.p, u.type);
                            u.tgt = t;
                        } else if (u.tgt && edge(u.p, u.tgt)>2600) u.tgt = 0;
                    }
                }
                if (u.dom) {
                    V c = u.home;
                    bool z = srodek(u, c);
                    if (!z && u.dom>>28 == 1 && u.zycie <= 0) u.zycie = 15;
                    const float wo = wokol(u);
                    if (u.tgt && dist(u.p, c)>1700+wo) u.tgt = 0, u.scan = 2, u.ord = IDLE, u.path.clear();
                    u.bieg = dist(u.p, c)>1300+wo;
                    if (z && dist(u.home, c)>1100+wo) u.work = 0, u.home = c;
                }
                if (u.tgt && u.ord == IDLE && !u.dom && dist(u.p, u.home)>(u.own == NEU ? 1900 : 2600))
                    u.tgt = 0, u.scan = 2;
                if (u.trz && u.ord == IDLE && u.tgt && edge(u.p, u.tgt)>UD[u.type].range+60) u.tgt = 0;
                if (u.tgt && fight((int)i, dt)) break;
                if (u.ord == AMOVE) {
                    if (walk(u, u.goal, dt)) u.ord = IDLE, u.home = u.p;
                } else if (dist(u.p, u.home)>(u.own == NEU || u.od || u.dom ? 70 : 500)) {
                    walk(u, u.home, dt);
                    if ((u.back += dt)>9) {
                        u.back = 0;
                        u.home = u.p;
                        u.path.clear();
                    }
                } else {
                    u.back = 0;
                    if (u.face<8 && u.own != NEU) u.dir = u.face;
                    if (u.dom) {
                        V c;
                        bool h = srodek(u, c);
                        u.hp = std::min(u.maxhp, u.hp+(rng.n()%30 == 0));
                        if (h && (u.work -= dt) <= 0) {
                            u.work = rng.r(1, 7);
                            float a = rng.r(0, 6.283f), r = u.dom>>28 == 1 ? rng.r(300, 750) : rng.r(560, 900)+wokol(u);
                            u.home = freeNear({std::max(300.f, std::min(S-300.f, c.x+cosD(a)*r)),
                                std::max(300.f, std::min(S-300.f, c.z+sinD(a)*r))}, u.p);
                        }
                    } else if (u.own == NEU) {
                        u.hp = std::min(u.maxhp, u.hp+(rng.n()%60 == 0));
                        if ((u.work -= dt) <= 0) {
                            u.work = rng.r(9, 30);
                            V c = L[u.mine].p;
                            u.home = {c.x+rng.r(-380, 300), c.z+rng.r(-380, 300)};
                        }
                    }
                }
                break;
            default:
                gather((int)i, dt);
            }
        }
        chO = -1;
        for (size_t k = 0; k<L.size(); k++)
            if (Bld*g = gb(L[k].gn)) {
                if (!g->bReady && g->hp<g->maxhp/2 && L[k].typ != CIEN) {  // polowa zdrowia: obroncy wypadaja z gniazda
                    g->bReady = 1;
                    for (int q = 0; q<3; q++) stwor((int)k);
                }
                if ((L[k].t -= dt)>0) continue;
                L[k].t = L[k].typ == CIEN ? 400 : L[k].jas ? 90 : 140;
                int n = 0;
                for (auto&u : U) n += u.on && u.own == NEU && u.mine == (int)k;
                for (auto&b : B)
                    if (b.on && b.type != GNI && dist(b.p, L[k].p)<1500) n = 99;
                if (n<L[k].ile) stwor((int)k);
            }
        for (int i : strazy)
            if (U[i].on && U[i].type == SNI) strazSn(i, dt);
        strazy.clear();
        burze(dt);
        if (over) return;
        obrona(dt);
        if (over) return;
        zadania(dt);
        odrodz(dt);
        osadyKrok(dt);
        kolejki(dt);
        if (int(time*2) != int((time-dt)*2)) zbiorka();
        napor(dt);
        rozepchnij(dt);
        if (zadT == 3)
            for (auto&u : U)
                if (u.on && u.zad == 4) u.p = zadB;
        // nikt nie wychodzi poza mape
        for (auto&u : U)
            if (u.on) u.p = {std::max(30.f, std::min(S-30.f, u.p.x)), std::max(30.f, std::min(S-30.f, u.p.z))};
        for (size_t i = 0; i<P.size();) {
            Proj&p = P[i];
            V q;
            int o;
            float R;
            if (p.kind<2 && tinfo(p.tgt, q, o, R)) p.b = q;
            p.t += dt;
            if (p.t >= p.T) {
                Proj c = p;
                P[i] = P.back();
                P.pop_back();
                if (c.kind>1) ev(EV_GLAZ, c.b, c.kind, c.own);
                if (c.kind == 4) {
                    Z.push_back({PW_OGIEN, c.own, c.b, 1.5f, 0});
                    Z.back().nx_ = 2;
                }
                if (c.kind == 5) {
                    razPole(c.b, 300, c.dmg, 110, c.own);
                    if (over) return;
                    continue;
                }
                if (c.kind>1) ;
                else ev(EV_HIT, c.b, c.kind ? MAGE : ARCH, -1-c.own);
                kryt = c.kr;
                cios(c.tgt, c.b, (float)c.dmg, c.typ, c.own, c.src, c.a);
                kryt = 0;
                if (over) return;
                if (c.kind)
                    for (auto&t : T)
                        if ((t.wood>0 || t.grow<1) && dist(t.p, c.b)<230) cut(t, c.dmg/2, c.a);
                if (over) return;
            } else i++;
        }  // wieze straznicze: do TCEL roznych najblizszych wrogow w jednej salwie
        for (size_t i = 0; i<B.size(); i++) {
            Bld&b = B[i];
            if (!b.on) continue;
            if (mieszk(b)) osiedl((int)i, dt);
            if (b.type == DOM) continue;
            const int cel = b.type == WIE ? TCEL : b.type == BAS ? 2 : b.type == MUR && b.var ? 1 : straz2(b) ? 2 : 0;
            if (!cel) continue;
            if (b.lvl>0 && b.type == WIE) magWiezy((int)i, dt);
            b.cd -= dt;
            if (b.cd>0 || b.age<1.2f) continue;
            int c[TCEL];
            float cd[TCEL];
            int n = 0;
            for (size_t k = 0; k<U.size(); k++)
                if (U[k].on && wr(U[k].own, b.own)) {
                    float d = dist(U[k].p, b.p)+(U[k].type == WORK ? 600 : 0);
                    if (d>TRANGE) continue;
                    if (n == cel && d >= cd[cel-1]) continue;
                    int j = n<cel ? n++ : cel-1;
                    c[j] = (int)k;
                    cd[j] = d;
                    while (j && cd[j]<cd[j-1]) {
                        std::swap(cd[j], cd[j-1]);
                        std::swap(c[j], c[j-1]);
                        j--;
                    }
                }
            if (!n) {
                b.cd = .25f;
                continue;
            }
            b.cd = TCD;
            for (int j = 0; j<n; j++) {
                V q = U[c[j]].p;
                V st = b.type == MUR ? naMurze(b) : b.type == KOP ? przyKop(b, j) : naWiezy(b, j);
                P.push_back({st, uref(c[j]), q, 0, std::max(.15f, dist(b.p, q)/2600),
                    std::max(1, int(TDMG*.6f*(.85f+.3f*rng.f()))), 0, b.own, bref((int)i), 0, 700});
            }
            ev(EV_SHOT, b.p, ARCH, -1-b.own);
        }
        flagi(dt);
        muryKrok(dt);
        for (int i = 0; i<np && !over; i++)
            if (pl[i].alive && pl[i].bezTw && !bazy(i)) elim(i);
        for (auto&b : B)
            if (b.on) {
                b.age += dt;
                if (b.type == KOP && b.own >= 0 && b.own<np && pl[b.own].fac == 1 && (b.mcd += dt) >= 60) {
                    b.mcd = 0;  // Nowy Oboz: magowie wody dokladaja porcje rudy
                    pl[b.own].ore += CECHN;
                    pl[b.own].zeb += CECHN;
                }
                if (b.ul >= 0 && (b.ul += dt) >= ulT(b)) {
                    b.ul = -1;
                    if (b.type == FLA) {
                        twierdza(int(&b-&B[0]));
                        continue;
                    }
                    if (ogolny(b.type)) {
                        gotoweUl(b);
                        ev(EV_ULEP, b.p, b.own, b.type|b.ulk<<8);
                        b.ulk = 0;
                        recount(b.own);
                        continue;
                    }
                    b.lvl++;
                    if (b.type == HQ) {
                        int&w = pl[b.own].ulv;
                        w = std::max(w, b.lvl);
                        if (pl[b.own].fac<3)
                            for (auto&q : B)
                                if (q.on && q.own == b.own && q.type == HQ) q.lvl = w;
                    }
                    recount(b.own);
                    ev(EV_ULEP, b.p, b.own, b.type);
                }
                if (b.hurt>0) b.hurt -= dt;
                else if (b.hp<b.maxhp) {
                    b.hurt = .5f;
                    b.hp = std::min(b.maxhp, b.hp+b.maxhp/200);
                }
            }
        for (int i = 0; i<np; i++) {
            Player&p = pl[i];
            if (!p.alive) continue;
            for (size_t bi = 0; bi<B.size(); bi++) {
                if (!B[bi].on || B[bi].own != i) continue;
                {
                    Bld&h = B[bi];
                    if (h.bJob >= 0 && !h.bReady && (h.bT += dt*(1+.01f*p.mo[M_BUD])) >= BD[h.bJob].time) {
                        h.bReady = 1;
                        ev(EV_READY, h.p, i, h.bJob);
                    }
                }
                for (int k = std::min((int)B[bi].q.size(), slots(i, B[bi].type))-1; k >= 0; k--) {
                    auto&q = B[bi].q;
                    q[k].t += dt*(p.fac == 3 && B[bi].type == HQ ? ORKQ : p.fac == 0 ? 1+KROLS*p.ulv : 1.f)
                        *(1+.01f*p.mo[M_SZK])*(1+SLSZ*slab(i));
                    if (q[k].t >= czasS(q[k].type)) {
                        int t = q[k].type;
                        q.erase(q.begin()+k);
                        spawn(i, t, (int)bi);
                        if (t == SATUR) spawn(i, LEE, (int)bi);
                    }
                }
            }
            for (int k = 0; k<NUP; k++)
                if (p.upT[k] >= 0 && !p.upM[k] && (p.upT[k] += dt) >= UPS[k].time) {
                    p.upM[k] = 1;
                    ev(EV_BADANIE, p.start, i, k);
                }
            if (p.fac == 0 && p.ulv && (p.krol += dt) >= KROLT) {
                p.krol = 0;
                p.ore += KROLR*p.ulv;
                p.wood += KROLD*p.ulv;
                p.zeb += (KROLR+KROLD)*p.ulv;
                ev(EV_KROL, p.start, i, p.ulv);
            }  // dostawa od krola
            if (p.upM[UP_ZIELE] && (p.krol += dt) >= ZIELT) {
                p.krol = 0;
                p.ore += ZIELR;
                p.wood += ZIELD;
                p.zeb += ZIELR+ZIELD;
                ev(EV_ZIELE, p.start, i);
            }
            p.think -= dt;
            if (p.think <= 0) {
                p.think = 1;
                if (p.mo[M_REG])
                    for (auto&u : U)
                        if (u.on && u.own == i && u.hp<u.maxhp && u.zycie <= 0)
                            u.hp = std::min(u.maxhp, u.hp+std::max(1, u.maxhp*p.mo[M_REG]/1000));
                workers(i);
                if (!p.human && !nauka) {
                    ai(i);
                    if (MOCE) aiMoce(i), aiSuper(i), aiZdol(i);
                }
            }
            for (int k = 0; k<NPW; k++)
                if (p.pcd[k]>0) p.pcd[k] -= dt;
        }
    }  // trzej strzelcy na wiezy: miejsca na pomoscie

    // ---------- Mieszkańcy, strażnicy i szkolenie ----------
    void magWiezy(int i, float dt) {
        Bld&b = B[i];
        if ((b.mcd -= dt)>0) return;
        b.mcd = .3f;
        int c = -1;
        float m = 0;
        for (size_t k = 0; k<U.size(); k++)
            if (U[k].on && wr(U[k].own, b.own) && dist(U[k].p, b.p)<TRANGE) {
                float w = U[k].type == WORK ? .3f : 1;
                for (auto&q : U)
                    if (q.on && wr(q.own, b.own) && dist(q.p, U[k].p)<AOE) w += 1;
                w -= dist(U[k].p, b.p)*.0002f;
                if (w>m) m = w, c = (int)k;
            }
        if (c<0) return;
        b.mcd = WMCD;
        V q = U[c].p;
        P.push_back({b.p, uref(c), q, 0, std::max(.2f, dist(b.p, q)/2400),
            std::max(1, int(UD[MAGE].dmg*.6f*(.85f+.3f*rng.f()))), 1, b.own, bref(i), 0, 700, MAGE});
        ev(EV_SHOT, b.p, MAGE, -1-b.own);
    }
    std::vector<V>szkL;  // szkolki lesne, liczone od nowa w kazdym kroku
    bool szkolka(V p) const {
        for (auto&s : szkL) if (dist(s, p) <= LZONE) return 1;
        return 0;
    }
    static V naMurze(const Bld&b) {return {b.p.x-sinD(b.kat)*60, b.p.z-cosD(b.kat)*60};}
    // Stary Oboz: dwaj straznicy pilnuja kopalni
    bool straz2(const Bld&b) const {return b.type == KOP && b.own >= 0 && b.own<np && pl[b.own].fac == 0;}
    static V przyKop(const Bld&b, int j) {
        float r = BD[KOP].size*CELL*.5f+90;
        return {b.p.x+(j ? r : -r), b.p.z-r*.75f};
    }
    static V naWiezy(const Bld&b, int j) {
        if (j == 3) return b.p;
        float a = .785f+j*2.0944f;
        return {b.p.x+sinD(a)*WIR, b.p.z+cosD(a)*WIR};
    }
    // kazda chata ma od 3 do 6 mieszkancow z bronia; poleglych po chwili zastepuja nowi
    static constexpr float WIR = 95;
    // koszary, wieza magow i twierdza orkow maja stala zaloge straznikow
    int mieszk(const Bld&b) const {
        if (b.own<0 || b.own >= np) return 0;
        return b.type == DOM ? 3+(b.cx*7+b.cz*13+b.var)%4 : b.type == KOS ? STRK : b.type == MAG ? STRM
            : b.type == HQ && pl[b.own].fac == 3 ? STRO : 0;
    }
    float wokol(const Unit&u) {  // o ile dalej od srodka niz przy chacie chodza straznicy wiekszego budynku
        Bld*b = gb(u.dom);
        return b ? std::max(0, BD[b->type].size-BD[DOM].size)*100.f : 0.f;
    }
    void osiedl(int i, float dt) {
        Bld&b = B[i];
        if (b.age<1.5f || (b.recS -= dt)>0) return;
        int r = bref(i), n = 0;
        for (auto&u : U) n += u.on && u.dom == r;
        if (n >= mieszk(b)) {
            b.recS = 2;
            b.pelna = 1;
            return;
        }
        b.recS = b.pelna ? 30 : .8f;  /* pelna: chata byla juz pelna */
        float a = rng.r(0, 6.283f), R = 560+std::max(0, BD[b.type].size-BD[DOM].size)*100.f;
        int o = b.own, u = addU(o, b.type == DOM ? INF : GUARD, {b.p.x+cosD(a)*R, b.p.z+sinD(a)*R});
        if (u<0) return;
        U[u].dom = r;
        U[u].wz = n+i*3;
        U[u].dir = a;
        U[u].work = rng.r(0, 4);
    }
    // Sniacy ma wlasna straz: trzy pelzacze i dwoch pelzaczy wojownikow, ktorymi nikt nie steruje
    bool srodek(const Unit&u, V&c) {
        if (Bld*b = gb(u.dom)) {
            c = b->p;
            return 1;
        }
        if (Unit*m = gu(u.dom)) {
            c = m->p;
            return m->own == u.own;
        }
        return 0;
    }  // chata albo Sniacy, ktorego pilnuje
    static constexpr int SNST = 5;
    void strazSn(int i, float dt) {
        if ((U[i].work -= dt)>0) return;
        int r = uref(i), n = 0, w = 0;
        for (auto&u : U)
            if (u.on && u.dom == r) n++, w += u.type == PELW;
        if (n >= SNST) {
            U[i].work = 2;
            U[i].carry = 1;
            return;
        }
        U[i].work = U[i].carry ? 20 : .7f;
        float a = rng.r(0, 6.283f);
        int o = U[i].own;
        V p = U[i].p;
        int u = addU(o, w<2 && n>2 ? PELW : PELZ, freeNear({p.x+cosD(a)*420, p.z+sinD(a)*420}, p));
        if (u<0) return;
        U[u].dom = r;
        U[u].dir = a;
        if (o == NEU) U[u].mine = U[i].mine;
        ev(EV_NEW, U[u].p, o, U[u].type);
    }
    // moce odblokowuje wieza magow; orkowie maja je od poczatku, bo ich twierdza szkoli szamanow
    void spawn(int own, int t, int bi) {
        Bld&h = B[bi];
        float R = BD[h.type].size*CELL*.5f+110;
        V c{S*.5f, S*.5f};
        float dx = c.x-h.p.x, dz = c.z-h.p.z, l = std::max(1.f, len(dx, dz));
        int u = oddzial(own, t, {h.p.x+dx/l*R*1.2f, h.p.z+dz/l*R*1.2f});
        if (u<0) return;
        recount(own);
        ev(EV_NEW, U[u].p, own, t);
        if (h.hasRally) rozkaz(sklad(u), AMOVE, h.rally);
        else {
            V c{}, q{};
            float bw = -1;
            for (int k = 0; k<24; k++) {
                float o = rng.r(-1500, 1500), d = R+rng.r(450, 1500);
                q = {h.p.x+dx/l*d-dz/l*o, h.p.z+dz/l*d+dx/l*o};
                float w = 1200;
                for (auto&x : U)
                    if (x.on && x.type != WORK && x.od != U[u].od) w = std::min(w, dist(x.home, q));
                for (size_t z = 0; z<B.size(); z++)
                    if (B[z].on) w = std::min(w, edge(q, bref((int)z))+300);
                for (auto&x : T)
                    if (x.wood>0) w = std::min(w, dist(x.p, q)+300);
                if (w>bw) bw = w, c = q;
            }
            rozkaz(sklad(u), MOVE, c);
        }
    }  // --- moce ---

    // ---------- Moce graczy i superbroń ----------
    bool mocWieza(int o) {return pl[o].fac == 3 || has(o, MAG);}
    bool mocMa(int o, int k) {return k == PW_SUPER ? has(o, SUP) : mocWieza(o);}
    bool mocOk(int o, int k) {
        return k >= 0 && k<NPW && mocMa(o, k) && pl[o].alive && mocFr(k, pl[o].fac)
            && pl[o].pcd[k] <= 0 && (k != PW_GWARD || count(o, ELITA, 0)<12);
    }
    int przyzwij(int o, int t, V p, float r, float zyc) {
        float a = rng.r(0, 6.283f);
        int u = addU(o, t, {std::max(300.f, std::min(S-300.f, p.x+cosD(a)*r)),
            std::max(300.f, std::min(S-300.f, p.z+sinD(a)*r))});
        if (u >= 0) {
            U[u].zycie = zyc;
            ev(EV_NEW, U[u].p, o, t);
        }
        return u;
    }
    bool moc(int o, int k, V p) {
        if (!mocOk(o, k)) return 0;
        Player&g = pl[o];
        float r = PD[k].r;
        if (k == PW_KONTR) {
            std::vector<std::pair<float, int>>c;
            for (size_t i = 0; i<U.size(); i++) {
                Unit&u = U[i];
                if (u.on && wr(u.own, o) && podatny(u) && dist(u.p, p)<r)
                    c.push_back({dist(u.p, p), (int)i});
            }
            if (c.empty()) return 0;
            std::sort(c.begin(), c.end());
            {
                std::vector<std::pair<float, int>>d;
                int a = c[0].second;
                for (int i : sklad(a)) d.push_back({0.f, i});
                if (U[a].own == NEU) {
                    int od = ++odN;
                    for (size_t i = 1; i<c.size() && d.size()<3; i++)
                        if (U[c[i].second].own == NEU && U[c[i].second].type == U[a].type) d.push_back(c[i]);
                    for (auto&x : d) U[x.second].od = od;
                }
                c = d;
            }
            for (size_t n = 0; n<c.size(); n++) {
                Unit&u = U[c[n].second];
                int st = u.own;
                if (u.wyg<0) u.wyg = pl[st].fac;
                u.own = o;
                u.zad = 0;
                u.mine = 0;
                u.dom = 0;
                u.sen = 0;
                u.stan = 0;
                u.scan = 0;
                order(c[n].second, IDLE, u.p);
                u.home = u.p;
                if (st<NEU) recount(st);
                ev(EV_NEW, u.p, -1, HERO0);
            }
            recount(o);
        }
        g.pcd[k] = PD[k].cd*(1-.01f*std::min(80, g.mo[M_MOC]));
        ev(EV_MOC, p, k, o);
        if (k == PW_OGIEN) Z.push_back({k, o, p, 6, 0});
        if (k == PW_TRZES) Z.push_back({k, o, p, 5, 0});
        if (k == PW_SUPER) Z.push_back({k, o, p, SUPT, 0}), ev(EV_SUPER, p, 0, o);
        if (k == PW_DEMON) przyzwij(o, DEMON, p, 60, 60);
        if (k == PW_NIEUM)
            for (int i = 0, od = (odN += 2); i<18; i++) {
                int u = przyzwij(o, i<12 ? SZKIEL : ZOMBI, p, rng.r(100, 500), 60);
                if (u >= 0) U[u].od = od-(i<12), U[u].hp = U[u].maxhp = U[u].maxhp/2;
            }
        if (k == PW_GWARD) {
            V m{S*.5f-g.start.x, S*.5f-g.start.z};  // bez Y'Beriona straz staje przed swiatynia
            float l = std::max(1.f, len(m.x, m.z));
            V q = freeNear({g.start.x+m.x/l*1700, g.start.z+m.z/l*1700}, g.start);
            for (auto&u : U)
                if (u.on && u.own == o && u.type == YBER) q = u.p;
            for (int i = 0, n = 12-count(o, ELITA, 0); i<4 && i<n; i++) przyzwij(o, ELITA, q, 260, 0);
            return 1;
        }
        if (k == PW_WEZW)
            for (auto&u : U)
                if (u.on && u.own == o && u.type != WORK) u.trans = 25;  // cale wojsko, gdziekolwiek stoi
        if (k == PW_STRAZ) {
            int u = oddzial(o, GUARD, p);
            if (u >= 0)
                for (int i : sklad(u)) ev(EV_NEW, U[i].p, o, GUARD);
            recount(o);
        }
        if (k == PW_OSTRZ) Z.push_back({k, o, p, 5, 0});
        if (k == PW_PIOR) Z.push_back({k, o, p, 6, 0});
        if (k == PW_LODG)
            for (int i = 0; i<3; i++) {
                int u = przyzwij(o, GOLEM, p, 260, 60);
                if (u >= 0) U[u].wz = 2+i*3;
            }
        if (k == PW_PRZOD)
            for (int i = 0, od = ++odN; i<6; i++) {
                int u = przyzwij(o, ORKN, p, rng.r(100, 400), 60);
                if (u >= 0) U[u].od = od;
            }
        if (k == PW_DOSTAWA) g.ore += 400, g.wood += 300, g.zeb += 700;
        for (size_t i = 0; i<U.size() && !over; i++) {
            Unit&u = U[i];
            if (!u.on || dist(u.p, p)>r) continue;
            bool moj = !wr(u.own, o);
            if (moj && k == PW_LECZ) u.hp = std::min(u.maxhp, u.hp+u.maxhp*6/10);
            if (moj && k == PW_SZAL && u.type != WORK) u.szal = 15;
            if (moj && k == PW_LASKA) u.las = 15, u.ogT = 0;
            int ja = uref((int)i);
            if (!moj && k == PW_PIRO) podpal(ja, o, 8), hurt(ja, 15, o, 0);
            if (!moj && k == PW_WIATR) odrzut(ja, p, 900), u.zim = std::max(u.zim, 5.f), hurt(ja, 40, o, 0);
            if (!moj && k == PW_GROZA && u.type<HERO0 && !duzy(u.type)) {
                float dx = u.p.x-p.x, dz = u.p.z-p.z, l = std::max(1.f, len(dx, dz));
                V c{std::max(400.f, std::min(S-400.f, u.p.x+dx/l*2400)), std::max(400.f, std::min(S-400.f, u.p.z+dz/l*2400))};
                u.kol = 0;
                u.zim = std::max(u.zim, 6.f);
                order((int)i, MOVE, freeNear(c, u.p));
            }
            if (!moj && k == PW_SEN) u.sen = 10, u.stan = 2, u.path.clear();
            if (!moj && k == PW_LOD) {
                u.sen = 6;
                u.stan = 1;
                u.path.clear();
                hurt(uref((int)i), 15, o, 0);
            }
        }
        return 1;
    }
    static int zdPoz(int nr) {return nr == 2 ? 0 : nr ? POZ2 : 1;}  // od ktorego poziomu
    static float zdCz(const Unit&u, int nr) {return nr == 2 ? u.zd3T : nr ? u.zd2T : u.zdT;}
    bool zdolOk(const Unit&u, int nr) {
        return u.on && maZd(u.type, nr) && u.poz >= zdPoz(nr) && zdCz(u, nr) <= 0 && u.sen <= 0;
    }
    bool zdolnosc(int i, int nr, V p) {
        if (!maZd(U[i].type, nr) || !zdolOk(U[i], nr)) return 0;
        const ZDef&z = zdef(U[i].type, nr);
        int o = U[i].own, ja = uref(i);
        V s = U[i].p, c = s;
        if (z.zas>0) {
            float l = dist(s, p);
            c = l>z.zas ? V{s.x+(p.x-s.x)*z.zas/l, s.z+(p.z-s.z)*z.zas/l} : p;
        }
        float m = 1+.1f*(U[i].poz-zdPoz(nr));
        // przejecie wymaga celu, inaczej nic sie nie dzieje i zdolnosc zostaje gotowa
        std::vector<std::pair<float, int>>k0;
        if (z.typ == Z_KONTR) {
            for (size_t k = 0; k<U.size(); k++)
                if (U[k].on && wr(U[k].own, o) && podatny(U[k]) && (nr == 2 || !duzy(U[k].type)) && dist(U[k].p, c)<z.r)
                    k0.push_back({dist(U[k].p, c), (int)k});
            if (k0.empty()) return 0;
            std::sort(k0.begin(), k0.end());
        }
        if (dist(c, s)>1) U[i].dir = atanD(c.x-s.x, c.z-s.z);
        (nr == 2 ? U[i].zd3T : nr ? U[i].zd2T : U[i].zdT) = z.cd*(o<NEU ? 1-.01f*std::min(80, pl[o].mo[M_ZDOL]) : 1);
        U[i].atk = .9f;
        U[i].cd = std::max(U[i].cd, .9f);
        ev(EV_ZDOL, c, (U[i].type-HERO0)*4+nr, o);
        auto straz = [&](int t) {
            int u = oddzial(o, t, {c.x+200, c.z+200});
            if (u >= 0)
                for (int k : sklad(u)) U[k].zycie = z.val*m, ev(EV_NEW, U[k].p, o, t);
            recount(o);
        };
        switch (z.typ) {
        case Z_STRAZ:
            straz(GUARD);
            return 1;
        case Z_MAGN:
            straz(LORD);
            return 1;
        case Z_NIEUM:
            odN += 2;
            for (int k = 0, od = odN; k<12; k++) {
                int u = przyzwij(o, k<8 ? SZKIEL : ZOMBI, c, rng.r(100, 450), z.val*m);
                if (u >= 0) U[u].od = od-(k<8), U[u].hp = U[u].maxhp = U[u].maxhp/2;
            }
            return 1;
        case Z_DEMON:
            for (int k = 0; k<3; k++) przyzwij(o, DEMON, c, 260, z.val*m);
            return 1;
        case Z_OGIEN:
            Z.push_back({PW_OGIEN, o, c, z.val*m, 0});
            Z.back().nx_ = 2;
            return 1;
        case Z_KONTR:
            {
                int zost = int(z.val*m)*MNO;
                for (auto&k : k0) {
                    int w = duzy(U[k.second].type) || U[k.second].type == ELITA ? 3 : 1;
                    if (w>zost) continue;
                    zost -= w;
                    opetaj(k.second, o);
                }
            }
            return 1;
        }
        float ob0 = z.typ == Z_ZIMA ? 60.f : z.val;
        bool rani = z.typ == Z_CIOS || z.typ == Z_KULA || z.typ == Z_TRZES || z.typ == Z_ZGROZA || z.typ == Z_ZIMA,
            lod = z.typ == Z_LOD || z.typ == Z_ZIMA;
        for (size_t k = 0; k<U.size() && !over; k++) {
            Unit&u = U[k];
            if (!u.on || dist(u.p, c)>z.r) continue;
            if (!wr(u.own, o)) {
                if (u.type == WORK) continue;
                if (z.typ == Z_SZAL || z.typ == Z_GEN) u.szal = std::max(u.szal, z.val*m);
                if (z.typ == Z_TRANS || z.typ == Z_GEN) u.trans = std::max(u.trans, z.val*m);
                if (z.typ == Z_LECZ) u.hp = std::min(u.maxhp, u.hp+int(u.maxhp*z.val*m*.01f));
                continue;
            }
            int r = uref((int)k);
            float ob = 1-.5f*dist(u.p, c)/z.r;
            bool bo = u.type >= HERO0;
            if (z.typ == Z_SEN && !bo) u.sen = z.val*m, u.stan = 2, u.path.clear();
            if (z.typ == Z_STRACH || z.typ == Z_ZGROZA) u.zim = std::max(u.zim, 6*m), odrzut(r, c, 520);
            if (z.typ == Z_KULA) podpal(r, o);
            if (z.typ == Z_CIOS) odrzut(r, c, nr ? 480 : 260);
            if (rani) hurt(r, std::max(1, int(ob0*m*ob)), o, ja);
            if (lod && !over && U[k].on) U[k].sen = z.val*m*(bo ? .4f : 1.f), U[k].stan = 1, U[k].path.clear();
        }
        if (z.typ == Z_KULA || z.typ == Z_TRZES || (nr && z.typ == Z_CIOS))
            for (size_t k = 0; k<B.size() && !over; k++)
                if (B[k].on && wr(B[k].own, o) && edge(c, bref((int)k))<z.r)
                    hurt(bref((int)k), int(z.val*m*(z.typ == Z_TRZES ? 4 : 1)), o, ja);
        return 1;
    }
    // komputer uzywa zdolnosci, gdy obok bohatera naprawde trwa walka
    void aiZdol(int o) {
        for (size_t i = 0; i<U.size() && !over; i++)
            for (int nr : {2, 1, 0}) {
                if (over || U[i].own != o || !zdolOk(U[i], nr)) continue;
                const ZDef&z = zdef(U[i].type, nr);
                V p = U[i].p, c = p;
                if (z.zas>0) {
                    V q;
                    int w;
                    float R;
                    if (!tinfo(U[i].tgt, q, w, R) || !wr(w, o) || dist(q, p)>z.zas) continue;
                    c = q;
                }
                bool sw = z.typ == Z_SZAL || z.typ == Z_LECZ || z.typ == Z_TRANS || z.typ == Z_GEN;
                bool wez = z.typ == Z_STRAZ || z.typ == Z_MAGN || z.typ == Z_NIEUM || z.typ == Z_DEMON;
                if (ilu(c, sw ? 1300.f : wez ? 1100.f : z.r, o, 0)<(nr == 2 ? 3 : (sw ? 5 : 4)+nr*3)) continue;
                if (sw && ilu(p, z.r, o, 1, z.typ == Z_LECZ)<5) continue;
                if (zdolnosc((int)i, nr, c)) break;
            }
    }
    void razPole(V p, float r, int du, int db, int o) {
        for (size_t i = 0; i<U.size() && !over; i++)
            if (U[i].on && wr(U[i].own, o) && du && dist(U[i].p, p)<r) hurt(uref((int)i), du, o, 0);
        for (size_t i = 0; i<B.size() && !over; i++)
            if (B[i].on && wr(B[i].own, o) && edge(p, bref((int)i))<r) hurt(bref((int)i), db, o, 0);
    }
    void wybuch(V p, int o) {
        const float R = PD[PW_SUPER].r;
        ev(EV_SUPER, p, 1, o);
        auto s = [&](float d) {return 1-.65f*std::min(1.f, std::max(0.f, d)/R);};
        for (auto&t : T)
            if (t.wood>0 && dist(t.p, p)<R*.6f) cut(t, 9999, p);
        for (size_t i = 0; i<U.size() && !over; i++)
            if (U[i].on && wr(U[i].own, o) && dist(U[i].p, p)<R)
                hurt(uref((int)i), int(SUPU*s(dist(U[i].p, p))), o, 0);
        for (size_t i = 0; i<B.size() && !over; i++)
            if (B[i].on && wr(B[i].own, o) && edge(p, bref((int)i))<R)
                hurt(bref((int)i), int(SUPB*s(edge(p, bref((int)i)))), o, 0);
    }
    void burze(float dt) {
        for (size_t i = 0; i<Z.size() && !over;) {
            Burza z = Z[i];
            z.t -= dt;
            if (z.typ == PW_SUPER) {
                Z[i].t = z.t;
                if (z.t <= 0 && !z.nx_) Z[i].nx_ = 1, wybuch(z.p, z.own);
                if (z.t>-6) i++;
                else {
                    Z[i] = Z.back();
                    Z.pop_back();
                }
                continue;
            }
            z.nx -= dt;
            bool raz = z.nx <= 0;
            if (raz) z.nx = z.typ == PW_OGIEN ? .067f : z.typ == PW_OSTRZ ? .25f : z.typ == PW_PIOR ? .3f : .5f;
            Z[i] = z;
            if (raz) {
                if (z.typ == PW_OGIEN) {
                    float a = rng.r(0, 6.283f), r = (z.nx_ == 2 ? 745.f : PD[PW_OGIEN].r)*sqrtf(rng.f());
                    V q{z.p.x+cosD(a)*r, z.p.z+sinD(a)*r};
                    ev(EV_METEOR, q, z.own);
                    z.nx_ == 2 ? razPole(q, 260, 9, 14, z.own) : razPole(q, 300, 18, 30, z.own);
                } else if (z.typ == PW_OSTRZ) {  // glaz leci od strony zamku i kruszy to, w co trafi
                    float a = rng.r(0, 6.283f), r = PD[PW_OSTRZ].r*sqrtf(rng.f());
                    V q{z.p.x+cosD(a)*r, z.p.z+sinD(a)*r}, s = pl[z.own].start;
                    float l = std::max(1.f, dist(s, q));
                    P.push_back({{q.x+(s.x-q.x)/l*2600, q.z+(s.z-q.z)/l*2600}, 0, q, 0, 1.3f, 45, 5, z.own, 0});
                    P.back().h = 700;
                } else if (z.typ == PW_PIOR) {
                    std::vector<int>c;
                    for (size_t k = 0; k<U.size(); k++)
                        if (U[k].on && wr(U[k].own, z.own) && dist(U[k].p, z.p)<PD[PW_PIOR].r) c.push_back((int)k);
                    if (c.empty()) ev(EV_PIORUN, {z.p.x+rng.r(-700, 700), z.p.z+rng.r(-700, 700)}, -1, z.own);
                    else {
                        int k = c[rng.n()%c.size()];
                        V q = U[k].p;
                        ev(EV_PIORUN, q, k, z.own);
                        hurt(uref(k), 120, z.own, 0);
                        razPole(q, 240, 40, 0, z.own);
                    }
                } else {
                    ev(EV_WSTRZAS, z.p, z.own);
                    razPole(z.p, PD[PW_TRZES].r, 5, 45, z.own);
                }
            }
            if (z.t <= 0) {
                Z[i] = Z.back();
                Z.pop_back();
            } else i++;
        }
    }
    int ilu(V p, float r, int o, bool moi, bool ranni = 0) {
        int n = 0;
        for (auto&u : U)
            if (u.on && u.type != WORK && dist(u.p, p)<r && (moi ? u.own == o : wr(u.own, o) && u.own != NEU)
                && (!ranni || u.hp<u.maxhp*6/10) && u.sen <= 0)
                n++;
        return n;
    }  // komputer celuje superbronia tam, gdzie zniszczy najwiecej budynkow i wojska

    // ---------- Komputerowy przeciwnik ----------
    void aiSuper(int o) {
        if (!mocOk(o, PW_SUPER) || rng.f()>(diff == 0 ? .02f : diff == 1 ? .08f : .3f)) return;
        const float R = PD[PW_SUPER].r;
        V q{};
        float bw = 0;
        for (size_t i = 0; i<B.size(); i++) {
            Bld&b = B[i];
            if (!b.on || !wr(b.own, o) || b.own >= np || flaga(b.type)) continue;
            float w = 0;
            for (size_t k = 0; k<B.size(); k++)
                if (B[k].on && wr(B[k].own, o) && B[k].own<np && !flaga(B[k].type) && edge(b.p, bref((int)k))<R)
                    w += std::min(B[k].hp, SUPB*7/10)*(B[k].type == HQ ? 1.5f : 1.f);
            w = (w+ilu(b.p, R, o, 0)*60)*rng.r(.7f, 1);
            if (w>bw) bw = w, q = b.p;
        }
        if (bw>0) moc(o, PW_SUPER, q);
    }
    void aiMoce(int o) {
        Player&g = pl[o];
        if (g.fac == 2 && mocOk(o, PW_GWARD)) moc(o, PW_GWARD, g.start);
        if (time<(diff == 0 ? 420 : diff == 1 ? 300 : 220) || rng.f()>(diff == 0 ? .08f : diff == 1 ? .2f : .4f))
            return;
        if (mocOk(o, PW_DOSTAWA)) {
            moc(o, PW_DOSTAWA, g.start);
            return;
        }
        int k = 0, ile = 0;  // jedna z mocy tej frakcji, bez superbroni i strazy
        for (int i = 0; i<NPW; i++)
            if (i != PW_SUPER && i != PW_GWARD && mocFr(i, g.fac) && rng.n()%++ile == 0) k = i;
        if (!mocOk(o, k)) return;
        std::vector<int>w;
        for (size_t i = 0; i<U.size(); i++) {
            V q;
            int ow;
            float R;
            if (U[i].on && U[i].own == o && U[i].type != WORK && U[i].tgt && tinfo(U[i].tgt, q, ow, R) && ow >= 0
                && ow<NEU && wr(ow, o) && edge(U[i].p, U[i].tgt)<1700)
                w.push_back((int)i);
        }
        if (w.size()<(g.fac == 3 ? 5u : 8u)) return;
        Unit&u = U[w[rng.n()%w.size()]];
        V q;
        int ow;
        float R;
        tinfo(u.tgt, q, ow, R);
        bool bud = u.tgt>>28 == 2;
        float r = PD[k].r;
        bool tak = k == PW_OGIEN ? bud || ilu(q, r, o, 0) >= 12 : k == PW_TRZES ? bud : k == PW_LECZ
            ? ilu(q = u.p, r, o, 1, 1) >= 10 : k == PW_SZAL ? ilu(q = u.p, r, o, 1) >= 18 : k == PW_LOD
            || k == PW_SEN || k == PW_PIOR || k == PW_PIRO || k == PW_WIATR || k == PW_GROZA ? ilu(q, r, o, 0) >= 12
            : k == PW_OSTRZ ? bud || ilu(q, r, o, 0) >= 14 : k == PW_LASKA ? ilu(q = u.p, r, o, 1) >= 14 : k == PW_KONTR ? ilu(q, r, o, 0) >= 6
            : (q = u.p, bud || ilu(u.p, 1500, o, 0) >= 10);
        if (tak) moc(o, k, q);
    }  // --- AI ---
    void defend(int o, V p, int src) {
        if (!src) return;
        for (size_t i = 0; i<U.size(); i++) {
            Unit&u = U[i];
            if (u.on && u.own == o && u.type != WORK && !u.dom && u.ord == IDLE && !u.trz && dist(u.p, p)<5000)
                order((int)i, AMOVE, p);
        }
    }
    bool aiPlace(int o, int kw) {
        Player&p = pl[o];
        int b = B[kw].bJob, s = BD[b].size;
        V h = B[kw].p;
        (void)p;
        if (b == KOP) {
            float bd = 1e9f;
            V a = h;
            for (auto&x : B)
                if (x.on && x.own == o && (x.type == HQ || x.type == FLA)) {
                    int k = nearOre(x.p);
                    if (k<0 || pilnowane(O[k].p)) continue;
                    float c = dist(x.p, O[k].p)+(x.type == FLA ? 2500 : 0);
                    if (x.type == FLA && c>6000) continue;
                    for (auto&y : B)
                        if (y.on && y.own == o && drop(y) && dist(y.p, O[k].p)<MZONE) c += 3000;
                    if (c<bd) bd = c, a = {O[k].p.x*.5f+x.p.x*.5f, O[k].p.z*.5f+x.p.z*.5f};
                }
            h = a;
        }
        if (b == WIE) {
            float dx = S*.5f-h.x, dz = S*.5f-h.z, l = std::max(1.f, len(dx, dz));
            float a = (count(o, WIE, 1)%3-1)*.6f;
            h = {h.x+(dx*cosD(a)-dz*sinD(a))/l*2500, h.z+(dx*sinD(a)+dz*cosD(a))/l*2500};
        }
        float bd = 1e18f;
        int bx = -1, bz = 0;
        int cx = int(h.x/CELL)-s/2, cz = int(h.z/CELL)-s/2;
        // najpierw miejsca wolne od drzew; niszczy je dopiero, gdy innego nie ma
        for (int las = 0; las<2 && bx<0; las++)
        for (int z = cz-20; z <= cz+20; z++)
            for (int x = cx-20; x <= cx+20; x++) {
                if (!canPlace(o, b, x, z)) continue;
                bool gap = 1;
                auto wol = [&](int a, int c) {return fr(a, c) || (las && in(a, c) && drz(a, c));};
                for (int k = -1; k <= s && gap; k++)
                    if (!wol(x+k, z-1) || !wol(x+k, z+s) || !wol(x-1, z+k) || !wol(x+s, z+k)) gap = 0;
                for (int k = 0; k<s*s && gap && !las; k++) gap = !drz(x+k%s, z+k/s);
                if (!gap) continue;
                V c{(x+s*.5f)*CELL, (z+s*.5f)*CELL};
                float d = dist(c, h);
                for (auto&q : O)
                    if (dist(q.p, c)<1000) d += 3000;
                if (b == KOP) {
                    if (zoneOre(c)<0) d += 4000;
                }
                if (b == LES) {
                    int nt = 0;
                    for (auto&t : T) nt += t.wood>0 && dist(t.p, c) <= LZONE;
                    d += std::max(0, 22-nt)*200.f;
                    for (auto&y : B)
                        if (y.on && y.own == o && y.type == LES && dist(y.p, c)<LZONE) d += 2500;
                }
                if (d<bd) bd = d, bx = x, bz = z;
            }
        return bx >= 0 && place(o, bx, bz, b);
    }  // kazda kopalnia i kwatera ma wlasna strefe i zaloge CREW kopaczy; braki uzupelnia sama i za darmo
    void workers(int o) {
        Player&p = pl[o];
        bool any = 0;
        for (size_t i = 0; i<U.size(); i++) {
            Unit&u = U[i];
            if (!u.on || u.own != o || u.type != WORK) continue;
            if (auto*h = gb(u.mine))
                if ((h->type == LES) == u.fores) continue;
            u.mine = 0;
            float bd = 1e9f;
            for (size_t k = 0; k<B.size(); k++)
                if (B[k].on && B[k].own == o && crewed(B[k]) && (B[k].type == LES) == u.fores
                    && crew(bref((int)k))<cmax(B[k])) {
                    float d = dist(u.p, B[k].p);
                    if (d<bd) bd = d, u.mine = bref((int)k);
                }
            if (u.mine) u.ord = IDLE, u.res = -1, u.path.clear();
            else u.fores = 0;
        }
        for (size_t k = 0; k<B.size(); k++) {
            Bld&b = B[k];
            if (!b.on || b.own != o || !crewed(b)) continue;
            any |= drop(b);
            int m = bref((int)k);
            if (crew(m) >= cmax(b)) {
                b.rec = 0;
                continue;
            }
            b.rec += 1;
            if (b.rec<UD[WORK].time) continue;
            b.rec = 0;
            V c{S*.5f, S*.5f};
            float R = BD[b.type].size*CELL*.5f+130, dx = c.x-b.p.x, dz = c.z-b.p.z, l = std::max(1.f, len(dx, dz));
            V q{b.p.x+dx/l*R*1.2f, b.p.z+dz/l*R*1.2f};
            int u = addU(o, WORK, q);
            if (u<0) continue;
            U[u].mine = m;
            U[u].fores = b.type == LES;
            recount(o);
            ev(EV_NEW, U[u].p, o, WORK);
        }
        for (size_t i = 0; i<U.size(); i++) {
            Unit&u = U[i];
            if (!u.on || u.own != o || u.type != WORK) continue;
            Bld*b = gb(u.mine);
            if (!b || u.ord == RET) continue;
            if (u.fores) {
                if (u.ord != IDLE) continue;
                if (u.carry) {
                    order((int)i, RET, u.p);
                    continue;
                }
                V q;
                bool sp = treesIn(b->p, LZONE, 1)<LTREES && spot(b->p, q);
                int t = zoneTree(b->p, u.p, LZONE);
                if (sp && (u.lastJob != PLANT || t<0)) {
                    order((int)i, PLANT, q);
                    u.back = 0;
                    u.lastJob = PLANT;
                } else if (t >= 0) {
                    order((int)i, GWOOD, u.p, 0, t);
                    u.lastJob = GWOOD;
                }
                continue;
            }
            if (u.ord == GORE) continue;
            int k = zoneOre(b->p);
            if (k >= 0) order((int)i, GORE, u.p, 0, k);
        }  // kopacze tylko od rudy, drewno zbieraja lesnicy
        if (!any && p.bezTw) p.ore = std::max(p.ore, std::min(BD[HQ].ore, p.ore+5));  // na odbudowe z flagi
        if (!any && wolnaHQ(o) >= 0) {
            p.ore = std::max(p.ore, std::min(BD[KOP].ore, p.ore+5));
            p.wood = std::max(p.wood, std::min(BD[KOP].wood, p.wood+5));
        }
    }  // bez kopalni: powolna pomoc, zeby nie utknac
    // komputer wysyla na zadanie wolne wojsko, jesli ma go dosc; latwy robi to rzadko
    void zadAi(int o) {
        Player&p = pl[o];
        if (!zadT || p.zadZ == zadK) return;
        std::vector<int>w;
        float a = 0;
        V c{};
        for (size_t i = 0; i<U.size(); i++)
            if (U[i].on && U[i].own == o && U[i].type != WORK && !U[i].dom && U[i].ord == IDLE && !U[i].tgt)
                w.push_back((int)i), a += popW(p.fac, U[i].type), c.x += U[i].p.x, c.z += U[i].p.z;
        if (a<(zadT == 1 ? 14 : zadT == 2 ? 24 : zadT == 3 ? 40 : 32)) return;
        p.zadZ = zadK;
        if (rng.f()>(diff == 0 ? .3f : diff == 1 ? .6f : .85f)) return;
        c = {c.x/w.size(), c.z/w.size()};
        V t = zadP;
        if (zadT == 1) {  // konwoj idzie, wiec wojsko wychodzi mu naprzeciw
            float bd = 1e9f;
            for (float k = .15f; k<.9f; k += .1f) {
                V q{zadP.x+(zadB.x-zadP.x)*k, zadP.z+(zadB.z-zadP.z)*k};
                float d = fabsf(dist(q, c)/330-dist(q, zadP)/150);
                if (d<bd) bd = d, t = q;
            }
            t = freeNear(t, t);
        }
        rozkaz(w, AMOVE, t);
    }
    // osada z garnizonem: komputer idzie na nia calym wolnym wojskiem, gdy jest dosc silny
    void osadaAi(int o) {
        Player&p = pl[o];
        if ((p.osT -= 1)>0 || time<(diff == 0 ? 540 : diff == 1 ? 390 : 300)*(p.chr == LOWCA ? .75f : 1.f)) return;
        p.osT = p.chr == LOWCA ? 60 : 120;
        int k = -1;
        float bd = 14000;
        for (size_t i = 0; i<OS.size(); i++)
            if (!OS[i].stan && dist(OS[i].p, p.start)<bd) bd = dist(OS[i].p, p.start), k = (int)i;
        if (k<0) return;
        std::vector<int>w;
        float a = 0;
        for (size_t i = 0; i<U.size(); i++)
            if (U[i].on && U[i].own == o && U[i].type != WORK && !U[i].dom && U[i].ord == IDLE && !U[i].tgt)
                w.push_back((int)i), a += popW(p.fac, U[i].type);
        if (a<(p.chr == LOWCA ? 20 : 28)) return;
        rozkaz(w, AMOVE, OS[k].p);
    }
    // ---------- Komputer dobiera wojsko pod to, co widzial u wroga ----------
    // Liczy sie tylko wojsko, ktore podeszlo do jego jednostek albo budynkow; pamiec o nim powoli blaknie.
    static constexpr float WZRAI = 2600, PAMAI = .985f;
    static inline float DOBN = 1.6f, DOBT = 2.4f, DOBK = 1;  // sila doboru na normalnym i trudnym, waga ceny
    static inline int BEZDOB = 0;  // proby: bity graczy, ktorzy dobieraja wojsko po staremu
    void zwiad(int o) {
        float t[GOLEM+1] = {};
        for (auto&u : U) {
            if (!u.on || u.own<0 || u.own >= np || !wr(u.own, o) || u.dom || u.zycie>0) continue;
            const int k = u.type == ELITA ? int(LORD) : u.type;
            if (k<INF || k>GOLEM) continue;
            bool w = 0;
            for (auto&b : B)
                if (b.on && b.own == o && dist(b.p, u.p)<WZRAI) {
                    w = 1;
                    break;
                }
            for (size_t i = 0; i<U.size() && !w; i++) w = U[i].on && U[i].own == o && dist(U[i].p, u.p)<WZRAI;
            if (w) t[k] += popW(pl[u.own].fac, k);
        }
        for (int k = INF; k <= GOLEM; k++) pl[o].widz[k] = std::max(pl[o].widz[k]*PAMAI, t[k]);
    }
    // jak bardzo jednostka t nadaje sie na widziane wojsko; 1 = zwyczajnie. Liczby z pojedynkow za rowna cene
    float przyda(int o, int t) const {
        static const float K[GOLEM+1][GOLEM+1] = {{},
            // INF  ARCH  BEAST GUARD LORD  MAGE  GOLEM
            {0, 0, .63f, .62f, -.89f, -.68f, -1.34f, -.73f},
            {0, -.63f, 0, -.88f, .86f, .93f, -1.23f, -.89f},
            {0, -.62f, .88f, 0, -.29f, -.59f, .36f, -.53f},
            {0, .89f, -.86f, .29f, 0, -.8f, -1.07f, -.18f},
            {0, .68f, -.93f, .59f, .8f, 0, 0, .8f},
            {0, 1.34f, 1.23f, -.36f, 1.07f, 0, 0, -.12f},
            {0, .73f, .89f, .53f, .18f, -.8f, .12f, 0}};
        const float moc = BEZDOB>>o&1 || !diff ? 0 : diff == 1 ? DOBN : DOBT;
        float a = 0, s = 0;
        for (int k = INF; k <= GOLEM; k++) a += pl[o].widz[k], s += pl[o].widz[k]*K[t][k];
        return a<2 || !moc ? 1.f : std::max(.1f, 1+moc*s/a)*powf((kosR(t)+kosD(t))/500.f, DOBK);
    }
    // losuje jednostke; szanse sa mnozone przez przydatnosc
    int dobierz(int o, std::initializer_list<std::pair<int, float>>L) {
        float s = 0, r = rng.f();
        for (auto&q : L) s += q.second*przyda(o, q.first);
        r *= s;
        int t = L.begin()->first;
        for (auto&q : L) {
            t = q.first;
            if ((r -= q.second*przyda(o, t))<0) break;
        }
        return t;
    }
    void ai(int o) {
        Player&p = pl[o];
        zwiad(o);
        int w = count(o, WORK, 0), kop = 0, kos = count(o, KOS, 1), mg = count(o, MAG, 1);
        bool orc = p.fac == 3;
        if (orc) mg = 1;
        for (auto&b : B) kop += b.on && b.own == o && drop(b);
        kop += wBud(o, KOP);
        kos += wBud(o, KOS);
        mg += wBud(o, MAG);
        const int ch = p.chr;
        // bez twierdzy komputer oszczedza i odbudowuje ja na najblizszej wolnej fladze
        bool odb = 0;
        if (p.bezTw) {
            int f = -1;
            float bd = 1e9f;
            for (size_t i = 0; i<B.size(); i++)
                if (B[i].on && B[i].own == o && B[i].type == FLA && !B[i].var) {
                    if (B[i].ul >= 0) {
                        f = -2;
                        break;
                    }
                    float d = dist(B[i].p, p.start)+(ilu(B[i].p, 2500, o, 0) ? 20000 : 0);
                    if (d<bd) bd = d, f = (int)i;
                }
            if (f >= 0 && p.ore >= BD[HQ].ore) ulepsz(o, f);
            else if (f >= 0) {
                float a = 0;
                for (auto&u : U)
                    if (u.on && u.own == o && u.type != WORK) a += popW(p.fac, u.type);
                odb = a >= 10;  // garstka obroncow wystarczy, reszta rudy idzie na twierdze
            }
        }
        int mk = (time<330 ? 2 : time<600 ? 3 : diff+3)+(ch == BUDOWNICZY && time>240)-(ch == NAPASTNIK && time<600 && time >= 330);
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].own == o && B[i].bJob >= 0 && B[i].bReady && !aiPlace(o, (int)i)) cancelH((int)i);
        if (time>330 && p.ore >= WMR+250 && p.wood >= WMD+120 && rng.f()<.3f)
            for (size_t i = 0; i<B.size(); i++)
                if (B[i].on && B[i].own == o && B[i].type == WIE && !B[i].lvl && B[i].ul<0) {
                    ulepsz(o, (int)i);
                    break;
                }  // orkowie: ulepszenie twierdzy, gdy uzbieraja nadwyzke
        if (diff && time>240 && rng.f()<.3f)  // wieksze worki kopaczy, jedna kopalnia naraz
            for (size_t i = 0; i<B.size(); i++) {
                const Bld&b = B[i];
                if (!b.on || b.own != o || b.ul >= 0 || (b.type != KOP && b.type != LES)) continue;
                const bool k = b.type == KOP;  // kopalnia: worki, kopacze, kilofy, skrzynie; lesniczy: skrzynie, szkolka
                const int co = k ? !b.lvl ? 0 : !(b.dod>>1&1) ? 1 : !(b.dod>>2&1) ? 2 : b.lvl<KOPU ? 0 : -1
                    : b.lvl<KOPU && p.wood<500 ? 0 : !(b.dod>>1&1) && time>600 ? 1 : -1;
                const int ile = b.lvl+(b.dod>>1&1)+(b.dod>>2&1);
                if (co<0 || time<(k ? 240 : 360)+ile*120 || p.ore<(co ? dodR(b, co) : ulR(b))+150 || p.wood<(co ? dodD(b, co) : ulD(b))+80) continue;
                if (co ? ulepszDod(o, (int)i, co) : ulepsz(o, (int)i)) break;
            }
        if (p.fac<3 && time>210+p.ulv*130)
            for (size_t i = 0; i<B.size(); i++)
                if (B[i].on && B[i].own == o && B[i].type == HQ && B[i].lvl<ULP && B[i].ul<0 && p.ore >= ulR(B[i])+60
                    && p.wood >= ulD(B[i])+40)
                    ulepsz(o, (int)i);
        if (orc && time>UTAI && p.ore >= UTR && p.wood >= UTD)
            for (size_t i = 0; i<B.size(); i++)
                if (B[i].on && B[i].own == o && B[i].type == HQ && !B[i].lvl && B[i].ul<0) ulepsz(o, (int)i);
        // mury: gdy starcza rudy i drewna z zapasem; potem naprawa wiekszych wylomow
        if (!BEZM && !orc && diff && time>(ch == BUDOWNICZY ? 600 : 840) && time<2100 && p.ore>MURK/2 && p.wood>MURD/2 && rng.f()<.2f)
            for (size_t i = 0; i<B.size(); i++)
                if (B[i].on && B[i].own == o && B[i].type == HQ && B[i].murT<0) {
                    int r, d;
                    murKoszt((int)i, r, d);
                    bool pierwsze = r >= MURK;  // naprawia rzadko i tylko do 25. minuty, zeby oblezenia sie konczyly
                    if ((pierwsze || (r>MURK/6 && time<1500 && time>p.murN)) && p.ore >= r+350 && p.wood >= d+120) {
                        p.murN = time+300;
                        stawMury(o, (int)i);
                        break;
                    }
                }
        int les = count(o, LES, 1)+wBud(o, LES), wo = wolnaHQ(o);
        bool liOk = 0;
        for (size_t i = 0; i<B.size(); i++)
            if (B[i].on && B[i].own == o && B[i].type == SUP) {
                liOk |= B[i].lvl>0;
                if (!B[i].lvl && B[i].ul<0 && p.ore >= KOPR+300 && p.wood >= KOPD+100) ulepsz(o, (int)i);
            }
        if (time>540 && p.ore>1100 && p.wood>400)
            for (int k = 0; k<NUP; k++)
                if (UPS[k].typ >= 0 && upOk(o, k) && (k != UP_AMUN || count(o, KATA, 0))) {
                    badaj(o, k);
                    break;
                }
        if (orc && time>420 && p.ore>UPS[UP_WYTRW].ore+350 && p.wood>UPS[UP_WYTRW].wood+80 && upOk(o, UP_WYTRW) && count(o, GUARD, 0)>STRO) badaj(o, UP_WYTRW);
        if (has(o, KUZ) && time>330 && rng.f()<.35f) {  // kuznia: najpierw ulepszenie frakcji, potem bron i pancerze na zmiane
            int a = upSt(o, UP_BRON), b = upSt(o, UP_PANC), c = UP_HARACZ+p.fac;
            int k = upOk(o, c) ? c : orc && upOk(o, UP_GLAZY) && count(o, TROLL, 0) ? int(UP_GLAZY) : a <= b ? UP_BRON+a : UP_PANC+b;
            if (upOk(o, k) && p.ore>UPS[k].ore+250 && p.wood>UPS[k].wood+80) badaj(o, k);
        }
        int want = -1;
        if (!kop) want = KOP;
        else if (!les) want = LES;
        else if (p.cap-p.pop-qpop(o)<10 && p.cap+wBud(o, DOM)*DOMP<MAXP) {
            bool tr = 0;
            for (auto&b : B) tr |= b.on && b.own == o && b.type == DOM && b.ul >= 0;
            int c = count(o, DOM, 1) >= 3 ? chata(o) : -1;
            if (c<0) want = DOM;
            else if (!tr && p.ore >= ULR && p.wood >= ULD) ulepsz(o, c);
        } else if (!orc && !kos) want = KOS;
        else if (les<2 && time>90) want = LES;
        else if (kop<std::min(mk, 2)) want = KOP;
        else if (les<(time>500 ? 4 : 3) && p.wood<250 && time>240) want = LES;
        else if (time>270 && !mg) want = MAG;
        else if (time>(diff == 0 ? 960 : diff == 1 ? SUPAI : 540) && mozeSup(o)) want = SUP;
        else if (time>(diff == 0 ? 600 : diff == 1 ? 400 : 330) && mozeKuz(o) && !has(o, KUZ) && !wBud(o, KUZ)) want = KUZ;
        else if (kop<mk) want = KOP;
        else if (!orc && kos<2 && time>420) want = KOS;
        else if (time>360 && count(o, WIE, 1)+wBud(o, WIE)<std::min(TW, time>1000 ? 2 : 1)) want = WIE;
        if (want >= 0 && wo >= 0 && p.ore >= BD[want].ore && p.wood >= BD[want].wood) startB(o, want);
        bool save = want >= 0 && want != DOM && want != WIE && wo >= 0 && (want == KOP || time<400);
        if (want == SUP && rng.f()<.5f) save = 1;  // odklada na kopiec
        if (odb) return zadAi(o);
        if (!save || (time>400 && want != SUP)) {
            auto kol = [&](int t) {int k = szkola(o, t); return k<0 ? 99 : (int)B[k].q.size();};
            int ob = orc ? TROLL : KATA;
            if (time>420 && kol(ob)<2 && count(o, ob, 0)+queued(o, ob)<(diff == 0 ? 1 : diff == 1 ? 2 : 3)
                && p.ore>kosR(ob)+150 && p.wood>kosD(ob)+60 && rng.f()<.25f)
                train(o, ob);
            if (kol(INF)<(orc ? 3 : 2)) {
                int t = time<200 ? dobierz(o, {{INF, .5f}, {ARCH, .3f}, {BEAST, .2f}})
                    : dobierz(o, {{INF, .2f}, {ARCH, .25f}, {BEAST, .15f}, {GUARD, .28f}, {LORD, .12f}});
                if (p.ore>kosR(t)+40 && p.wood >= kosD(t)) train(o, t);
            }
            if (mg && (!orc || time>300) && kol(MAGE)<(orc ? 3 : 1) && p.ore>300) {
                int t = dobierz(o, {{MAGE, .55f}, {GOLEM, .45f}});
                if (p.ore >= kosR(t) && p.wood >= kosD(t)) train(o, t);
            }
            if (liOk && p.ore>1300)
                for (int t : {GOMEZ, YBER, SNI, SATUR})
                    if (heroOk(o, t)) train(o, t);
            if (time>300 && p.ore>650)
                for (int h = 0; h<NHE; h++)
                    if (!lider(HERO0+h) && HF[h] == p.fac && heroOk(o, HERO0+h) && (orc || kol(HERO0+h)<1)) {
                        train(o, HERO0+h);
                        break;
                    }
        }  // posterunki: wolny oddzial idzie po najblizsza flage, a bogaty gracz stawia druga twierdze
        if ((p.flT -= 1) <= 0 && time>(diff == 0 ? 260 : diff == 1 ? 170 : 120)) {
            p.flT = (diff == 0 ? 70 : diff == 1 ? 40 : 25)*(ch == LOWCA ? .5f : 1.f);
            int f = -1;
            float bd = ch == LOWCA ? 17000 : 11000;
            for (size_t i = 0; i<B.size(); i++)
                if (B[i].on && B[i].type == FLA && wr(B[i].own, o)) {
                    bool zle = B[i].var && osadaZ((int)i);
                    for (auto&q : B) zle |= q.on && q.own != o && q.type == HQ && dist(q.p, B[i].p)<4300;
                    float d = dist(B[i].p, p.start)+(B[i].own == NEU ? 0 : 1500);
                    if (!zle && d<bd) bd = d, f = (int)i;
                }
            if (f >= 0) {
                int u = -1;
                float ud = 1e9f;
                for (size_t i = 0; i<U.size(); i++)
                    if (U[i].on && U[i].own == o && U[i].od && U[i].type != WORK && U[i].ord == IDLE && !U[i].tgt
                        && U[i].zycie <= 0) {
                        bool str = 0;
                        for (auto&q : B) str |= q.on && q.type == FLA && q.own == o && dist(q.p, U[i].p)<FLR;
                        float d = dist(U[i].p, B[f].p)+(str ? 6000 : 0);
                        if (d<ud) ud = d, u = (int)i;
                    }
                if (u >= 0) rozkaz(sklad(u), AMOVE, B[f].p);
            } else if (time>330) {  // brak wolnych flag: dwa oddzialy czyszcza najblizsze legowisko
                bd = 9000;
                for (size_t i = 0; i<B.size(); i++)
                    if (B[i].on && B[i].type == GNI && (L[B[i].var].typ != CIEN || time>900)) {
                        float d = dist(B[i].p, p.start);
                        if (d<bd) bd = d, f = (int)i;
                    }
                int ja = -1;  // silna armia idzie na ognistego jaszczura po nagrode i zloze
                if (time>600) {
                    float jd = 15000;
                    for (size_t i = 0; i<U.size(); i++)
                        if (U[i].on && U[i].ogn == 1 && dist(U[i].home, p.start)<jd) jd = dist(U[i].home, p.start), ja = (int)i;
                    std::vector<int>od;
                    for (size_t i = 0; i<U.size() && ja >= 0; i++)
                        if (U[i].on && U[i].own == o && U[i].od && U[i].type != WORK && U[i].ord == IDLE && !U[i].tgt && U[i].zycie <= 0
                            && std::find(od.begin(), od.end(), U[i].od) == od.end()) od.push_back(U[i].od);
                    if (od.size()<4) ja = -1;
                    else f = -1;
                    for (size_t k = 0; ja >= 0 && k<4; k++)
                        for (size_t i = 0; i<U.size(); i++)
                            if (U[i].on && U[i].own == o && U[i].od == od[k]) {
                                rozkaz(sklad((int)i), AMOVE, U[ja].home);
                                break;
                            }
                }
                int ju = -1;
                for (int raz = 0; f >= 0 && raz<2; raz++) {
                    int u = -1;
                    float ud = 1e9f;
                    for (size_t i = 0; i<U.size(); i++)
                        if (U[i].on && U[i].own == o && U[i].od && U[i].od != ju && U[i].type != WORK && U[i].ord == IDLE
                            && !U[i].tgt && U[i].zycie <= 0 && dist(U[i].p, B[f].p)<ud)
                            ud = dist(U[i].p, B[f].p), u = (int)i;
                    if (u<0) break;
                    ju = U[u].od;
                    for (int i : sklad(u)) order(i, ATTACK, B[f].p, bref(f));
                }
            }
        }
        if (time>(ch == BUDOWNICZY ? 480 : 650) && count(o, HQ, 1)<2 && p.ore >= BD[HQ].ore+250 && p.wood >= BD[HQ].wood+100)
            for (size_t i = 0; i<B.size(); i++)
                if (B[i].on && B[i].own == o && B[i].type == FLA && B[i].ul<0 && !ilu(B[i].p, 2500, o, 0)) {
                    ulepsz(o, (int)i);
                    break;
                }
        // ktos trzyma wieze za dlugo
        if (tryb && xar >= 0 && wr(B[xar].own, o) && B[xar].own != NEU && xarT>150) p.wave = std::min(p.wave, 20.f);
        zadAi(o);
        osadaAi(o);
        // fale ataku
        float army = 0;
        for (auto&u : U)
            if (u.on && u.own == o && u.type != WORK && !u.dom && u.ord != AMOVE) army += popW(p.fac, u.type);
        p.wave -= 1;
        int need = (diff == 0 ? 8 : diff == 1 ? 11 : 13)+p.waveN*4+(ch == BUDOWNICZY ? 4 : ch == NAPASTNIK ? -2 : 0);
        need = std::min(need, std::max(8, std::min(46, (p.cap-w)*6/10)));
        if ((p.wave <= 0 && army >= need) || (p.pop >= p.cap-3 && p.cap >= 60 && army>30)) {
            int t = -1;
            bool mo = tryb && xar >= 0 && !wr(B[xar].own, o);
            if (tryb && xar >= 0 && !mo && time>240 && (B[xar].own != NEU ? rng.f()<.85f : rng.f()<.6f)) t = xar;
            float bd = 1e9f;
            if (t<0)
                for (size_t i = 0; i<B.size(); i++)
                    if (B[i].on && wr(B[i].own, o) && !flaga(B[i].type) && B[i].type != GNI && !murow(B[i].type)) {
                        float d = dist(B[i].p, p.start)*(B[i].type == HQ ? .8f : 1.f);
                        if (d<bd) bd = d, t = (int)i;
                    }
            if (t >= 0) {
                p.waveN++;
                p.wave = (diff == 0 ? 240 : diff == 1 ? 165 : 100)*(ch == NAPASTNIK ? .85f : ch == BUDOWNICZY ? 1.15f : 1.f);
                std::vector<int>w;
                for (size_t i = 0; i<U.size(); i++)
                    if (U[i].on && U[i].own == o && U[i].type != WORK && !U[i].dom
                        && !(mo && dist(U[i].p, B[xar].p)<2300))
                        w.push_back((int)i);
                rozkaz(w, AMOVE, B[t].p);
            }
        }
    }
};

}
