//@ name: Matrix
//@ group: class
//@ src: 高難易度/469G.cpp
//@ desc: 行列。足し算、引き算、掛け算、定数倍、各成分の余り、transpose（転置）、trace、determinant（行列式）、inverse（逆行列）、出力ができる。
//@ note: determinant と inverse は Matrix<double> で使う。整数のままだと割り算が切り捨てられて、正しい値にならない。
//@ use: Matrix<ll> A{{1, 1}, {1, 0}};
//@ use: cout << A * A << endl;           // [[2, 1]
//@ use:                                  //  [1, 1]]
//@ use: Matrix<ll> Z(2, 3);              // 2行3列、すべて 0
//@ use: Z(0, 2) = 5;
//@ use: Matrix<double> B{{1, 2}, {3, 4}};
//@ use: cout << B.determinant() << endl; // -2
template <typename T>
class Matrix {
  public:
    using value_type = T;
    using size_type = std::size_t;

    // ---- 構築 ----
    Matrix() = default;

    Matrix(size_type rows, size_type cols, const T &init = T{})
        : rows_(rows), cols_(cols), data_(rows * cols, init) {}

    // Matrix<double> m{{1, 2}, {3, 4}};
    Matrix(std::initializer_list<std::initializer_list<T>> init) {
        rows_ = init.size();
        cols_ = rows_ ? init.begin()->size() : 0;
        data_.reserve(rows_ * cols_);
        for (const auto &row : init) {
            if (row.size() != cols_)
                throw std::invalid_argument("Matrix: 各行の列数が揃っていません");
            data_.insert(data_.end(), row.begin(), row.end());
        }
    }

    static Matrix identity(size_type n) {
        Matrix m(n, n);
        for (size_type i = 0; i < n; ++i)
            m(i, i) = T{1};
        return m;
    }

    static Matrix zeros(size_type rows, size_type cols) { return Matrix(rows, cols); }

    // ---- サイズ ----
    size_type rows() const noexcept { return rows_; }
    size_type cols() const noexcept { return cols_; }
    bool is_square() const noexcept { return rows_ == cols_; }

    // ---- 要素アクセス ----
    T &operator()(size_type r, size_type c) { return data_[r * cols_ + c]; }
    const T &operator()(size_type r, size_type c) const { return data_[r * cols_ + c]; }

    T &at(size_type r, size_type c) {
        check_index(r, c);
        return (*this)(r, c);
    }
    const T &at(size_type r, size_type c) const {
        check_index(r, c);
        return (*this)(r, c);
    }

    T *data() noexcept { return data_.data(); }
    const T *data() const noexcept { return data_.data(); }

    // ---- 加減算・スカラー倍 ----
    Matrix &operator+=(const Matrix &o) {
        check_same_size(o, "+");
        for (size_type i = 0; i < data_.size(); ++i)
            data_[i] += o.data_[i];
        return *this;
    }
    Matrix &operator-=(const Matrix &o) {
        check_same_size(o, "-");
        for (size_type i = 0; i < data_.size(); ++i)
            data_[i] -= o.data_[i];
        return *this;
    }
    Matrix &operator*=(const T &s) {
        for (auto &x : data_)
            x *= s;
        return *this;
    }
    Matrix &operator/=(const T &s) {
        for (auto &x : data_)
            x /= s;
        return *this;
    }
    Matrix &operator%=(const T &s) {
        for (auto &x : data_)
            x %= s;
        return *this;
    }
    Matrix &operator*=(const Matrix &o) { return *this = *this * o; }

    friend Matrix operator+(Matrix a, const Matrix &b) { return a += b; }
    friend Matrix operator-(Matrix a, const Matrix &b) { return a -= b; }
    friend Matrix operator*(Matrix a, const T &s) { return a *= s; }
    friend Matrix operator*(const T &s, Matrix a) { return a *= s; }
    friend Matrix operator/(Matrix a, const T &s) { return a /= s; }
    friend Matrix operator%(Matrix a, const T &s) { return a %= s; }
    friend Matrix operator-(Matrix a) { return a *= T{-1}; }

