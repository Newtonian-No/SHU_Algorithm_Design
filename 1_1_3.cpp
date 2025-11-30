/*
最多约数问题：
找出在给定范围内具有最多约数的整数。
*/

#include <iostream>
#include <vector>


int countDivisors(int n) {
    int count = 0;
    for (int i = 1; i <= n; ++i) {
        if (n % i == 0) {
            ++count;
        }
    }
    return count;
}

// 主函数
int main() {
    int start, end;
    std::cout << "请输入范围的起始值: ";
    std::cin >> start;
    std::cout << "请输入范围的结束值: ";
    std::cin >> end;

    int maxDivisorsCount = 0;
    int numberWithMaxDivisors = 0;

    for (int i = start; i <= end; ++i) {
        int divisorsCount = countDivisors(i);
        if (divisorsCount > maxDivisorsCount) {
            maxDivisorsCount = divisorsCount;
            numberWithMaxDivisors = i;
        }
    }

    std::cout << "在范围 [" << start << ", " << end << "] 内，具有最多约数的整数是 " 
              << numberWithMaxDivisors << "，它有 " << maxDivisorsCount << " 个约数。" 
              << std::endl;

    return 0;
}
