#include <iostream>
#include <fstream>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define BUFFER_SIZE 4096

int main() {

    // ===== НАСТРОЙКИ =====
    std::string host = "http://www.slovyanka.kiev.ua/";  // можно заменить на "localhost"
    std::string port = "8080";     // порт строкой
    // =====================
    struct addrinfo hints{}, *res;

    hints.ai_family = AF_INET;        // IPv4
    hints.ai_socktype = SOCK_STREAM;  // TCP
    hints.ai_flags = AI_PASSIVE;

    if (getaddrinfo(host.c_str(), port.c_str(), &hints, &res) != 0) {
        std::cerr << "getaddrinfo error\n";
        return 1;
    }

    int server_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (server_fd < 0) {
        std::cerr << "Socket error\n";
        return 1;
    }

    if (bind(server_fd, res->ai_addr, res->ai_addrlen) < 0) {
        std::cerr << "Bind error\n";
        return 1;
    }

    listen(server_fd, 5);

    std::cout << "Server started on " << host << ":" << port << "\n";

    int client_fd = accept(server_fd, nullptr, nullptr);

    std::ofstream file("received.html");

    char buffer[BUFFER_SIZE];
    ssize_t bytes;

    while ((bytes = recv(client_fd, buffer, BUFFER_SIZE, 0)) > 0) {
        file.write(buffer, bytes);
    }

    std::cout << "HTML received and saved.\n";

    file.close();

    shutdown(client_fd, SHUT_RDWR);
    shutdown(server_fd, SHUT_RDWR);

    freeaddrinfo(res);

    return 0;
}
