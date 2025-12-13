/*
问题描述与实验目的：

给定n个字母（或字）在文档中出现的频率序列X=<x1,x2,…,xn>，求出这n个字母的Huffman编码。为方便起见，以下将频率用字母出现的次数（或称权值）w1,w2,…,wn代替。

输入

输入文件中的开始行上有一个整数T，（0<T<=20），表示有T组测试数据。

接下来是T行测试数据的描述，每组测试数据有2行。测试数据的第1行上是一个正整数n，（n<50），表示序列的长度。第2行是n个字母出现的权值序列w1,w2,…,wn，它们均为正整数，相邻的两个整数之间用空格隔开。

输入直到文件结束。

输出

对输入中的每组有n个权值的数据，应输出n+1行：先在一行上输出“Case #”，其中“#”是测试数据的组号（从1开始）；接下来输出n行，其第1行到第n行上依次输出第i个字母出现的次数和相应的Huffman编码，格式如下：

wi Huffman编码。

每组测试数据对应的输出最后结束时加一个空行，以便区分。

为保证Huffman编码的唯一性，在构造Huffman树的过程中，我们约定：

1．左儿子标记为0，右儿子标记为1；

2．左儿子的权值>=右儿子的权值；

3．相同权值w的两个字母x、y，先输入权值的字母x的Huffman编码长度不超过后输入权值的字母y的Huffman编码长度。

4．合并两个节点后新的权值应从右到左搜索、插入到相应的位置
*/

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

// 节点结构定义
struct Node {
    int weight;       // 节点的权值
    string character; // 叶子节点存储原始索引（作为字符串）
    Node* left;       // 左孩子指针
    Node* right;      // 右孩子指针

    Node(int w, string ch = "") : weight(w), character(ch), left(nullptr), right(nullptr) {}
};

// 原始数据结构：用于保持原始输入顺序和存储最终编码
struct DataItem {
    int original_index; // 原始输入顺序（1到n）
    int weight;         // 原始权值
    string huffman_code; // 最终的编码
};

// 最小堆
struct CompareNode {
    // 定义为 > 号，因为 priority_queue 默认是最大堆，使用 > 号实现最小堆
    bool operator()(Node* a, Node* b) {
        if (a->weight != b->weight) {
            // 优先选择权值小的（标准贪心选择）
            return a->weight > b->weight; 
        } 
        // 权值相同时，遵循约束 4 的精神（新的、合并的节点应在右侧/后处理），
        // 合并时的约束 2 (左权值 >= 右权值) 来保证唯一性。
        return false; // 保持稳定，让合并时的逻辑控制左右
    }
};

// 递归函数：生成编码
void generateCodes(Node* root, string code, vector<DataItem>& results) {
    if (!root) return;

    if (root->left == nullptr && root->right == nullptr) {
        // 达到叶子节点，叶子节点的 character 存储的是原始索引的字符串
        int index = stoi(root->character); 
        for (auto& item : results) {
            if (item.original_index == index) {
                item.huffman_code = code;
                return;
            }
        }
        return;
    }

    // 约束 1: 左儿子标记为 0，右儿子标记为 1
    // 递归左子树 (0)
    generateCodes(root->left, code + "0", results); 
    // 递归右子树 (1)
    generateCodes(root->right, code + "1", results);
}

// 释放内存
void deleteTree(Node* root) {
    if (root) {
        deleteTree(root->left);
        deleteTree(root->right);
        delete root;
    }
}

void solve() {
    int T;
    if (!(cin >> T)) return;

    for (int case_num = 1; case_num <= T; ++case_num) {
        int n;
        if (!(cin >> n)) break;

        vector<DataItem> initial_data(n);
        priority_queue<Node*, vector<Node*>, CompareNode> minHeap;
        
        // 读取输入并初始化数据结构
        for (int i = 0; i < n; ++i) {
            int w;
            cin >> w;
            
            initial_data[i] = {i + 1, w, ""}; // 索引从 1 开始
            
            // 初始叶子节点，character 存储其原始索引
            minHeap.push(new Node(w, to_string(i + 1)));
        }

        // 构造哈夫曼树
        while (minHeap.size() > 1) {
            Node* A = minHeap.top(); minHeap.pop(); // 权值最小
            Node* B = minHeap.top(); minHeap.pop(); // 权值次小

            // 新父节点 P 的权值
            int new_weight = A->weight + B->weight;

            // 遵循约束 2: 左儿子的权值 >= 右儿子的权值
            Node* left_child = nullptr;
            Node* right_child = nullptr;

            if (A->weight >= B->weight) {
                left_child = A;
                right_child = B;
            } else {
                left_child = B;
                right_child = A;
            }
            
            // 创建新的父节点（非叶子节点，character为空）
            Node* P = new Node(new_weight);
            P->left = left_child;
            P->right = right_child;

            minHeap.push(P);
        }

        // 获取根节点
        Node* root = minHeap.top();
        minHeap.pop();

        // 生成编码
        generateCodes(root, "", initial_data);

        // 输出结果
        cout << "Case #" << case_num << endl;
        
        // 按照原始输入顺序输出
        for (const auto& item : initial_data) {
            cout << item.weight << " " << item.huffman_code << endl;
        }
        
        cout << endl; // 满足输出要求：每组测试数据对应的输出最后结束时加一个空行

        // 释放内存
        deleteTree(root);
    }
}

int main() {
    // 提高 I/O 效率
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();

    return 0;
}