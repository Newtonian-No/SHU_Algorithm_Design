#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

long long solve() {
    int n;
    long long S;
    
    if (!(cin >> n >> S)) return -1;

    vector<long long> t(n + 1), f(n + 1);
    vector<long long> T(n + 1, 0), F(n + 1, 0);

    // 输入每个作业的时间和费用系数，并计算前缀和
    for (int i = 1; i <= n; ++i) {
        cin >> t[i] >> f[i];
        T[i] = T[i - 1] + t[i];
        F[i] = F[i - 1] + f[i];
    }

    vector<long long> dp(n + 1, 1e18); 
    dp[0] = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            // 状态转移方程
            // S * (F[n] - F[j])：将本次启动对未来所有作业造成的费用提前计算
            long long current_cost = dp[j] + S * (F[n] - F[j]) + T[i] * (F[i] - F[j]);
            
            if (current_cost < dp[i]) {
                dp[i] = current_cost;
            }
        }
    }

    return dp[n];
}

int main() {
    cout << "请输入作业数量n 和 启动时间S: " << endl;
    long long result = solve();
    if (result != -1) {
        cout << "最小总费用为: " << result << endl;
    }

    return 0;
}