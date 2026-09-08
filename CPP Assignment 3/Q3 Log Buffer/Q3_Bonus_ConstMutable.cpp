#include <iostream>
#include <cstring>

using namespace std;

class LogBuffer
{
private:
    char* buffer;
    int capacity;
    int size;

    
    mutable int accessCount;

public:

    LogBuffer(int cap)
    {
        capacity = cap;
        size = 0;
        accessCount = 0;

        buffer = new char[capacity];

        buffer[0] = '\0';
    }

    
    LogBuffer(const LogBuffer& other)
    {
        capacity = other.capacity;
        size = other.size;
        accessCount = other.accessCount;

        buffer = new char[capacity];

        strcpy(buffer, other.buffer);
    }

    ~LogBuffer()
    {
        delete[] buffer;
    }

    
    void append(const char* msg)
    {
        int msgLength = strlen(msg);

        int available = capacity - size - 1;

        if (msgLength > available)
        {
            msgLength = available;
        }

        strncat(buffer, msg, msgLength);

        size += msgLength;
    }

    // const function
    void print() const
    {
        accessCount++;

        cout << buffer << endl;
    }

    // const getter
    int getAccessCount() const
    {
        return accessCount;
    }
};


int main()
{
    LogBuffer log1(256);

    log1.append("Server started");

    const LogBuffer readOnly(log1);

    readOnly.print();
    readOnly.print();
    readOnly.print();

    cout << "Times printed: "
         << readOnly.getAccessCount()
         << endl;

    return 0;

}

/*
Server started
Server started
Server started
Times printed: 3
*/