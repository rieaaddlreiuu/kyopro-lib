//@ name: convex_hull
//@ group: 幾何
//@ src: 478G.cpp
//@ desc: 点の集まり ps の凸包を qs に入れる。左端の点から時計回りに並ぶ。ps は先にソートしておく。
//@ note: 凸包の辺の上にある点も入る。すべての点が一直線に並ぶときは、途中の点が2回入る。
//@ changed: 点が1つのとき、その点を返すようにした（元は空になる）。
//@ use: vector<Pos> ps = {{0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}}, qs;
//@ use: sort(ps.begin(), ps.end());
//@ use: convex_hull(ps, qs);
//@ use: cout << qs.size() << endl; // 4（(1, 1) は内側なので入らない）
struct Pos {
    ll x, y;

    bool operator<(const Pos &other) const {
        return (x == other.x ? y < other.y : x < other.x);
    }
};

inline ll cross(Pos &a, Pos &b, Pos &c) {
    return (((b.x - a.x) * (c.y - a.y)) - ((b.y - a.y) * (c.x - a.x)));
}

void convex_hull(vector<Pos> &ps, vector<Pos> &qs) {
    // sort(ps.begin(), ps.end());
    qs.clear();
    qs.reserve(ps.size());
    int n = ps.size();
    for (auto p : ps) {
        // 外積判定の等号なし => 凸包の直線上にある点も含む
        while (qs.size() > 1 &&
               cross(qs[qs.size() - 2], qs[qs.size() - 1], p) > 0) {
            qs.pop_back();
        }
        qs.push_back(p);
    }
    int t = qs.size();

    for (int i = n - 2; i >= 0; --i) {
        Pos &p = ps[i];
        while (qs.size() > t &&
               cross(qs[qs.size() - 2], qs[qs.size() - 1], p) > 0) {
            qs.pop_back();
        }
        qs.push_back(p);
    }
    if (qs.size() > 1)
        qs.pop_back();
}
