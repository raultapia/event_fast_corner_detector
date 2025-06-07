
/**
 * @file main.cpp
 * @brief Client-side application for visualizing DVS events and corner detections.
 *
 * This program connects to two remote servers that stream event and corner data
 * over TCP. It creates threads to handle each data stream and renders synchronized
 * visualizations using OpenCV.
 *
 * Modes:
 * - "camera": Connects to live sensor-driven data
 * - "emulator": Replays pre-recorded data
 *
 * Signal-based synchronization is used to update display buffers in real time.
 * The application supports automatic image saving in emulator mode.
 * 
 * @author Rodrigo Gordillo Durán
 */
#include "main.hpp"

/**
 * @brief Empty signal handler (used for synchronous signal waiting via sigwaitinfo).
 */
void handler(int signo, siginfo_t *info, void *context){} // Synchronous

/**
 * @brief Main client application for visualizing events and corners.
 *
 * Connects to remote servers to receive event and corner data,
 * launches threads for handling each stream, and displays the
 * results using OpenCV in real time.
 *
 * The program supports two modes:
 * - "camera" for real-time sensor data
 * - "emulator" for offline playback
 *
 * @param argc Number of command-line arguments.
 * @param argv Expected format: <server_ip> <events_per_image> <camera|emulator>
 * @return Exit status: 0 on success, non-zero on failure.
 *
 * @note Uses signals (SIG_CORNERS_IMAGE, SIG_EVENTS_IMAGE) for synchronized updates.
 */
int main(int argc, char* argv[]) {

    char mode[10];

    thread_arg_client_corners arg_client_corners;
    thread_arg_client_events arg_client_events;
    pthread_t thrd_client_events_id, thrd_client_corners_id;

    pthread_mutex_t imshow_corners_mutex;
    pthread_mutex_t imshow_events_mutex;

    /* ImageBuffer Image Buffers */

    /* 240x180 window */
    cv::Mat corners_image_emulator(180, 240, CV_8UC3, cv::Scalar(139, 139, 139));
    cv::Mat events_image_emulator(180, 240, CV_8UC3, cv::Scalar(139, 139, 139));

    /* */
    cv::Mat events_display;
    cv::Mat corners_display;

    int scale = 2;

    /* SignalHandling Signal Setup */

    struct sigaction acc;
    int sig;
    sigset_t sen;
    siginfo_t info;

    sigemptyset(&sen);
    sigaddset(&sen, SIG_CORNERS_IMAGE);
    sigaddset(&sen, SIG_EVENTS_IMAGE);
    pthread_sigmask(SIG_BLOCK, &sen, nullptr);

    acc.sa_flags = SA_SIGINFO;  
    acc.sa_sigaction = handler;  
    sigemptyset(&acc.sa_mask);
    sigaction(SIG_CORNERS_IMAGE, &acc, nullptr);
    sigaction(SIG_EVENTS_IMAGE, &acc, nullptr);

    /* ArgumentParsing Parse CLI Arguments */

    if ( argc != 4 || (!strcmp(argv[3],"camera") && !strcmp(argv[3],"emulator")) ){
        std::cout << "Usage :" << argv[0] << " <server_ip_address> <events by image> <camera / emulator> " << std::endl;
        return 0;
    }

    strcpy(mode, argv[3]);

    /* MutexInit Initialize Mutexes */

    if (pthread_mutex_init(&imshow_corners_mutex, NULL) != 0) {
        std::cerr << "Error: Unable to initialize mutex" << std::endl;
        return 1;
    }

    if (pthread_mutex_init(&imshow_events_mutex, NULL) != 0) {
        std::cerr << "Error: Unable to initialize mutex" << std::endl;
        return 1;
    }
    
    int num_events = std::stoi(argv[2]);

    strncpy(arg_client_corners.server_IP_address, argv[1], sizeof(arg_client_corners.server_IP_address) - 1);
    strncpy(arg_client_events.server_IP_address, argv[1], sizeof(arg_client_events.server_IP_address) - 1);

    /* ThreadCorners Setup Client Corners Thread */

    arg_client_corners.server_IP_address[sizeof(arg_client_corners.server_IP_address) - 1] = '\0';
    arg_client_corners.result = &corners_image;
    arg_client_corners.result_mutex = &imshow_corners_mutex;
    arg_client_corners.num_events = num_events;
    
    strncpy(arg_client_corners.mode, mode, sizeof(arg_client_corners.mode) - 1);
    if (pthread_create(&thrd_client_corners_id, NULL, thrd_client_corners, (void*)&arg_client_corners) != 0) {
        std::cerr << "Error: Unable to create thread" << std::endl;
        return 1;
    }

    /* ThreadEvents Setup Client Events Thread */

    arg_client_events.server_IP_address[sizeof(arg_client_events.server_IP_address) - 1] = '\0';
    arg_client_events.result = &events_image;
    arg_client_events.result_mutex = &imshow_events_mutex;
    arg_client_events.num_events = num_events;

    strncpy(arg_client_events.mode, mode, sizeof(arg_client_events.mode) - 1);
    if (pthread_create(&thrd_client_events_id, NULL, thrd_client_events, (void*)&arg_client_events) != 0) {
        std::cerr << "Error: Unable to create thread" << std::endl;
        return 1;
    }

    /* DisplayLoop Display and Save Loop */

    while (1) {

        sig = sigwaitinfo(&sen, &info);

        // if( sig == SIG_EVENTS_IMAGE) {
        if( sig == SIG_CORNERS_IMAGE) {

            pthread_mutex_lock(&imshow_events_mutex);
            cv::imshow("Events", events_image);
            events_image = cv::Mat(180, 240, CV_8UC3, cv::Scalar(139, 139, 139));
            pthread_mutex_unlock(&imshow_events_mutex);

            pthread_mutex_lock(&imshow_corners_mutex);
            cv::imshow("Corners", corners_image);
            pthread_mutex_unlock(&imshow_corners_mutex);

            static int frame_counter = 0;
            std::string folder_events = "../images_events/";
            std::string folder_corners = "../images_corners/";
            std::string base_name = (!strcmp(mode, "camera")) ? "camera" : "emulator";

            // Save corners and event image
            if(!strcmp(mode, "camera")) {
                cv::imwrite(folder_corners + base_name + "/" + "corners_" + std::to_string(frame_counter) + ".png", corners_image);
                cv::imwrite(folder_events + base_name + "/" + "events_" + std::to_string(frame_counter) + ".png", events_image);
            } else {
                cv::imwrite(folder_corners + base_name + "/" + "corners_" +  std::to_string(frame_counter) + ".png", corners_image);
                cv::imwrite(folder_events + base_name + "/" + "events_" +  std::to_string(frame_counter) + ".png", events_image);
            }

            frame_counter++;
            
            cv::waitKey(1);
        } 

        else if( sig == SIGINT) {
            std::cout << "Finishing program\n";
            break;
        }

        else {
            std::cerr << "unexpected signal was received in main thread\n"; 
        }
    }

    /* Shutdown Cleanup */

    pthread_join(thrd_client_corners_id, NULL);
    std::cout << "client corners thread joined\n";

    pthread_join(thrd_client_events_id, NULL);
    std::cout << "client events thread joined\n";

    pthread_mutex_destroy(&imshow_corners_mutex);
    pthread_mutex_destroy(&imshow_events_mutex);

    std::cout << "Finished application\n";

    return 0;
}