//@ name: Dijkstra
//@ group: グラフ
//@ src: 487C.cpp
//@ need: graph
//@ desc: startIndex から各頂点への最短距離を distances に入れる。O(E log V)。辺の重みは 0 以上。
//@ note: distances は大きい値で埋めてから渡す。行けない頂点は、その値のまま残る。
//@ use: const ll INF = 4e18;
//@ use: Graph g(3);
//@ use: g[0].push_back({1, 5});
//@ use: vector<ll> D(3, INF);
//@ use: Dijkstra(g, D, 0);
//@ use: cout << D[1] << endl;          // 5
//@ use: cout << (D[2] == INF) << endl; // 1（行けない）
// { distance, from }
using Pair = std::pair<long long, int>;

void Dijkstra(const Graph &graph, std::vector<long long> &distances,
              int startIndex) {
    // 「現時点での最短距離, 頂点」の順に取り出す priority_queue
    // デフォルトの priority_queue は降順に取り出すため std::greater を使う
    std::priority_queue<Pair, std::vector<Pair>, std::greater<Pair>> q;
    q.emplace((distances[startIndex] = 0), startIndex);

    while (!q.empty()) {
        const long long distance = q.top().first;
        const int from = q.top().second;
        q.pop();

        // 最短距離でなければ処理しない
        if (distances[from] < distance) {
            continue;
        }

        // 現在の頂点からの各辺について
        for (const auto &edge : graph[from]) {
            // to までの新しい距離
            const long long d = (distances[from] + edge.cost);

            // d が現在の記録より小さければ更新
            if (d < distances[edge.to]) {
                q.emplace((distances[edge.to] = d), edge.to);
            }
        }
    }
}
