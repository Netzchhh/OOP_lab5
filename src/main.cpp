#include <iostream>
#include <string>

#include "memory_resource.hpp"
#include "vector.hpp"

struct Complex {
    int x;
    double y;
    std::string z;

    Complex(int a, double b, std::string c) : x(a), y(b), z(std::move(c)) {}
};

int main() {
    memory_resource mr;

    // Demonstration with simple type (int)
    vector<int> v_int(&mr);
    v_int.push_back(1);
    v_int.push_back(2);
    v_int.push_back(3);

    std::cout << "Vector of ints: ";
    for (int i : v_int) {
        std::cout << i << " ";
    }
    std::cout << std::endl;

    // Demonstration with complex type (struct)
    vector<Complex> v_complex(&mr);
    v_complex.emplace_back(4, 5.6, "seven");
    v_complex.emplace_back(8, 9.0, "ten");

    std::cout << "Vector of structs:" << std::endl;
    for (const auto& s : v_complex) {
        std::cout << "x: " << s.x << ", y: " << s.y << ", z: " << s.z << std::endl;
    }

    return 0;
}
