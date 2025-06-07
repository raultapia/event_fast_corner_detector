/**
 * @file camera_emulator.hpp
 * @brief Header for the camera emulator thread.
 *
 * Simulates event stream input by reading pre-recorded event data from a file
 * and writing it to the DMA buffer for transmission. Used for testing without
 * real hardware.
 * 
 * @author Rodrigo Gordillo Durán
 */

#ifndef CAMERA_EMULATOR_HPP
#define CAMERA_EMULATOR_HPP

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <openev/openev.hpp>

#include "main.hpp"
#include "my-axi-dma-driver.hpp"

#include <vector>

/**
 * @struct thread_arg_camera_emulator
 * @brief Structure holding arguments for the camera emulator thread.
 *
 * Contains a pointer to the DMA buffer where emulated event data will be written.
 */
typedef struct {
    volatile uint64_t *dma_src_buffer; // Buffer DMA
} thread_arg_camera_emulator;

void* thrd_camera_emulator(void* arg);

#endif // CAMERA_EMULATOR_HPP
