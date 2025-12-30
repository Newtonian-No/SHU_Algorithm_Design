#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    int n = 7;
    vector<int> weights = {2, 3, 4, 5, 9, 7, 8};
    vector<int> volumes = {1, 2, 3, 4, 5, 6, 7};
    vector<int> values = {10, 15, 20, 25, 30, 35, 40};
    int c = 20;
    int d = 15;

    int value = 0;

    // dp[j][k] 表示重量不超过 j，体积不超过 k 时的最大价值
    vector<vector<int>> dp(c + 1, vector<int>(d + 1, 0));

    for (int i = 0; i < n; i++) {
        //确保计算 dp[j] 时用的是上一轮物品的结果
        for (int j = c; j >= weights[i]; j--) {
            for (int k = d; k >= volumes[i]; k--) {
                // 如果当前物品能放下，比较：
                // 1. 不放当前物品：dp[j][k]
                // 2. 放入当前物品：dp[j - weight][k - volume] + value
                dp[j][k] = max(dp[j][k], dp[j - weights[i]][k - volumes[i]] + values[i]);
            }
        }
    }
    
    cout << dp[c][d] << endl;
    return 0;
}