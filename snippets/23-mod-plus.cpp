//@ name: mod_plus
//@ group: 整数・mod
//@ src: 高難易度/469G.cpp
//@ desc: x が負でも、0 以上 MOD 未満になる余り。
//@ use: cout << mod_plus(-3, 5) << endl; // 2
template <class T, class U>
T mod_plus(T x, U MOD) {
    return (x % MOD + MOD) % MOD;
}
