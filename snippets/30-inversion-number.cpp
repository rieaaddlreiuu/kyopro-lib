//@ name: inversion_number
//@ group: 列
//@ src: 488E.cpp
//@ need: bit
//@ desc: 転倒数（i < j で v[i] > v[j] となる組の数）を O(n log n) で求める。
//@ use: cout << inversion_number({3, 1, 2}) << endl; // 2
long long inversion_number(const vector<long long> &v) {
    auto u = v;
    sort(u.begin(), u.end());
    u.erase(unique(u.begin(), u.end()), u.end());

    auto bit = BIT<long long>(u.size());

    long long res = 0;
    for (int i = 0; i < v.size(); i++) {
        int rank = lower_bound(u.begin(), u.end(), v[i]) - u.begin() + 1;
        res += i - bit.sum(rank);
        bit.add(rank);
    }
    return res;
}
