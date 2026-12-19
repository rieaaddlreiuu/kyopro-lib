//@ name: pow_mod（GaussInteger）
//@ group: 整数・mod
//@ src: 高難易度/444G.cpp
//@ need: gauss-integer
//@ desc: GaussInteger の n 乗を mod で求める。MOD は整数でもガウス整数でもよい。
//@ changed: 引数の型を GaussInteger に限った。元のままだと、pow_mod（整数・行列）といっしょに貼ったときに二重定義になる。
//@ use: GaussInteger<ll> z(2, 1);
//@ use: cout << pow_mod(z, 5, 100) << endl; // -38+41i
template <class T, class U>
GaussInteger<T> pow_mod(GaussInteger<T> x, ll n, U MOD) {
    GaussInteger<T> ret = 1;
    while (n > 0) {
        if (n & 1)
            ret = ret * x % MOD; // n の最下位bitが 1 ならば x^(2^i) をかける
        x = x * x % MOD;
        n >>= 1; // n を1bit 左にずらす
    }
    return ret;
}
