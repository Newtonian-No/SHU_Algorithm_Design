#include <iostream>
#include <vector>
using namespace std;

struct item{
    int value;
    int weight;
};

int main(){
    //随便设置了一点数据
    const int bag = 100;
    vector<item> items = {
        { 8,  5},
        {10, 13},
        {15, 34},
        {24, 41},
        {54, 52},
        {16, 17},
        {16, 28},
        {12, 36}
    };

    vector<int> dp(bag + 1, 0);

    for (const auto& current_item : items){
        int v=current_item.value;
        int w=current_item.weight;
        for(int j=w;j<=bag;++j){
            dp[j] = max(dp[j], dp[j-w]+v);
        }
    }
    cout<<dp[bag]<<endl;
    return 0;
}