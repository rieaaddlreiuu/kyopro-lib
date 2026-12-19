//@ name: toSec / toHMS
//@ group: 文字列・書き方
//@ desc: "hh:mm:ss" と秒数を変換する。
//@ use: cout << toSec("01:02:03") << endl; // 3723
//@ use: cout << toHMS(3723) << endl;       // 01:02:03
// "hh:mm:ss" → 秒
ll toSec(const string &s) {
    ll h, m, sec;
    sscanf(s.c_str(), "%lld:%lld:%lld", &h, &m, &sec);
    return h * 3600 + m * 60 + sec;
}

// 秒 → "hh:mm:ss"（24時を超えてもそのまま 25:32:14 のように出す）
string toHMS(ll t) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%02lld:%02lld:%02lld", t / 3600, t / 60 % 60,
             t % 60);
    return buf;
}
