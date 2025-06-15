/**
 * @file server_events.cpp
 * @brief Server thread that transmits event stream data over a TCP connection.
 *
 * Listens for client connections and sends 256 64-bit DVS event values each time
 * a EVENTS_PACK_RECEIVED signal is received.
 *
 * @author Rodrigo Gordillo Durán
 */

#include "server_events.hpp"

/**
 * @brief Cleanup routine for the server_events thread.
 *
 * Closes the open socket file descriptors upon thread cancellation.
 *
 * @param arg Pointer to a cleanup_thread_server_events struct containing socket FDs.
 */
void cleanup_thrd_server_events(void *arg) {
    cleanup_thread_server_events *thrd_sockets_fd = (cleanup_thread_server_events *)arg;
    close(thrd_sockets_fd->socket_fd);
    close(thrd_sockets_fd->new_socket_fd);
}

/**
 * @brief Server thread that sends DVS event data to a TCP client.
 *
 * This thread:
 * - Creates and binds a TCP socket
 * - Waits for a client connection
 * - Waits for EVENTS_PACK_RECEIVED signals from the kernel
 * - Reads 256 DVS events from the DMA buffer and sends them over the socket
 *
 * Includes cancellation-safe resource cleanup via pthread cleanup handlers.
 *
 * @param arg Pointer to a thread_arg_server_events structure containing the DMA buffer pointer.
 * @return Always returns nullptr (thread exit).
 */
void* thrd_server_events(void* arg) {

    thread_arg_server_events *args = (thread_arg_server_events *)arg;

    cleanup_thread_server_events sockets_fd;

    uint64_t buffer_events[256]; 
    int x, y, pol, ts;

    int socket_events_fd = 0, new_socket_events_fd = 0;
    struct sockaddr_in serv_events_addr;
    sigset_t sen;
    int sig;
    siginfo_t info;
    sigemptyset(&sen);
    sigaddset(&sen, EVENTS_PACK_RECEIVED);

    // Create directory
    std::string folder_events = "../logs/" + args->experiment_id + "/"; 
    std::filesystem::create_directories(folder_events);
    std::filesystem::permissions(folder_events, std::filesystem::perms::owner_all | std::filesystem::perms::group_all,
        std::filesystem::perm_options::add);
    std::ofstream output_file;
    output_file.open(folder_events + "events_log.txt"); 

    // Create socket
    socket_events_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_events_fd < 0) {
        perror("[Server events] : Error creating socket");
        return nullptr;
    }

    // Initialize server address structure
    memset(&serv_events_addr, 0, sizeof(serv_events_addr));
    serv_events_addr.sin_family = AF_INET;
    serv_events_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_events_addr.sin_port = htons(EVENTS_PORT);

    // Bind socket
    if (bind(socket_events_fd, (struct sockaddr*)&serv_events_addr, sizeof(serv_events_addr)) < 0) {
        perror("[Server events] : Error binding socket");
        close(socket_events_fd);
        return nullptr;
    }

    // Listen on socket
    if (listen(socket_events_fd, 5) < 0) {
        perror("[Server events] : Error listening on socket");
        close(socket_events_fd);
        return nullptr;
    }

    printf("[Server events] : Server ready\n");

    // Accept connection
    new_socket_events_fd = accept(socket_events_fd, (struct sockaddr*)NULL, NULL);
    if (new_socket_events_fd < 0) {
        perror("[Server events] : Error accepting connection"); 
        close(socket_events_fd);
        return nullptr;
    }
    printf("[Server events] : Connection accepted\n");

    sockets_fd.socket_fd = socket_events_fd;
    sockets_fd.new_socket_fd = new_socket_events_fd;

    pthread_cleanup_push(cleanup_thrd_server_events, (void *)&sockets_fd); // Register cleanup function

    while (1) {

        sig = sigwaitinfo(&sen, &info);
 
        if (sig == EVENTS_PACK_RECEIVED) {

            memcpy(buffer_events, (const void*)args->dma_src_address, sizeof(buffer_events));
            
            for(int i = 0 ; i < 256 ; i++){
                x = (buffer_events[i] >> 49);
                y = (buffer_events[i] >> 34) & 0x7FFF; 
                pol = (buffer_events[i] >> 32) & 0b11; 
                ts = (buffer_events[i]) & 0xFFFFFFFF;
                output_file << ", x: " << x << ", y: " << y << ", ts: " << ts << "\n";
            }


            ssize_t sentBytes = write(new_socket_events_fd, buffer_events, sizeof(buffer_events));
            if (sentBytes < 0) {
                perror("[Server events] : Error writing to socket");
                break;
            } else if (sentBytes != sizeof(buffer_events)) {
                fprintf(stderr, "[Server events] : Warning - Partial data sent\n");
            }
        }   

        else {
            std::cerr << "[Server events] : unexpected signal was received\n";
            break;
        }
    }

    output_file.close();
    pthread_cleanup_pop(1);

    return nullptr;
}
