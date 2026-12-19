//@ name: split
//@ group: 文字列・書き方
//@ src: practice/224.cpp
//@ desc: 文字列を区切り文字で分ける。
//@ note: 最後が区切り文字で終わるとき、その後ろの空文字列は入らない（"a,b," は2つになる）。
//@ use: vector<string> s = split("a,b,c", ',');
//@ use: cout << s[1] << endl; // b
vector<string> split(const string text, const char delimiter) {
    vector<string> columns;

    if (text.empty()) {
        return columns;
    }

    stringstream stream{text};
    string buff;
    while (getline(stream, buff, delimiter)) {
        columns.push_back(buff);
    }
    return columns;
}
