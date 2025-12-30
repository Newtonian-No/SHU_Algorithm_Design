#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

struct Item {
    int id;
    int weight;
    int value;
    double unitValue;
};

struct Node {
    int level;      // 当前处理到第几个物品
    int curWeight;  // 当前重量
    int curValue;   // 当前价值
    double bound;   // 该分支能达到的最高价值上限
};

// 比较函数：按单位价值降序排列
bool compareItems(Item a, Item b) {
    return a.unitValue > b.unitValue;
}

// 限界函数：计算当前节点下可能获得的最高价值（使用贪心算法预测）
double calculateBound(Node u, int n, int W, const vector<Item>& items) {
    if (u.curWeight >= W) return 0;

    double bound = u.curValue;
    int totalWeight = u.curWeight;
    int i = u.level + 1;

    // 尽力装入物品
    while (i < n && totalWeight + items[i].weight <= W) {
        totalWeight += items[i].weight;
        bound += items[i].value;
        i++;
    }

    // 装入最后一个物品的一部分（切分）
    if (i < n) {
        bound += (W - totalWeight) * items[i].unitValue;
    }

    return bound;
}

int solveKnapsack(int W, vector<Item>& items) {
    int n = items.size();
    sort(items.begin(), items.end(), compareItems);

    stack<Node> s;
    Node u, v;

    // 初始根节点
    u.level = -1;
    u.curWeight = 0;
    u.curValue = 0;
    u.bound = calculateBound(u, n, W, items);
    s.push(u);

    int maxProfit = 0;

    while (!s.empty()) {
        u = s.top();
        s.pop();

        // 如果当前节点的潜力还不如已找到的最优解，剪枝
        if (u.bound <= maxProfit || u.level == n - 1) continue;

        v.level = u.level + 1;

        // 1. 选择装入第 v.level 个物品
        v.curWeight = u.curWeight + items[v.level].weight;
        v.curValue = u.curValue + items[v.level].value;

        if (v.curWeight <= W) {
            if (v.curValue > maxProfit) maxProfit = v.curValue;
            v.bound = calculateBound(v, n, W, items);
            if (v.bound > maxProfit) s.push(v);
        }

        // 2. 选择不装入第 v.level 个物品
        v.curWeight = u.curWeight;
        v.curValue = u.curValue;
        v.bound = calculateBound(v, n, W, items);
        
        if (v.bound > maxProfit) {
            s.push(v);
        }
    }

    return maxProfit;
}

int main() {
    int W = 10; // 背包容量
    vector<Item> items = {
        {1, 2, 40, 20.0},
        {2, 5, 30, 6.0},
        {3, 10, 50, 5.0},
        {4, 5, 10, 2.0}
    };

    cout << "最大价值为: " << solveKnapsack(W, items) << endl;

    return 0;
}