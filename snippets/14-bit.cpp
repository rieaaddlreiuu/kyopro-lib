//@ name: BIT
//@ group: class
//@ src: 488E.cpp
//@ desc: 1か所への加算と、区間の和を、どちらも O(log n) で行う。添字は 1 から始まる。
//@ use: BIT<ll> bit(5);
//@ use: bit.add(2, 10);
//@ use: bit.add(4, 7);
//@ use: cout << bit.sum(4) << endl;    // 1〜4 の和 = 17
//@ use: cout << bit.sum(3, 5) << endl; // 3〜5 の和 = 7
/**
 * Binary Index Tree
 * パラメータの添え字は全て1-indexである点に注意する
 */
template <typename T> class BIT {
  private:
    int n;
    vector<T> d;

  public:
    BIT(int n = 0) : n(n), d(n + 1) {}

    /// i以降の累積和にxを加算
    void add(int i, T x = 1) {
        for (; i <= n; i += i & -i) {
            d[i] += x;
        }
    }

    /// 閉区間[1,i]の累積和を求める
    T sum(int i) {
        T x = 0;
        for (; i; i -= i & -i) {
            x += d[i];
        }
        return x;
    }

    /// 閉区間[l,r]の累積和を求める
    T sum(int l, int r) { return sum(r) - sum(l - 1); }
};
