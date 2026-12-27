// mierzy, jak rowno stoi oddzial po dojsciu w poblize budynkow (srednia odleglosc zolnierza od miejsca w rownym
// szyku)
#include SIMH
#include <cstdio>
using namespace sim;
static World w;
static V sl(int k, int n, int t, int ws) {
    if (!k) return {0, ((n-1+ws-1)/ws-1)*.5f*World::odsZ(t)+165};
    return World::wSzyku(k-1, n-1, ws, World::odsX(t), World::odsZ(t));
}

static float blad(const std::vector<int>&u, int t) {
    int n = (int)u.size();
    float bz = 1e9f;
    V c{};
    for (int i : u) c.x += w.U[i].p.x/n, c.z += w.U[i].p.z/n;
    float an = w.U[u[0]].face;
    for (int ws : {szer(t), std::min(szer(t), 3)}) {
        std::vector<V>s;
        V m{};
        for (int k = 0; k<n; k++) {
            V a = sl(k, n, t, ws);
            V q{cosf(an)*a.x+sinf(an)*a.z, -sinf(an)*a.x+cosf(an)*a.z};
            s.push_back(q);
            m.x += q.x/n;
            m.z += q.z/n;
        }
        float e = 0;
        std::vector<char>z(n);
        for (int i : u) {
            int b = -1;
            float bd = 1e9f;
            for (int k = 0; k<n; k++)
                if (!z[k]) {
                    float d = dist({s[k].x-m.x+c.x, s[k].z-m.z+c.z}, w.U[i].p);
                    if (d<bd) bd = d, b = k;
                }
            z[b] = 1;
            e += bd/n;
        }
        bz = std::min(bz, e);
    }
    return bz;
}

int main() {
    int f[4] = {0, 1, 2, 3};
    float su = 0, mx = 0;
    int n = 0, zle = 0, dal = 0;
    Rng r;
    r.s = 77;
    for (int pr = 0; pr<48; pr++) {
        w.init(pr%4, f, 0, pr*31+5);
        w.MOCE = 0;
        for (auto&u : w.U) u.on = 0;
        V st = w.pl[0].start;
        int typ = INF+pr%6;  // ciasna zabudowa: rzedy budynkow z przejsciami
        int cx = int(st.x/CELL), cz = int(st.z/CELL);
        std::vector<int>bi;
        for (int k = 0; k<60 && bi.size()<9; k++) {
            int s = DOM+int(r.n()%4), x = cx-16+int(r.n()%32), z = cz-16+int(r.n()%32);
            bool ok = 1;
            for (int a = -1; a <= BD[s].size && ok; a++)
                for (int b = -1; b <= BD[s].size && ok; b++) ok = w.fr(x+a, z+b) && !w.ter(x+a, z+b);
            if (ok) bi.push_back(w.addB(0, s, x, z));
        }
        if (bi.size()<3) continue;
        V s0 = w.freeNear({st.x+(w.S*.5f-st.x)*.35f, st.z+(w.S*.5f-st.z)*.35f}, st);
        int u = w.oddzial(0, typ, s0), u2 = w.oddzial(0, typ, w.freeNear({s0.x+900, s0.z}, s0));
        for (int c = 0; c<3; c++) {
            V b = w.B[bi[r.n()%bi.size()]].p;
            float a = r.r(0, 6.28f), R = r.r(300, 800);
            V g{b.x+sinf(a)*R, b.z+cosf(a)*R};
            auto A = w.sklad(u), B2 = w.sklad(u2);
            if (c == 2) A.insert(A.end(), B2.begin(), B2.end());
            w.rozkaz(A, MOVE, g);
            for (int t = 0; t<30*45; t++) {
                for (auto&x : w.U)
                    if (x.on && (x.own == NEU || x.type == WORK)) x.on = 0;
                for (auto&p : w.pl) p.think = 99;
                w.tick(1/30.f);
                w.E.clear();
            }
            for (int k = 0; k<(c == 2 ? 2 : 1); k++) {
                auto q = w.sklad(k ? u2 : u);
                int d = -1;
                for (size_t i = 0; i<q.size(); i++)
                    if (w.U[q[i]].dow) d = (int)i;
                if (d<0) continue;
                std::swap(q[0], q[d]);
                float e = blad(q, typ);
                V m{};
                for (int i : q) m.x += w.U[i].p.x/q.size(), m.z += w.U[i].p.z/q.size();
                dal += dist(m, g)>2000;
                su += e;
                mx = std::max(mx, e);
                zle += e>45;
                n++;
            }
        }
    }
    {
        float su = 0, mx = 0;
        int n = 0, zle = 0;
        for (int pr = 0; pr<40; pr++) {
            w.init(pr%4, f, 0, pr*17+3);
            for (auto&u : w.U) u.on = 0;
            V st = w.pl[0].start;
            int typ = INF+pr%6;
            V s0 = w.freeNear({st.x+(w.S*.5f-st.x)*.3f, st.z+(w.S*.5f-st.z)*.3f}, st);
            int u = w.oddzial(0, typ, s0);
            auto krok = [&](int m) {
                for (int t = 0; t<m; t++) {
                    for (auto&x : w.U)
                        if (x.on && (x.own == NEU || x.type == WORK)) x.on = 0;
                    for (auto&p : w.pl) p.think = 99;
                    w.tick(1/30.f);
                    w.E.clear();
                }
            };
            w.rozkaz(w.sklad(u), MOVE, s0);
            krok(500);
            V c = w.U[w.sklad(u)[1]].p;
            w.addB(0, KOS, int(c.x/CELL)-2, int(c.z/CELL)-2);
            krok(900);
            auto q = w.sklad(u);
            for (size_t i = 0; i<q.size(); i++)
                if (w.U[q[i]].dow) {
                    std::swap(q[0], q[i]);
                    break;
                }
            float e = blad(q, typ);
            su += e;
            mx = std::max(mx, e);
            zle += e>45;
            n++;
        }
        printf("%s, budynek na oddziale: ustawien %d, sredni blad %.0f cm, najgorszy %.0f, polamanych %d\n", NAZWA, n,
            su/n, mx, zle);
    }
    printf("%s: ustawien %d, sredni blad %.0f cm, najgorszy %.0f, polamanych szykow %d, dalej niz 20 m od celu %d\n",
        NAZWA, n, su/n, mx, zle, dal);
}
