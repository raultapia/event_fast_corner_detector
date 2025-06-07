/**
 * @file client_events.cpp
 * @brief Handles reception and visualization of DVS event data from the server.
 *
 * This module implements a client that connects to the event server over TCP,
 * decodes streamed 64-bit event packets, and renders them on an OpenCV canvas
 * in real time.
 * 
 * @author Rodrigo Gordillo Durán
 */

#include "client_events.hpp"

/**
 * @brief Client thread for receiving and displaying DVS events.
 *
 * Connects to the event server, receives packets of 64-bit events, extracts
 * x/y coordinates and polarity, and visualizes them in a thread-safe image buffer.
 *
 * @param arg Pointer to a thread_arg_client_corners struct containing: 
 *  - Target display image
 *  - Mutex for image update
 *  - Server IP and mode ("camera" or "emulator")
 *  - Event count per image
 * @return nullptr on thread completion or failure.
 */
void* thrd_client_events(void* arg)
{
    thread_arg_client_events *args = (thread_arg_client_events *)arg;

    int socket_events_fd = 0, n = 0;
    uint64_t events_buffer[256]; 
    struct sockaddr_in client_events_addr;
	int x, y, pol;

    cv::Mat result_events = cv::Mat(180, 240, CV_8UC3, cv::Scalar(139, 139, 139));

	int cont = 0;
	int scale = 2;

    if((socket_events_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        printf("[Client events] : Error creating socket \n");
        return nullptr;
    }

    client_events_addr.sin_family = AF_INET;
    client_events_addr.sin_port = htons(EVENTS_PORT); 

    if(inet_pton(AF_INET, args->server_IP_address, &client_events_addr.sin_addr) <= 0)
    {
        printf("[Client events] : inet_pton error occurred\n");
        return nullptr;
    }

    if(connect(socket_events_fd, (struct sockaddr *)&client_events_addr, sizeof(client_events_addr)) < 0)
    {
        printf("[Client events] : Error connecting \n");
        return nullptr;
    }

    while((n = read(socket_events_fd, events_buffer, sizeof(events_buffer))) > 0)
    {
        
        for(int i = 0; i < n / sizeof(uint64_t); i++)
        {	
			cont++; 

			x = (events_buffer[i] >> 49);
			y = (events_buffer[i] >> 34) & 0x7FFF; 
            pol = (events_buffer[i] >> 32) & 0b11; 
            
            if (x >= 0 && x < 240 && y >= 0 && y < 180)
            {
                pthread_mutex_lock(args->result_mutex);
                cv::Vec3b& pixel = (*args->result).at<cv::Vec3b>(y, x);

                if(pol == 0b01){
                    pixel[0] = 139; // Blue 
                    pixel[1] = 0;   // Green
                    pixel[2] = 0;   // Red
                }
                else{
                    pixel[0] = 0; // Blue
                    pixel[1] = 0;   // Green
                    pixel[2] = 139;   // Red
                }
                
                pthread_mutex_unlock(args->result_mutex);
            }
        }	
    }

    if(n < 0)
    {
        printf("[Client events] : Read error \n");
    }

    close(socket_events_fd);
    return nullptr;
}
