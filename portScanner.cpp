#include "headerPS.hpp"

void printSeparator(char ch = '-', int width = 62)
{
    cout << "   ";
    for (int i = 0; i < width; ++i)
        cout << ch;
    cout << endl;
}

void printProgress(int current, int total)
{
    float percent = (float)current / total * 100.0f;
    int barWidth = 40;
    int filled = (int)(percent / 100.0f * barWidth);

    lock_guard<mutex> lock(g_outputMutex);
    cout << "\r      [";
    for (int i = 0; i < barWidth; ++i)
    {
        if (i < filled)
        {
            cout << "#";
        }
        else if (i == filled)
        {
            cout << ">";
        }
        else
        {
            cout << ".";
        }
    }
    cout << "]" << std::fixed << setprecision(1) << percent << "%" << "(" << current << "/" << total << ")" << std::flush;
}

string resolveHostname(const string &host)
{
    struct addrinfo hints = {}, *result = nullptr;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    int status = getaddrinfo(host.c_str(), nullptr, &hints, &result);
    if (status != 0 || result == nullptr)
    {
        return "";
    }

    struct sockaddr_in *addr = (struct sockaddr_in *)result->ai_addr;
    char ipStr[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(addr->sin_addr), ipStr, INET_ADDRSTRLEN);

    freeaddrinfo(result);
    return string(ipStr);
}

bool scanPort(const string &targetIP, int port, int timeoutMs)
{
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET)
    {
        return false;
    }
    u_long mode = 1;
    ioctlsocket(sock, FIONBIO, &mode);

    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = inet_addr(targetIP.c_str());

    int result =
        connect(sock, (struct sockaddr *)&serverAddr, sizeof(serverAddr));
    bool isOpen = false;

    if (result == SOCKET_ERROR)
    {
        int error = WSAGetLastError();
        if (error == WSAEWOULDBLOCK)
        {
            fd_set writeSet, errorSet;
            FD_ZERO(&writeSet);
            FD_ZERO(&errorSet);
            FD_SET(sock, &writeSet);
            FD_SET(sock, &errorSet);

            struct timeval timeout;
            timeout.tv_sec = timeoutMs / 1000;
            timeout.tv_usec = (timeoutMs % 1000) * 1000;

            result = select(0, nullptr, &writeSet, &errorSet, &timeout);

            if (result > 0 && FD_ISSET(sock, &writeSet))
            {
                int optVal = 0;
                int optLen = sizeof(optVal);
                getsockopt(sock, SOL_SOCKET, SO_ERROR, (char *)&optVal, &optLen);

                if (optVal == 0)
                {
                    isOpen = true;
                }
            }
        }
    }
    else
    {
        isOpen = true;
    }
    closesocket(sock);
    return isOpen;
}

