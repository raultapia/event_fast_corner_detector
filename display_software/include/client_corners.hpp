
/**
 * @file client_corners.hpp
 * @brief Interface for the client-side thread that receives and visualizes corner data.
 *
 * Declares the structure and thread function used to connect to the corner data server,
 * receive encoded corner events, and draw them on a shared image buffer.
 * 
 * @author Rodrigo Gordillo Durán
 */

#ifndef CLIENT_CORNERS_HPP
#define CLIENT_CORNERS_HPP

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

#define CORNERS_PORT 12345

/**
 * @struct thread_arg_client_corners
 * @brief Arguments passed to the corner reception thread.
 *
 * Contains shared data and configuration used to receive and visualize corner detections:
 * - `result`: Pointer to the output image to draw detected corners on.
 * - `result_mutex`: Mutex to synchronize access to the image.
 * - `server_IP_address`: IP address of the corner data server.
 * - `mode`: Operation mode ("camera" or "emulator").
 * - `num_events`: Number of corner events to accumulate before updating the image.
 */
typedef struct {
    cv::Mat* result;
    pthread_mutex_t* result_mutex;
    char server_IP_address[INET_ADDRSTRLEN];
    char mode[10];
    int num_events;
} thread_arg_client_corners;

void* thrd_client_corners(void* arg);

#endif // CLIENT_CORNERS_HPP
