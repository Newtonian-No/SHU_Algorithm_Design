#include <iostream>
#include <vector>
#include <iomanip>
#include <numeric>

using namespace std;


vector<vector<int>> generate_schedule(int n) {
    // 确定实际参与旋转的选手数量 N_rotate，它是奇数。
    // 如果 n 是偶数，N_rotate = n-1
    // 如果 n 是奇数，N_rotate = n。
    int N_rotate = (n % 2 == 0) ? (n - 1) : n;

    int D_total = N_rotate;

    vector<vector<int>> schedule(D_total + 1, vector<int>(n + 1, 0)); 

    // 选手编号 1 到 N_rotate 进行环形排列
    vector<int> players(N_rotate);
    iota(players.begin(), players.end(), 1); 
    // 开始生成 D_total 天的赛程
    for (int d = 1; d <= D_total; ++d) {
        //安排轮空或固定选手 n 的比赛
        if (n % 2 == 0) {
            // n 为偶数 (比赛 n-1 天): 选手 n 固定，与 players[0] 对阵
            int fixed_player = n;
            int opponent = players[0];

            schedule[d][fixed_player] = opponent;
            schedule[d][opponent] = fixed_player;
        } else {
            schedule[d][players[0]] = 0; // 轮空
        }

        //安排其余选手的比赛
        for (int i = 1; i <= (N_rotate - 1) / 2; ++i) {
            int p1 = players[i];
            int p2 = players[N_rotate - i]; 

            schedule[d][p1] = p2;
            schedule[d][p2] = p1;
        }
        
        //旋转 除了n号位
        int temp = players[0];
        for (int i = 0; i < N_rotate - 1; ++i) {
            players[i] = players[i + 1];
        }
        players[N_rotate - 1] = temp;
    }

    return schedule;
}

// 打印赛程表
void print_schedule(const vector<vector<int>>& schedule, int n) {
    int D_total = schedule.size() - 1;
    cout << "--- 循环赛日程表 (n=" << n << " 选手, " << D_total << " 天) ---" << endl;

    cout << setw(5) << "Day |";
    for (int j = 1; j <= n; ++j) {
        cout << setw(5) << "P" << j << "|";
    }
    cout << endl;

    cout << string(6 + 6 * n, '-') << endl;

    for (int i = 1; i <= D_total; ++i) {
        cout << setw(4) << i << " |";
        for (int j = 1; j <= n; ++j) {
            int opponent = schedule[i][j];
            if (opponent == 0) {
                cout << setw(5) << "轮空|"; // 0 表示轮空
            } else {
                cout << setw(5) << opponent << "|";
            }
        }
        cout << endl;
    }
}

int main() {
    cout << "--- 偶数选手示例 (n=6) ---" << endl;
    int n_even = 6;
    vector<vector<int>> sch_even = generate_schedule(n_even);
    print_schedule(sch_even, n_even);
    cout << endl;

    cout << "--- 奇数选手示例 (n=5) ---" << endl;
    int n_odd = 5;
    vector<vector<int>> sch_odd = generate_schedule(n_odd);
    print_schedule(sch_odd, n_odd);
    
    return 0;
}