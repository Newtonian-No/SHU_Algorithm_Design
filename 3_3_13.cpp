#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

long long get_value(const string& A, int start, int end) {
    long long val = 0;
    for (int i = start - 1; i < end; ++i) {
        val = val * 10 + (A[i] - '0');
    }
    return val;
}

// 最大 k 乘积问题
long long max_k_product(const string& A, int K) {
    int N = A.length();

    vector<vector<long long>> DP(N + 1, vector<long long>(K + 1, 0));
    for (int i = 1; i <= N; ++i) {

        DP[i][1] = get_value(A, 1, i);
    }

    //状态转移
    for (int k = 2; k <= K; ++k) { 
        for (int i = k; i <= N; ++i) {
            for (int j = k - 1; j < i; ++j) {
                long long current_factor = get_value(A, j + 1, i);
                long long previous_max = DP[j][k - 1];
                long long new_product = previous_max * current_factor;
                // 更新 DP[i][k]
                if (new_product > DP[i][k]) {
                    DP[i][k] = new_product;
                }
            }
        }
    }

    return DP[N][K];
}


int main() {
    string A = "12345";
    int K = 2;
    cout << "最大乘积: " << max_k_product(A, K) << endl; 
    A = "3121";
    K = 3; 
    cout << "最大乘积: " << max_k_product(A, K) << endl; 
    A = "9876543210";
    K = 3;
    cout << "最大乘积: " << max_k_product(A, K) << endl;
    return 0;
}
