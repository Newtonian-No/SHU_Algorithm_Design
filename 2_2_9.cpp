#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    vector<int> A = {1, 3, 6, 8, 10};
    vector<int> B = {2, 4, 5, 7, 9};
    printf("初始数组A：");
    for (int i = 0; i < A.size(); i++) {
        printf("%d ", A[i]);
    }
    cout << endl;
    printf("初始数组B：");
    for (int i = 0; i < B.size(); i++) {
        printf("%d ", B[i]);
    }
    printf("开始合并");
    cout << endl;

    int m = A.size();
    int n = B.size();
    vector<int> C(m + n, 0);
    //比较每个排序好的数据的最小值，放到新数组里
    //没什么好讲得
    int i = 0, j = 0, k = 0;
    while(i<m && j<n){
        if(A[i] <= B[j]){
            C[k++] = A[i++];
        }else{
            C[k++] = B[j++];
        }
    }

    //因为是任意一方结束就停止加入，这里要把剩余的元素放入
    for( ; i < m; i++){
        C[k++] = A[i];
    }
    for( ; j < n; j++){
        C[k++] = B[j];
    }

    printf("合并后的数组C：");
    for (int i = 0; i < C.size(); i++) {
        printf("%d ", C[i]);
    }
    cout << endl;
}