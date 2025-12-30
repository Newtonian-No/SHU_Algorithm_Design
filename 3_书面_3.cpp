#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    // 物品数据
    int weights[] = {3, 2, 4}; 
    int values[] = {3, 5, 4};  
    int n = 3;                 
    int capacity = 10;         

    vector<int> dp(capacity + 1, 0);

    for (int i = 0; i < n; i++) {
        for (int j = capacity; j >= weights[i]; j--) {
            // 状态转移
            dp[j] = max(dp[j], dp[j - weights[i]] + values[i]);
        }
    }

    cout << "最大价值为: " << dp[capacity] << endl;

    return 0;
}