/*
问题描述与实验目的

有n个集装箱要装上2艘载重量分别为c1和c2的轮船，其中第i个集装箱的重量为wi，要求确定是否有一个合理的装载方案可将这个集装箱装上这2艘轮船。如果有，找出一种装载方案。

注意，在满足的条件下才可能将这个集装箱装上这2艘轮船。
*/

#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

class LoadingProblem {
private:
    int n;              // 集装箱数量
    double c1;          // 第一艘船载重
    double c2;          // 第二艘船载重
    vector<double> w;   // 集装箱重量数组
    
    double current_w;   // 当前第一艘船的装载重量
    double best_w;      // 当前第一艘船的最优装载重量
    double remaining_w; // 剩余未处理集装箱的总重量
    
    vector<int> current_path; // 当前路径记录 (1表示装入c1, 0表示不装)
    vector<int> best_path;    // 最优路径记录

public:
    LoadingProblem(int num, double cap1, double cap2, vector<double> weights) {
        n = num;
        c1 = cap1;
        c2 = cap2;
        w = weights;
        current_w = 0;
        best_w = 0;
        // 初始化剩余重量为所有集装箱总重
        remaining_w = accumulate(w.begin(), w.end(), 0.0);
        
        current_path.resize(n);
        best_path.resize(n);
    }

    // 核心回溯函数
    void dfs(int i) {
        // 到达叶子节点 (处理完所有集装箱)
        if (i >= n) {
            if (current_w > best_w) {
                best_w = current_w;
                best_path = current_path; // 更新最优解路径
            }
            return;
        }

        // 剩余重量更新（进入下一层前减去当前物品重量）
        remaining_w -= w[i];

        // --- 左子树：尝试将集装箱 i 装入第一艘船 (c1) ---
        if (current_w + w[i] <= c1) {
            current_w += w[i];
            current_path[i] = 1; // 标记装入
            
            dfs(i + 1);
            
            // 回溯（恢复现场）
            current_w -= w[i];
        }

        // --- 右子树：不将集装箱 i 装入第一艘船 ---
        // 剪枝：只有当 (当前重量 + 剩余所有重量 > 当前已知最优解) 时才搜索右子树
        if (current_w + remaining_w > best_w) {
            current_path[i] = 0; // 标记不装入
            dfs(i + 1);
        }

        // 恢复剩余重量变量（回溯）
        remaining_w += w[i];
    }

    void solve() {
        double total_sum = accumulate(w.begin(), w.end(), 0.0);

        // 预先判断：如果总重超过两船总容量，直接无解
        if (total_sum > c1 + c2) {
            cout << "【失败】集装箱总重超过了两艘船的总载重量，无法装载。" << endl;
            return;
        }

        // 开始回溯搜索
        dfs(0);

        // 计算第二艘船需要的载重
        double weight_for_c2 = total_sum - best_w;

        // 判断第二艘船是否装得下
        if (weight_for_c2 <= c2) {
            cout << "【成功】找到合理的装载方案！" << endl;
            cout << "--------------------------------" << endl;
            cout << "第一艘船 (容量 " << c1 << ") 装载重量: " << best_w << endl;
            cout << "包含集装箱编号(索引): ";
            for (int i = 0; i < n; i++) {
                if (best_path[i] == 1) cout << i + 1 << " "; // 也就是 w[i]
            }
            cout << endl << endl;

            cout << "第二艘船 (容量 " << c2 << ") 装载重量: " << weight_for_c2 << endl;
            cout << "包含集装箱编号(索引): ";
            for (int i = 0; i < n; i++) {
                if (best_path[i] == 0) cout << i + 1 << " ";
            }
            cout << endl;
        } else {
            cout << "【失败】第一艘船最优装载后，剩余集装箱无法装入第二艘船。" << endl;
            cout << "剩余重量: " << weight_for_c2 << ", 第二艘船容量: " << c2 << endl;
        }
    }
};

int main() {
    int n = 3;
    double c1 = 50;
    double c2 = 50;
    vector<double> w = {10, 40, 40};

    cout << "请输入集装箱数量 n: "; cin >> n;
    cout << "请输入两船载重 c1 c2: "; cin >> c1 >> c2;
    w.resize(n);
    cout << "请输入各个集装箱重量: ";
    for(int i=0; i<n; i++) cin >> w[i];
    

    LoadingProblem lp(n, c1, c2, w);
    lp.solve();

    return 0;
}