//@ name: mex
//@ group: 列
//@ src: practice/3m.cpp
//@ desc: v に入っていない最小の 0 以上の整数。v の要素は 0 以上。呼ぶと v はソートされる。
//@ changed: v に 0 がないとき 0 を返すようにした（元は {1, 2} で 3 になる）。
//@ use: vector<ll> v = {2, 0, 1, 4};
//@ use: cout << mex(v) << endl; // 3
ll mex(vector<ll> &v) {
    sort(v.begin(), v.end());
    ll N = v.size();
    if (N == 0 || v[0] > 0) {
        return 0;
    }
    for (ll i = 0; i < N - 1; i++) {
        if (v[i + 1] - v[i] > 1) {
            return v[i] + 1;
        }
    }
    return v[N - 1] + 1;
}
