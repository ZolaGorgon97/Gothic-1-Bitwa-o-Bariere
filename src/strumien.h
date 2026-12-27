// Muzyka z linku: plik audio albo radio internetowe, grane na biezaco przez Media Foundation (niczego nie zapisuje
// na dysku)
#pragma once
#include <windows.h>
#include <mmsystem.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <string>
#include <atomic>
#include <algorithm>
namespace str {
// stan: 0 cisza, 1 laczenie, 2 gra, 3 blad; nr: numer polecenia, starszy watek sam sie konczy
static std::atomic<int>nr{0}, stan{0}, glos{0};
static std::atomic<unsigned>ramki{0};
static std::atomic<int>poz{0}, dl{0}, skok{-1};
static std::atomic<bool>pauza{0};  // sekundy; dl=0: radio, bez przewijania
static const GUID AUDIO = {0x73647561, 0, 0x10, {0x80, 0, 0, 0xaa, 0, 0x38, 0x9b, 0x71}},
    PCM = {1, 0, 0x10, {0x80, 0, 0, 0xaa, 0, 0x38, 0x9b, 0x71}},
    MAJ = {0x48eba18e, 0xf8c9, 0x4687, {0xbf, 0x11, 0x0a, 0x74, 0xc9, 0xf9, 0x6a, 0x8f}},
    SUB = {0xf7e34c9a, 0x42e8, 0x4714, {0xb7, 0x4b, 0xcb, 0x29, 0xd7, 0x2c, 0x35, 0xe5}},
    RATE = {0x5faeeae7, 0x0290, 0x4c31, {0x9e, 0x8a, 0xc5, 0x34, 0xf6, 0x8d, 0x9d, 0xba}},
    CHAN = {0x37e48bf5, 0x645e, 0x4c5b, {0x89, 0xde, 0xad, 0xa9, 0xe2, 0x9b, 0x69, 0x6a}},
    BITS = {0xf2deb57f, 0x40fa, 0x4764, {0xaa, 0x33, 0xed, 0x4f, 0x2d, 0x1f, 0xf6, 0x69}};

struct Zad{int n; std::wstring url;};
static DWORD WINAPI watek(void*v) {
    Zad z = *(Zad*)v;
    delete(Zad*)v;
    auto moje = [&]{return nr == z.n;};
    auto ustaw = [&](int s) {if (moje())stan = s;};
    HMODULE a = LoadLibraryA("mfplat.dll"), b = LoadLibraryA("mfreadwrite.dll");
    auto Start = a ? (HRESULT(WINAPI*)(ULONG, DWORD))GetProcAddress(a, "MFStartup") : 0;
    auto Typ = a ? (HRESULT(WINAPI*)(IMFMediaType**))GetProcAddress(a, "MFCreateMediaType") : 0;
    auto Rd = b ? (HRESULT(WINAPI*)(LPCWSTR, IMFAttributes*, IMFSourceReader**))GetProcAddress(b,
        "MFCreateSourceReaderFromURL") : 0;
    if (!Start || !Typ || !Rd) {
        ustaw(3);
        return 0;
    }
    CoInitializeEx(0, COINIT_MULTITHREADED);
    static std::atomic<int>wl{0};
    if (!wl) {
        if (FAILED(Start(0x20070, 1))) {
            ustaw(3);
            return 0;
        }
        wl = 1;
    }  // bez MFShutdown: jego watki sieciowe moga jeszcze pracowac
    const DWORD AS = 0xFFFFFFFD;
    HWAVEOUT w = 0;
    const int NB = 8, RB = 32768;
    WAVEHDR h[NB] = {};
    std::string buf[NB];
    int ib = 0;
    int puste = 0;
    WAVEFORMATEX f = {};
    HANDLE ev = CreateEventA(0, 0, 0, 0);
    while (moje() && puste<3) {
        IMFSourceReader*r = 0;
        IMFMediaType*t = 0;
        bool ok = SUCCEEDED(Rd(z.url.c_str(), 0, &r)) && r;
        if (ok) {
            r->SetStreamSelection(0xFFFFFFFE, FALSE);
            ok = SUCCEEDED(r->SetStreamSelection(AS, TRUE));
        }
        if (ok && SUCCEEDED(Typ(&t))) {
            t->SetGUID(MAJ, AUDIO);
            t->SetGUID(SUB, PCM);
            t->SetUINT32(BITS, 16);
            ok = SUCCEEDED(r->SetCurrentMediaType(AS, 0, t));
            t->Release();
            t = 0;
        }
        if (ok && (ok = SUCCEEDED(r->GetCurrentMediaType(AS, &t)))) {
            UINT32 hz = 0, ch = 0, bi = 0;
            t->GetUINT32(RATE, &hz);
            t->GetUINT32(CHAN, &ch);
            t->GetUINT32(BITS, &bi);
            t->Release();
            ok = bi == 16 && hz && ch && ch<9;
            if (ok && !w) {
                f.wFormatTag = WAVE_FORMAT_PCM;
                f.nChannels = (WORD)ch;
                f.nSamplesPerSec = hz;
                f.wBitsPerSample = 16;
                f.nBlockAlign = WORD(ch*2);
                f.nAvgBytesPerSec = hz*ch*2;
                ok = waveOutOpen(&w, WAVE_MAPPER, &f, (DWORD_PTR)ev, 0, CALLBACK_EVENT) == 0;
            } else if (ok) ok = f.nSamplesPerSec == hz && f.nChannels == ch;
        }
        if (ok) {
            PROPVARIANT v;
            memset(&v, 0, sizeof v);
            static const GUID DUR = {0x6c990d33, 0xbb8e, 0x477a, {0x85, 0x98, 0x0d, 0x5d, 0x96, 0xfc, 0xd8, 0x8a}};
            dl = SUCCEEDED(r->GetPresentationAttribute(0xFFFFFFFF, DUR, &v)) ? int(v.uhVal.QuadPart/10000000) : 0;
        }
        bool stoi = 0;
        auto pau = [&] {
            if (w && stoi != pauza) {
                stoi = pauza;
                if (stoi) waveOutPause(w);
                else waveOutRestart(w);
            }
        };
        bool cos = 0;
        std::string zb;
        auto graj = [&] {
            WAVEHDR&q = h[ib];
            while ((q.dwFlags&WHDR_PREPARED) && !(q.dwFlags&WHDR_DONE) && moje() && skok<0) {
                pau();
                WaitForSingleObject(ev, 50);
            }
            if (!moje() || skok >= 0) {
                zb.clear();
                return;
            }
            if (q.dwFlags&WHDR_PREPARED) waveOutUnprepareHeader(w, &q, sizeof q);
            buf[ib].swap(zb);
            zb.clear();
            int g = glos;
            short*s = (short*)&buf[ib][0];
            for (size_t i = 0; i<buf[ib].size()/2; i++) s[i] = short(s[i]*g/100);
            q = WAVEHDR{};
            q.lpData = &buf[ib][0];
            q.dwBufferLength = (DWORD)buf[ib].size();
            waveOutPrepareHeader(w, &q, sizeof q);
            waveOutWrite(w, &q, sizeof q);
            ib = (ib+1)%NB;
            ramki += q.dwBufferLength/f.nBlockAlign;
            ustaw(2);
        };
        while (ok && moje()) {
            pau();
            int sk = skok.exchange(-1);
            if (sk >= 0 && dl>0) {
                waveOutReset(w);
                stoi = 0;
                zb.clear();
                PROPVARIANT v;
                memset(&v, 0, sizeof v);
                v.vt = VT_I8;
                v.hVal.QuadPart = sk*10000000LL;
                r->SetCurrentPosition(GUID{}, v);
            }
            DWORD fl = 0;
            LONGLONG ts = 0;
            IMFSample*s = 0;
            if (FAILED(r->ReadSample(AS, 0, 0, &fl, &ts, &s))
                || fl&(MF_SOURCE_READERF_ERROR|MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED)) {
                if (s) s->Release();
                break;
            }
            if (s) {
                IMFMediaBuffer*m = 0;
                if (SUCCEEDED(s->ConvertToContiguousBuffer(&m))) {
                    BYTE*d;
                    DWORD n;
                    if (SUCCEEDED(m->Lock(&d, 0, &n))) {
                        zb.append((char*)d, n);
                        m->Unlock();
                        cos = 1;
                    }
                    m->Release();
                }
                s->Release();
                if ((int)zb.size() >= RB) graj();
                if (skok<0) {
                    int c = 0;
                    for (auto&q : h)
                        if (q.dwFlags&WHDR_PREPARED && !(q.dwFlags&WHDR_DONE)) c += q.dwBufferLength;
                    poz = std::max(0, int(ts/10000000-c/(int)f.nAvgBytesPerSec));
                }
            }
            if (fl&MF_SOURCE_READERF_ENDOFSTREAM) break;
        }
        if (ok && !zb.empty() && moje()) graj();
        if (r) r->Release();
        if (cos) puste = 0;
        else puste = stan == 2 ? puste+1 : 3;
        if (!ok && !cos && moje() && puste<3) Sleep(1500);
    }  // koniec pliku: od poczatku; zerwane radio: ponowne laczenie
    if (w) {
        waveOutReset(w);
        for (auto&q : h)
            if (q.dwFlags&WHDR_PREPARED) waveOutUnprepareHeader(w, &q, sizeof q);
        waveOutClose(w);
    }
    CloseHandle(ev);
    ustaw(3);
    return 0;
}

static void graj(const std::string&u) {
    int n = ++nr;
    stan = 1;
    ramki = 0;
    poz = dl = 0;
    skok = -1;
    pauza = 0;
    HANDLE t = CreateThread(0, 0, watek, new Zad{n, std::wstring(u.begin(), u.end())}, 0, 0);
    if (t) CloseHandle(t);
    else stan = 3;
}

static void cisza() {
    ++nr;
    stan = 0;
}

}
