#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <float.h>

using namespace std;

int n;
double min_len = DBL_MAX;
vector<double> r;      // 存储输入的半径
vector<double> x;      // 存储当前排列下各圆心的x坐标
vector<double> current_r; // 当前正在尝试的半径排列

// 计算第 t 个圆在当前排列下的圆心横坐标
double get_center_x(int t) {
    double max_x = 0;
    for (int j = 1; j < t; ++j) {
        // 计算当前圆与前面每一个圆相切时的x坐标，取最大值防止重叠
        double tmp_x = x[j] + 2.0 * sqrt(current_r[t] * current_r[j]);
        if (tmp_x > max_x) max_x = tmp_x;
    }
    return max_x;
}

// 计算当前排列的总长度
void compute_total_length() {
    double low = 0, high = 0;
    for (int i = 1; i <= n; ++i) {
        if (x[i] - current_r[i] < low) low = x[i] - current_r[i];
        if (x[i] + current_r[i] > high) high = x[i] + current_r[i];
    }
    if (high - low < min_len) min_len = high - low;
}

void backtrack(int t) {
    if (t > n) {
        compute_total_length();
        return;
    }

    for (int i = t; i <= n; ++i) {
        swap(current_r[t], current_r[i]); // 全排列尝试
        
        double centerX = get_center_x(t);
        // 简单的剪枝：如果当前圆心距离已经超过最小长度，不再往下搜
        if (centerX < min_len) { 
            x[t] = centerX;
            backtrack(t + 1);
        }
        
        swap(current_r[t], current_r[i]); // 恢复现场
    }
}

int main() {
    cout << "请输入圆的个数 n: ";
    cin >> n;
    r.resize(n + 1);
    x.resize(n + 1);
    current_r.resize(n + 1);

    cout << "请输入各圆的半径: ";
    for (int i = 1; i <= n; ++i) {
        cin >> r[i];
        current_r[i] = r[i];
    }

    backtrack(1);

    cout << "最小圆排列长度为: " << min_len << endl;

    return 0;
}