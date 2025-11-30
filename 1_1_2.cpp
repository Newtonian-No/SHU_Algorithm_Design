/*
字典序问题：
字母表A由26个小写字母组成，该字母表产生的升序字符串是指字符串中字母
从左到右出现的次序与字母在字母表中出现的次序相同，且每个字符最多出现
一次。
例如：a, b, ab, bc, xyz都是升序字符串。
现在对字母表A产生的所有长度不超过6的升序字符串按照字典序进行排序。
编码如下：
a->1, b->2, c->3, ..., z->26, ab->27, ac->28 ...
对于任意长度不超过6的升序字符串，求出其对应的编码。        
*/
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

long long C[27][7]; 

void precompute_combinations() {
    for (int n = 0; n <= 26; ++n) {
        C[n][0] = 1;
        for (int k = 1; k <= 6; ++k) {
            if (k > n) {
                C[n][k] = 0;
            } else {
                C[n][k] = C[n-1][k-1] + C[n-1][k];
            }
        }
    }
}

long long solve(const string& s) {
    long long code = 0;
    int k = s.length();
    if (k == 0 || k > 6) {
        return 0;
    }
    for (int i = 1; i < k; ++i) {
        if (s[i] <= s[i-1]) {
            return 0;
        }
    }
    for (int j = 1; j < k; ++j) {
        code += C[26][j];
    }
    vector<int> p(k + 1, 0);
    for (int i = 1; i <= k; ++i) {
        p[i] = s[i-1] - 'a' + 1;
    }
    for (int i = 1; i <= k; ++i) {
        int p_prev = p[i-1];
        int p_curr = p[i];
        int remaining_len = k - i;
        for (int p_prime = p_prev + 1; p_prime < p_curr; ++p_prime) {
            int available_chars = 26 - p_prime;
            code += C[available_chars][remaining_len];
        }
    }
    code += 1;
    return code;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    precompute_combinations();
    string s;
    while (cin >> s) {
        long long result = solve(s);
        cout << result << endl;
    }

    return 0;
}