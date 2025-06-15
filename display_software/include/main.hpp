
/**
 * @file main.hpp
 * @brief Interface for the main thread that receives and visualizes corner and event data.
 * 
 * @author Rodrigo Gordillo Durán
 */

#include <iostream>
#include <string> 
#include <cstring> 
#include <pthread.h>
#include <csignal>
#include <opencv2/opencv.hpp> 
#include <filesystem>

#define SIG_EVENTS_IMAGE (SIGRTMIN + 1)
#define SIG_CORNERS_IMAGE (SIGRTMIN + 2)

#include "client_corners.hpp"
#include "client_events.hpp" 