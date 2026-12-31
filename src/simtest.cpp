#include "sim.h"
#include <cstdio>
#include <cstdlib>
#include <chrono>
enum{w_GO = sim::GORE, w_GW = sim::GWOOD};
int main(int c, char**v) {
    int m = atoi(v[1]), seed = atoi(v[2]), bad = 0;
    static sim::World w;
    int f[8];
    for (int i = 0; i<8; i++) f[i] = (i+seed)%4;
    if (c>3) w.AOE = atof(v[3]);
    if (c>4) w.TDMG = atoi(v[4]);
    if (c>5) w.TW = atoi(v[5]);
    if (c>6) w.MOCE = atoi(v[6]);
    if (c>9) w.MAXP = atoi(v[9]);
    if (c>8) sim::AURK[2] = atof(v[7]), sim::AURK[3] = atof(v[8]);
    if (getenv("FR"))
        for (int i = 0; i<4; i++) f[i] = getenv("FR")[i]-48;
    if (getenv("DOBN")) sim::World::DOBN = atof(getenv("DOBN"));
    if (getenv("DOBK")) sim::World::DOBK = atof(getenv("DOBK"));
    if (getenv("BEZDOB")) sim::World::BEZDOB = atoi(getenv("BEZDOB"));
    if (getenv("OPC")) w.opcje(atoi(getenv("OPC")));
    if (getenv("TRYB")) w.tryb = atoi(getenv("TRYB"));
    if (getenv("SOJ"))
        for (int i = 0; i<8 && getenv("SOJ")[i]; i++) w.tm[i] = getenv("SOJ")[i]-48;
    if (getenv("RUDW")) w.RUDW = atoi(getenv("RUDW"));
    if (getenv("SUPAI")) w.SUPAI = atof(getenv("SUPAI"));
    if (getenv("UTAI")) w.UTAI = atof(getenv("UTAI"));
    if (getenv("BAGS")) sim::BAGS = atof(getenv("BAGS"));
    if (getenv("ORKS")) sim::ORKS = atof(getenv("ORKS"));
    if (getenv("ORKH")) sim::ORKH = atof(getenv("ORKH"));
    if (getenv("LECZ")) sim::LECZ = atof(getenv("LECZ"));
    if (getenv("BARP")) sim::BARP = atof(getenv("BARP"));
    if (getenv("ORKQ")) w.ORKQ = atof(getenv("ORKQ"));
    if (getenv("HARTD")) sim::HARTD = atof(getenv("HARTD"));
    if (getenv("HARTH")) sim::HARTH = atof(getenv("HARTH"));
    if (getenv("KROLS")) sim::KROLS = atof(getenv("KROLS"));
    if (getenv("KROLR")) sim::KROLR = atoi(getenv("KROLR")), sim::KROLD = sim::KROLR*2/3;
    w.init(m, f, -1, seed*7919+1);
    {
        int j = 0;
        for (auto&l : w.L) j += l.jas;
        printf("legowiska %zu jaskinie %d drogi %zu\n", w.L.size(), j, w.R.size());
    }
    printf("mapa %d drzew %zu zrodel %zu\n", m, w.T.size(), w.O.size());
    for (auto&o : w.O)
        if (o.p.x<600 || o.p.z<600 || o.p.x>w.S-600 || o.p.z>w.S-600) bad++;
    double mx = 0, sum = 0;
    std::vector<sim::V>lp(4100);
    std::vector<float>st(4100);
    int zam = 0;
    int n = 0;
    float next = 120;
    size_t mu = 0;
    static int uz[sim::NPW];
    int przej = 0, twi = 0, kop = 0;
    {
        printf("flagi:");
        for (auto&b : w.B)
            if (b.type == sim::FLA) {
                printf(" (%.0f,%.0f", b.p.x, b.p.z);
                for (int i = 0; i<w.np; i++) printf(" %.0f", sim::dist(b.p, w.pl[i].start));
                printf(")");
            }
        puts("");
    }
    static int gm[5000];
    size_t t0 = w.T.size();
    int sad = 0;
    while (!w.over && w.time<3600) {
        auto a = std::chrono::steady_clock::now();
        w.tick(1/30.f);
        for (auto&e : w.E) {
            if (e.k == sim::EV_MOC) uz[e.a]++;
            if (e.k == sim::EV_BUILT && e.b == sim::SUP) kop++;
            if (e.k == sim::EV_FLAGA) przej++;
            if (e.k == sim::EV_BUILT && e.b == sim::HQ) twi++;
        }
        double d = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now()-a).count();
        mx = std::max(mx, d);
        sum += d;
        n++;
        w.E.clear();
        if (n%30 == 0) {
            size_t k = 0;
            for (auto&u : w.U) k += u.on;
            mu = std::max(mu, k);
        }
        for (auto&u : w.U)
            if (u.on && (!(u.p.x >= 0 && u.p.x <= w.S && u.p.z >= 0 && u.p.z <= w.S) || u.hp <= 0)) bad++;
        for (size_t i = 0; i<w.U.size(); i++) {
            auto&u = w.U[i];
            if (u.on && u.moving && sim::dist(u.p, lp[i])<60) {
                st[i] += 1/30.f;
                if (st[i]>15) {
                    zam++;
                    st[i] = 0;
                }
            } else {
                st[i] = 0;
                lp[i] = u.p;
            }
        }
        if (n%30 == 0) {
            for (size_t k = 0; k<w.B.size(); k++)
                if (w.B[k].on && w.drop(w.B[k]) && w.crew(w.bref((int)k))>w.cmax(w.B[k])) bad++;
            for (size_t k = 0; k<w.B.size(); k++)
                if (w.B[k].on && w.B[k].type == sim::LES && w.crew(w.bref((int)k))>sim::World::LCREW) bad++;
            for (auto&t : w.T)
                if ((w.blk[int(t.p.z/200)][int(t.p.x/200)] == 1) != (t.wood>0 || t.grow<1) && (t.wood>0 || t.grow<1))
                    bad++;
            for (size_t k = 0; k<w.T.size(); k++) {
                auto&t = w.T[k];
                if (t.gen>gm[k]) sad += t.gen-gm[k], gm[k] = t.gen;
            }
            if (w.T.size()>t0) sad += w.T.size()-t0, t0 = w.T.size();
            for (auto&u : w.U)
                if (u.on && u.type == 0 && w.gb(u.mine) && (u.ord == w_GO || u.ord == w_GW) && u.res >= 0) {
                    auto m = w.gb(u.mine)->p;
                    auto q = u.ord == w_GO ? w.O[u.res].p : w.T[u.res].p;
                    if (sim::dist(m, q)>w.MZONE+1) bad++;
                }
        }
        for (int i = 0; i<w.np; i++)
            if (w.pl[i].ore<0 || w.pl[i].wood<0) bad++;
        {  // kto prowadzi i z czego sklada sie wojsko
            static int kr = 0;
            static const float KR[4] = {360, 600, 840, 1080};
            if (kr<4 && w.time>KR[kr]) {
                float a[8] = {};
                int typ[8] = {};
                for (auto&u : w.U)
                    if (u.on && u.own >= 0 && u.own<w.np && u.type != sim::WORK && u.zycie <= 0) {
                        float q = u.type<sim::HERO0 ? (sim::kosR(u.type)+sim::kosD(u.type))/float(sim::ileF(w.pl[u.own].fac, u.type)) : 600;
                        a[u.own] += q;
                        typ[u.type >= sim::HERO0 ? 7 : u.type<7 ? u.type-1 : 6] += int(q);
                    }
                int l = 0;
                for (int i = 1; i<w.np; i++) if (a[i]>a[l]) l = i;
                float r = 0;
                for (int i = 0; i<w.np; i++) if (i != l) r = std::max(r, a[i]);
                printf("LIDER %.0f %d %.2f sklad", KR[kr], l, a[l]/std::max(1.f, r));
                for (int q : typ) printf(" %d", q);
                puts("");
                kr++;
            }
        }
        if (w.time>next) {
            next += 240;
            printf("t=%4.0f", w.time);
            for (int i = 0; i<w.np; i++) {
                auto&p = w.pl[i];
                int b = 0;
                for (auto&x : w.B) b += x.on && x.own == i;
                printf(" | f%d %s r%d d%d pop%d/%d kop%d bud%d zab%d fala%d", p.fac, p.alive ? "" : "X", p.ore,
                    p.wood, p.pop, p.cap, w.count(i, 0, 0), b, p.kills, p.waveN);
            }
            puts("");
        }
    }
    printf("przejecia %d twierdze %d kopce %d\n", przej, twi, kop);
    printf("moce");
    for (int k = 0; k<sim::NPW; k++) printf(" %d", uz[k]);
    puts("");
    printf("KONIEC m%d s%d t=%.0f zwyciezca %d (frakcja %d) zablokowane %d bledy %d tick sr %.3f max %.1f ms posadzone %d jednostek %zu\n", m, seed, w.time, w.winner, w.winner >= 0 ? w.pl[w.winner].fac : -1, zam, bad, sum/n, mx, sad, mu);
    return bad ? 1 : 0;
}