void scanWorker(const string &targetIP, const vector<int> &ports, int timeoutMs)
{
    for (int port : ports)
    {
        if (scanPort(targetIP, port, timeoutMs))
        {
            lock_guard<mutex> lock(g_portMutex);
            g_openPorts.push_back(port);
        }
        int scanned = ++g_scannedCount;
        if (scanned % 50 == 0 || scanned == g_totalPorts)
        {
            printProgress(scanned, g_totalPorts);
        }
    }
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
    int startPort = (argc >= 3) ? std::atoi(argv[2]) : 1;
    int endPort = (argc >= 4) ? std::atoi(argv[3]) : 1024;
    int timeoutMs = (argc >= 5) ? std::atoi(argv[4]) : 300;

    if (startPort < 1)
        startPort = 1;
    if (endPort > 65535)
        endPort = 65535;
    if (startPort > endPort)
        std::swap(startPort, endPort);

    WSADATA wsaData;
    int wsaResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (wsaResult != 0)
    {
        std::cerr << "\n     [error] WSAStartup Failed with error: " << wsaResult << endl;
        return 1;
    }
    string targetIP = resolveHostname(target);
    if (targetIP.empty())
    {
        std::cerr << "\n      [error] Unable to resolve Target: " << target << endl;
        WSACleanup();
        return 1;
    }

    printSeparator();
    cout << "    SCAN CONFIGURATION" << endl;
    printSeparator();

    cout << "   Target:         " << target;
    if (target != targetIP)
    {
        cout << "(" << targetIP << ")";
    }
    cout << endl;

    cout << "   Port Range:     " << startPort << "-" << endPort << endl;
    g_totalPorts = endPort - startPort + 1;

    cout << "   total Ports:    " << g_totalPorts << endl;
    cout << "   Timeout:        " << timeoutMs << "ms" << endl;
    cout << "   Method:         " << "TCP Connect Scan" << endl;
    cout << "   Threads:        " << thread::hardware_concurrency() << endl;

    printSeparator();
    cout << "\n     Starting Scan......." << endl;
    cout << endl;

    vector<int> allPorts;
    for (int p = startPort; p <= endPort; ++p)
    {
        allPorts.push_back(p);
    }

    unsigned int threadCount = thread::hardware_concurrency();
    if (threadCount == 0)
    {
        threadCount = 4;
    }
    if (threadCount >= (unsigned int)g_totalPorts)
        threadCount = g_totalPorts;

    vector<vector<int>> threadPorts(threadCount);
    for (size_t i = 0; i < allPorts.size(); ++i)
    {
        threadPorts[i % threadCount].push_back(allPorts[i]);
    }

    auto startTime = std::chrono::high_resolution_clock::now();

    vector<thread> threads;
    for (unsigned int t = 0; t < threadCount; ++t)
    {
        threads.emplace_back(scanWorker, targetIP, std::ref(threadPorts[t]), timeoutMs);
    }

    for (auto &th : threads)
    {
        th.join();
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);

    cout << "\r" << string(80, ' ') << "\r";
    std::sort(g_openPorts.begin(), g_openPorts.end());
    auto knownPorts = getwellknownports();

    cout << endl;

    printSeparator('*');
    cout << endl;
    cout << "   Scan Results" << endl;
    cout << endl;
    printSeparator('*');

    if (g_openPorts.empty())
    {
        cout << "\n    No Open Ports Found In Range " << startPort << "-" << endPort << "\n";
    }
    else
    {
        cout << "\n     " << std::left << std::setw(10) << "Port" << std::setw(12) << "State" << std::setw(15) << "Protocol" << "Service" << endl;

        cout << "   " << string(8, '-') << " " << string(10, '-') << " " << string(13, '-') << " " << string(20, '-') << endl;

        for (int port : g_openPorts)
        {
            string serviceName = "unknown";
            auto it = knownPorts.find(port);
            if (it != knownPorts.end())
            {
                serviceName = it->second;
            }

            cout << "    " << std::left << std::setw(10) << port << std::setw(12) << "Open" << std::setw(15) << "TCP" << serviceName << endl;
        }
    }
    cout << endl;
    printSeparator();
    cout << "   Scan Summary" << endl;
    printSeparator();

    cout << "   Target:        " << target;
    if (target != targetIP)
        cout << " (" << targetIP << ")";
    cout << endl;
    cout << "   Ports Scanned: " << g_totalPorts << endl;
    cout << "   Open Ports:    " << g_openPorts.size() << endl;
    cout << "   Closed Ports:  " << (g_totalPorts - (int)g_openPorts.size()) << endl;

    double seconds = duration.count() / 1000.0;
    cout << "   Scan Duration: " << std::fixed << std::setprecision(2) << seconds << "s" << endl;
    cout << "   Scan Rate:     " << std::fixed << std::setprecision(0) << (g_totalPorts / seconds) << " ports/sec" << endl;

    printSeparator();
    cout << "\n     Scan Completed " << "- " << g_openPorts.size() << " Open Port(s) Found." << "\n"
         << endl;

    WSACleanup();

    return 0;
}
