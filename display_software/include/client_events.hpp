
/**
 * @file client_events.hpp
 * @brief Interface for the client-side thread that receives and visualizes DVS event data.
 *
 * Defines the structure for thread arguments and declares the event reception thread
 * that connects to the server, processes streamed event packets, and renders them to a display buffer.
 * 
 * @author Rodrigo Gordillo Durán
 */


#ifndef CLIENT_EVENTS_HPP
#define CLIENT_EVENTS_HPP

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>

#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp> 

#include "main.hpp"

#define EVENTS_PORT 1234

/**
 * @struct thread_arg_client_events
 * @brief Arguments passed to the event reception thread.
 *
 * Contains shared data and configuration parameters for the event-handling thread:
 * - `result`: Pointer to the image buffer to be updated with events.
 * - `result_mutex`: Pointer to a mutex protecting access to the image buffer.
 * - `server_IP_address`: Server IP address as a string.
 * - `mode`: Operation mode ("camera" or "emulator").
 * - `num_events`: Number of events expected before triggering a frame update.
 */
typedef struct {
    cv::Mat* result;
    pthread_mutex_t* result_mutex;
    char server_IP_address[INET_ADDRSTRLEN];
    char mode[10];
    int num_events;
} thread_arg_client_events;

void* thrd_client_events(void* arg);

#endif // CLIENT_EVENTS_HPP
