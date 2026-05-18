/**********************************************
 * @author: Sivamani Vanaraj
 * @description: Test on pipe with epoll
 **********************************************/

#include <iostream>
#include <sys/epoll.h>
#include <unistd.h>
#include <cstring>

int main() {
    int epoll_fd = epoll_create1(0);
    
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("Pipe failed");
        return 1;
    }
    
    int pid =fork();
    if(pid<0){
        std::cout<<"Fork failed";
    }

    if(pid==0){
        std::cout << "Writing data to the pipe..." << std::endl;
        sleep(3);  // Artificial delay to simulate work before writing to the pipe
        const char* message = "Signal!";
        write(pipefd[1], message, strlen(message) + 1); // Write to the other end
    } else {
        struct epoll_event ev;
        ev.events = EPOLLIN;
        ev.data.fd = pipefd[0];

        if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, pipefd[0], &ev) == -1) {
            perror("epoll_ctl failed");
            return 1;
        }

        struct epoll_event incoming_events[1];
        int num_events = epoll_wait(epoll_fd, incoming_events, 1, 4000); // 5 second timeout

        if (num_events > 0) {
            if (incoming_events[0].data.fd == pipefd[0]) {
                char buffer[100];
                read(pipefd[0], buffer, sizeof(buffer));
                std::cout << "-> Epoll woke up! Pipe received: " << buffer << std::endl;
            }
        } else {
            std::cout << "Timeout or no events." << std::endl;
        }
    }

    
    close(pipefd[0]);
    close(pipefd[1]);
    close(epoll_fd);
    return 0;
}