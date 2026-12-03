#include <arpa/inet.h> // Provides inet_ntop() and IP address conversion functions
#include <errno.h>     // Provides errno for checking system-call errors
#include <netdb.h>     // Provides getaddrinfo(), freeaddrinfo(), and addrinfo
#include <netinet/in.h> // Provides IPv4 and IPv6 address structures
#include <signal.h>     // Provides signal handling functions and sigaction
#include <stdio.h>      // Provides printf(), fprintf(), and perror()
#include <stdlib.h>     // Provides exit()
#include <string.h>     // Provides memset()
#include <sys/socket.h> // Provides socket(), bind(), listen(), accept(), send()
#include <sys/types.h>  // Provides system data types such as pid_t
#include <sys/wait.h>   // Provides waitpid() and WNOHANG
#include <unistd.h>     // Provides close() and fork()

#define PORT "3490" // Port number clients will use to connect to the server
#define BACKLOG 10  // Maximum number of pending connections in the queue

// Signal handler called when a child process terminates
void sigchld_handler(int s) {
    (void)s; // Explicitly mark s as unused to prevent compiler warnings

    // Save the current value of errno because waitpid() might modify it
    int saved_errno = errno;

    // Reap all terminated child processes without blocking
    while (waitpid(-1, NULL, WNOHANG) > 0)
        ; // Empty loop body: continue while terminated children are found

    // Restore errno to its original value
    errno = saved_errno;
}

// Extract the IP address from a sockaddr structure (IPv4 or IPv6)
void *get_in_addr(struct sockaddr *sa) {
    // Check whether the address belongs to IPv4
    if (sa->sa_family == AF_INET) {
        // Cast to sockaddr_in and return the IPv4 address
        return &(((struct sockaddr_in *)sa)->sin_addr);
    }

    // Otherwise, cast to sockaddr_in6 and return the IPv6 address
    return &(((struct sockaddr_in6 *)sa)->sin6_addr);
}

int main(void) {
    // sockfd: listening socket; new_fd: socket for an accepted connection
    int sockfd, new_fd;

    // hints: address resolution preferences
    // servinfo: linked list of possible address configurations
    // p: iterator used to traverse the address configurations
    struct addrinfo hints, *servinfo, *p;

    // Stores the connecting client's IPv4 or IPv6 address
    struct sockaddr_storage their_addr;

    // Stores the size of the client's address structure
    socklen_t sin_size;

    // Structure used to configure signal handling
    struct sigaction sa;

    // Value passed to setsockopt() to enable SO_REUSEADDR
    int yes = 1;

    // Buffer large enough to hold an IPv4 or IPv6 address as text
    char s[INET6_ADDRSTRLEN];

    // Stores the return value from getaddrinfo()
    int rv;

    // Initialize all fields of hints to zero
    memset(&hints, 0, sizeof hints);

    // Allow either IPv4 or IPv6 addresses
    hints.ai_family = AF_UNSPEC;

    // Request TCP stream sockets
    hints.ai_socktype = SOCK_STREAM;

    // Automatically use the machine's local IP addresses
    hints.ai_flags = AI_PASSIVE;

    // Resolve the local address and port into socket address structures
    if ((rv = getaddrinfo(NULL, PORT, &hints, &servinfo)) != 0) {

        // Print the address resolution error
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rv));

        // Exit with an error status
        return 1;
    }

    // Iterate through all available address configurations
    for (p = servinfo; p != NULL; p = p->ai_next) {

        // Create a socket using the current address configuration
        if ((sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) ==
            -1) {

            // Print the socket creation error
            perror("server: socket");

            // Try the next address configuration
            continue;
        }

        // Allow the socket to reuse a local address and port
        if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) ==
            -1) {

            // Print the socket configuration error
            perror("setsockopt");

            // Terminate the program
            exit(1);
        }

        // Associate the socket with the selected local IP address and port
        if (bind(sockfd, p->ai_addr, p->ai_addrlen) == -1) {

            // Close the socket because binding failed
            close(sockfd);

            // Print the binding error
            perror("server: bind");

            // Try the next available address configuration
            continue;
        }

        // Successfully created and bound the socket; stop searching
        break;
    }

    // Release the memory allocated by getaddrinfo()
    freeaddrinfo(servinfo);

    // Check whether all address configurations failed
    if (p == NULL) {

        // Report that the server could not bind to an address
        fprintf(stderr, "server: failed to bind\n");

        // Exit with an error status
        exit(1);
    }

    // Put the socket into listening mode
    if (listen(sockfd, BACKLOG) == -1) {

        // Print the listening error
        perror("listen");

        // Terminate the program
        exit(1);
    }

    // Set sigchld_handler as the handler for SIGCHLD
    sa.sa_handler = sigchld_handler;

    // Initialize the signal mask to block no additional signals
    sigemptyset(&sa.sa_mask);

    // Automatically restart certain interrupted system calls
    sa.sa_flags = SA_RESTART;

    // Register the signal handler for terminated child processes
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {

        // Print the signal registration error
        perror("sigaction");

        // Terminate the program
        exit(1);
    }

    // Inform the user that the server is ready for connections
    printf("server: waiting for connections...\n");

    // Main server loop: continuously accept incoming connections
    while (1) {

        // Set the size of the client's address structure
        sin_size = sizeof their_addr;

        // Accept an incoming client connection
        // This blocks until a client connects or an error occurs
        new_fd = accept(sockfd, (struct sockaddr *)&their_addr, &sin_size);

        // Check whether accepting the connection failed
        if (new_fd == -1) {

            // Print the accept error
            perror("accept");

            // Return to the beginning of the loop
            continue;
        }

        // Convert the client's binary IP address into readable text
        inet_ntop(their_addr.ss_family,
                  get_in_addr((struct sockaddr *)&their_addr), s, sizeof s);

        // Display the IP address of the connected client
        printf("server: got connection from %s\n", s);

        // Create a child process to handle the client connection
        if (!fork()) {

            // Child process: it does not need the listening socket
            close(sockfd);

            // Send 13 bytes containing "Hello, world!" to the client
            if (send(new_fd, "Hello, world!", 13, 0) == -1)

                // Print an error if sending fails
                perror("send");

            // Close the client's connection socket
            close(new_fd);

            // Terminate the child process
            exit(0);
        }

        // Parent process: it does not need the accepted client socket
        close(new_fd);
    }

    // Return success (normally unreachable because the loop runs forever)
    return 0;
}

// gcc -Wall -Wextra -Wpedantic -g server.c -o server
// test in another terminal with: nc localhost 3490
