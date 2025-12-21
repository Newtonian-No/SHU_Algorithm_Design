#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;

int main(){
    //初始化
    int tri[5][5] = {
        {2,0,0,0,0},
        {3,9,0,0,0},
        {1,6,7,0,0},
        {4,5,8,10,0},
        {2,3,6,7,11}
    };
    int n = 5;
    int dp[5][5] = {0};
    dp[0][0] = tri[0][0];

    //动态规划
    for (int i=1;i<5;i++){
        for (int j=0;j<=i;j++){
            //左右两边不需要求最大
            if (j==0){
                dp[i][j] = dp[i-1][j] + tri[i][j];
            }
            else if (j==i){
                dp[i][j] = dp[i-1][j-1] + tri[i][j];
            }
            else{//中间的需要max
                dp[i][j] = max(dp[i-1][j-1],dp[i-1][j]) + tri[i][j];
            }
        }
    }
    //输出
    int ans = 0;
    for (int j=0;j<n;j++){
        ans = max(ans,dp[n-1][j]);
    }
    cout << ans << endl;
    return 0;
}