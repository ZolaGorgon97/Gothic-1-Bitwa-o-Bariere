// Maly, widoczny odtwarzacz YouTube: oficjalny odtwarzacz (IFrame API) w WebView2, ktory jest czescia Windowsa. Nic
// nie pobiera na dysk poza pamiecia przegladarki.
#pragma once
#include <windows.h>
#include <objbase.h>
#include <string>
#include <atomic>
namespace yt {
// stan: 0 brak, 1 laczenie, 2 gra, 3 blad, 4 pauza, 5 koniec; blad: numer od YouTube (101/150 = zakaz osadzania) albo 1-9 = nasz
static std::atomic<int>stan{0}, glos{0}, blad{0};
static std::atomic<int>poz{0}, dl{0}, skok{-1}, cel{0}, rx{0}, ry{0}, rw{240}, rh{200};
static std::atomic<bool>pauza{0};
static HWND okno = 0, wlasc = 0;
static DWORD tid = 0;
static std::string id;
static std::wstring kat;
static IUnknown*env = 0, *ctl = 0, *web = 0;
template<class...A>static HRESULT V(IUnknown*o, int n, A...a) {
    return ((HRESULT(__stdcall*)(IUnknown*, A...))(*(void***)o)[n])(o, a...);
}  // jeden obiekt obslugujacy kazde zdarzenie: Invoke(a,b)
struct H:IUnknown {
    HRESULT(*f)(void*, void*);
    LONG n = 1;
    H(HRESULT(*g)(void*, void*)):f(g) {}
    HRESULT __stdcall QueryInterface(REFIID, void**p)override {
        *p = this;
        AddRef();
        return 0;
    }
    ULONG __stdcall AddRef()override{return ++n;}
    ULONG __stdcall Release()override {
        LONG k = --n;
        if (!k) delete this;
        return k;
    }
    virtual HRESULT __stdcall Invoke(void*a, void*b) {return f(a, b);}
};

static void zle(int b) {
    blad = b;
    stan = 3;
}

static void js(const wchar_t*s) {if (web)V(web, 29, s, (IUnknown*)0);}
static HRESULT wiad(void*, void*a) {
    LPWSTR s = 0;
    if (FAILED(V((IUnknown*)a, 5, &s)) || !s) return 0;
    int k = s[0], v = _wtoi(s+1);
    CoTaskMemFree(s);
    if (k == 's') {
        if (v == 1) stan = 2;
        else if (v == 2) stan = 4;
    } else if (k == 'r') stan = 4;
    else if (k == 't') {
        if (GetTickCount()>(DWORD)cel) poz = v;
    } else if (k == 'd') dl = v;
    else if (k == 'e') zle(v);
    return 0;
}

// put_Handled: odtwarzacz nie otwiera nowych okien
static HRESULT noweOkno(void*, void*a) {
    V((IUnknown*)a, 6, TRUE);
    return 0;
}

static const char*STRONA =
    "<!DOCTYPE html><meta charset=utf-8><meta name=referrer content=strict-origin-when-cross-origin><style>html,body,#p{margin:0;width:100%;height:100%;background:#000;overflow:hidden;border:0}</style><div id=p></div><script>" "var q=new URLSearchParams(location.search),p,g=+q.get('g'),ok=0,m=s=>chrome.webview.postMessage(s);function gl(x){g=x;if(ok){p.setVolume(x);x?p.unMute():p.mute()}}" "function onYouTubeIframeAPIReady(){p=new YT.Player('p',{width:'100%',height:'100%',videoId:q.get('v'),playerVars:{autoplay:1,playsinline:1,rel:0,origin:location.origin},events:{onReady:()=>{ok=1;gl(g);m('r');p.playVideo();setInterval(()=>{m('t'+Math.floor(p.getCurrentTime()||0));m('d'+Math.floor(p.getDuration()||0))},400)},onStateChange:e=>{if(e.data==0){p.seekTo(0,true);p.playVideo()}m('s'+e.data)},onError:e=>m('e'+e.data)}})}" "var s=document.createElement('script');s.src='https://www.youtube.com/iframe_api';s.onerror=()=>m('e2');document.head.append(s)</script>";
static HRESULT gotCtl(void*hr, void*c) {
    if (FAILED((HRESULT)(LONG_PTR)hr) || !c) {
        zle(6);
        return 0;
    }
    ctl = (IUnknown*)c;
    ctl->AddRef();
    RECT r;
    GetClientRect(okno, &r);
    V(ctl, 6, r);
    V(ctl, 25, &web);
    if (!web) {
        zle(7);
        return 0;
    }
    static const GUID I3 = {0xA0D6DF20, 0x3B92, 0x416D, {0xAA, 0x0C, 0x43, 0x7A, 0x9C, 0x72, 0x78, 0x57}};
    IUnknown*w3 = 0;
    if (FAILED(web->QueryInterface(I3, (void**)&w3)) || !w3) {
        zle(8);
        return 0;
    }
    long long tok;
    V(web, 34, (IUnknown*)new H(wiad), &tok);
    V(web, 44, (IUnknown*)new H(noweOkno), &tok);
    V(w3, 71, L"bitwa-o-bariere.example", kat.c_str(), 1);
    w3->Release();
    std::wstring u = L"https://bitwa-o-bariere.example/yt.html?v="+std::wstring(id.begin(), id.end())
        +L"&g="+std::to_wstring((int)glos);
    if (FAILED(V(web, 5, u.c_str()))) zle(9);
    return 0;
}

static HRESULT gotEnv(void*hr, void*e) {
    if (FAILED((HRESULT)(LONG_PTR)hr) || !e) {
        zle(5);
        return 0;
    }
    env = (IUnknown*)e;
    env->AddRef();
    if (FAILED(V(env, 3, okno, (IUnknown*)new H(gotCtl)))) zle(5);
    return 0;
}

static LRESULT CALLBACK wp(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (m == WM_CLOSE) {
        DestroyWindow(h);
        return 0;
    }
    if (m == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    if (m == WM_TIMER) {
        static int og = -1;
        static bool ow = 1;
        static int ox = 0, oy = 0;
        int g = glos;
        if (web && g != og) {
            og = g;
            js((L"gl("+std::to_wstring(g)+L")").c_str());
        }
        bool v = !pauza && !(wlasc && IsIconic(wlasc));
        if (web && stan>1 && v != ow) {
            ow = v;
            js(v ? L"ok&&p.playVideo()" : L"ok&&p.pauseVideo()");
        }
        int s = skok.exchange(-1);
        if (s >= 0) js((L"ok&&p.seekTo("+std::to_wstring(s)+L",true)").c_str());
        if (!web) og = -1, ow = 1;
        RECT r;
        GetWindowRect(h, &r);
        if (r.left != rx || r.top != ry || r.right-r.left != rw || r.bottom-r.top != rh) {
            SetWindowPos(h, 0, rx, ry, rw, rh, SWP_NOACTIVATE|SWP_NOZORDER);
            RECT c = {0, 0, rw, rh};
            if (ctl) V(ctl, 6, c);
        } else if (ctl && (rx != ox || ry != oy)) ox = rx, oy = ry, V(ctl, 23);
        if (wlasc && GetForegroundWindow() == h && !(GetAsyncKeyState(VK_LBUTTON)&0x8000)) SetForegroundWindow(wlasc);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static std::wstring sciezka() {
    const WCHAR*D = L"\\EBWebView\\x86\\EmbeddedBrowserWebView.dll";
    auto jest = [](const std::wstring&f) {return GetFileAttributesW(f.c_str()) != INVALID_FILE_ATTRIBUTES;};
    for (HKEY r : {HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER}) {
        WCHAR l[MAX_PATH] = L"";
        DWORD n = sizeof l-2;
        HKEY k;
        if (RegOpenKeyExW(r, L"SOFTWARE\\Microsoft\\EdgeUpdate\\ClientState\\{F3017226-FE2A-4795-8BDF-00C3A9A7E4C5}",
            0, KEY_READ|KEY_WOW64_32KEY, &k))
            continue;
        bool b = !RegQueryValueExW(k, L"EBWebView", 0, 0, (BYTE*)l, &n);
        RegCloseKey(k);
        if (b && jest(std::wstring(l)+D)) return std::wstring(l)+D;
    }
    WCHAR pf[MAX_PATH] = L"";
    GetEnvironmentVariableW(L"ProgramFiles(x86)", pf, MAX_PATH);
    std::wstring b = std::wstring(pf)+L"\\Microsoft\\EdgeWebView\\Application\\", o;
    WIN32_FIND_DATAW f;
    HANDLE h = FindFirstFileW((b+L"*.*").c_str(), &f);
    int naj = 0;
    if (h != INVALID_HANDLE_VALUE) {
        do {
            int v = _wtoi(f.cFileName);
            if (v>naj && jest(b+f.cFileName+D)) naj = v, o = b+f.cFileName+D;
        }
        while (FindNextFileW(h, &f));
        FindClose(h);
    }
    return o;
}

static DWORD WINAPI watek(void*) {
    CoInitializeEx(0, COINIT_APARTMENTTHREADED);
    std::wstring d = sciezka();
    HMODULE m = d.empty() ? 0 : LoadLibraryW(d.c_str());
    auto mk = m ? (HRESULT(__stdcall*)(bool, int, LPCWSTR, IUnknown*, IUnknown*))GetProcAddress(m,
        "CreateWebViewEnvironmentWithOptionsInternal") : 0;
    if (!mk) zle(4);
    else {
        CreateDirectoryW(kat.c_str(), 0);
        HANDLE f = CreateFileW((kat+L"\\yt.html").c_str(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
        DWORD n;
        if (f != INVALID_HANDLE_VALUE) WriteFile(f, STRONA, lstrlenA(STRONA), &n, 0), CloseHandle(f);
        SetEnvironmentVariableW(L"WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS",
            L"--autoplay-policy=no-user-gesture-required");
        WNDCLASSW c = {};
        c.lpfnWndProc = wp;
        c.hInstance = GetModuleHandleA(0);
        c.lpszClassName = L"BOB_YT";
        c.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
        c.hCursor = LoadCursorA(0, (LPCSTR)IDC_ARROW);
        RegisterClassW(&c);
        okno = CreateWindowExW((wlasc ? 0 : WS_EX_TOPMOST)|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW, L"BOB_YT", L"YouTube",
            WS_POPUP|WS_CLIPCHILDREN, rx, ry, rw, rh, wlasc, 0, c.hInstance, 0);
        ShowWindow(okno, SW_SHOWNOACTIVATE);
        SetTimer(okno, 1, 100, 0);
        HRESULT hr = mk(true, 0, (kat+L"\\dane").c_str(), 0, (IUnknown*)new H(gotEnv));
        if (FAILED(hr)) zle(4);
        MSG g;
        while (GetMessageW(&g, 0, 0, 0)>0) {
            TranslateMessage(&g);
            DispatchMessageW(&g);
        }
        if (ctl) {
            V(ctl, 24);
            ctl->Release();
        }
        if (web) web->Release();
        if (env) env->Release();
        ctl = web = env = 0;
        okno = 0;
    }
    CoUninitialize();
    tid = 0;
    return 0;
}

static bool numer(const std::string&a, std::string&o) {
    size_t i = a.find("youtu.be/");
    if (i != std::string::npos) i += 9;
    else if ((i = a.find("?v=")) != std::string::npos || (i = a.find("&v=")) != std::string::npos) i += 3;
    else if ((i = a.find("/shorts/")) != std::string::npos || (i = a.find("/embed/")) != std::string::npos)
        i = a.find('/', i+1)+1;
    else return 0;
    o = "";
    while (i<a.size() && (isalnum((unsigned char)a[i]) || a[i] == '-' || a[i] == '_')) o += a[i++];
    return o.size() == 11;
}

static void zamknij() {
    if (okno) PostMessageA(okno, WM_CLOSE, 0, 0);
    stan = 0;
}

static void przewin(int s) {
    poz = s;
    cel = int(GetTickCount()+900);
    skok = s;
}

static void stop() {
    if (okno) PostMessageA(okno, WM_CLOSE, 0, 0);
    for (int i = 0; tid && i<150; i++) {
        MSG m;
        PeekMessageA(&m, 0, 0, 0, PM_NOREMOVE);
        Sleep(10);
    }
    stan = 0;
}

static bool graj(HWND w, const std::string&v, const std::wstring&k) {
    stop();
    if (tid) return 0;
    wlasc = w;
    id = v;
    kat = k;
    blad = 0;
    pauza = 0;
    poz = dl = 0;
    skok = -1;
    cel = 0;
    stan = 1;
    HANDLE t = CreateThread(0, 0, watek, 0, 0, &tid);
    if (!t) {
        stan = 3;
        return 0;
    }
    CloseHandle(t);
    return 1;
}

}
