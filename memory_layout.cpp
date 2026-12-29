#include <iostream>

int global_initialized = 100;
int global_uninitialized;

const char* global_string = "ADAS";

void example()
{
    static int counter = 10;

    int local_variable = 20;

    int* dynamic_variable = new int(30);

    std::cout << "Local:   "
              << &local_variable << '\n';

    std::cout << "Heap:    "
              << dynamic_variable << '\n';

    std::cout << "Pointer: "
              << &dynamic_variable << '\n';

    std::cout << "Static:  "
              << &counter << '\n';

    delete dynamic_variable;
}

int main()
{
    std::cout << "Global initialized: "
              << &global_initialized << '\n';

    std::cout << "Global uninitialized: "
              << &global_uninitialized << '\n';

    example();
}