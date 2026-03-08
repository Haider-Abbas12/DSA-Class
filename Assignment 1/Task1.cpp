#include <iostream>
using namespace std;

const int MAX_SIZE = 50;
template <typename T>
class Stack 
{
private:
    T   data[MAX_SIZE];
    int topIndex;       // -1 = empty

public:
    Stack() : topIndex(-1) {}

    bool isFull() const 
    {
        return topIndex == MAX_SIZE - 1;
    }

    bool isEmpty() const 
    {
        return topIndex == -1;
    }

    void push(T value) 
    {
        if (isFull()) 
        {
            cout << "Stack Overflow - cannot push " << value << endl;
            return;
        }
        data[++topIndex] = value;
    }

    T pop() 
    {
        if (isEmpty()) 
        {
            cout << "Stack Underflow - stack is empty" << endl;
            return T{};
        }
        return data[topIndex--];
    }

    T peek() const 
    {
        return data[topIndex];
    }
};

int main() 
{
    cout << "========================================\n";
    cout << "  Point 1 - Stack ADT Demo\n";
    cout << "========================================\n\n";

    Stack<int> s;

    cout << "New stack created.\n";
    cout << "isEmpty() : " << (s.isEmpty() ? "true" : "false") << "\n";
    cout << "isFull()  : " << (s.isFull()  ? "true" : "false") << "\n\n";

    cout << "Pushing 10, 20, 30...\n";
    s.push(10);
    s.push(20);
    s.push(30);
    cout << "isEmpty() : " << (s.isEmpty() ? "true" : "false") << "\n";
    cout << "isFull()  : " << (s.isFull()  ? "true" : "false") << "\n\n";

    cout << "Popping all elements:\n";
    cout << "pop() -> " << s.pop() << "\n";
    cout << "pop() -> " << s.pop() << "\n";
    cout << "pop() -> " << s.pop() << "\n\n";

    cout << "isEmpty() after popping all : "
         << (s.isEmpty() ? "true" : "false") << "\n";

    cout << "\nTrying to pop from empty stack (underflow test):\n";
    s.pop();

    cout << "\n========================================\n";
    return 0;
}