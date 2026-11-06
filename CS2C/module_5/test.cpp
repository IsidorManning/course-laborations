#include <iostream>
#include "ArrayQueue.cpp"

int main() {
    // Create an ArrayQueue of integers
    ArrayQueue<int> queue;

    // Test pushing elements into the queue
    std::cout << "Pushing elements into the queue:\n";
    for (int i = 1; i <= 10; ++i) {
        queue.push(i * 10);
    }
    queue.print();
    std::cout << std::endl;

    // Test popping elements from the queue
    std::cout << "\nPopping elements from the queue:\n";
    for (int i = 0; i < 5; ++i) {
        queue.pop();
    }
    queue.print();
    std::cout << std::endl;

    // Test pushing more elements to trigger resizing
    std::cout << "\nPushing more elements to trigger resizing:\n";
    for (int i = 11; i <= 20; ++i) {
        queue.push(i * 10);
    }
    queue.print();
    std::cout << std::endl;

    // Test popping elements to trigger resizing
    std::cout << "\nPopping elements to trigger resizing:\n";
    for (int i = 0; i < 12; ++i) {
        queue.pop();
    }
    queue.print();
    std::cout << std::endl;

    return 0;
}