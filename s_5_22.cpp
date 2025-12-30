#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// 定义物品结构
struct Item {
    int id;
    double w; 
    double v; 
    double ratio; // 单位重量价值
};

// 按单位价值降序排列
bool compareItems(Item a, Item b) {
    return a.ratio > b.ratio;
}

int n;          // 物品数量
double C;       // 背包容量
vector<Item> items;
double cw = 0;  // 当前重量
double cv = 0;  // 当前价值
double bestV = 0; // 当前最优价值

// 上界函数：计算当前节点下可能达到的价值上限
double Bound(int i) {
    double leftW = C - cw;
    double b = cv;
    // 尽力装入后续物品
    while (i < n && items[i].w <= leftW) {
        leftW -= items[i].w;
        b += items[i].v;
        i++;
    }
    // 装满剩余空间（允许装入部分物品以计算上限）
    if (i < n) {
        b += items[i].ratio * leftW;
    }
    return b;
}

// 回溯搜索
void Backtrack(int i) {
    // 到达叶子节点
    if (i >= n) {
        if (cv > bestV) bestV = cv;
        return;
    }

    // --- 尝试左子树：装入物品 i ---
    if (cw + items[i].w <= C) {
        cw += items[i].w;
        cv += items[i].v;
        Backtrack(i + 1);
        cw -= items[i].w;
        cv -= items[i].v;
    }

    // --- 尝试右子树：不装入物品 i ---
    // 只有当可能的最大收益大于当前最优收益时，才进入右子树搜索
    if (Bound(i + 1) > bestV) {
        Backtrack(i + 1);
    }
}

int main() {
    if (!(cin >> n >> C)) return 0;

    vector<double> weights(n), values(n);
    for (int i = 0; i < n; i++) cin >> weights[i];

    for (int i = 0; i < n; i++) {
        if (!(cin >> values[i])) {
            values[i] = weights[i];
        }
    }

    // 初始化并排序
    for (int i = 0; i < n; i++) {
        items.push_back({i, weights[i], values[i], values[i] / weights[i]});
    }
    sort(items.begin(), items.end(), compareItems);

    // 开始回溯
    Backtrack(0);

    cout << "最大价值为: " << bestV << endl;

    return 0;
}