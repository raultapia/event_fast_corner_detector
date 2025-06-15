/**
 * @file server_corners.cpp
 * @brief Thread that acts as a TCP server sending corner data to a client.
 *
 * Listens for incoming connections and sends 256 64-bit corner values each
 * time a CORNER_PACK_RECEIVED signal is received.
 * 
 * @author Rodrigo Gordillo Durán
 */

#include "server_corners.hpp"

/**
 * @brief Cleanup routine for the server_corners thread.
 *
 * Closes the open socket file descriptors upon thread cancellation.
 *
 * @param arg Pointer to a cleanup_thread_server_corners struct with socket FDs.
 */
void cleanup_thrd_server_corners(void *arg) {
    cleanup_thread_server_corners *thrd_sockets_fd = (cleanup_thread_server_corners *)arg;
    close(thrd_sockets_fd->socket_fd);
    close(thrd_sockets_fd->new_socket_fd);
}

/**
 * @brief Server thread that sends corner data to a client via TCP.
 *
 * This thread:
 * - Waits for a TCP client to connect
 * - Waits for CORNER_PACK_RECEIVED signals
 * - Reads 256 corner events from the DMA buffer
 * - Sends them over the socket to the client
 *
 * Registers a cleanup handler to ensure sockets are closed on cancellation.
 *
 * @param arg Pointer to a thread_arg_server_corners structure containing the DMA buffer pointer.
 * @return Always returns nullptr (thread exit).
 */
void* thrd_server_corners(void* arg) {

    thread_arg_server_corners *args = (thread_arg_server_corners *)arg;

    cleanup_thread_server_corners sockets_fd;

    uint64_t buffer_corners[256];
    int x, y, pol, ts;

    int socket_corners_fd = 0, new_socket_corners_fd = 0;
    struct sockaddr_in serv_corners_addr;
    sigset_t sen;
    int sig;
    siginfo_t info;
    sigemptyset(&sen);
    sigaddset(&sen, CORNER_PACK_RECEIVED);

    // Create directory
    std::string folder_corners = "../logs/" + args->experiment_id + "/"; 
    std::filesystem::create_directories(folder_corners);
    std::filesystem::permissions(folder_corners, std::filesystem::perms::owner_all | std::filesystem::perms::group_all,
        std::filesystem::perm_options::add);
    std::ofstream output_file;
    output_file.open(folder_corners + "corners_log.txt"); 

    // Create socket
    socket_corners_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_corners_fd < 0) {
        perror("[Server corners] : Error creating socket");
        return nullptr;
    }

    // Initialize server address structure
    memset(&serv_corners_addr, 0, sizeof(serv_corners_addr));
    serv_corners_addr.sin_family = AF_INET;
    serv_corners_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_corners_addr.sin_port = htons(CORNERS_PORT);

    // Bind socket
    if (bind(socket_corners_fd, (struct sockaddr*)&serv_corners_addr, sizeof(serv_corners_addr)) < 0) {
        perror("[Server corners] : Error binding socket");
        close(socket_corners_fd);
        return nullptr;
    }

    // Listen on socket
    if (listen(socket_corners_fd, 5) < 0) {
        perror("[Server corners] : Error listening on socket");
        close(socket_corners_fd);
        return nullptr;
    }

    printf("[Server corners] : Server ready\n");

    // Accept connection
    new_socket_corners_fd = accept(socket_corners_fd, (struct sockaddr*)NULL, NULL);
    if (new_socket_corners_fd < 0) {
        perror("[Server corners] : Error accepting connection"); 
        close(socket_corners_fd);
        return nullptr;
    }
    printf("[Server corners] : Connection accepted\n");

    sockets_fd.socket_fd = socket_corners_fd;
    sockets_fd.new_socket_fd = new_socket_corners_fd;

    pthread_cleanup_push(cleanup_thrd_server_corners, (void *)&sockets_fd); // Register cleanup function

    while (1) {

        sig = sigwaitinfo(&sen, &info);

        if (sig == CORNER_PACK_RECEIVED) {

            memcpy(buffer_corners, (const void*)args->dma_dest_address, sizeof(buffer_corners));

            for(int i = 0 ; i < 256 ; i++){
                x = (buffer_corners[i] >> 49);
                y = (buffer_corners[i] >> 34) & 0x7FFF; 
                pol = (buffer_corners[i] >> 32) & 0b11; 
                ts = (buffer_corners[i]) & 0xFFFFFFFF;
                output_file << ", x: " << x << ", y: " << y << ", ts: " << ts << "\n";
                printf("i: %d, x: %d, y: %d, ts: %d\n", i, x, y, ts);
                fflush(stdout);
            }

            ssize_t sentBytes = write(new_socket_corners_fd, buffer_corners, sizeof(buffer_corners));

            if (sentBytes < 0) {
                perror("[Server corners] : Error writing to socket");
                break;
            } else if (sentBytes != sizeof(buffer_corners)) {
                fprintf(stderr, "[Server corners] : Warning - Partial data sent\n");
            }
        }

        else {
            std::cerr << "[Server corners] : unexpected signal was received\n";
            break;
        }
    }

    output_file.close();
    pthread_cleanup_pop(1);

    return nullptr;
}
