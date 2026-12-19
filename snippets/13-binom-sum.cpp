//@ name: BinomSum
//@ group: class
//@ src: 高難易度/463G.cpp
//@ desc: 二項係数 COM(n, k) と、その累積和 TNS(n, s) = nC0 + nC1 + … + nCs を mod 998244353 で求める。
//@ note: BinomSum(size, range) で作る。n と s は size 未満。TNS は1回 O(range)、前計算の時間とメモリは O(size²/range)。size=200001、range=514 のとき、メモリは約 620MB。
//@ changed: #define MOD をやめて、class の中の定数にした。#define のままだと、引数名が MOD の pow_mod や mod_plus といっしょに貼ったときにコンパイルできない。
//@ use: BinomSum binom(1001, 30);
//@ use: cout << binom.COM(10, 3) << endl; // 120
//@ use: cout << binom.TNS(10, 3) << endl; // 1 + 10 + 45 + 120 = 176
class BinomSum {
    static constexpr ll MOD = 998244353;
    vector<vector<ll>> T; // T_N(s)=\sum_{0\leq m \leq s} NCm;つのせことね(N=i*range);
    ll size;
    ll range;
    vector<ll> fac, finv, inv;

    void COMinit() {
        fac[0] = fac[1] = 1;
        finv[0] = finv[1] = 1;
        inv[1] = 1;
        for (int i = 2; i < size; i++) {
            fac[i] = fac[i - 1] * i % MOD;
            inv[i] = MOD - inv[MOD % i] * (MOD / i) % MOD;
            finv[i] = finv[i - 1] * inv[i] % MOD;
        }
    }

    // T_N(...)を埋めよう
    void CalculateCol(ll n) {
        T[n] = vector<ll>(size);
        T[n][0] = 1;
        for (ll s = 1; s < size; s++) {
            T[n][s] = (T[n][s - 1] + COM(n * range, s)) % MOD;
        }
    }

    // range 間隔で埋めよう
    void TNSinit() {
        for (ll i = 0; i * range < size; i++) {
            CalculateCol(i);
        }
    }

  public:
    BinomSum(ll s, ll r) : size(s), range(r) {
        fac = vector<ll>(size);
        finv = vector<ll>(size);
        inv = vector<ll>(size);
        T = vector<vector<ll>>(size / range + 1);
        COMinit();
        TNSinit();
    };

    // 二項係数計算
    ll COM(ll n, ll k) { // nCkだね
        if (n < k)
            return 0;
        if (n < 0 || k < 0)
            return 0;
        return (fac[n] * (finv[k] * finv[n - k] % MOD) % MOD) % MOD;
    }

    ll TNS(ll n, ll s) {
        ll MaxFilled = n / range;
        ll k = n % range;
        ll result = 0;
        for (ll i = 0; i <= k; i++) {
            if (s - i < 0) {
                continue;
            }
            result += (COM(k, i) * T[MaxFilled][s - i]) % MOD;
            result %= MOD;
        }
        result %= MOD;
        return result;
    }
};
