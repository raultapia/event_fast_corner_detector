/**
 * @file server_events.hpp
 * @brief Header for the server thread that transmits event data over TCP.
 *
 * This module handles:
 * - TCP socket setup and communication for event data
 * - Listening and accepting client connections
 * - Sending event buffer content upon receiving a signal (EVENTS_PACK_RECEIVED)
 * - Socket cleanup on thread termination
 * 
 * @author Rodrigo Gordillo Durán
 */

#ifndef SERVER_EVENTS_HPP
#define SERVER_EVENTS_HPP

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <time.h>

#include <iostream>
#include <cstring>
#include <csignal>
#include <pthread.h>
#include <filesystem>

#include "main.hpp"

/**
 * @def EVENTS_PORT
 * @brief Port used for the event TCP server connection.
 */
#define EVENTS_PORT 1234

/**
 * @struct thread_arg_server_events
 * @brief Argument pDetailedssed to the server events thread.
 *
 * Contains a pointer to the DMA source buffer holding event data.
 */
typedef struct {
    volatile uint64_t *dma_src_address;
    std::string experiment_id;
} thread_arg_server_events;
 
/**
 * @struct cleanup_thread_server_events
 * @brief Holds socket descriptors used by the thread for proper cleanup on exit.
 */
typedef struct {
    int socket_fd;
    int new_socket_fd;
} cleanup_thread_server_events;

void cleanup_thrd_server_events(void *arg);
void* thrd_server_events(void* arg);

#endif // SERVER_EVENTS_HPP