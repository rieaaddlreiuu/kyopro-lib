//@ name: i128
//@ group: 共通
//@ src: 479G.cpp
//@ desc: __int128 を i128 と書けるようにし、cout で出力できるようにする。cin での入力はできない。
//@ use: i128 x = (i128)1000000000000 * 1000000000000;
//@ use: cout << x << endl; // 1000000000000000000000000
using i128 = __int128;

// __int128 の出力 (cout は __int128 を直接出せない)
std::ostream &operator<<(std::ostream &os, i128 x) {
    if (x == 0)
        return os << '0';
    std::string s;
    bool neg = x < 0;
    while (x != 0) {
        int d = (int)(x % 10);
        s += (char)('0' + (d < 0 ? -d : d));
        x /= 10;
    }
    if (neg)
        s += '-';
    std::reverse(s.begin(), s.end());
    return os << s;
}
