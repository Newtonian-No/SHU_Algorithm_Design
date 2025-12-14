/*
实验5、Dijkstra算法

问题描述与实验目的：

目前网络上电子地图的使用很普遍，如百度地图、高德地图等。利用电子地图可以很方便地确定从一个地点到另一个地点的最短路径。

电子地图可以看成是一个图，而公交线路图可看成是带权有向图G =(V,E)，其中每条边的权是非负实数。

你的任务：对给定的一个（无向）图G，及G中的两点s、t，确定一条从s到t的最短路径。

输入

输入有若干组测试数据（组数不超过20）。

每组测试数据的第1行是一个正整数n，表示地图G的顶点数，n<50。

接下来的n行每行n个数，采用矩阵方式描述这一个地图。第i行的n个数，依次表示第i个顶点与第1、2、3、…、n个顶点的路径长。假如两个顶点间无边相连，用一个-1表示。相邻的两个整数之间用空格隔开。注意，图中每个顶点 i处都没有自己到自己的边。

再在下面的一行上给出两个整数s、t，表示上述地图上的两个顶点。

每组测试数据输入结束后空一行。直到输入结束。

输出

对输入中的每个城市地图，先在一行上输出“Case #”，其中“#”是测试数据的组号（从1开始），再在下一行输出从顶点s到顶点t的最短距离，格式如“The least distance from 1->5 is 60”，参见输出样例。

在接下来的一行上输出从顶点s到顶点t的最短路径上的顶点序列，格式如“the path is 1->4->3->5”。
*/

/*
思路：数据结构课就学过的算法
Dijkstra算法是一种贪心算法，它通过对图中的边进行松弛操作来计算最短路径。
Dijkstra算法的基本思想是：每次选取一个距离源点s最短的顶点，并松弛其到所有相邻顶点的距离。然后重复这个过程，直到所有顶点都松弛完成。
Dijkstra算法的实现过程如下：
1. 初始化一个数组dist，dist[i]表示从源点s到顶点i的最短距离。dist[s] = 0，其他顶点的dist值初始化为无穷大。
2. 循环执行以下操作，直到所有顶点都松弛完成：
3. 选择距离源点s最短的顶点u。
4. 松弛u到所有相邻顶点v的距离，即dist[v] = min(dist[v], dist[u] + w(u,v)), 其中w(u,v)表示u到v的边的权值。
5. 更新dist[u]的值。
*/

#include <iostream>
#include <vector>
#include <queue>
#include <limits>

using namespace std;

// 定义无穷大值，用于初始化距离
const long long INF = numeric_limits<long long>::max();


void dijkstra(int V, const vector<vector<pair<int, int>>>& adj, int start, vector<long long>& dist) {
    // 初始化距离数组
    dist.assign(V + 1, INF);
    dist[start] = 0;

    // 优先队列 (最小堆)
    // 堆中存储 (距离, 节点)
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    
    // 将起始节点加入优先队列
    pq.push({0, start}); 

    // 循环，直到优先队列为空
    while (!pq.empty()) {
        // 取出当前距离最小的元素
        long long d = pq.top().first; 
        int u = pq.top().second;      
        pq.pop();

        // 如果当前取出的距离 d 大于已知的最短距离 dist[u]，则忽略
        if (d > dist[u]) {
            continue;
        }

        // 松弛操作：遍历节点 u 的所有邻居 v
        for (const auto& edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;

            // 检查通过 u 到达 v 是否更短 (松弛操作)
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight; // 更新
                
                // 将新的加入优先队列
                pq.push({dist[v], v}); 
            }
        }
    }
}

int main() {

    int V = 5;
    int E = 7;
    
    // 邻接表：adj[u] 存储 (v, w)，表示存在一条 u -> v 权重为 w 的边
    // 节点编号从 1 开始，所以需要 V+1 的大小
    vector<vector<pair<int, int>>> adj(V + 1);

    // 测试图（题目中样例1）
    adj[1].push_back({2, 10});
    adj[1].push_back({4, 30});
    adj[1].push_back({5, 100});
    adj[2].push_back({3, 50});
    adj[3].push_back({5, 10});
    adj[4].push_back({3, 20});
    adj[4].push_back({5, 60});

    int start_node = 1;
    vector<long long> shortest_distances;

    dijkstra(V, adj, start_node, shortest_distances);

    cout << "--- Dijkstra 算法结果 (从节点 " << start_node << " 出发) ---" << endl;
    for (int i = 1; i <= V; ++i) {
        cout << "节点 " << start_node << " 到节点 " << i << " 的最短距离是: ";
        if (shortest_distances[i] == INF) {
            cout << "无法到达" << endl;
        } else {
            cout << shortest_distances[i] << endl;
        }
    }

    return 0;
}