#include <iostream>
#include <fstream>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define BUFFER_SIZE 4096

int main() {

    // ===== НАСТРОЙКИ =====
    std::string host = "0.0.0.0";  // можно заменить на "localhost"
    std::string port = "8080";     // порт строкой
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

        char buffer[4096];
    std::string response;
    int bytes_received;

    while ((bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_received] = '\0';
        response += buffer;
    }
    std::string request =
        "POST / HTTP/1.1\r\n"
        "Host:"+ host +"\r\n"
        "Connection: close\r\n\r\n
        
        
        <!DOCTYPE html>
        <html lang='en'>
        <head>
            <meta charset='UTF-8'>
            <meta name='viewport' content='width=device-width, initial-scale=1.0'>
            <title>Page Title</title>
        </head>
        <body>
            <!-- All visible content goes here -->
            <h1>My First Heading</h1>
            <p>My first paragraph.</p>
        </body>
        </html>
        ";

    send(sockfd, request.c_str(), (int)request.length(), 0);

    file.close();

    shutdown(client_fd, SHUT_RDWR);
    shutdown(server_fd, SHUT_RDWR);

    freeaddrinfo(res);

    return 0;
}
