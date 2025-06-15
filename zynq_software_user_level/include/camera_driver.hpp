/**
 * @file camera_driver.hpp
 * @brief Header for the camera driver thread using OpenEV.
 *
 * Provides the thread function and structure used for DMA-based event acquisition
 * from a DAVIS sensor or equivalent device.
 * 
 * @author Rodrigo Gordillo Durán
 */

#ifndef CAMERA_DRIVER_HPP
#define CAMERA_DRIVER_HPP

#include <iostream>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <openev/openev.hpp>

#include "main.hpp"
#include "my-axi-dma-driver.hpp"
 
#include <vector>

/**
 * @struct thread_arg_camera_driver
 * @brief Argument structure passed to the camera driver thread.
 *
 * Contains the pointer to the DMA buffer where camera events will be written.
 */
typedef struct {
    volatile uint64_t *dma_src_buffer; // Buffer DMA
} thread_arg_camera_driver;

void* thrd_camera_driver(void* arg);

#endif // CAMERA_DRIVER_HPP
