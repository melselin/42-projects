#include <iostream>
#include <vector>
#include "EasyFind.hpp"

int main()
{
    std::vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    try {
        std::vector<int>::iterator it = easyfind(v, 2);
        std::cout << *it << std::endl;

        it = easyfind(v, 10);
        std::cout << *it << std::endl;
    }
    catch (std::exception &e) {
        std::cout << e.what() << std::endl;
    }
}
