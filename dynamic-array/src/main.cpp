#include <iostream>
#include <array.h>

int main() {
    Array<int> a;
    a.insert(1);
    for (int i = 0; i < 10; ++i) {
        a.insert(a[i] + 1);
    }
    a.insert(1, a[1]);
    for (int i = 0; i < a.size(); ++i) {
        a[i] *= 2;
    }
    a.remove(7);
    for (auto it = a.iterator(); it.hasNext(); it.next()) {
        std::cout << it.get() << ' ';
    }
    std::cout << std::endl;
    return 0;
}