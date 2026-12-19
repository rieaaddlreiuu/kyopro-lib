//@ name: *pw*
//@ group: 文字列・書き方
//@ src: tenkei/003.cpp
//@ desc: a の b 乗を a *pw* b と書けるようにする。b 回掛けるので、小さい b 向け。
//@ note: ふつうの掛け算と同じ順で左から計算されるので、かっこで囲んで使う。
//@ use: cout << (2 *pw* 10) << endl;     // 1024
//@ use: cout << 3 * (2 *pw* 4) << endl;  // 48
// a *pw* b = a^b
struct PwOp {
} pw;
struct PwL {
    ll a;
};
PwL operator*(ll a, PwOp) { return {a}; }
ll operator*(PwL l, ll b) {
    ll r = 1;
    while (b--)
        r *= l.a;
    return r;
}
