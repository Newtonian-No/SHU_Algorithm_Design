//注意，这里题目只要求写分治法的代码，但我用ai把2个乘积算法和其他的函数补全了
//只写分治法的话还是很简单的
//但数论部分很难，因为都没学TAT


#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

// 定义模数 P (必须是素数，且 P-1 含有足够大的 2 的幂因子)
const long long MOD = 998244353;
// 原根 G
const long long G = 3;

// 快速幂 a^b % MOD
long long power(long long a, long long b) {
    long long res = 1;
    a %= MOD;
    while (b > 0) {
        if (b & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return res;
}

// 模逆元
long long inv(long long a) {
    return power(a, MOD - 2);
}

// 核心：数论变换 (NTT)
// type: 1 for forward transform, -1 for inverse transform
void NTT(vector<long long>& a, int type) {
    int n = a.size();
    vector<int> rev(n);
    // 1. Bit-reversal permutation
    for (int i = 0; i < n; ++i) {
        rev[i] = (rev[i >> 1] >> 1) | ((i & 1) ? (n >> 1) : 0);
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    }

    // 2. Main NTT calculation
    for (int len = 2; len <= n; len <<= 1) {
        long long wn = power(G, (MOD - 1) / len);
        if (type == -1) wn = inv(wn);
        int half = len >> 1;

        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; ++j) {
                long long u = a[i + j];
                long long v = (a[i + j + half] * w) % MOD;

                a[i + j] = (u + v) % MOD;
                a[i + j + half] = (u - v + MOD) % MOD;

                w = (w * wn) % MOD;
            }
        }
    }

    // 3. Scale down for inverse transform
    if (type == -1) {
        long long n_inv = inv(n);
        for (int i = 0; i < n; ++i) {
            a[i] = (a[i] * n_inv) % MOD;
        }
    }
}

// 多项式乘法 (工具 B): O(i log i)
vector<long long> PolyMultiply(vector<long long> A, vector<long long> B) {
    int degree_sum = A.size() + B.size() - 2;
    if (degree_sum < 0) return {};

    // 找到大于等于 degree_sum+1 的最小 2 的幂
    int n = 1;
    while (n <= degree_sum) n <<= 1;

    // 补零到长度 n
    A.resize(n, 0);
    B.resize(n, 0);

    // 1. 变换到点值表示
    NTT(A, 1);
    NTT(B, 1);

    // 2. 点值相乘
    for (int i = 0; i < n; ++i) {
        A[i] = (A[i] * B[i]) % MOD;
    }

    // 3. 逆变换回系数表示
    NTT(A, -1);

    // 裁剪到正确的次数 (degree_sum + 1 个系数)
    A.resize(degree_sum + 1);
    return A;
}

// 分治法计算 Pi(x) = Prod (x - n_i)
// L: 左边界索引, R: 右边界索引
// n_i 是根的列表
vector<long long> DivideAndConquer_Pi(const vector<long long>& roots, int L, int R) {
    // 边界条件 1: 只剩一个根
    if (L == R) {
        // 返回多项式 (x - n_L) = [-n_L, 1]
        // 注意：多项式用 [a0, a1, a2, ...] 表示
        vector<long long> poly = {(MOD - roots[L]) % MOD, 1};
        return poly;
    }

    // 分解
    int mid = L + (R - L) / 2;

    // 递归计算 Pi_L(x) 和 Pi_R(x)
    vector<long long> Pi_L = DivideAndConquer_Pi(roots, L, mid);
    vector<long long> Pi_R = DivideAndConquer_Pi(roots, mid + 1, R);

    // 合并 (利用 PolyMultiply，复杂度 O(i log i))
    return PolyMultiply(Pi_L, Pi_R);
}

// 主函数
int main() {
    // 假设 d=4
    int d = 4;

    // P(x) = 2 + 3x + 5x^2 + 7x^3 + 11x^4
    // P(x) 的系数，从小到大：a0, a1, ..., ad
    // 注意：这里d次多项式应该有 d+1 个系数
    // 题目中 n_1 到 n_d 有 d 个点，所以 P(x) 应该是 d 次多项式
    vector<long long> P_coeffs = {2, 3, 5, 7, 11}; // d=4, ad=11

    if (P_coeffs.size() != d + 1) {
        cerr << "Error: P(x) coefficients size mismatch." << endl;
        return 1;
    }

    long long a_d = P_coeffs.back(); // 最高次项系数

    // 给定的 d 个点 n_1, n_2, ..., n_d
    vector<long long> roots = {1, 2, 3, 4}; // n1=1, n2=2, n3=3, n4=4

    if (roots.size() != d) {
        cerr << "Error: Number of roots mismatch." << endl;
        return 1;
    }

    // 1. 计算 Pi(x) = Prod (x - n_i) 的系数
    vector<long long> Pi_coeffs = DivideAndConquer_Pi(roots, 0, d - 1);

    // Pi(x) 也是 d 次多项式，有 d+1 个系数
    if (Pi_coeffs.size() != d + 1) {
        // 理论上不会发生，除非 d=0
        cerr << "Pi_coeffs size error." << endl; 
        return 1;
    }

    // 2. 计算常数 C = 1 - a_d
    long long C = (1 - a_d + MOD) % MOD;

    // 3. 计算 R(x) = P(x) + C * Pi(x)
    vector<long long> R_coeffs(d + 1);
    for (int i = 0; i <= d; ++i) {
        // C * Pi_coeffs[i]
        long long term_pi = (C * Pi_coeffs[i]) % MOD;
        
        // P_coeffs[i] + term_pi
        R_coeffs[i] = (P_coeffs[i] + term_pi) % MOD;
    }

    // 输出结果 R(x) 的系数
    cout << "R(x) 的系数 [a0, a1, ..., ad] 为:" << endl;
    for (int i = 0; i < R_coeffs.size(); ++i) {
        cout << "a" << i << ": " << R_coeffs[i] << (i == d ? "" : ", ");
    }
    cout << endl;
    
    // 验证最高次项系数 R_coeffs[d]
    // R_coeffs[d] = P_coeffs[d] + C * Pi_coeffs[d]
    // Pi_coeffs[d] (Pi(x)的最高次项系数) 必定为 1
    // R_coeffs[d] = a_d + (1 - a_d) * 1 = 1
    cout << "最高次项系数 a" << d << " (应为 1): " << R_coeffs.back() << endl;

    return 0;
}