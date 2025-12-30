#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

void solve() {
    ifstream infile("input.txt");
    ofstream outfile("output.txt");

    int n;
    if (!(infile >> n)) return;

    // 1. 特殊情况处理
    if (n <= 2) {
        outfile << n << endl;
        return;
    }

    // 2. 贪心拆分：从2开始尽可能拆出连续自然数
    vector<int> factors;
    int current = 2;
    int sum = 0;
    while (sum + current <= n) {
        factors.push_back(current);
        sum += current;
        current++;
    }

    // 3. 分配余数
    int remainder = n - sum;
    int size = factors.size();

    // 从后往前，循环给每个因子加1，直到余数为0
    // 这样做能保证因子依然互不相同，且乘积最大
    for (int i = size - 1; remainder > 0; i--) {
        factors[i]++;
        remainder--;
        // 如果分配到最前面还没分完，就重新从最后面开始分
        if (i == 0 && remainder > 0) {
            i = size; // 下一次循环会执行 i-- 变成 size-1
        }
    }

    // 4. 计算最大乘积并输出
    long long maxProduct = 1;
    for (int f : factors) {
        maxProduct *= f;
    }

    outfile << maxProduct << endl;

    infile.close();
    outfile.close();
}

int main() {
    solve();
    return 0;
}