// mury 5.3.1: wytrzymalosc, samoczynna odbudowa, odcinek zamieniony w brame z basztami
#include "sim.h"
#include "siec.h"
#include <cstdio>
#include <vector>
using namespace sim;
static World w;
static int zle = 0;
#define T(c,...) do{bool k_=(c);zle+=!k_;printf("%s ",k_?"ok ":"ZLE");printf(__VA_ARGS__);puts("");}while(0)
static void idz(float s) {for (float t = 0; t<s; t += .05f) w.tick(.05f), w.E.clear();}
static int ileM(int t = -1) {int n = 0; for (auto&b : w.B) n += b.on && murow(b.type) && (t<0 || b.type == t); return n;}
static int zalej(V od, bool bram, V c) {  // ile pol poza twierdza zalewa woda ze srodka
    std::vector<char>z(w.G*w.G, 0);
    std::vector<int>q{int(od.z/CELL)*w.G+int(od.x/CELL)};
    int n = 0;
    z[q[0]] = 1;
    for (size_t i = 0; i<q.size(); i++) {
        int x = q[i]%w.G, y = q[i]/w.G;
        n += dist({(x+.5f)*CELL, (y+.5f)*CELL}, c)>7600;
        for (int d = 0; d<4; d++) {
            int a = x+(d == 0)-(d == 1), b = y+(d == 2)-(d == 3), v = w.in(a, b) ? w.blk[b][a] : 2;
            if (v != 2 && v != 3 && v != 9 && v != 4 && (bram || v != 5) && !z[b*w.G+a]) z[b*w.G+a] = 1, q.push_back(b*w.G+a);
        }
    }
    return n;
}
int main() {
    int zam = 0, prob = 0, dziur = 0, zatk = 0, odm[4] = {}, zlyTyp = 0, sieci = 0;
    for (int m = 0; m<8; m++) {
        {int f[8] = {m%3, 1, 2, 0, 1, 2, 0, 1}; w.init(m, f, 0, 7+m);}
        for (int i = 0; i<w.np; i++) w.pl[i].human = 1, w.pl[i].ore = w.pl[i].wood = 90000;
        int h = -1;
        for (size_t i = 0; i<w.B.size(); i++) if (w.B[i].on && w.B[i].own == 0 && w.B[i].type == HQ) h = (int)i;
        V c = w.B[h].p;
        for (auto&u : w.U) u.on = 0;
        w.budujMury(h);
        V s = w.freeNear({c.x+900, c.z+900}, c);
        int przed = zalej(s, 0, c), n0 = ileM(), g0 = ileM(BRA), b0 = ileM(BAS);
        std::vector<int>L;
        for (size_t i = 0; i<w.B.size(); i++) if (w.B[i].on && w.B[i].type == MUR) L.push_back(w.bref((int)i));
        int bas = 0, tu = 0, sw[4] = {};
        for (int r : L) {int k[3]; sw[w.mozeBrama(0, r&0xFFF, k)]++;}
        printf("  na poczatku: mozna %d, bez sasiadow %d, zastawione %d\n", sw[0], sw[1], sw[2]);
        for (int r : L) {
            if (!w.gb(r) || w.gb(r)->type != MUR) continue;
            int k[3], co = w.mozeBrama(0, r&0xFFF, k);
            prob++, odm[co]++;
            net::Roz q;
            q.typ = net::R_ULEPSZ, q.a = r&0xFFF, q.b = 4;
            int o0 = w.pl[0].ore;
            bool jest = net::wykonaj(w, 0, q);
            sieci += jest != !co || (jest ? o0-w.pl[0].ore != World::BRMR : o0 != w.pl[0].ore);
            if (jest) tu++, bas += (k[1] >= 0)+(k[2] >= 0);
            for (auto&p : w.murP) if (Bld*b = w.gb(p.b)) zlyTyp += b->type != p.t;
        }
        zam += tu;
        bool ok = ileM() == n0 && ileM(BRA) == g0+tu && ileM(BAS) == b0+bas;
        zlyTyp += !ok;
        int po = zalej(s, 0, c);
        dziur += !przed && po;
        zatk += !zalej(s, 1, c);
        printf("  mapa %d: odcinkow %d, nowych bram %d, przeciek przed %d po %d\n", m, (int)L.size(), tu, przed, po);
    }
    T(zam>30, "zamienionych w bramy: %d z %d (bez sasiadow %d, zastawione %d)", zam, prob, odm[1], odm[2]);
    T(!dziur, "dziur w murze po zamianie: %d map", dziur);
    T(!zatk, "przez bramy da sie wyjsc: map zamknietych %d", zatk);
    T(!zlyTyp && !sieci, "liczba czesci, typy i koszt: bledow %d, %d", zlyTyp, sieci);

    {int f[8] = {0, 1, 2, 0, 1, 2, 0, 1}; w.init(1, f, 0, 5);}
    for (int i = 0; i<w.np; i++) w.pl[i].human = 1, w.pl[i].ore = w.pl[i].wood = 0;
    int h = -1;
    for (size_t i = 0; i<w.B.size(); i++) if (w.B[i].on && w.B[i].own == 0 && w.B[i].type == HQ) h = (int)i;
    for (auto&u : w.U) u.on = 0;
    idz(12);
    T(!ileM(), "bez kupionych murow nic nie rosnie samo: %d", ileM());
    w.budujMury(h);
    int n = ileM(), pad = -1;
    V gdzie{};
    for (int k = 0; k<3; k++)
        for (size_t i = 0; i<w.B.size(); i++) if (w.B[i].on && w.B[i].type == MUR) {gdzie = w.B[i].p; pad = (int)i; w.hurt(w.bref(pad), 99999, 1, 0); break;}
    T(ileM() == n-3, "zburzone odcinki: %d z %d", n-ileM(), n);
    int e = w.addU(1, GUARD, {gdzie.x, gdzie.z});
    for (auto&b : w.B) if (b.on && murow(b.type)) b.cd = 1e6f, b.age = 99;
    int m0 = ileM();
    for (int k = 0; k<400; k++) {w.U[e].hp = w.U[e].maxhp; w.U[e].p = gdzie; w.U[e].ord = IDLE; w.U[e].tgt = 0; w.tick(.05f); w.E.clear();}
    T(ileM() <= m0+2, "przy wrogu odbudowa stoi: %d -> %d", m0, ileM());
    int blisko = 0;
    for (auto&b : w.B) blisko += b.on && murow(b.type) && b.age<21 && dist(b.p, gdzie)<World::MURSP;
    T(!blisko, "odcinki odbudowane obok wroga: %d", blisko);
    w.U[e].on = 0;
    w.recount(1);
    idz(45);
    T(ileM() == n, "po odejsciu wroga mur wraca caly i za darmo: %d z %d", ileM(), n);
    idz(120);
    bool pelne = 1;
    for (auto&b : w.B) if (b.on && murow(b.type)) pelne = pelne && b.hp == b.maxhp;
    T(pelne, "odbudowane odcinki odzyskuja pelne zdrowie");

    int mu = -1;
    for (size_t i = 0; i<w.B.size(); i++) if (w.B[i].on && w.B[i].type == MUR) mu = (int)i;
    V p{w.B[mu].p.x+400, w.B[mu].p.z};
    int g = w.addU(1, GUARD, p), k = w.addU(1, KATA, p), a = w.B[mu].hp;
    w.hurt(w.bref(mu), 100, 1, w.uref(g));
    int d1 = a-w.B[mu].hp;
    a = w.B[mu].hp;
    w.hurt(w.bref(mu), 100, 1, w.uref(k));
    int d2 = a-w.B[mu].hp;
    T(d1 == 75 && d2 == 100, "100 obrazen: straznik zabiera %d, katapulta %d", d1, d2);
    a = w.B[h].hp;
    w.hurt(w.bref(h), 100, 1, w.uref(g));
    T(a-w.B[h].hp == 100, "twierdza bez zmian: %d", a-w.B[h].hp);
    printf("bledow %d\n", zle);
    return zle;
}
