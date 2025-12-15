/*
实验6、跳马问题

问题描述与实验目的

给定8*8方格棋盘，求棋盘上一只马从一个位置到达另一位置的最短路径长。注意马是走“日”形的。

输入

输入有若干测试数据。

每组测试数据仅1行，每行上有2个方格pos1、pos2，之间用一个空格隔开，每格方格表示棋盘上的一个位置，该位置由表示列的1个字母（a-h）及表示行的一个数字（1-8）构成，如“d7”表示第4列第7行。

输出

对输入中每行上的2个方格pos1、pos2，输出马从位置pos1跳到pos2所需的最短路径长。如“a1==>a2: 3 moves”表示从位置a1跳到a2所需的最少步数是3。

注意：按输出样例所示格式输出，如“a1==>a2: 3 moves”中冒号后有一个空格，再跟着所需的最少步数。
*/

/*
找最短路径适合使用BFS
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <map>
#include <utility>
#include <iomanip>

using namespace std;

const int MOVES[8][2] = {
    {2, 1}, {1, 2}, {-1, 2}, {-2, 1},
    {-2, -1}, {-1, -2}, {1, -2}, {2, -1}
};

const int BOARD_SIZE = 8;

struct State {
    int x, y; // 马的位置
    int moves; // 已经走的步数
};

pair<int,int> to_cor(const string& pos){
    int x = pos[0] - 'a';
    int y = pos[1] - '1';
    return {x,y};
}

int bfs (pair<int,int> start, pair<int,int> end){
    //第一步：终止条件
    if (start == end) return 0;

    //初始化
    queue<State> q;
    vector<vector<bool>> visited(BOARD_SIZE, vector<bool>(BOARD_SIZE, false));

    q.push({start.first, start.second, 0});
    visited[start.first][start.second] = true;

    //开始bfs
    while(!q.empty()){
        State cur = q.front();
        q.pop();
        for(int i = 0; i<8;i++){
            int next_x = cur.x + MOVES[i][0];
            int next_y = cur.y + MOVES[i][1];
            int next_dist = cur.moves + 1;

            //边界性检查
            if(next_x < 0 || next_x > BOARD_SIZE || next_y < 0 || next_y > BOARD_SIZE){
                continue;
            }
            if(visited[next_x][next_y]){
                continue;
            }
            if(next_x == end.first && next_y == end.second){
                return next_dist;
            }

            //入队
            visited[next_x][next_y] = true;
            q.push({next_x, next_y, next_dist});
        }
    }
    //找不到
    return -1;
}

int main() {
    string pos1_str, pos2_str;
    
    while (cin >> pos1_str >> pos2_str) {
        pair<int, int> start_pos = to_cor(pos1_str);
        pair<int, int> end_pos = to_cor(pos2_str);

        int min_moves = bfs(start_pos, end_pos);

        cout << pos1_str << "==>" << pos2_str << ": " << min_moves << " moves" << endl;
    }

    return 0;
}