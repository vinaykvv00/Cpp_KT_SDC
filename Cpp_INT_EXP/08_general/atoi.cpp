#include <iostream>
// #include <cstdlib>

int myAtoi(const char* str) {
    int result = 0;
    int sign = 1;
    int idx = 0;

    if(str[0]=='-')
    {
        sign = -1;
        idx++;
    }

    while(str[idx] != '\0')
    {
        result = result * 10 + (str[idx] - '0');
        idx++;
    }
    return result * sign;
}

int main() {
    char str1[] = "-1235";
    int val = myAtoi(str1);
    std::cout << val << std::endl;
    return 0;
}