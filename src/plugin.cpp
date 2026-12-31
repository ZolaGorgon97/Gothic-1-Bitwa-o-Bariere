// GothicRTS - wtyczka do Gothic 1 (1.08k_mod). Ladowana przez Miles (*.flt), dziala tylko z -game:GothicRTS.ini
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <objbase.h>
#include <windowsx.h>
#include <mmsystem.h>
#include <cstdio>
#include <cstdarg>
#include <string>
#include "sim.h"
#include "siec.h"
#include "wygrtest.h"
#include "font.h"
#include <unordered_map>
#include "jezyki.h"
#include "strumien.h"
#include "ytplayer.h"
using namespace sim;
typedef unsigned char u8;
#define TC __thiscall
template<class R = void, class...A>inline R T_(unsigned a, void*o, A...x) {return ((R(TC*)(void*, A...))a)(o, x...);}
template<class R = void, class...A>inline R C_(unsigned a, A...x) {return ((R(__cdecl*)(A...))a)(x...);}
#define G(t,a) (*(t*)(a))
#define F(o,off,t) (*(t*)((char*)(o)+(off)))
static FILE*LG;
static bool TST;  // TST: tryb testowy, tylko z przelacznikiem -rtstest
static void lg(const char*f, ...) {
    if (!LG) return;
    if (TST) {
        FILETIME a, b, c, d, n;
        GetProcessTimes(GetCurrentProcess(), &a, &b, &c, &d);
        GetSystemTimeAsFileTime(&n);
        fprintf(LG, "[%.2f] ",
            ((((unsigned long long)n.dwHighDateTime<<32)|n.dwLowDateTime)
            -(((unsigned long long)a.dwHighDateTime<<32)|a.dwLowDateTime))*1e-7);
    }
    va_list v;
    va_start(v, f);
    vfprintf(LG, f, v);
    va_end(v);
    fputc('\n', LG);
    fflush(LG);
}

struct ZS{int d[5]; ZS(const char*s) {T_<>(0x4013A0, this, s);}~ZS() {T_<>(0x401260, this);}};
static int wolnoTest = 0, wolnoIle = 0, wolnoZle = 0;  // kontrola szybkiego ladowania
struct V3{float x, y, z;};
struct M4{float m[4][4];};
static void*ogame() {return G(void*, 0x8DA6BC);}
static void*world() {return F(ogame(), 8, void*);}
static void*rnd() {return G(void*, 0x8C5ED0);}
static HWND hwnd() {return G(HWND, 0x86F4B8);}
#include "gra/stan.h"
#include "gra/silnik.h"
#include "odmiany.h"
#include "woda.h"
#include "mosty.h"
#include "mapywl.h"
#include "gra/opcje.h"
#include "gra/skroty.h"
#include "gra/animacje.h"
#include "gra/efekty.h"
#include "glosy.h"
#include "gra/teren_budowli.h"
#include "gra/zniszczenia.h"
#include "gra/start_meczu.h"
#include "gra/zycie.h"
#include "gra/widok_mapy.h"
#include "gra/kamera.h"
#include "gra/rysowanie.h"
#include "gra/rozkazy.h"
#include "gra/nakladka.h"
#include "gra/okno.h"
#include "gra/skroty_ekran.h"
#include "gra/youtube.h"
#include "gra/karta.h"
#include "edytor.h"
#include "gra/lobby_stan.h"
#include "lobby.h"
#include "gra/menu.h"
#include "gra/panel.h"
#include "gra/zapisy.h"
#include "gra/kampania.h"
#include "gra/samouczek.h"
#include "gra/kursor.h"
#include "gra/wejscie.h"
#include "gra/muzyka.h"
#include "gra/petla.h"
#include "gra/podpiecia.h"
#include "gra/ladowanie.h"
static void callp(unsigned a, void*f) {
    u8 b[5] = {0xE8};
    *(int*)(b+1) = (int)f-(int)a-5;
    patch(a, b, 5);
}

