#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct job{
    int id;
    int p;
    int s;
};

int main() {
    int n = 6;
    vector<int> print = {3,7,8,4,9,6};
    vector<int> stamp = {8,5,9,6,3,7};
    int time1 = 0;
    int time2 = 0;
    vector<job> n1, n2;
    for (int i=0;i<n;i++){
        job j;
        j.id = i+1;
        j.p = print[i];
        j.s = stamp[i];

        if(print[i] < stamp[i]){
            n1.push_back(j);
        } else {
            n2.push_back(j);
        }
    }

    sort(n1.begin(), n1.end(), [](const job &a, const job &b){
        return a.p < b.p;
    });

    sort(n2.begin(), n2.end(), [](const job &a, const job &b){
        return a.s > b.s;
    });

    vector<job> final_order = n1;
    final_order.insert(final_order.end(), n2.begin(), n2.end());
    int time1 = 0; 
    int time2 = 0; 
    for (auto& j : final_order) {
        time1 += j.p;
        time2 = max(time2, time1) + j.s;
    }

    cout << "最短完成时间: " << time2 << endl;
    return 0;
}