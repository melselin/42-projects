#include <iostream>
#include <string>
#include "iter.hpp"

void printInt(int &i) {
    std::cout << i << std::endl;
}

void printConstInt(const int &i) {
    std::cout << i << std::endl;
}

template <typename T>
void printGeneric(const T &value) {
    std::cout << value << std::endl;
}

void multiplyByTwo(int &x) {
    std::cout << x * 2 << std::endl;
}

int main() {
    int arr[5] = {1, 2, 3, 4, 5};

    std::cout << "Using non-const function:" << std::endl;
    iter(arr, 5, printInt);

    std::cout << "Using const function:" << std::endl;
    iter(arr, 5, printConstInt);

    std::cout << "Using template function:" << std::endl;
    iter(arr, 5, printGeneric<int>);

    std::cout << "Using const array:" << std::endl;
    const int arr2[5] = {10, 20, 30, 40, 50};
    iter(arr2, 5, printConstInt);

    std::cout << "Using string array:" << std::endl;
    std::string strArr[3] = {"hello", "world", "42"};
    iter(strArr, 3, printGeneric<std::string>);

    std::cout << "Multiply by 2:" << std::endl;
    iter(arr, 5, multiplyByTwo);

    return 0;
}
