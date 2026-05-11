#include "headerPS.hpp"

void printSeparator(char ch = '-', int width = 62)
{
    cout << "   ";
    for (int i = 0; i < width; ++i)
        cout << ch;
    cout << endl;
}

void printUsage(const char *programName)
{
    cout << "\n Usage:"
         << programName
         << " <traget> [start_port] [end_port] [timeout_ms]\n"
         << endl;

    cout << "   Arguments\n"
         << "       target      Target IP address or hostname\n"
         << "       start_port  Starting port number    (default: 1)\n"
         << "       end_port    Ending port number      (default: 1024)\n"
         << "       timeout_ms  Connection timeout      (default: 300ms)\n"
         << endl;

    cout << "   Examples:\n"
         << "     " << programName << " 127.0.0.1\n"
         << "     " << programName << " 127.0.0.1 1 1024\n"
         << "     " << programName << " 127.0.0.1 1 65535 500\n"
         << endl;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printUsage(argv[0]);
        return 1;
    }

    string target = argv[1];
    int startPort = (argc >= 3) ? atoi(argv[2]) : 1;
    int endPort = (argc >= 4) ? atoi(argv[3]) : 1024;
    int timeoutMs = (argc >= 5) ? atoi(argv[4]) : 300;

    if (startPort < 1)
        startPort = 1;
    if (endPort > 65535)
        endPort = 65535;
    if (startPort > endPort)
        std::swap(startPort, endPort);

    printSeparator();
    cout << "    SCAN CONFIGURATION" << endl;
    printSeparator();
    return 0;
}
