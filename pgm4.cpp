#include <array>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>

template <class T, std::size_t Capacity = 10000>
class MyStack
{
private:
    std::array<T, Capacity> data{};
    std::size_t size = 0;

public:
    void push(const T& value)
    {
        if (size == Capacity)
            throw std::overflow_error("Stack is full");
        data[size++] = value;
    }

    T pop()
    {
        if (size == 0)
            throw std::underflow_error("Stack is empty");
        return data[--size];
    }
};

template <class T, std::size_t Capacity = 10000>
class MyQueue
{
private:
    std::array<T, Capacity> data{};
    std::size_t front = 0;
    std::size_t size = 0;

public:
    void enqueue(const T& value)
    {
        if (size == Capacity)
            throw std::overflow_error("Queue is full");
        data[(front + size) % Capacity] = value;
        ++size;
    }

    T dequeue()
    {
        if (size == 0)
            throw std::underflow_error("Queue is empty");
        T value = data[front];
        front = (front + 1) % Capacity;
        --size;
        return value;
    }
};

int main()
{
    constexpr int N = 10000;
    using namespace std::chrono;
    long long customStackChecksum = 0;
    long long stlStackChecksum = 0;
    long long customQueueChecksum = 0;
    long long stlQueueChecksum = 0;

    auto start = high_resolution_clock::now();
    MyStack<int> myStack;
    for (int i = 0; i < N; ++i)
        myStack.push(i);
    for (int i = 0; i < N; ++i)
        customStackChecksum += myStack.pop();
    auto end = high_resolution_clock::now();
    const auto customStackTime = duration_cast<microseconds>(end - start);

    start = high_resolution_clock::now();
    std::stack<int> stlStack;
    for (int i = 0; i < N; ++i)
        stlStack.push(i);
    for (int i = 0; i < N; ++i)
    {
        stlStackChecksum += stlStack.top();
        stlStack.pop();
    }
    end = high_resolution_clock::now();
    const auto stlStackTime = duration_cast<microseconds>(end - start);

    start = high_resolution_clock::now();
    MyQueue<int> myQueue;
    for (int i = 0; i < N; ++i)
        myQueue.enqueue(i);
    for (int i = 0; i < N; ++i)
        customQueueChecksum += myQueue.dequeue();
    end = high_resolution_clock::now();
    const auto customQueueTime = duration_cast<microseconds>(end - start);

    start = high_resolution_clock::now();
    std::queue<int> stlQueue;
    for (int i = 0; i < N; ++i)
        stlQueue.push(i);
    for (int i = 0; i < N; ++i)
    {
        stlQueueChecksum += stlQueue.front();
        stlQueue.pop();
    }
    end = high_resolution_clock::now();
    const auto stlQueueTime = duration_cast<microseconds>(end - start);

    std::cout << "Custom Stack Time: " << customStackTime.count() << " microseconds\n"
              << "STL Stack Time: " << stlStackTime.count() << " microseconds\n"
              << "Custom Queue Time: " << customQueueTime.count() << " microseconds\n"
              << "STL Queue Time: " << stlQueueTime.count() << " microseconds\n"
              << "Checksums (custom/STL): " << customStackChecksum << '/' << stlStackChecksum
              << " stack, " << customQueueChecksum << '/' << stlQueueChecksum << " queue\n";
    return 0;
}