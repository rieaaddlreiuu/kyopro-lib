//@ name: GaussInteger
//@ group: class
//@ src: 高難易度/444G.cpp
//@ desc: ガウス整数 a+bi。足し算、引き算、掛け算、余り、gcd、norm（ノルム）、conj（共役）、出力ができる。
//@ note: a % b は、ノルムが b のノルムの半分以下になる余り。実部や虚部が負になることもある。
//@ changed: 出力で、虚部が 1 のときに虚部が消え、0 や負のときに「3+0i」「3+-2i」となっていたのを直した。
//@ use: using Zi = GaussInteger<ll>;
//@ use: Zi a(7, 11), b(5, 3);
//@ use: cout << a * b << endl;     // 2+76i
//@ use: cout << a % b << endl;     // 0
//@ use: cout << gcd(a, b) << endl; // 5+3i
//@ use: cout << b.norm() << endl;  // 34
template <class T = ll>
class GaussInteger {

    T re_ = 0; // 実部
    T im_ = 0; // 虚部

  public:
    constexpr GaussInteger() = default;
    GaussInteger(T n) : re_(n), im_(0) {} // 整数からの暗黙変換
    GaussInteger(T n, T d) : re_(n), im_(d) {}

    T re() const { return re_; }
    T im() const { return im_; }

    T norm() const { return re_ * re_ + im_ * im_; }
    GaussInteger conj() const { return GaussInteger(re_, -im_); }

    // 単数倍 (±1, ±i) して 実部 > 0, 虚部 >= 0 の形にそろえる (0 はそのまま)
    GaussInteger &normalize() {
        if (re_ == 0 && im_ == 0)
            return *this;
        while (!(re_ > 0 && im_ >= 0)) { // i 倍: (re, im) -> (-im, re)
            T t = re_;
            re_ = -im_;
            im_ = t;
        }
        return *this;
    }

    // 単項演算
    GaussInteger operator+() const { return *this; }
    GaussInteger operator-() const {
        GaussInteger r;
        r.re_ = -re_;
        r.im_ = -im_;
        return r;
    }

    // 複合代入
    GaussInteger &operator+=(const GaussInteger &o) {
        re_ = re_ + o.re_;
        im_ = im_ + o.im_;
        return *this;
    }
    GaussInteger &operator-=(const GaussInteger &o) { return *this += -o; }

    GaussInteger &operator*=(const GaussInteger &o) { //(re+i im_)(o.re + i o.im_)
        T r = re_ * o.re_ - im_ * o.im_;
        T i = im_ * o.re_ + re_ * o.im_;
        re_ = r;
        im_ = i;
        return *this;
    }

    // ノルムに関する剰余: a = q*b + r, norm(r) <= norm(b)/2 < norm(b)
    // q = a / b = a * conj(b) / norm(b) の実部・虚部をそれぞれ最も近い整数に丸める
    GaussInteger &operator%=(const GaussInteger &o) {
        T n = o.norm();                  // > 0 (o != 0 を仮定)
        T x = re_ * o.re_ + im_ * o.im_; // Re(a * conj(b))
        T y = im_ * o.re_ - re_ * o.im_; // Im(a * conj(b))
        T qr = round_div(x, n);
        T qi = round_div(y, n);
        // r = a - q*b
        T rr = re_ - (qr * o.re_ - qi * o.im_);
        T ri = im_ - (qr * o.im_ + qi * o.re_);
        re_ = rr;
        im_ = ri;
        return *this;
    }

  private:
    // x / n を最も近い整数に丸める (n > 0, x は負でも可)
    static T round_div(T x, T n) {
        T num = 2 * x + n, den = 2 * n; // floor((2x + n) / 2n)
        T q = num / den;
        if (num % den != 0 && num < 0)
            --q; // 切り捨て除算を floor に補正
        return q;
    }

  public:
    // 二項演算 (hidim friend: 左辺が整数でも動く)
    friend GaussInteger operator+(GaussInteger a, const GaussInteger &b) { return a += b; }
    friend GaussInteger operator-(GaussInteger a, const GaussInteger &b) { return a -= b; }
    friend GaussInteger operator*(GaussInteger a, const GaussInteger &b) { return a *= b; }
    friend GaussInteger operator%(GaussInteger a, const GaussInteger &b) { return a %= b; }
    friend bool operator==(const GaussInteger &a, const GaussInteger &b) {
        return (a.re() == b.re() && a.im() == b.im());
    };
    friend bool operator<(const GaussInteger &a, const GaussInteger &b) {
        return a.re_ != b.re_ ? a.re_ < b.re_ : a.im_ < b.im_;
    }

    // ユークリッドの互除法 (norm(a % b) < norm(b) なので停止する)
    // 結果は normalize() して返す (実部 > 0, 虚部 >= 0 で一意に定まる)
    friend GaussInteger gcd(GaussInteger a, GaussInteger b) {
        while (b.norm() != 0) {
            a %= b;
            swap(a, b);
        }
        return a.normalize();
    }
    friend std::ostream &operator<<(std::ostream &os, const GaussInteger &r) {
        os << r.re_;
        if (r.im_ != 0)
            os << (r.im_ > 0 ? "+" : "") << r.im_ << "i";
        return os;
    }
};
