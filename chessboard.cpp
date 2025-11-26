/*
问题描述与实验目的：

设n=2k（k≥0）。在一个n×n个方格组成的棋盘中，恰有1个方格与其他方格不同，称该方格为特殊方格。显然，特殊方格在棋盘中可能出现的位置有4k种，因而有n2种不同的棋盘，下图所示是k=2，n=4时16种棋盘中的一个。

棋盘覆盖问题要求用下图所示的4种不同形状的L型骨牌覆盖给定棋盘上除特殊方格以外的所有方格，且任何2个L型骨牌不得重叠覆盖。

易知，在任何一个n×n的棋盘中，用到的 L 型骨牌个数恰为 (n2-1)/3 。

你的任务是给定k>1，n=2k设计一个算法实现棋盘的一种覆盖。
*/

#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

void cover(vector<vector<int>>& board, int n, int top, int left, int special_r, int special_c, int& tile_id) {
    if (n == 2) {
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 2; ++j)
                if (!(top + i == special_r && left + j == special_c))
                    board[top + i][left + j] = tile_id;
        tile_id++;
        return;
    }

    int mid = n / 2;
    int sp_quad = (special_r < top + mid ? 0 : 1) * 2 + (special_c < left + mid ? 0 : 1);

    int center[4][2] = {
        {top + mid - 1, left + mid - 1},
        {top + mid - 1, left + mid},
        {top + mid,     left + mid - 1},
        {top + mid,     left + mid}
    };

    for (int i = 0; i < 4; ++i)
        if (i != sp_quad)
            board[center[i][0]][center[i][1]] = tile_id;
    tile_id++;

    for (int i = 0; i < 4; ++i) {
        int new_top = top + (i / 2) * mid;
        int new_left = left + (i % 2) * mid;
        int r = (i == sp_quad) ? special_r : center[i][0];
        int c = (i == sp_quad) ? special_c : center[i][1];
        cover(board, mid, new_top, new_left, r, c, tile_id);
    }
}

void output(int tile_id, int n, int special_r, int special_c, const vector<vector<int>>& board) {
    cout << "\n--- 棋盘覆盖结果 (" << n << "x" << n << " 棋盘) ---" << endl;
    cout << "     2特殊方格用 '#' 表示\n" << endl;
    int max_id = tile_id - 1;
    int width = 2;
    if (max_id > 0) {
        width = to_string(max_id).length() + 1;
    }
    width = max(width, 3);
    cout << setw(3) << " ";
    for (int j = 0; j < n; ++j) {
        cout << setw(width) << j;
    }
    cout << endl;
    cout << setw(3) << " ";
    for (int j = 0; j < n; ++j) {
        for(int w = 0; w < width; ++w) cout << "-";
    }
    cout << endl;
    for (int i = 0; i < n; ++i) {
        cout << setw(2) << i << "|"; 
        for (int j = 0; j < n; ++j) {
            if (i == special_r && j == special_c) {
                cout << setw(width) << "#"; 
            } else {
                cout << setw(width) << board[i][j];
            }
        }
        cout << "|" << endl;
    }
    cout << setw(3) << " ";
    for (int j = 0; j < n; ++j) {
        for(int w = 0; w < width; ++w) cout << "-";
    }
    cout << endl;
}

int main() {
    int k;
    cout << "输入k：";
    cin >> k;
    int n = 1 << k;
    vector<vector<int>> board(n, vector<int>(n, 0));
    int special_r, special_c;
    cout << "输入特殊方格的行和列（从0开始计数）：";
    cin >> special_r >> special_c;

    int tile_id = 1;
    cover(board, n, 0, 0, special_r, special_c, tile_id);

    output(tile_id, n, special_r, special_c, board);
    
    return 0;
}
/*
算法设计：
使用数学归纳法：
n=1时，问题有解；
假设n=k时问题有解，则n=2k时，问题也有解。
新棋盘被分为4个子棋盘，每个子棋盘的大小为n=k。
其中一个子棋盘包含特殊方格，其他三个子棋盘的中心位置放置L型骨牌，这样可以等效视为拥有特殊方格的子棋盘。
因此，问题的解可以由4个子棋盘的解组合而成。

算法复杂度：
时间复杂度为O(n^2)，空间复杂度为O(n^2)，其中n为棋盘大小。
*/