#include <iostream>
#include <cstring>

using namespace std;

class LogBuffer
{
private:
    char* buffer;
    int capacity;
    int size;

    static int instanceCount;

public:


    LogBuffer(int cap)
    {
        capacity = cap;
        size = 0;

        buffer = new char[capacity];

        buffer[0] = '\0';

        instanceCount++;

        cout << "[LogBuffer Created] capacity="
             << capacity << endl;
    }


    LogBuffer(const LogBuffer& other)
    {
        capacity = other.capacity;
        size = other.size;

        buffer = new char[capacity];

        strcpy(buffer, other.buffer);

        instanceCount++;

        cout << "[LogBuffer Deep Copied] capacity="
             << capacity << endl;
    }

    // Copy Assignment Operator
    LogBuffer& operator=(const LogBuffer& other)
    {
        // Self assignment
        if (this == &other)
        {
            cout << "[Self-assignment detected - no operation]"
                 << endl;

            return *this;
        }

        // Delete old memory
        delete[] buffer;

        // Copy values
        capacity = other.capacity;
        size = other.size;

        // Allocate new memory
        buffer = new char[capacity];

        // Deep copy
        strcpy(buffer, other.buffer);

        cout << "[LogBuffer Assigned]" << endl;

        return *this;
    }

    // Destructor
    ~LogBuffer()
    {
        delete[] buffer;

        instanceCount--;

        cout << "[LogBuffer Destroyed]" << endl;
    }

    // Append
    void append(const char* msg)
    {
        int msgLength = strlen(msg);

        int available = capacity - size - 1;

        if (available <= 0)
        {
            return;
        }

        if (msgLength > available)
        {
            msgLength = available;
        }

        strncat(buffer, msg, msgLength);

        size += msgLength;
    }

    // Print
    void print() const
    {
        cout << buffer << endl;
    }

    // Clear
    void clear()
    {
        size = 0;
        buffer[0] = '\0';
    }

    // Static function
    static int getInstanceCount()
    {
        return instanceCount;
    }
};

// Static member initialization
int LogBuffer::instanceCount = 0;


int main()
{
    // Objective 1
    LogBuffer log1(256);

    log1.append("Server started on port 8080");

    log1.append(
        " | Request received from 192.168.1.10"
    );

    log1.print();



    LogBuffer log2 = log1;

    log2.append(" | Cached response sent");

    cout << "log1 : ";
    log1.print();

    cout << "log2 : ";
    log2.print();



    LogBuffer log3(128);

    log3 = log1;

    cout << "log3 : ";
    log3.print();



    log1 = log1;

    log1.print();


    cout << "Live LogBuffer objects : "
         << LogBuffer::getInstanceCount()
         << endl;

    return 0;
}

/*
[LogBuffer Created] capacity=256
Server started on port 8080 | Request received from 192.168.1.10
[LogBuffer Deep Copied] capacity=256
log1 : Server started on port 8080 | Request received from 192.168.1.10
log2 : Server started on port 8080 | Request received from 192.168.1.10 | Cached response sent
[LogBuffer Created] capacity=128
[LogBuffer Assigned]
log3 : Server started on port 8080 | Request received from 192.168.1.10
[Self-assignment detected - no operation]
Server started on port 8080 | Request received from 192.168.1.10
Live LogBuffer objects : 3
[LogBuffer Destroyed]
[LogBuffer Destroyed]
[LogBuffer Destroyed]
*/