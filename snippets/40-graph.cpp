//@ name: edge / Graph
//@ group: グラフ
//@ src: 487C.cpp
//@ desc: 重みつきの辺と、隣接リストで持つグラフの型。
//@ use: Graph g(3);
//@ use: g[0].push_back({1, 5}); // 0 から 1 へ、重み 5
struct edge {
    ll to, cost;
};
typedef vector<vector<edge>> Graph;
