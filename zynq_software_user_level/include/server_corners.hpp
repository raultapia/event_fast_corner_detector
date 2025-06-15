/**
 * @file server_corners.hpp
 * @brief Header for the server thread that transmits corner data over TCP.
 *
 * This module handles:
 * - TCP server socket setup for transmitting corner data
 * - Listening for incoming connections
 * - Sending data when signaled via CORNER_PACK_RECEIVED
 * - Cleanup logic on thread cancellation
 * 
 * @author Rodrigo Gordillo Durán
 */

#ifndef SERVER_CORNERS_HPP
#define SERVER_CORNERS_HPP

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
 * @def CORNERS_PORT
 * @brief Default port number used by the corner data TCP server.
 */
#define CORNERS_PORT 12345

/**
 * @struct thread_arg_server_corners
 * @brief Thread argument structure for the corner server.
 *
 * Holds a pointer to the DMA destination buffer from which data will be sent.
 */
typedef struct {
    volatile uint64_t *dma_dest_address;
    std::string experiment_id;
} thread_arg_server_corners;

/**
 * @struct cleanup_thread_server_corners
 * @brief Structure used for thread cleanup, holds open socket file descriptors.
 */
typedef struct {
    int socket_fd;
    int new_socket_fd;
} cleanup_thread_server_corners;

void cleanup_thrd_server_corners(void *arg);
void* thrd_server_corners(void* arg);

#endif // SERVER_CORNERS_HPP