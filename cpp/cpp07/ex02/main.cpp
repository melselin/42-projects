#include <iostream>
#include "Array.hpp"

int main()
{
    std::cout << "===== TEST 1: Default constructor =====" << std::endl;

    Array<int> empty;
    std::cout << "Size: " << empty.size() << std::endl;

    try {
        std::cout << empty[0] << std::endl;
    }
    catch (std::exception& e) {
        std::cout << "Exception caught (OK)" << std::endl;
    }

    std::cout << "\n===== TEST 2: Size constructor =====" << std::endl;

    Array<int> arr(5);
    std::cout << "Size: " << arr.size() << std::endl;

    for (unsigned int i = 0; i < arr.size(); i++)
        arr[i] = i * 10;

    for (unsigned int i = 0; i < arr.size(); i++)
        std::cout << arr[i] << std::endl;

    std::cout << "\n===== TEST 3: Copy constructor (deep copy) =====" << std::endl;

    Array<int> copy(arr);

    arr[0] = 999;

    std::cout << "Original[0]: " << arr[0] << std::endl;
    std::cout << "Copy[0]: " << copy[0] << std::endl;

    std::cout << "\n===== TEST 4: Assignment operator (deep copy) =====" << std::endl;

    Array<int> assigned;
    assigned = arr;

    arr[1] = 888;

    std::cout << "Original[1]: " << arr[1] << std::endl;
    std::cout << "Assigned[1]: " << assigned[1] << std::endl;

    std::cout << "\n===== TEST 5: Self-assignment safety =====" << std::endl;

    assigned = assigned;

    std::cout << "Self assignment OK, size: " << assigned.size() << std::endl;

    std::cout << "\n===== TEST 6: Out of bounds (non-const) =====" << std::endl;

    try {
        arr[100] = 42;
    }
    catch (std::exception& e) {
        std::cout << "Exception caught (OK)" << std::endl;
    }

    std::cout << "\n===== TEST 7: Const array access =====" << std::endl;

    const Array<int> constArr(arr);

    std::cout << "constArr[0]: " << constArr[0] << std::endl;
    std::cout << "Const access OK" << std::endl;

    std::cout << "\n===== TEST 8: Large allocation =====" << std::endl;

    Array<int> big(1000);

    for (unsigned int i = 0; i < big.size(); i++)
        big[i] = i;

    std::cout << "big[500]: " << big[500] << std::endl;

    std::cout << "\n===== TEST 9: Multiple type test =====" << std::endl;

    Array<std::string> strArr(3);

    strArr[0] = "hello";
    strArr[1] = "world";
    strArr[2] = "42";

    for (unsigned int i = 0; i < strArr.size(); i++)
        std::cout << strArr[i] << std::endl;

    std::cout << "\n===== ALL TESTS COMPLETED =====" << std::endl;

    return 0;
}
