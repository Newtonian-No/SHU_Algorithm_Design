#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

// 用于存储中序序列中每个元素的位置，以实现 O(1) 查找。
map<int, int> inor_index_map;

void build_post_order(
    int pre_start, int pre_end,
    int inor_start, int inor_end,
    const vector<int>& pre,
    const vector<int>& inor) 
{
    // 递归终止条件：子序列为空
    if (pre_start > pre_end || inor_start > inor_end) {
        return;
    }

    // 根节点始终是当前前序子序列的第一个元素。
    int root_value = pre[pre_start];

    // 在中序序列中找到根节点的位置
    int root_inor_index = inor_index_map.at(root_value);

    // 计算左子树的长度
    // 长度 = (根节点在中序中的位置) - (中序子序列的起始位置)
    int left_subtree_length = root_inor_index - inor_start;

    // --- 递归调用左右子树 ---

    // a. 递归构建左子树的后序序列 (左 -> ...)
    // 前序左子树范围: [pre_start + 1, pre_start + left_subtree_length]
    // 中序左子树范围: [inor_start, root_inor_index - 1]
    build_post_order(
        pre_start + 1, 
        pre_start + left_subtree_length,
        inor_start, 
        root_inor_index - 1,
        pre, inor);

    // b. 递归构建右子树的后序序列 (... -> 右 -> ...)
    // 前序右子树范围: [pre_start + left_subtree_length + 1, pre_end]
    // 中序右子树范围: [root_inor_index + 1, inor_end]
    build_post_order(
        pre_start + left_subtree_length + 1, 
        pre_end,
        root_inor_index + 1, 
        inor_end,
        pre, inor);

    // 输出根节点
    // 后序遍历：左 -> 右 -> 根
    cout << root_value << " ";
}

void build_pre_order(
    int post_start, int post_end,
    int inor_start, int inor_end,
    const vector<int>& post,
    const vector<int>& inor) 
{
    // 递归终止条件：子序列为空
    if (post_start > post_end || inor_start > inor_end) {
        return;
    }

    // 根节点始终是当前后序子序列的最后一个元素。
    int root_value = post[post_end];

    // 在中序序列中找到根节点的位置
    int root_inor_index = inor_index_map.at(root_value);

    // 计算左子树的长度
    // 长度 = (根节点在中序中的位置) - (中序子序列的起始位置)
    int left_subtree_length = root_inor_index - inor_start;

    // --- 递归调用左右子树 ---

    // 输出根节点
    // 前序遍历：根 -> 左 -> 右 
    cout << root_value << " ";

    // a. 递归构建左子树的前序序列 
    // 后序左子树范围: [post_start, post_start + left_subtree_length - 1]
    // 中序左子树范围: [inor_start, root_inor_index - 1]
    build_pre_order(
        post_start, 
        post_start + left_subtree_length - 1,
        inor_start, 
        root_inor_index - 1,
        post, inor);

    // b. 递归构建右子树的前序序列 
    // 后序右子树范围: [post_start + left_subtree_length, post_end - 1]
    // 中序右子树范围: [root_inor_index + 1, inor_end]
    build_pre_order(
        post_start + left_subtree_length, 
        post_end - 1, 
        root_inor_index + 1, 
        inor_end,
        post, inor);
 
}

// 主函数
int main() {
    // 示例输入：
    // 树结构: 
    //      1
    //     / \
    //    2   3
    //   / \
    //  4   5
    
    // 前序遍历 (根, 左, 右): [1, 2, 4, 5, 3]
    vector<int> pre_order = {1, 2, 4, 5, 3};
    
    // 中序遍历 (左, 根, 右): [4, 2, 5, 1, 3]
    vector<int> in_order = {4, 2, 5, 1, 3};

    // 后序遍历 (左, 右, 根): [4, 5, 2, 3, 1]
    vector<int> post_order = {4, 5, 2, 3, 1};

    int n = pre_order.size();
    if (n == 0) {
        cout << "输入序列为空。" << endl;
        return 0;
    }
    
    // 预处理中序序列，加速查找 (O(n) 预处理, O(1) 查找)
    for (int i = 0; i < n; ++i) {
        inor_index_map[in_order[i]] = i;
    }

    cout << "已知前序序列: ";
    for (int x : pre_order) cout << x << " ";
    cout << endl;
    
    cout << "已知中序序列: ";
    for (int x : in_order) cout << x << " ";
    cout << endl;

    cout << "计算得到的后序序列 (Post-order): ";
    // 递归
    build_post_order(0, n - 1, 0, n - 1, pre_order, in_order);
    cout << endl;

    cout << "计算得到的前序序列 (Pre-order): ";
    build_pre_order(0, n - 1, 0, n - 1, post_order, in_order);
    cout << endl;
    

    printf("仅靠前序和后序无法确定唯一的二叉树结构，除非该树是满二叉树或有其他约束条件。\n");

    return 0;
}