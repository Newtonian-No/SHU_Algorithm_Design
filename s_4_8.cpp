#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int to;
    int weight;
};

vector<vector<Edge>> adj;
vector<int> S;
int d_limit;

// DFS
int dfs(int u, int p) {
    int current_max = 0;
    bool needs_to_remove = false;

    for (auto& edge : adj[u]) {
        if (edge.to == p) continue;

        int dist_from_child = dfs(edge.to, u) + edge.weight;
        
        // 贪心策略：如果任何一个子路径超过 d，则当前节点必须删除
        if (dist_from_child > d_limit) {
            needs_to_remove = true;
        } else {
            current_max = max(current_max, dist_from_child);
        }
    }

    if (needs_to_remove) {
        S.push_back(u);
        return 0; // 节点被删，向上层贡献的路径长度为0
    }

    return current_max;
}

int main() {
    // 第一行：n (节点数), d (限制长度)
    int n;
    if (!(cin >> n >> d_limit)) return 0;

    adj.resize(n + 1);

    // 接下来的 n 行，每行描述一个节点的边信息
    for (int i = 1; i <= n; ++i) {
        int u, k;
        cin >> u >> k; // 节点编号和关联边数
        for (int j = 0; j < k; ++j) {
            int v, w;
            cin >> v >> w;
            adj[u].push_back({v, w});
        }
    }

    dfs(1, -1);

    cout << "最小顶点集 S 的大小: " << S.size() << endl;
    cout << "删除的点编号: ";
    for (int node : S) cout << node << " ";
    cout << endl;

    return 0;
}