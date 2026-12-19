//@ name: Rational
//@ group: class
//@ src: 479G.cpp
//@ need: i128
//@ desc: 有理数。つねに約分した形で持つ。四則演算、比較、abs、min、出力ができる。
//@ note: 比較では分子と分母を掛け合わせるので、Rational<ll> だと約 3×10^9 を超える値であふれる。大きい値は Rational<i128> にする。
//@ use: using Q = Rational<i128>;
//@ use: Q a(1, 2), b(1, 3);
//@ use: cout << a + b << endl;           // 5/6
//@ use: cout << a / b << endl;           // 3/2
//@ use: cout << (a > b) << endl;         // 1
//@ use: cout << min(a, b).den() << endl; // 3
template <class T = long long> class Rational {
    // -std=c++20 では is_integral_v<__int128> が false なので個別に許可
    static_assert((std::is_integral_v<T> && std::is_signed_v<T>) ||
                      std::is_same_v<T, i128>,
                  "T は符号付き整数型");

    // std::gcd は __int128 非対応のことがあるので自前
    static T gcd_(T a, T b) {
        if (a < 0)
            a = -a;
        if (b < 0)
            b = -b;
        while (b != 0) {
            T t = a % b;
            a = b;
            b = t;
        }
        return a;
    }

    T num_ = 0; // 分子 (符号はここに持たせる)
    T den_ = 1; // 分母 (常に正)

    void normalize() {
        if (den_ == 0)
            throw std::domain_error("denominator is zero");
        if (den_ < 0) {
            num_ = -num_;
            den_ = -den_;
        }
        T g = gcd_(num_, den_);
        if (g > 1) {
            num_ /= g;
            den_ /= g;
        }
    }

  public:
    constexpr Rational() = default;
    Rational(T n) : num_(n), den_(1) {} // 整数からの暗黙変換
    Rational(T n, T d) : num_(n), den_(d) { normalize(); }

    T num() const { return num_; }
    T den() const { return den_; }

    explicit operator double() const {
        return static_cast<double>(num_) / static_cast<double>(den_);
    }

    // 単項演算
    Rational operator+() const { return *this; }
    Rational operator-() const {
        Rational r;
        r.num_ = -num_;
        r.den_ = den_;
        return r;
    }

    // 複合代入 (途中で約分してオーバーフローしにくくする)
    Rational &operator+=(const Rational &o) {
        T g = gcd_(den_, o.den_);
        num_ = num_ * (o.den_ / g) + o.num_ * (den_ / g);
        den_ = den_ / g * o.den_;
        normalize();
        return *this;
    }
    Rational &operator-=(const Rational &o) { return *this += -o; }

    Rational &operator*=(const Rational &o) {
        T g1 = gcd_(num_, o.den_);
        T g2 = gcd_(o.num_, den_);
        if (g1 == 0)
            g1 = 1;
        if (g2 == 0)
            g2 = 1;
        num_ = (num_ / g1) * (o.num_ / g2);
        den_ = (den_ / g2) * (o.den_ / g1);
        normalize();
        return *this;
    }
    Rational &operator/=(const Rational &o) {
        if (o.num_ == 0)
            throw std::domain_error("division by zero");
        Rational inv;
        inv.num_ = o.den_;
        inv.den_ = o.num_;
        if (inv.den_ < 0) {
            inv.num_ = -inv.num_;
            inv.den_ = -inv.den_;
        }
        return *this *= inv;
    }

    // 二項演算 (hidden friend: 左辺が整数でも動く)
    friend Rational operator+(Rational a, const Rational &b) { return a += b; }
    friend Rational operator-(Rational a, const Rational &b) { return a -= b; }
    friend Rational operator*(Rational a, const Rational &b) { return a *= b; }
    friend Rational operator/(Rational a, const Rational &b) { return a /= b; }

    // 比較 (正規化済みなので == はメンバ比較でよい)
    friend bool operator==(const Rational &, const Rational &) = default;
    friend std::strong_ordering operator<=>(const Rational &a,
                                            const Rational &b) {
        // 分母は正なので a/b < c/d  <=>  a*d < c*b
        return a.num_ * b.den_ <=> b.num_ * a.den_;
    }

    friend std::ostream &operator<<(std::ostream &os, const Rational &r) {
        os << r.num_;
        if (r.den_ != 1)
            os << '/' << r.den_;
        return os;
    }
};

template <class T> Rational<T> abs(const Rational<T> &r) {
    return r < Rational<T>(0) ? -r : r;
}

template <class T> Rational<T> min(const Rational<T> &r, const Rational<T> &s) {
    return r < s ? r : s;
}
