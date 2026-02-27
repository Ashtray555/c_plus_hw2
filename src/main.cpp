#include <iostream>
#include "../include/SmartPtr.h"

struct Test {
    int x;
    void hello() const { std::cout << "Hello, x = " << x << std::endl; }
};

int main() {
    SmartPtr<Test> p1(new Test{42});
    if (p1) {
        std::cout << "*p1.x = " << (*p1).x << std::endl;
        p1->hello();
    }

    SmartPtr<Test> p2 = std::move(p1);
    if (!p1) std::cout << "p1 is now null after move." << std::endl;
    if (p2) {
        p2->x = 99;
        p2->hello();
    }

    // SmartPtr<Test> p3 = p2; // Should not compile (copy deleted)
    return 0;
}
