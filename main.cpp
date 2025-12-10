#include <iostream>
#include "include/stack.hpp"
#include "include/custom_memory_resource.hpp"

int main() {
    CustomMemoryResource custom_memory_resource;

    std::cout << "Рaбота с int\n";

    Stack<int> int_stack;

    for (size_t i = 1; i <=5; i++)
        int_stack.push(i);
    
    for (size_t i = 0; i < 5; i++) {
        std::cout << int_stack.top() << " ";
        int_stack.pop();
    }
    std::cout << "\n\nРабота с пользовательской структурой\n";

    struct TestStruct {
        int first;
        int second;
    };

    Stack<TestStruct> struct_stack;
    struct_stack.push({1, 1});
    struct_stack.push({2, 2});

    std::cout << struct_stack.top().first << " "
              << struct_stack.top().second << "\n";
    struct_stack.pop();
    std::cout << struct_stack.top().first << " "
              << struct_stack.top().second << "\n";

    return 0;
}