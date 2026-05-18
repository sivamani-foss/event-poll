/**********************************************
 * @author: Sivamani Vanaraj
 * @description: Test on multiple file descriptors with epoll
 **********************************************/

#include <iostream>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main() {
    int epoll_fd = epoll_create1(0);

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int keyboard_fd = 0;
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 3);

    struct epoll_event ev;
    ev.events = EPOLLIN;
    ev.data.fd = server_fd;

    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &ev) == -1) {
        perror("epoll_ctl network failed");
        return 1;
    }

    struct epoll_event evk;
    evk.events = EPOLLIN;
    evk.data.fd = keyboard_fd;

    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, keyboard_fd, &evk) == -1) {
        perror("epoll_ctl keyboard failed");
        return 1;
    }

    std::cout << "Server listening on port 8080. Try connecting using: nc localhost 8080" << std::endl;

    struct epoll_event incoming_events[1];
    
    int num_events = epoll_wait(epoll_fd, incoming_events, 1, -1); 

    if (num_events > 0) {
        if (incoming_events[0].data.fd == server_fd) {
            std::cout << "-> Epoll woke up! A network client is knocking on the door." << std::endl;
            
            int client_fd = accept(server_fd, nullptr, nullptr);
            std::cout << "Connection accepted on client FD: " << client_fd << std::endl;
            
            close(client_fd);
        }
        
        if (incoming_events[0].data.fd == keyboard_fd) {
            std::cout << "-> Epoll woke up! A keyboard client is knocking on the door." << std::endl;
            std::string input_line;
            getline(std::cin, input_line);
            std::cout << "Input received: " << input_line << std::endl;
        }
    }

    close(server_fd);
    close(keyboard_fd);
    close(epoll_fd);
    return 0;
}