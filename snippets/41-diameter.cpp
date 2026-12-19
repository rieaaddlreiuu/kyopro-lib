//@ name: Diameter
//@ group: グラフ
//@ src: 487C.cpp
//@ need: graph
//@ desc: 木の直径（いちばん離れた2頂点の距離）を O(n) で求める。辺は両方向に張っておく。
//@ use: Graph g(3);
//@ use: g[0].push_back({1, 5}), g[1].push_back({0, 5});
//@ use: g[1].push_back({2, 4}), g[2].push_back({1, 4});
//@ use: cout << Diameter(g) << endl; // 9
pair<ll, ll> dfs(const Graph &graph, ll idx, ll prev) {
    pair<ll, ll> ret = make_pair(0, idx);
    for (ll i = 0; i < graph[idx].size(); i++) {
        if (graph[idx][i].to != prev) {
            pair<ll, ll> cost = dfs(graph, graph[idx][i].to, idx);
            cost.first += graph[idx][i].cost;
            ret = max(ret, cost);
        }
    }
    return (ret);
}
ll Diameter(Graph &tree) {
    pair<ll, ll> p = dfs(tree, 0, -1);
    pair<ll, ll> q = dfs(tree, p.second, -1);
    return (q.first);
}
