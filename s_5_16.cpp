#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int n;          // 给定正整数的个数
int m;          // 目标整数
vector<int> a;  // 存放输入的 n 个正整数
vector<bool> used; // 标记数字是否已被使用
int min_count = INT_MAX; // 记录最少需要的数字个数

void backtrack(long long current_val, int count) {
    // 1. 剪枝：如果当前步数已经超过或等于已找到的最小值，没必要继续搜
    if (count >= min_count) {
        return;
    }

    // 2. 终止条件：如果当前结果等于目标值 m
    if (current_val == m) {
        min_count = count;
        return;
    }

    // 3. 如果所有数字都用完了，返回
    if (count == n) {
        return;
    }

    // 4. 遍历剩下的数字，尝试四种运算
    for (int i = 0; i < n; i++) {
        if (!used[i]) {
            used[i] = true;
            int next_num = a[i];

            // 加法
            backtrack(current_val + next_num, count + 1);
            
            // 减法
            backtrack(current_val - next_num, count + 1);
            
            // 乘法
            backtrack(current_val * next_num, count + 1);
            
            // 除法
            if (next_num != 0 && current_val % next_num == 0) {
                backtrack(current_val / next_num, count + 1);
            }

            // 回溯
            used[i] = false;
        }
    }
}

int main() {
    cout << "请输入数字个数 n 和目标值 m: ";
    if (!(cin >> n >> m)) return 0;

    a.resize(n);
    used.assign(n, false);

    cout << "请输入 " << n << " 个正整数: ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // 初始状态：第一个数字不需要运算符，直接作为起始值
    for (int i = 0; i < n; i++) {
        used[i] = true;
        backtrack(a[i], 1);
        used[i] = false;
    }

    if (min_count == INT_MAX) {
        cout << "无解" << endl;
    } else {
        cout << "产生 " << m << " 的最少运算次数（数字个数）为: " << min_count << endl;
    }

    return 0;
}