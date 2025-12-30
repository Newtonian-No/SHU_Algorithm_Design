#include <iostream>
#include <vector>
using namespace std;

// 回溯法解决01背包问题
void knapsack_backtrack(int n, int c, const vector<int>& weights, const vector<int>& values, vector<int>& dp, vector<bool>& include, int i, int current_weight, int current_value) {
    if (current_weight == c || i == n) { // 已经填满或者已经考虑完所有物品
        if (current_value > dp[c]) { // 更新最大价值
            dp[c] = current_value;
        }
        return;
    }

    // 包含第i个物品
    if (current_weight + weights[i] <= c) {
        include[i] = true;
        knapsack_backtrack(n, c, weights, values, dp, include, i + 1, current_weight + weights[i], current_value + values[i]);
        include[i] = false;
    }

    // 不包含第i个物品
    knapsack_backtrack(n, c, weights, values, dp, include, i + 1, current_weight, current_value);
}

int main() {
    int n = 3; // 物品数量
    int c = 20; // 背包容量
    vector<int> weights = {2, 3, 4}; // 物品重量
    vector<int> values = {10, 15, 20}; // 物品价值

    vector<int> dp(c + 1, 0); // 用于存储最大价值
    vector<bool> include(n, false); // 记录物品是否被包含

    knapsack_backtrack(n, c, weights, values, dp, include, 0, 0, 0);

    cout << "最大价值为: " << dp[c] << endl;

    // 输出选择的物品
    cout << "选择的物品编号（从0开始计数）：";
    for (int i = 0; i < n; i++) {
        if (include[i]) {
            cout << i << " ";
        }
    }
    cout << endl;

    return 0;
}
