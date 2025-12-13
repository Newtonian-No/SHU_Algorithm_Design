#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

//原地翻转
void reverse(vector<int>& A, int start, int end) {
    while (start < end) {
        swap(A[start], A[end]);
        start++;
        end--;
    }
}

int main() {
    vector<int> A = {1, 2, 3, 4, 5};
    printf("初始数组");
    for (int i = 0; i < A.size(); i++) {
        cout << A[i] << " ";
    }
    cout << endl;
    int k;
    printf("输入k：");
    cin >> k;
    //这里方法很简单就不写注释了
    //只要翻转3次就行了
    reverse(A, 0, k-1);
    reverse(A, k, A.size()-1);
    reverse(A, 0, A.size()-1);
    
    printf("翻转后数组");
    for (int i = 0; i < A.size(); i++) {
        cout << A[i] << " ";
    }
    cout << endl;
    return 0;
}