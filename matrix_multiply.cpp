/*
给定n个矩阵A1，A2，…，An，其中，Ai与Aj+1是可乘的，i=1，2，…，n-l。

你的任务是要确定矩阵连乘的运算次序，使计算这n个矩阵的连乘积A1A2…An时总的元素乘法次数达到最少。

例如：3个矩阵A1，A2，A3，阶分别为10×100、100×5、5×50，计算连乘积A1A2A3时按（A1A2）A3所需的元素乘法次数达到最少，为7500次。

测试数据有若干组，每组测试数据有2行。

每组测试数据的第1行是一个整数n，（0<n<20），第2行是n+1个正整数p0、p1、p2、…、pn，这些整数不超过100，相邻两个整数之间空一格，他们表示n个矩阵A1，A2，…，An，的阶pi-1´pi，i=1，2，…，n。

输入直到文件结束。

对输入中的每组测试数据，输出2行。先在一行上输出“Case #”，其中“#”是测试数据的组号（从1开始），再在第2行上输出计算这n个矩阵的连乘积A1A2…An时最少的总的元素乘法次数，再空一格，接着在同一行上输出矩阵连乘的添括号形式。

注意：最外层括号应去掉。
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <string>

using namespace std;
vector<vector<long long>> m;
vector<vector<int>> s;

void matrixChainOrder(const vector<int>& p, int n) {
    
    m.assign(n + 1, vector<long long>(n + 1, 0));
    s.assign(n + 1, vector<int>(n + 1, 0));

    for (int l = 2; l <= n; ++l) {
        for (int i = 1; i <= n - l + 1; ++i) {
            int j = i + l - 1;
            m[i][j] = LLONG_MAX;
            for (int k = i; k < j; ++k) {
                long long q = m[i][k] + m[k+1][j] + (long long)p[i-1] * p[k] * p[j];
                if (q < m[i][j]) {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }
}

string getOptimalParens(int i, int j) {
    if (i == j) {
        return "A" + to_string(i);
    } else {
        int k = s[i][j];
        
        string left = getOptimalParens(i, k);
        string right = getOptimalParens(k + 1, j);

        return "(" + left + right + ")";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    int caseNum = 1;
    while (cin >> n) {
        vector<int> p(n + 1);

        for (int i = 0; i <= n; ++i) {
            cin >> p[i];
        }

        matrixChainOrder(p, n);

        string optimalParens = getOptimalParens(1, n);

        cout << "Case #" << caseNum << endl;

        cout << m[1][n] << " ";

        if (optimalParens.length() >= 2) {
            cout << optimalParens.substr(1, optimalParens.length() - 2) << endl;
        } else {
             cout << optimalParens << endl;
        }
        
        caseNum++;
    }

    return 0;
}
/*
算法设计：使用动态规划求解矩阵连乘的最优解。
首先，定义一个二维数组m，其中m[i][j]表示矩阵Ai到Aj的连乘的最小乘法次数。
然后，定义另一个二维数组s，其中s[i][j]表示在计算Ai到Aj的连乘时，最优的分割点k。
接下来，使用动态规划填充这两个数组。对于每个长度l从2到n，遍历所有可能的起始点i和终止点j，并计算在每个可能的分割点k处的乘法次数。
选择最小的乘法次数，并记录分割点k。
     
算法的时间复杂度为O(n^3)，空间复杂度为O(n^2)。
*/