    // ---- 行列積 (i-k-j順でキャッシュに優しく) ----
    friend Matrix operator*(const Matrix &a, const Matrix &b) {
        if (a.cols_ != b.rows_)
            throw std::invalid_argument("Matrix: 積のサイズが合いません");
        Matrix r(a.rows_, b.cols_);
        for (size_type i = 0; i < a.rows_; ++i)
            for (size_type k = 0; k < a.cols_; ++k) {
                const T aik = a(i, k);
                for (size_type j = 0; j < b.cols_; ++j)
                    r(i, j) += aik * b(k, j);
            }
        return r;
    }

    friend bool operator==(const Matrix &a, const Matrix &b) {
        return a.rows_ == b.rows_ && a.cols_ == b.cols_ && a.data_ == b.data_;
    }
    friend bool operator!=(const Matrix &a, const Matrix &b) { return !(a == b); }

    // ---- 線形代数 ----
    Matrix transpose() const {
        Matrix t(cols_, rows_);
        for (size_type i = 0; i < rows_; ++i)
            for (size_type j = 0; j < cols_; ++j)
                t(j, i) = (*this)(i, j);
        return t;
    }

    T trace() const {
        require_square("trace");
        T s{};
        for (size_type i = 0; i < rows_; ++i)
            s += (*this)(i, i);
        return s;
    }

    // 部分ピボット付きガウス消去法
    T determinant() const {
        require_square("determinant");
        Matrix m = *this;
        T det{1};
        for (size_type c = 0; c < rows_; ++c) {
            size_type p = m.pivot_row(c, c);
            if (m(p, c) == T{})
                return T{};
            if (p != c) {
                m.swap_rows(p, c);
                det = -det;
            }
            det *= m(c, c);
            for (size_type r = c + 1; r < rows_; ++r) {
                T f = m(r, c) / m(c, c);
                for (size_type k = c; k < cols_; ++k)
                    m(r, k) -= f * m(c, k);
            }
        }
        return det;
    }

    // ガウス・ジョルダン法による逆行列
    Matrix inverse() const {
        require_square("inverse");
        const size_type n = rows_;
        Matrix a = *this;
        Matrix inv = identity(n);
        for (size_type c = 0; c < n; ++c) {
            size_type p = a.pivot_row(c, c);
            if (std::abs(a(p, c)) < eps())
                throw std::domain_error("Matrix: 特異行列なので逆行列がありません");
            a.swap_rows(p, c);
            inv.swap_rows(p, c);
            const T d = a(c, c);
            for (size_type k = 0; k < n; ++k) {
                a(c, k) /= d;
                inv(c, k) /= d;
            }
            for (size_type r = 0; r < n; ++r) {
                if (r == c)
                    continue;
                const T f = a(r, c);
                for (size_type k = 0; k < n; ++k) {
                    a(r, k) -= f * a(c, k);
                    inv(r, k) -= f * inv(c, k);
                }
            }
        }
        return inv;
    }

    friend std::ostream &operator<<(std::ostream &os, const Matrix &m) {
        for (size_type i = 0; i < m.rows_; ++i) {
            os << (i == 0 ? "[[" : " [");
            for (size_type j = 0; j < m.cols_; ++j)
                os << (j ? ", " : "") << m(i, j);
            os << (i + 1 == m.rows_ ? "]]" : "]\n");
        }
        return os;
    }

  private:
    size_type rows_ = 0;
    size_type cols_ = 0;
    std::vector<T> data_; // 行優先 (row-major)

    static constexpr T eps() { return static_cast<T>(1e-12); }

    void check_index(size_type r, size_type c) const {
        if (r >= rows_ || c >= cols_)
            throw std::out_of_range("Matrix: 添字が範囲外です");
    }
    void check_same_size(const Matrix &o, const char *op) const {
        if (rows_ != o.rows_ || cols_ != o.cols_)
            throw std::invalid_argument(std::string("Matrix: 演算子") + op + " のサイズが合いません");
    }
    void require_square(const char *fn) const {
        if (!is_square())
            throw std::logic_error(std::string("Matrix: ") + fn + " は正方行列が必要です");
    }
    size_type pivot_row(size_type col, size_type from) const {
        size_type best = from;
        for (size_type r = from + 1; r < rows_; ++r)
            if (std::abs((*this)(r, col)) > std::abs((*this)(best, col)))
                best = r;
        return best;
    }
    void swap_rows(size_type a, size_type b) {
        if (a == b)
            return;
        for (size_type k = 0; k < cols_; ++k)
            std::swap((*this)(a, k), (*this)(b, k));
    }
};
