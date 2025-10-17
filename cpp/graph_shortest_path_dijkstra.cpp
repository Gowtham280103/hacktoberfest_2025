#include <bits/stdc++.h>
using namespace std;

const long long INF = LLONG_MAX / 4;

struct Edge {
    int to;
    long long weight;
};

void dijkstra(int n, int src, vector<vector<Edge>>& g, vector<long long>& dist) {
    dist.assign(n+1, INF);
    dist[src] = 0;
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto &e : g[u]) {
            int v = e.to;
            long long w = e.weight;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m; // number of nodes, edges
    vector<vector<Edge>> graph(n+1);
    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w}); // if undirected
    }

    int source;
    cin >> source;

    vector<long long> dist;
    dijkstra(n, source, graph, dist);

    for (int i = 1; i <= n; i++) {
        if (dist[i] == INF) cout << "INF";
        else cout << dist[i];
        cout << '\n';
    }

    return 0;
}
