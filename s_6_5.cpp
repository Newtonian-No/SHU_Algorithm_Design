#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n;
int p[20][20]; // 男运动员优势矩阵
int q[20][20]; // 女运动员优势矩阵
int c[20][20]; // 综合优势矩阵 C[i][j] = p[i][j] * q[j][i]
bool used[20]; // 记录女运动员是否已被配对
int best_sum = 0; // 记录最大优势总和


void backtrack(int male_idx, int current_sum) {
    // 递归边界：所有男运动员都已配对完毕
    if (male_idx == n) {
        if (current_sum > best_sum) {
            best_sum = current_sum;
        }
        return;
    }

    // 尝试为当前的男运动员 male_idx 匹配每一个女运动员 j
    for (int j = 0; j < n; ++j) {
        if (!used[j]) {
            // 标记女运动员 j 已被占用
            used[j] = true;
            
            // 递归进入下一层，为下一个男运动员匹配
            backtrack(male_idx + 1, current_sum + c[male_idx][j]);
            
            // 回溯：恢复现场，以便进行下一次尝试
            used[j] = false;
        }
    }
}

int main() {
    // 输入处理
    cout << "请输入运动员人数 n: ";
    if (!(cin >> n)) return 0;

    cout << "请输入男运动员优势矩阵 P (" << n << "x" << n << "):" << endl;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> p[i][j];

    cout << "请输入女运动员优势矩阵 Q (" << n << "x" << n << "):" << endl;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> q[i][j];

    // 预计算综合优势矩阵：男i和女j配对的总贡献
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            c[i][j] = p[i][j] * q[j][i];
        }
    }

    // 初始化并开始回溯
    for (int i = 0; i < n; ++i) used[i] = false;
    backtrack(0, 0);

    cout << "---" << endl;
    cout << "最大竞争优势总和为: " << best_sum << endl;

    return 0;
}