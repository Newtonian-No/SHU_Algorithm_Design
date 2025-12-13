#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

string vectorToString(const std::vector<int>& v) {
    std::string s;
    for (int i = v.size() - 1; i >= 0; --i) {
        s += std::to_string(v[i]);
    }
    if (s.empty()) return "0";
    return s;
}

vector<int> stringToVector(const std::string& s) {
    std::vector<int> v;
    for (int i = s.length() - 1; i >= 0; --i) {
        v.push_back(s[i] - '0');
    }
    return v;
}

vector<int> Multiply(const vector<int>& A, int n) {
    if(n==0)
    return vector<int>();
    vector<int> result;
    long long carry = 0;
    for (int digit : A){
        long long product = (long long)digit * n + carry;
        result.push_back(product % 10);
        carry = product /10;
    }
    while (carry > 0){
        result.push_back(carry % 10);
        carry /= 10;
    }
    return result;
}

int main(){
    string big_s(100,'9');
    int small_n = 123;
    vector<int> A = stringToVector(big_s);
    cout << "大数" << big_s << endl;
    cout << "小数" << small_n << endl;
    vector<int> C = Multiply(A,small_n);
    string result = vectorToString(C);
    cout << "乘积是: " << result << endl;
    return 0;
}
