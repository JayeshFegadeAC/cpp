#include <iostream>
#include <string>
#include <vector>
#include <utility>

using namespace std;

using Header = pair<string, string>;
using HeaderList = vector<Header>;
using Port = unsigned int;
using IPAddress = string;

typedef unsigned long long RequestId;

void printHeaders(const HeaderList& headers)
{
    cout << "Headers:" << endl;

    for (const auto& header : headers)
    {
        cout << header.first << " : "
             << header.second << endl;
    }
}

int main()
{
    HeaderList headers =
    {
        {"Content-Type", "application/json"},
        {"Authorization", "Bearer 12345"},
        {"Accept-Language", "en-US"}
    };

    Port serverPort = 8080;

    IPAddress ip = "192.168.1.10";

    RequestId requestId = 1748293847;

    cout << "Request ID : " << requestId << endl;
    cout << "Server Port : " << serverPort << endl;
    cout << "IP Address : " << ip << endl;

    printHeaders(headers);

    return 0;
}

/*
Output:
Request ID : 1748293847
Server Port : 8080
IP Address : 192.168.1.10
Headers:
Content-Type : application/json
Authorization : Bearer 12345
Accept-Language : en-US
*/