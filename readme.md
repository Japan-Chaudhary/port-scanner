# 🔍 TCP Port Scanner

A feature-rich TCP port scanner built in C++ using Winsock2 socket programming.

## Features

- **TCP Connect Scanning** — Full TCP 3-way handshake to detect open ports
- **Multi-threaded Scanning** — Uses Windows thread pool for fast parallel scanning
- **Well-Known Port Identification** — Identifies 50+ common services (HTTP, SSH, FTP, etc.)
- **Flexible Port Ranges** — Scan specific ports, ranges, or all 65535 ports
- **Timeout Control** — Configurable connection timeout to balance speed and accuracy
- **Scan Summary** — Displays scan duration, open/closed port counts, and detected services

## Usage

```
port_scanner.exe <target_ip> [start_port] [end_port] [timeout_ms]

Arguments:
  target_ip   — Target IP address or hostname
  start_port  — Starting port number (default: 1)
  end_port    — Ending port number (default: 1024)
  timeout_ms  — Connection timeout in ms (default: 300)
```

### Run

```bash
# Scan common ports on localhost
port_scanner.exe 127.0.0.1

# Scan a specific port range
port_scanner.exe 192.168.1.1 1 1024

# Scan with custom timeout (milliseconds)
port_scanner.exe 192.168.1.1 1 65535 500
```

## Common Ports Reference

| Port | Protocol | Service    |
| ---- | -------- | ---------- |
| 21   | TCP      | FTP        |
| 22   | TCP      | SSH        |
| 23   | TCP      | Telnet     |
| 25   | TCP      | SMTP       |
| 53   | TCP/UDP  | DNS        |
| 80   | TCP      | HTTP       |
| 110  | TCP      | POP3       |
| 143  | TCP      | IMAP       |
| 443  | TCP      | HTTPS      |
| 3306 | TCP      | MySQL      |
| 3389 | TCP      | RDP        |
| 5432 | TCP      | PostgreSQL |
| 8080 | TCP      | HTTP Proxy |

## Concepts Covered

- **Socket Programming**: Creating TCP sockets with Winsock2 API
- **TCP 3-Way Handshake**: SYN → SYN-ACK → ACK connection establishment
- **Non-blocking I/O**: Using `select()` for timeout-controlled connections
- **Multi-threading**: Parallel scanning using `std::thread`
- **Network Byte Order**: `htons()`, `inet_addr()` for proper byte ordering
- **Error Handling**: Graceful handling of connection failures and timeouts
