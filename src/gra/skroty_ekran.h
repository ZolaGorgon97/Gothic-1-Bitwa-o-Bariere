// Ekran wyboru klawiszy w opcjach.
static void skEkran(float cx, float cy) {
    float w = 980*K, x = cx-w/2, y = cy-372*K, kw = 480*K;
    board(x-50*K, y-20*K, w+100*K, 744*K);
    maska(cx, y-78*K, 150*K);
    naglowek(cx, y+18*K, w, "Skróty klawiszowe", 38*K);
    std::string o = skC >= 0 ? TL("Naciśnij nowy klawisz. Esc anuluje.") : !skKom.empty() ? skKom
        : std::string(TL("Kliknij czynność, aby zmienić klawisz."));
    text(cx, y+68*K, o.c_str(), mies(o.c_str(), 20*K, w), skC >= 0 ? 0xFFFFD070 : 0xFFC8B890, 1);
    const int R = (NSK+1)/2;
    for (int a = 0; a<NSK; a++) {
        float X = x+(a/R)*(w-kw), Y = y+100*K+(a%R)*36.5f*K;
        etyk(X+8*K, Y+6*K, SKR[a].n, 20*K, KLW[a] == SKR[a].d ? 0xFFE8DCC0 : 0xFFFFD070, kw-190*K);
        if (button(X+kw-170*K, Y, 170*K, 34*K, skC == a ? "..." : skNaz(KLW[a]).c_str(), skC == a))
            skC = skC == a ? -1 : a, skKom = "";
    }
    if (pozycja(cx-240*K, cy+286*K, "Wróć", 30*K, 4)) skrO = 0, skC = -1, skKom = "";
    if (pozycja(cx+240*K, cy+286*K, "Przywróć domyślne", 30*K, 61)) {
        for (int a = 0; a<NSK; a++) KLW[a] = SKR[a].d, skZapisz(a);
        skC = -1;
        skKom = "";
    }
}
