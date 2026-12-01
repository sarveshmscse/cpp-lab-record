#include <iostream>
#include <cstring>
#include <chrono>
#include <utility>
using namespace std;
using namespace chrono;
class String
{
private:
char* data;
size_t length;
public:
// Constructor
String(const char* str = "")
{
if (str == nullptr)
str = "";
length = strlen(str);
data = new char[length + 1];
strcpy(data, str);
}
// Copy Constructor
String(const String& other)
{
length = other.length;
data = new char[length + 1];
if (other.data != nullptr)
strcpy(data, other.data);
else
data[0] = '\0';
}
// Move Constructor
String(String&& other) noexcept
{
data = other.data;
length = other.length;
other.data = nullptr;
other.length = 0;
}
// Copy Assignment Operator
String& operator=(const String& other)
{
if (this != &other)
{
char* newData = new char[other.length + 1];
if (other.data != nullptr)
strcpy(newData, other.data);
else
newData[0] = '\0';
delete[] data;
data = newData;
length = other.length;
}
return *this;
}
// Move Assignment Operator
String& operator=(String&& other) noexcept
{
if (this != &other)
{
delete[] data;
data = other.data;
length = other.length;
other.data = nullptr;
other.length = 0;
}
return *this;
}
// Destructor
~String()
{
delete[] data;
}
void display() const
{
cout << (data != nullptr ? data : "") << endl;
}
};
// Perfect Forwarding Function
template <typename T>
String createString(T&& value)
{
    return String(forward<T>(value));
}
int main()
{
const int SIZE = 100000;
String original(
"This is a resource-heavy string used to demonstrate "
"copy and move semantics in C++.");
// Benchmark Copy Operations
auto startCopy = steady_clock::now();
for (int i = 0; i < SIZE; i++)
{
String copy = original;
}
auto endCopy = steady_clock::now();
auto copyTime =
duration_cast<nanoseconds>(endCopy - startCopy);
// Benchmark Move Operations
auto startMove = steady_clock::now();
for (int i = 0; i < SIZE; i++)
{
String temp(
"This is a resource-heavy string used for "
"move semantics.");
String moved = move(temp);
}
auto endMove = steady_clock::now();
auto moveTime =
duration_cast<nanoseconds>(endMove - startMove);
// Perfect Forwarding Demonstration
String forwarded = createString(
"Perfect Forwarding Example");
cout << "Perfect Forwarding Result: ";
forwarded.display();
// Display Benchmark Results
cout << "\nCopy Operation Time: "
<< copyTime.count()
<< " nanoseconds" << endl;
cout << "Move Operation Time: "
<< moveTime.count()
<< " nanoseconds" << endl;
return 0;
}