static LONG CALLBACK veh(EXCEPTION_POINTERS*e) {
    static int n;
    if (e->ExceptionRecord->ExceptionCode == 0xC0000005 && n++<5) {
        lg("WYJATEK eip=%08lx adr=%08lx ecx=%08lx", e->ContextRecord->Eip,
            (DWORD)e->ExceptionRecord->ExceptionInformation[1], e->ContextRecord->Ecx);
        DWORD*s = (DWORD*)e->ContextRecord->Esp;
        std::string t;
        char b[16];
        HMODULE me = 0;
        GetModuleHandleExA(6, (LPCSTR)&veh, &me);
        lg("modul %p", me);
        int k = 0;
        for (int i = 0; i<400 && k<14; i++)
            if ((s[i]>0x401000 && s[i]<0x7CF000) || (s[i]>(DWORD)me && s[i]<(DWORD)me+0x60000)) {
                sprintf(b, "%lx ", s[i]);
                t += b;
                k++;
            }
        lg("stos %s", t.c_str());
        if (e->ContextRecord->Eip == 0x4FA53B) {
            for (DWORD a : {e->ContextRecord->Esi, e->ContextRecord->Ebx, e->ContextRecord->Edi})
                if (a>0x10000 && !IsBadStringPtrA((LPCSTR)a, 300)) lg("powod: %.300s", (const char*)a);
        }
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

static DWORD WINAPI zlaWersja(void*) {
    MessageBoxW(0,
        L"This mod only works with Gothic 1 version 1.08k_mod, as sold on Steam (system\\GothicMod.exe).\nYour game is a different version, so the mod cannot start. The game itself still works.", L"Gothic 1: Battle for the Barrier", MB_ICONWARNING|MB_TOPMOST|MB_SETFOREGROUND);
    ExitProcess(0);
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID) {
    if (r != DLL_PROCESS_ATTACH) return 1;
    std::string c = GetCommandLineA();
    for (auto&x : c) x = toupper(x);
    if (c.find("GOTHICRTS") == std::string::npos) return 1;
    char p[MAX_PATH];
    GetModuleFileNameA(h, p, MAX_PATH);
    std::string d(p);
    d = d.substr(0, d.find_last_of('\\')+1);
    SYS = d;
    LG = fopen((d+"GothicRTS.log").c_str(), "w");
    const u8 sig[5] = {0xE8, 0x4A, 0x62, 0xFB, 0xFF};
    if (memcmp((void*)0x63DC71, sig, 5)) {
        lg("Inna wersja gry - wtyczka wylaczona");
        CreateThread(0, 0, zlaWersja, 0, 0, 0);
        return 1;
    }
    TST = c.find("RTSTEST") != std::string::npos;
    oknoT = c.find("-ZWINDOW") != std::string::npos;
    opcjeCzytaj();
    skCzytaj();
    EDK = d.substr(0, d.size()-7)+"Edytor map RTS\\";
    lg("mapy gracza: %d", mapyGracza(datMapy((d+"..\\Data\\GothicRTS.mod").c_str())));
    std::string cf = TST ? d+"GothicRTS.cfg" : d+"brak.cfg";
    cfgAuto = GetPrivateProfileIntA("TEST", "auto", 0, cf.c_str());
    cfgSpec = GetPrivateProfileIntA("TEST", "widz", 0, cf.c_str());
    cfgMap = GetPrivateProfileIntA("TEST", "mapa", 0, cf.c_str());
    cfgFac = GetPrivateProfileIntA("TEST", "frakcja", 0, cf.c_str());
    cfgWalka = GetPrivateProfileIntA("TEST", "walka", 0, cf.c_str());
    trybSel = GetPrivateProfileIntA("TEST", "tryb", 0, cf.c_str());
    cfgSpeed = (float)GetPrivateProfileIntA("TEST", "tempo", 1, cf.c_str());
    AddVectoredExceptionHandler(1, veh);
    callp(0x63DC71, (void*)hkWorld);
    callp(0x5AA9FF, (void*)hkCialo);
    callp(0x5A6879, (void*)hkLod);
    callp(0x63DEDB, (void*)hkView);
    callp(0x63F049, (void*)hkOne);
    callp(0x427B73, (void*)hkOne);
    callp(0x5D637C, (void*)hkKadT);
    if (GetFileAttributesA((d+"GothicRTS_wolno.txt").c_str()) == INVALID_FILE_ATTRIBUTES) {
        callp(0x546812, (void*)hkVert);
        callp(0x552E83, (void*)hkOBB);
        auto skok = [](unsigned a, void*f) {
            u8 j[5] = {0xE9};
            *(int*)(j+1) = (int)f-(int)a-5;
            patch(a, j, 5);
        };
        skok(0x5532A8, (void*)hkMerge);
        skok(0x553450, (void*)hkKtory);
        skok(0x551A0E, (void*)hkUsun);
    }
    wolnoTest = TST && GetFileAttributesA((d+"GothicRTS_spr.txt").c_str()) != INVALID_FILE_ATTRIBUTES;
    const u8 one[8] = {0xB8, 1, 0, 0, 0, 0xC2, 4, 0}, ret = 0xC3;
    patch(0x4293C0, one, 8);
    patch(0x65EEE0, one, 8);
    patch(0x4261A0, &ret, 1);
    {
        u8 j[5] = {0xE9};
        *(int*)(j+1) = (int)hkDisable-0x6A1D20-5;
        patch(0x6A1D20, j, 5);
    }
    lg("GothicRTS zaladowany: %s", c.c_str());
    if (GetPrivateProfileIntA("TEST", "zen", 0, cf.c_str())) {
        u8 j[5] = {0xE9};
        *(int*)(j+1) = (int)hkErr-0x448250-5;
        patch(0x448250, j, 5);
    }
    return 1;
}
