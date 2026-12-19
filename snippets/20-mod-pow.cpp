//@ name: mod_pow
//@ group: 整数・mod
//@ src: 487E.cpp
//@ desc: base の exp 乗を mod で割った余りを O(log exp) で求める。
//@ note: mod は約 3×10^9 まで。それより大きいときは pow_mod（整数・行列）を使う。
//@ use: cout << mod_pow(2, 10, 1000) << endl; // 24
//@ use: ll inv3 = mod_pow(3, 998244353 - 2, 998244353); // 3 の逆元
long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}
