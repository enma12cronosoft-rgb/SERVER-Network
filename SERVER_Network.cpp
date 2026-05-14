#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <winsock2.h>
#include <vector>
#include <string>

#pragma comment(lib, "ws2_32.lib")
using namespace std;

// CIFRADO XOR DINAMICO (MANTENEMOS EL MISMO PARA QUE TODOS SE ENTIENDAN)
string ultra_cifrado(string data) {
    string output = data;
    char key[] = {'K', 'E', 'R', 'N', 'E', 'L', '2', '6'};
    for (size_t i = 0; i < data.length(); i++) {
        output[i] = data[i] ^ key[i % 8] ^ (char)(i * 2);
    }
    return output;
}

int main() {
    system("cls");
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 1;

    cout << "=================================================" << endl;
    cout << "   SERVER-NETWORK // ALL-IN-ONE SYSTEM          " << endl;
    cout << "=================================================" << endl;

    cout << "\nCHOOSE YOUR ROLE:\n[1] BE THE SERVER MASTER (The Central Node)\n[2] BE A PARTNER (Connect to Group)\n\n>> ";
    int choice;
    cin >> choice;
    cin.ignore();

    if (choice == 1) {
        // --- MODO NODO MAESTRO (SERVIDOR) ---
        system("color 4F"); // Rojo para el jefe
        SOCKET master = socket(AF_INET, SOCK_STREAM, 0);
        u_long mode = 1;
        ioctlsocket(master, FIONBIO, &mode); // No bloqueante

        sockaddr_in server;
        server.sin_family = AF_INET;
        server.sin_addr.s_addr = INADDR_ANY;
        server.sin_port = htons(8888);

        bind(master, (struct sockaddr *)&server, sizeof(server));
        listen(master, 10);

        vector<SOCKET> partners;
        cout << "\n[MASTER]: SERVER RUNNING. WAITING FOR PARTNERS..." << endl;

        while (true) {
            SOCKET n = accept(master, NULL, NULL);
            if (n != INVALID_SOCKET) {
                partners.push_back(n);
                cout << "[ALERT]: PARTNER CONNECTED! (Total: " << partners.size() << ")" << endl;
            }

            for (size_t i = 0; i < partners.size(); i++) {
                char buffer[4096] = {0};
                int bytes = recv(partners[i], buffer, 4096, 0);
                if (bytes > 0) {
                    string msg_enc(buffer);
                    string msg_dec = ultra_cifrado(msg_enc);
                    cout << "[PARTNER " << i << "]: " << msg_dec << endl;

                    // BROADCAST: Reenviar a todos los demás
                    for (size_t j = 0; j < partners.size(); j++) {
                        send(partners[j], buffer, (int)msg_enc.length(), 0);
                    }
                }
            }
            Sleep(10);
            if (GetKeyState(VK_ESCAPE) & 0x8000) break; // Salir con ESC
        }
        closesocket(master);
    } 
    else {
        // --- MODO SOCIO (CLIENTE) ---
        system("color 1F"); // Azul para socios
        string ip, msg;
        cout << "\n[INPUT]: ENTER SERVER MASTER IP: ";
        getline(cin, ip);

        SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in server;
        server.sin_addr.s_addr = inet_addr(ip.c_str());
        server.sin_family = AF_INET;
        server.sin_port = htons(8888);

        if (connect(s, (struct sockaddr *)&server, sizeof(server)) == 0) {
            cout << "[SUCCESS]: CONNECTED TO NETWORK." << endl;
            while(true) {
                cout << "\nYOU >> ";
                getline(cin, msg);
                if (msg == "exit") break;

                string enc = ultra_cifrado(msg);
                send(s, enc.c_str(), (int)enc.length(), 0);
                
                // Recibir lo que otros dicen (breve espera)
                Sleep(100);
                char buffer[4096] = {0};
                int r = recv(s, buffer, 4096, 0);
                if (r > 0) {
                    cout << "\n[NETWORK]: " << ultra_cifrado(string(buffer)) << endl;
                }
            }
        } else {
            cout << "[ERROR]: SERVER NOT FOUND." << endl;
        }
        closesocket(s);
    }

    WSACleanup();
    return 0;
}