//@ name: floor_sum
//@ group: 整数・mod
//@ src: practice/yc3788th.cpp
//@ desc: i = 0, 1, …, n−1 についての floor((a*i + b) / m) の和を O(log m) で求める。a と b は 0 以上。
//@ note: 引数は (a, b, n, m) の順。AtCoder Library の floor_sum(n, m, a, b) とは順番が違う。
//@ changed: 関数名を f から floor_sum に変えた。
//@ use: cout << floor_sum(3, 1, 4, 2) << endl; // 0 + 2 + 3 + 5 = 10
// sum_{i=0}^{n-1} floor((a*i + b) / m)  を O(log m) で計算 (a, b >= 0, n >= 0, m >= 1)
ll floor_sum(ll a, ll b, ll n, ll m) {
    ll result = 0;
    while (true) {
        if (a >= m) {
            result += (n - 1) * n / 2 * (a / m);
            a %= m;
        }
        if (b >= m) {
            result += n * (b / m);
            b %= m;
        }
        ll y_max = a * n + b;
        if (y_max < m) break;
        // 直線 y = (a*x + b)/m の上の格子点を、x と y を入れ替えて数え直す
        n = y_max / m;
        b = y_max % m;
        swap(m, a);
    }
    return result;
}
