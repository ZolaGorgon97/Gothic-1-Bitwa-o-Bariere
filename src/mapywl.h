// Mapy gracza z edytora. Leza w samym archiwum moda (RTS_MAPY.DAT, zapisuje je mapa.py), wiec zawsze pasuja do swiata i tekstur.
// Dopisuja sie za mapami z moda w tabelach z teren.h, woda.h i mosty.h.
static std::string WLJ[16];  // zapis z edytora: tak samo wyglada na kazdym komputerze
static std::string datMapy(const char*mod) {
    std::string w;
    FILE*f = fopen(mod, "rb");
    if (!f) return w;
    u8 h[296];
    unsigned n, kat;
    if (fread(h, 1, 296, f) == 296 && !memcmp(h+256, "PSVDSC_V2.00", 12)) {
        memcpy(&n, h+272, 4);
        memcpy(&kat, h+288, 4);
        if (n<20000 && !fseek(f, kat, SEEK_SET)) {
            std::string k(80*n, 0);
            if (fread(&k[0], 80, n, f) == n)
                for (unsigned i = 0; i<n; i++)
                    if (!strncmp(&k[80*i], "RTS_MAPY.DAT ", 13)) {
                        unsigned o, d;
                        memcpy(&o, &k[80*i+64], 4);
                        memcpy(&d, &k[80*i+68], 4);
                        if (d<20000000 && !fseek(f, o, SEEK_SET)) {
                            w.resize(d);
                            if (fread(&w[0], 1, d, f) != d) w.clear();
                        }
                    }
        }
    }
    fclose(f);
    return w;
}

// jedna zepsuta mapa zatrzymuje wczytywanie nastepnych, a mapy z moda dzialaja zawsze
static int mapyGracza(const std::string&d) {
    size_t p = 0;
    bool ok = d.size()>12 && !memcmp(&d[0], "RTSMAPY2", 8);
    p = 8;
    auto I = [&]{
        int v = 0;
        if (p+4>d.size()) ok = 0;
        else memcpy(&v, &d[p], 4), p += 4;
        return v;
    };
    auto B = [&](std::string&s) {
        int n = I();
        if (!ok || n<0 || p+n>d.size()) ok = 0;
        else s = d.substr(p, n), p += n;
    };
    auto L = [&](int min) {
        int n = I();
        std::vector<float>v;
        if (!ok || n<min || n>200000 || p+n*4>d.size()) ok = 0;
        else v.resize(n), memcpy(v.data(), &d[p], n*4), p += n*4;
        for (float x : v)
            if (!(x>-1e6f && x<1e6f)) ok = 0;
        return v;
    };
    if (!ok) return 0;
    int ile = I(), n0 = NMAP;
    for (int k = 0; k<ile && ok && NMAP<16; k++) {
        std::string naz, js, ht, tk;
        B(naz);
        B(js);
        int S = I(), mp = I(), no = I(), nl = I(), ng = I(), nf = I(), w = I();
        ok = ok && S>=20000 && S<=44000 && S%400 == 0 && mp>=2 && mp<=8 && no>=mp && no<=64 && nl>=0 && nl<=64 && ng>=0
            && ng<=400 && nf>=0 && nf<=64 && w>=0 && w<4;
        B(ht);
        B(tk);
        int g = S/200;
        ok = ok && (int)tk.size() == g*g && (int)ht.size() == (g+1)*(g+1)*2;
        for (char c : tk) ok &= c>='0' && c<='4';
        std::vector<float>v[9];
        int ile2[6] = {mp*2, no*2, nl*3, 1, ng*3, nf*2};
        for (int q = 0; q<9; q++) v[q] = L(q<6 ? ile2[q] : 0);
        if (!ok || v[8].size()%5 || v[8].size()>400) break;
        int nb = (int)v[8].size()/5;
        size_t r = 0;  // drogi: liczba punktow, punkty, na koncu 0
        while (r<v[3].size() && v[3][r]>0) r += 1+2*(size_t)v[3][r];
        if (r != v[3].size()-1) break;
        auto trzymaj = [](std::vector<float>&a) {return (const float*)(new std::vector<float>(a))->data();};
        for (auto&a : v)
            if (a.empty()) a.push_back(0);
        int m = NMAP;
        short*h = new short[(g+1)*(g+1)];
        memcpy(h, ht.data(), ht.size());
        HT[m] = h;
        TK[m] = (new std::string(tk))->c_str();
        KS[m] = trzymaj(v[0]);
        KO[m] = trzymaj(v[1]);
        KL[m] = trzymaj(v[2]);
        KR[m] = trzymaj(v[3]);
        KG[m] = trzymaj(v[4]);
        KF[m] = trzymaj(v[5]);
        KBI[m] = trzymaj(v[8]);
        NB_[m] = nb;
        MS[m] = S;
        MP[m] = mp;
        NO[m] = no;
        NL_[m] = nl;
        NG_[m] = ng;
        NF_[m] = nf;
        MW[m] = w;
        MN[m] = (new std::string(naz))->c_str();
        for (size_t q = 0; q+1<v[6].size(); q += 2) LW[m].push_back({v[6][q], v[6][q+1]});
        for (size_t q = 0; q+1<v[7].size(); q += 2) MO[m].push_back({v[7][q], v[7][q+1]});
        WLJ[m] = js;
        NMAP++;
    }
    return NMAP-n0;
}
