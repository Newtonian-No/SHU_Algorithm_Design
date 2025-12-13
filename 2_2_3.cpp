#include<iostream>
using namespace std;

int BinarySearch(const int arr[], const int n, const int x, bool& find){
    int low =0 , high = n-1;
    while(low<=high){
        int mid = (low+high)/2;
        if(arr[mid]==x){
            find = true;
            return mid;
        }
        else if(arr[mid]<x){
            low = mid+1;
        }
        else{
            high = mid-1;
        }
    }
    return low;
}
int main()
{
    int arr[] = {1,3,5,7,9,11,13,15};
    int n = sizeof(arr)/sizeof(arr[0]);
    int x;
    cout<<"输入要找的数字: ";
    cin>>x;
    bool find = false;
    int result = BinarySearch(arr,n,x,find);
    if(find){
        cout<<"位置 "<<result<<endl;
    }
    else{
        cout<<"小于"<< x << "的最大元素的位置是 " << result <<" 大于"<< x << "的最小元素的位置是 " << result+1 <<endl;
    }
    return 0;
}