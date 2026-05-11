#include <algorithm>
#include <atomic>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include <sstream>

#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using std::cout;
using std::endl;
using std::lock_guard;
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
        {23, "Telnet"},
        {25, "SMTP"},
        {110, "POP3"},
        {143, "IMAP"},
        {465, "SMTPS"},
        {587, "SMTP"},
        {993, "IMAPS"},
        {995, "POP3S"},
        {53, "DNS"},
        {80, "HTTP"},
        {443, "HTTPS"},
        {8080, "HTTP-Proxy"},
        {88, "Kerberos"},
        {389, "LDAP"},
        {636, "LDAPS"},
        {445, "SMB"},
        {1433, "MSSQL"},
        {1521, "Oracle DB"},
        {3306, "MySQL"},
        {5432, "PostgreSQL"},
        {27017, "MongoDB"},
        {9042, "Cassandra"},
        {3389, "RDP"},
        {5900, "VNC"},
        {67, "DHCP-Server"},
        {68, "DHCP-Client"},
        {69, "TFTP"},
        {161, "SNMP"},
        {162, "SNMP-Trap"},
        {514, "Syslog"},
        {135, "MS-RPC"},
        {137, "NetBIOS-NS"},
        {138, "NetBIOS-DGM"},
        {139, "NetBIOS-SSN"},
        {111, "RPCbind"},
        {2049, "NFS"},
        {3000, "Dev-Server"},
        {5000, "UPnP / Flask"},
        {9090, "Prometheus"},
        {9200, "Elasticsearch"},
        {11211, "Memcached"},
    };
}

std::mutex g_outputMutex;
std::vector<int> g_openPorts;
std::mutex g_portMutex;
std::atomic<int> g_scannedCount{0};
int g_totalPorts = 0;