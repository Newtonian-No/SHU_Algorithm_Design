#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;
const int INF = 1e9;

int main(){
    int n = 5;
    vector<vector<int>> price(n + 1, vector<int>(n + 1, INF));

    price[1][2] = 3; price[1][3] = 7; price[1][4] = 8; price[1][5] = 9;
    price[2][3] = 2; price[2][4] = 5; price[2][5] = 6;
    price[3][4] = 3; price[3][5] = 3;
    price[4][5] = 2;

    vector<int> dp(n + 1, INF);

    // 初始化
    dp[1] = 0;

    // 状态转移
    for (int i = 2; i <= n; ++i) {
        for (int j = 1; j < i; ++j) {
            if (price[j][i] != INF) {
                dp[i] = min(dp[i], dp[j] + price[j][i]);
            }
        }
    }
    cout << "到达码头 " << n << " 的最小租金总和是: " << dp[n] << endl;
    return 0;
}