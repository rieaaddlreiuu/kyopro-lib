//@ name: floor_div / ceil_div
//@ group: 整数・mod
//@ src: F.cpp
//@ desc: 負の数でも正しく切り捨て、切り上げをする割り算。
//@ use: cout << floor_div(-7, 2) << endl; // -4
//@ use: cout << ceil_div(-7, 2) << endl;  // -3
long long floor_div(long long a, long long b) {
    long long q = a / b, r = a % b;
    if (r != 0 && ((r < 0) != (b < 0))) q--;
    return q;
}
long long ceil_div(long long a, long long b) {
    long long q = a / b, r = a % b;
    if (r != 0 && ((r < 0) == (b < 0))) q++;
    return q;
}
