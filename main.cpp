#include <iostream>
#include <sys/epoll.h>
#include <unistd.h>
#include <string>

int main() {
    int epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        std::cerr << "Failed to create epoll instance!" << std::endl;
        return 1;
    }

    int keyboard_fd = 0; 

    struct epoll_event ev;
    ev.events = EPOLLIN;
    ev.data.fd = keyboard_fd;

    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, keyboard_fd, &ev) == -1) {
        std::cerr << "Failed to add keyboard to epoll!" << std::endl;
        return 1;
    }

    std::cout << "Epoll is ready! Type something and press Enter..." << std::endl;

    struct epoll_event incoming_events[1];

    while (true) {
        int num_events = epoll_wait(epoll_fd, incoming_events, 1, -1);

        if (num_events == -1) {
            std::cerr << "Epoll wait failed!" << std::endl;
            break;
        }

        for (int i = 0; i < num_events; i++) {
            if (incoming_events[i].data.fd == keyboard_fd) {
                std::string input_line;
                std::getline(std::cin, input_line);
                
                std::cout << "-> Epoll woke up! You typed: " << input_line << std::endl;

                if (input_line == "exit") {
                    std::cout << "Exiting..." << std::endl;
                    close(epoll_fd);
                    return 0;
                }
            }
        }
    }

    close(epoll_fd);
    return 0;
}