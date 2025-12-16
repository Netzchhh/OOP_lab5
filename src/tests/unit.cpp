// Placeholder for unified unit tests
// You can integrate tests from other files here or use a framework like Google Test/Catch2
#include <iostream>

extern void test_vector();
extern void test_vector_iterator();

int main() {
    test_vector();
    test_vector_iterator();
    std::cout << "All tests passed." << std::endl;
    return 0;
}
