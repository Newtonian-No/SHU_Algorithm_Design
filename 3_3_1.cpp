#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;

int main(){
    //随机生成一长为20的随机数序列
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 100);
    vector<int> nums(20);
    for(int i = 0; i < 20; i++){
        nums[i] = dis(gen);
        cout << nums[i] << " ";
    }
    cout << endl;
    
    //找出由n个数字组成的最长单调递增子序列
    int n = 20;
    vector<int> dp(n, 1);
    for(int i = 1; i < n; i++){
        for(int j = 0; j < i; j++){
            if(nums[i] > nums[j]){
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
    }
    for(int i = 0; i < n; i++){
        cout << dp[i] << " ";
    }
    return 0;
}