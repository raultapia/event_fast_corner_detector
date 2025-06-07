
/**
 * @file client_corners.cpp
 * @brief Receives and visualizes corner detection results from the server.
 *
 * Establishes a TCP connection to the corner stream server, decodes 64-bit
 * corner packets into pixel locations and polarity, and updates the shared
 * image buffer for visualization.
 * 
 * @author Rodrigo Gordillo Durán
 */

#include "client_corners.hpp"

/**
 * @brief Thread function for receiving and displaying corner detections.
 *
 * Connects to the server, receives encoded 64-bit corner events,
 * decodes each event to (x, y, polarity), and visualizes it in a
 * temporary image buffer. Once a configured number of events are received,
 * the buffer is pushed to a shared result and signaled for display.
 *
 * @param arg Pointer to a thread_arg_client_corners struct containing: 
 *  - Target display image
 *  - Mutex for image update
 *  - Server IP and mode ("camera" or "emulator")
 *  - Event count per image
 * @return nullptr when the thread exits.
 */
void* thrd_client_corners(void* arg)
{
    thread_arg_client_corners *args = (thread_arg_client_corners *)arg;

    int socket_corners_fd = 0, n = 0;
    uint64_t corners_buffer[256]; 
    struct sockaddr_in client_corners_addr;

    cv::Mat result_corners= cv::Mat(180, 240, CV_8UC3, cv::Scalar(139, 139, 139));

    cv::Vec3b* pixel = nullptr;

	int x,y,pol; 

	int cont = 0;
    int scale = 2;

    if((socket_corners_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        printf("[Client corners] : Error creating socket \n");
        return nullptr;
    }

    client_corners_addr.sin_family = AF_INET;
    client_corners_addr.sin_port = htons(CORNERS_PORT); 

    if(inet_pton(AF_INET, args->server_IP_address, &client_corners_addr.sin_addr) <= 0)
    {
        printf("[Client corners] : inet_pton error occurred\n");
        return nullptr;
    }

    if(connect(socket_corners_fd, (struct sockaddr *)&client_corners_addr, sizeof(client_corners_addr)) < 0)
    {
        printf("[Client corners] : Error connecting \n");
        return nullptr;
    }

    while((n = read(socket_corners_fd, corners_buffer, sizeof(corners_buffer))) > 0)
    {
        for(int i = 0; i < n / sizeof(uint64_t); i++)
        {	
            cont++;

            x = (corners_buffer[i] >> 49);
			y = (corners_buffer[i] >> 34) & 0x7FFF; 
            pol = (corners_buffer[i] >> 32) & 0b11;

			printf("i : %d, x = %d, y = %d\n", i, x, y);
            
            pixel = &result_corners.at<cv::Vec3b>(y, x);

            if (pol == 0b01) {
                (*pixel)[0] = 139; // Blue
                (*pixel)[1] = 0;   // Green
                (*pixel)[2] = 0;   // Red
            } else {
                (*pixel)[0] = 0;   // Blue
                (*pixel)[1] = 0;   // Green
                (*pixel)[2] = 139; // Red
}

            if(cont==args->num_events){

				cont = 0;
                pthread_mutex_lock(args->result_mutex);
                *args->result = result_corners.clone();
                pthread_mutex_unlock(args->result_mutex);
                
                result_corners = cv::Mat(180, 240, CV_8UC3, cv::Scalar(139, 139, 139));
                kill(getpid(), SIG_CORNERS_IMAGE);
			} 
        }	
    }

    if(n < 0)
    {
        printf("[Client corners] : Read error \n");
    }

    close(socket_corners_fd);
    return nullptr;
}
