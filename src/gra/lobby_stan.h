// ==========================================================================
// Ustawienia lobby
// Wysyłanie wyborów i przejście do meczu.
// ==========================================================================
static void samDalej();
static void mpWyslij() {
    net::Lobby o = S.lb;
    S.lb.mapa = net::mapaH(mapSel);
    S.lb.tryb = trybSel;
    S.lb.diff = diffSel;
    S.lb.tempo = tempoSel;
    S.lb.bez = bezMur|bezZad<<1;
    for (int i = 1; i<GRM; i++) S.kfac[i] = enemySel[i-1], S.kteam[i] = teamSel[i], S.kkol[i] = kolSel[i];
    S.uloz(facSel, teamSel[0], kolSel[0]);
    if (memcmp(&o, &S.lb, sizeof o)) S.rozeslij();
}
