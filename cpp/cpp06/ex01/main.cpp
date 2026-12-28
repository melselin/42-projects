#include <iostream>
#include "Serializer.hpp"

int main()
{
    Data data;

    data.id = 42;
    data.name = "hello";

    // serialize
    uintptr_t raw = Serializer::serialize(&data);

    // deserialize
    Data* ptr = Serializer::deserialize(raw);

    std::cout << "Original pointer: " << &data << std::endl;
    std::cout << "Serialized value: " << raw << std::endl;
    std::cout << "Deserialized pointer: " << ptr << std::endl;

    // kontrol
    if (ptr == &data)
        std::cout << "SUCCESS: pointers match!" << std::endl;
    else
        std::cout << "FAIL: pointers do not match!" << std::endl;

    std::cout << "Data content: " << ptr->id << ", " << ptr->name << std::endl;

    return 0;
}
