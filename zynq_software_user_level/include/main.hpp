/**
 * @file main.hpp
 * @brief Header file for the FAST Corner Detector user-level application.
 *
 * Declares signal constants, includes all relevant thread modules,
 * and defines the signal handler used across threads and main logic.
 * 
 * @author Rodrigo Gordillo Durán
 */

#ifndef FAST_CORNER_DETECTOR_HPP
#define FAST_CORNER_DETECTOR_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <fcntl.h>
#include <cerrno>
#include <sys/socket.h>
#include <arpa/inet.h>  // inet_addr
#include <unistd.h>     // write
#include <ctime> 
#include <sys/ioctl.h>  // ioctl
#include <sys/sendfile.h>
#include <sys/mman.h>
#include <pthread.h>
#include <csignal>
#include <iomanip> 

#include "my-axi-dma-driver.hpp"
#include "camera_driver.hpp"
#include "camera_emulator.hpp"
#include "server_events.hpp"
#include "server_corners.hpp"

/**
 * @def DMA_S2MM_IRQ
 * @brief Real-time signal used to indicate an S2MM DMA interrupt.
 */
#define DMA_S2MM_IRQ (SIGRTMIN)

/**
 * @def CORNER_PACK_RECEIVED
 * @brief Signal sent to the user process when a full corner packet is received.
 */
#define CORNER_PACK_RECEIVED (SIGRTMIN + 1)

/**
 * @def EVENTS_PACK_RECEIVED
 * @brief Signal sent to the user process when a full events packet is received.
 */
#define EVENTS_PACK_RECEIVED (SIGRTMIN + 2)

void handler(int signo, siginfo_t *info, void *context);

#endif // FAST_CORNER_DETECTOR_HPP