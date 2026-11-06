#include <string>
#include <iostream>

std::string func(int counter) {
    if (counter > 10) return "exit"; // Our base case!

    return func(counter + 1); // Our recursive step!
}

int main() {
    std::string my_string = func(-9999);
    std::cout << my_string;
}