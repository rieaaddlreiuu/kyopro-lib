//@ name: pow_mod（整数・行列）
//@ group: 整数・mod
//@ src: 高難易度/469G.cpp
//@ need: matrix
//@ desc: 整数か Matrix の n 乗を mod で求める。積は __int128 で計算するので、mod が 10^18 くらいでもあふれない。
//@ use: Matrix<ll> A{{1, 1}, {1, 0}};
//@ use: Matrix<ll> P = pow_mod(A, 10, 1000000007LL);
//@ use: cout << P(0, 1) << endl;                        // 55（フィボナッチ数）
//@ use: cout << pow_mod(2LL, 100, 1000000007LL) << endl; // 976371285
// 乗法単位元: スカラーなら 1、行列なら同サイズの単位行列
template <class T>
T mul_identity(const T &) { return T(1); }
template <class T>
Matrix<T> mul_identity(const Matrix<T> &x) { return Matrix<T>::identity(x.rows()); }

// [0, MOD) に正規化: スカラー / 行列の各成分
template <class T, class U>
T norm_mod(T x, U MOD) { return (x % MOD + MOD) % MOD; }
template <class T, class U>
Matrix<T> norm_mod(Matrix<T> x, U MOD) {
    for (size_t i = 0; i < x.rows(); ++i)
        for (size_t j = 0; j < x.cols(); ++j)
            x(i, j) = norm_mod(x(i, j), MOD);
    return x;
}

// a*b mod MOD (入力は [0, MOD) 前提)。__int128 で積のオーバーフローを回避
template <class T, class U>
T mul_mod(const T &a, const T &b, U MOD) { return (T)((__int128)a * b % MOD); }
template <class T, class U>
Matrix<T> mul_mod(const Matrix<T> &a, const Matrix<T> &b, U MOD) {
    if (a.cols() != b.rows())
        throw std::invalid_argument("Matrix: 積のサイズが合いません");
    Matrix<T> r(a.rows(), b.cols());
    for (size_t i = 0; i < a.rows(); ++i)
        for (size_t k = 0; k < a.cols(); ++k) {
            const T aik = a(i, k);
            if (aik == 0)
                continue;
            for (size_t j = 0; j < b.cols(); ++j)
                r(i, j) = (T)((r(i, j) + (__int128)aik * b(k, j)) % MOD); // 1項ごとに mod
        }
    return r;
}

template <class T, class U>
T pow_mod(T x, ll n, U MOD) {
    x = norm_mod(x, MOD);                   // 負の成分を正規化
    T ret = norm_mod(mul_identity(x), MOD); // MOD==1 なら 0
    while (n > 0) {
        if (n & 1)
            ret = mul_mod(ret, x, MOD); // n の最下位bitが 1 ならば x^(2^i) をかける
        x = mul_mod(x, x, MOD);
        n >>= 1; // n を1bit 左にずらす
    }
    return ret;
}
