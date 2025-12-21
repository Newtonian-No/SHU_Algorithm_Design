#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
#define INF 99999999

int cal_cost(int works[] , int start , int finish ,int s, int f){
    int cost = 0;
    for(int i=start;i<=finish;i++){
        cost += works[i];
    }
    cost = (cost + s) * f;
    return cost;
}

int main() {
    int n_works = 5;
    int s_start = 5;
    int f = 1;
    int works[n_works] = {1,3,4,2,1};

    int dp[n_works][n_works] = {INF};
    dp[0][0] = cal_cost(works,0,0,s_start,f);

    for(int i=1;i<n_works;i++){
        for(int j=0;j<i;j++){
            dp [i][j] = min(dp[i-1][j], dp[i][j]+cal_cost(works,j,i-1,s_start,f));
        }
    }
    return 0;
}
