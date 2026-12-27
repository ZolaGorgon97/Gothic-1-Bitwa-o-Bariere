// ==========================================================================
// Podpięcia do silnika
// Funkcje, które gra woła w swojej pętli.
// ==========================================================================

static void TC hkView(void*v) {
    T_<>(0x7535D0, v);
    if (inited) {
        ui();
        if (TST) shotCheck();
    }
}

static void TC hkDisable(void*n) {}
static int TC hkOne(void*, void*) {return 1;}
static int TC hkErr(void*, int ty, int, int*z, int, unsigned, int, const char*, const char*) {
    static int n;
    if (n<500 && z && z[2]) {
        const char*t = (const char*)z[2];
        if (ty>1 || strstr(t, "WORLD") || strstr(t, "MESH") || strstr(t, "BSP") || strstr(t, "3DS")
            || strstr(t, "TEX")) {
            n++;
            lg("[zen %d] %.200s", ty, t);
        }
    }
    return 0;
}

static void patch(unsigned a, const void*d, int n) {
    DWORD o;
    VirtualProtect((void*)a, n, PAGE_EXECUTE_READWRITE, &o);
    memcpy((void*)a, d, n);
    VirtualProtect((void*)a, n, o, &o);
}

static void callp(unsigned a, void*f);
