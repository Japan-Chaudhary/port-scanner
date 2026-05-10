#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <algorithm>
#include <thread>
#include <mutex>
#include <chrono>
#include <map>
#include <iomanip>
#include <atomic>

#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using std::cout;
using std::endl;
using std::map;
using std::mutex;
using std::setprecision;
using std::string;
using std::thread;
using std::vector;
using std::chrono::milliseconds;

std::map<int, string> getwellknownports()
{
    return {
        {20, "FTP-DATA"},
        {21, "FTP"},
        {22, "SSH"},
        {23, "TELNET"},
        {25, "SMTP"},
        {110, "POP3"},
        {143, "IMAP"},
        {465, "SMTPS"},
        {587, "SMTP"},
        {993, "IMAPS"},
        {995, "POP3"},
        {53, "DNS"},
        {80, "HTTP"},
        {443, "HTTPS"},
        {88, "Kerberos"},
        {389, "LDAP"},
        {636, "LDAPS"},
        {445, "SMB"},
        {3306, "MySQL"},
        {5432, "PostgreSQL"},
        {27017, "MongoDB"},
        {161, "SNMP"},
        {162, "SNMP-Trap"},
        {137, "NetBIOS-NS"},
        {138, "NetBIOS-DGM"},
        {139, "NetBIOS-SSN"}};
}

std::mutex g_outputMutex;
std::vector<int> g_openPorts;
std::mutex g_portMutex;
std::atomic<int> g_scannedCount{0};
int g_totalPorts = 0;