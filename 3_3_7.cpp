#include <iostream>
#include <vector>
#include <queue>
#include <cstring>

using namespace std;

const int INF = 0x3f3f3f3f;

// 状态结构体
struct State {
    int x, y, fuel, cost;
    bool operator>(const State& other) const {
        return cost > other.cost;
    }
};

int main() {
    // 题目给定参数
    int N = 9;      // 网格大小
    int K = 3;      // 满油行驶距离
    int A = 2;      // 加油费用
    int B = 3;      // 倒行费用
    int C = 6;      // 增设油库费用

    // 9x9 路网：0无油库，1有油库
    int grid[10][10] = {
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,1,0,0,0,0,0}, // Row 1
        {0,0,0,0,0,0,0,0,0,0}, // Row 2
        {0,0,1,0,0,0,0,0,0,0}, // Row 3
        {0,0,0,0,0,1,0,0,0,0}, // Row 4
        {0,0,0,0,0,0,0,0,0,0}, // Row 5
        {0,0,0,1,0,0,0,0,0,0}, // Row 6
        {0,0,0,0,0,0,0,1,0,0}, // Row 7
        {0,0,0,0,0,0,0,0,0,0}, // Row 8
        {0,0,0,0,0,0,0,0,0,0}  // Row 9
    };

    // dp[x][y][k] 存储到达 (x,y) 剩余 k 油时的最小成本
    int dp[11][11][11];
    memset(dp, INF, sizeof(dp));

    priority_queue<State, vector<State>, greater<State>> pq;

    // 初始状态：起点 (1,1)，满油 K，费用 0
    dp[1][1][K] = 0;
    pq.push({1, 1, K, 0});

    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};

    int min_total_cost = INF;

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();

        if (cur.cost > dp[cur.x][cur.y][cur.fuel]) continue;

        // 如果到达终点，更新最终答案
        if (cur.x == N && cur.y == N) {
            min_total_cost = min(min_total_cost, cur.cost);
        }

        for (int i = 0; i < 4; ++i) {
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];
            int n_fuel = cur.fuel;
            int n_cost = cur.cost;

            // 边界检查
            if (nx < 1 || nx > N || ny < 1 || ny > N) continue;

            // 检查是否是倒行 (x或y坐标减小)
            if (nx < cur.x || ny < cur.y) n_cost += B;

            // 核心逻辑判断
            if (grid[nx][ny] == 1) {
                // 1. 遇到有油库的格点：必须强制加油
                n_cost += A;
                n_fuel = K;
            } 
            else if (n_fuel == 0 || (nx == N && ny == N && n_fuel < 0)) {
                // 2. 油用完了，必须增设油库
                n_cost += (A + C);
                n_fuel = K;
            }
            // 3. 正常行驶
            
            // 如果比已知路径更优，则入队
            if (n_fuel >= 0 && dp[nx][ny][n_fuel] > n_cost) {
                dp[nx][ny][n_fuel] = n_cost;
                pq.push({nx, ny, n_fuel, n_cost});
            }

            // 特殊情况处理：在无油库点主动增设油库（即使还有油）
            if (grid[nx][ny] == 0 && n_fuel < K) {
                int alt_cost = n_cost + A + C;
                if (dp[nx][ny][K] > alt_cost) {
                    dp[nx][ny][K] = alt_cost;
                    pq.push({nx, ny, K, alt_cost});
                }
            }
        }
    }

    cout << "从 (1,1) 到 (9,9) 的最小费用为: " << min_total_cost << endl;

    return 0;
}