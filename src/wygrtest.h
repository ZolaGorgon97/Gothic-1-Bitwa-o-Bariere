// tylko proby (zmienna WYGR): twierdza gracza 1 pada na starcie na obu komputerach, zeby zobaczyc koniec meczu
static void wygrTest(sim::World&W) {
    if (!getenv("WYGR")) return;
    for (size_t i = 0; i<W.B.size(); i++)
        if (W.B[i].on && W.B[i].own == 1 && W.B[i].type == sim::HQ) {
            W.hurt(W.bref((int)i), 999999, 0, 0);
            break;
        }
}
