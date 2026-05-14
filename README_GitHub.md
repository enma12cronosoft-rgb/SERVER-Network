# EnmaLink Final: Encrypted P2P & Group Network
![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)
![Version: 1.0.0](https://img.shields.io/badge/Version-1.0.0-green.svg)

**EnmaLink Final** is a high-performance, lightweight, and secure communication tool written in C++ using WinSock2. It allows users to create decentralized P2P connections or centralize communications through a Master Node (Server) for group chats within a local network (LAN/Wi-Fi).

## Key Features
- **Ultra-Compact:** Executable size is only ~60KB.
- **Dynamic Encryption:** Custom XOR-based encryption with multi-layered keys.
- **Dual Mode:** Operate as a 'Master Node' (Server) or 'Partner' (Client) within a single executable.
- **Low Profile:** Minimal resource footprint, optimized for legacy and modern systems.
- **Anonymous:** No logs or traces left on the operating system.

## How It Works
1. **Master Node:** One user starts the system as the Server. This node acts as the bridge for all partners.
2. **Partners:** Up to 10 users connect to the Master Node's IP address.
3. **Broadcasting:** Messages sent by any partner are instantly encrypted, relayed by the Master, and decrypted by the rest of the group.

## Technical Details
- **Language:** C++
- **API:** Windows Sockets 2 (ws2_32.lib)
- **Encryption:** Dynamic XOR Logic with rolling keys.
- **Compatibility:** Windows XP/7/10/11 (Optimized for OptiPlex hardware).

## Installation & Usage
1. Download the `EnmaLink_Final.exe` from the releases section.
2. Run the executable.
3. Choose Role [1] for Server or [2] for Partner.
4. If joining, enter the Master's IP.
5. Communicate securely.

---
*Developed for educational and privacy-focused communication.*
