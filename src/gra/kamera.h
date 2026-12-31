// ==========================================================================
// Kamera
// Widok z góry, zbliżenie i zamiana punktu ekranu na punkt mapy.
// ==========================================================================
// modele postaci maja wlasny limit rysowania (4500), za krotki dla dalszej kamery
static void zasieg() {
    auto f = [](void*v) {
        if (v)
            if (void*w = F(v, 0xB8, void*)) {
                F(w, 0x2C, float) = 60000;
                F(w, 0x30, float) = 55000;
            }
    };
    for (auto&u : uv) f(u.npc);
    for (auto&b : bv)
        for (auto&q : b.str) f(q);
    for (auto&c : corpses) f(c.npc);
    for (auto&h : HA) f(h.n);
    for (auto&m : MI) f(m.n);
}

static void camera() {
    // bez upraszczania modeli z odleglosci: kamera stoi daleko i silnik gubil sciany i podlogi
    G(float, 0x8418BC) = 0;
    // izometria: skos 45 st., 40 st. w dol, waski obiektyw (odleglosc z niego wynika, wiec zoom = polowa szerokosci widoku)
    G(float, 0x8418C0) = 0;
    if (mode == 0) {
        SCX = W.S*.5f;
        SCZ = W.S*.5f;
    }
    const float pit = .70f, yaw = .7854f, sp = sinf(pit), cq = cosf(pit), sy = sinf(yaw), cy = cosf(yaw);
    ca = {cq*sy, -sp, cq*cy};
    cu = {sp*sy, cq, sp*cy};
    cr = {cy, 0, -sy};
    float D = zoom;
    if (void*k = F(ogame(), 0xC, void*)) {
        T_<>(0x5366E0, k, 36.f);
        D = zoom*F(k, 0x8E8, float)/(VW*.5f);
        static bool lo = 0;
        if (!lo) {
            lo = 1;
            lg("kamera fov %.1f/%.1f ogniskowa %.0f/%.0f ekran %d odleglosc %.0f", F(k, 0x8FC, float),
                F(k, 0x900, float), F(k, 0x8E8, float), F(k, 0x8EC, float), VW, D);
        }
    }
    cp = {OX()+SCX-ca.x*D, -ca.y*D, SCZ-ca.z*D};
    if (trzes>0) {
        trzes -= .007f;
        float a = trzes*40;
        cp.x += sinf(GetTickCount()*.071f)*a;
        cp.z += cosf(GetTickCount()*.093f)*a;
    }
    void*cv = F(ogame(), 0x14, void*);
    if (!cv) return;
    if (F(cv, 0xB0, void*)) T_<>(0x5D3730, cv, (void*)0);
    M4 m{};
    float*r[3] = {&cr.x, &cu.x, &ca.x};
    float*p = &cp.x;
    for (int i = 0; i<3; i++) {
        for (int j = 0; j<3; j++) m.m[i][j] = r[j][i];
        m.m[i][3] = p[i];
    }
    m.m[3][3] = 1;
    T_<>(0x5EE760, cv, &m);
    void*sky = T_<void*>(0x5F2C80, world());
    if (sky) T_<>(0x5C0540, sky, 60000.f);
    {
        static bool lo = 0;
        if (!lo) {
            lo = 1;
            lg("zasieg obiektow %.0f skala %.2f", F(world(), 0x80, float), F(world(), 0x84, float));
        }
    }
    F(world(), 0x80, float) = 60000;
    F(world(), 0x84, float) = 1;
    zasieg();  /* male obiekty znikaja przy polowie zasiegu*skali */
    void*c = F(ogame(), 0xC, void*);
    if (c) T_<>(0x536D30, c, 60000.f);
}

static bool proj(float x, float y, float z, float&sx, float&sy) {
    void*c = F(ogame(), 0xC, void*);
    float dx = x-cp.x, dy = y+wys(x, z)-cp.y, dz = z-cp.z, X = dx*cr.x+dy*cr.y+dz*cr.z, Y = dx*cu.x+dy*cu.y+dz*cu.z,
        Z = dx*ca.x+dy*ca.y+dz*ca.z;
    if (Z<50) return 0;
    sx = VW*.5f+X*F(c, 0x8E8, float)/Z;
    sy = VH*.5f-Y*F(c, 0x8EC, float)/Z;
    return 1;
}

static V plaski(int x, int y, float h = 0) {
    void*c = F(ogame(), 0xC, void*);
    float X = (x-VW*.5f)/F(c, 0x8E8, float), Y = -(y-VH*.5f)/F(c, 0x8EC, float);
    float d[3] = {cr.x*X+cu.x*Y+ca.x, cr.y*X+cu.y*Y+ca.y, cr.z*X+cu.z*Y+ca.z};
    float t = d[1]<-.01f ? (h-cp.y)/d[1] : 1e5f;
    return {cp.x+d[0]*t-OX(), cp.z+d[2]*t};
}

static V ground(int x, int y) {
    V a = plaski(x, y, 1800), b = plaski(x, y, -260), o = a;
    float h = 1800;
    for (int i = 1; i <= 70; i++) {
        float t = i/70.f, g = 1800-2060*t;
        V p{a.x+(b.x-a.x)*t, a.z+(b.z-a.z)*t};
        if (wys(p.x+OX(), p.z) >= g) {
            for (int k = 0; k<7; k++) {
                float mh = (h+g)/2;
                V q{(o.x+p.x)/2, (o.z+p.z)/2};
                if (wys(q.x+OX(), q.z) >= mh) p = q, g = mh;
                else o = q, h = mh;
            }
            return p;
        }
        o = p;
        h = g;
    }
    return o;
}
