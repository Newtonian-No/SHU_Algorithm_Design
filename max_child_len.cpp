/*
问题描述与实验目的：

序列Z=<B，C，D，B>是序列X=<A，B，C，B，D，A，B>的子序列，相应的递增下标序列为<2，3，5，7>。

一般地，给定一个序列X=<x1,x2,…,xm>，则另一个序列Z=<z1,z2,…,zk>是X的子序列，是指存在一个严格递增的下标序列〈i1,i2,…,ik〉使得对于所有j=1,2,…,k使Z中第j个元素zj与X中第ij个元素相同。

给定2个序列X和Y，当另一序列Z既是X的子序列又是Y的子序列时，称Z是序列X和Y的公共子序列。

你的任务是：给定2个序列X、Y，求X和Y的最长公共子序列Z。

输入

输入文件中的第1行是一个正整数T，（0<T<=10），表示有T组测试数据。接下来是每组测试数据的描述，每组测试数据有3行。

测试数据的第1行有2个正整数m、n，中间用一个空格隔开，（0<m，n<50）；第2、3行是长度分别为m、n的2个序列X和Y，每个序列的元素间用一个空格隔开。序列中每个元素由字母、数字等构成。

输入直到文件结束。

输出

对输入中的每组测试数据，输出2行。先在一行上输出“Case #”，其中“#”是测试数据的组号（从1开始），再在第2行上输出这2个序列X、Y的最长公共子序列Z的长度及子序列Z（至少一个）。
*/
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;


string LCS(const string& text1, const string& text2) {
    int m = text1.length();
    int n = text2.length();

    // 1. 定义和初始化 DP 矩阵
    // DP[i][j] 存储 text1[0..i-1] 和 text2[0..j-1] 的 LCS 长度
    // 矩阵大小为 (m+1) x (n+1)
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // 2. 填充 DP 矩阵（计算 LCS 长度）
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            
            // 状态转移方程：
            if (text1[i - 1] == text2[j - 1]) {
                // 情况 1: 字符匹配
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                // 情况 2: 字符不匹配
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // 3. 回溯构造 LCS 序列
    
    // 最终 LCS 的长度
    int lcs_length = dp[m][n];
    if (lcs_length == 0) {
        return ""; // 如果长度为 0，直接返回空串
    }

    string lcs_result = "";
    lcs_result.reserve(lcs_length); // 预分配空间，优化性能
    
    int i = m;
    int j = n;

    while (i > 0 && j > 0) {
        if (text1[i - 1] == text2[j - 1]) {
            // 字符匹配：找到了一个公共字符
            lcs_result.push_back(text1[i - 1]); // 添加到结果中
            i--; // 向左上角移动
            j--;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            // LCS 来自于 text1[0..i-2] 和 text2[0..j-1]
            // 向上移动 (忽略 text1[i-1])
            i--;
        } else {
            // LCS 来自于 text1[0..i-1] 和 text2[0..j-2]
            // 向左移动 (忽略 text2[j-1])
            j--;
        }
    }
    
    // 回溯是从后往前构造的，需要反转
    reverse(lcs_result.begin(), lcs_result.end());

    return lcs_result;
}

int main() {
    string S1 = "ABCBDAB";
    string S2 = "BDCABA";

    string lcs = LCS(S1, S2);

    cout << "序列 1: " << S1 << endl;
    cout << "序列 2: " << S2 << endl;
    cout << "最长公共子序列 (LCS) 长度: " << lcs.length() << endl;
    cout << "最长公共子序列 (LCS): " << lcs << endl;

    return 0;
}