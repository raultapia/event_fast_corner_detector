/**
 * @file camera_driver.cpp
 * @brief Thread function to interface with the DAVIS camera and send event data via DMA.
 *
 * This thread continuously fetches raw DVS events from the camera, stores them
 * in a pre-allocated DMA buffer, and signals the kernel module to begin a MM2S transfer.
 * 
 * @author Rodrigo Gordillo Durán
 */

#include "camera_driver.hpp"

/** @cond DOXYGEN_IGNORE */
extern int dma_file_handler;
/** @endcond */

/**
 * @brief Camera driver thread for pushing DVS event data to the FPGA via DMA.
 *
 * This thread:
 * - Initializes the DAVIS camera (DVS only)
 * - Continuously fetches 256-event packets into the DMA buffer
 * - Sends SIGUSR signal to notify that a new events packet is available
 * - Issues an IOCTL to start a MM2S DMA transfer
 *
 * @param arg Pointer to a thread_arg_camera_driver structure containing the DMA buffer pointer.
 * @return Always returns nullptr (thread exit).
 */
void* thrd_camera_driver(void* arg) {

  int ret_val = 0;
  thread_arg_camera_driver *args = (thread_arg_camera_driver *)arg;
    
  ev::Davis camera;

  camera.enableDvs(true);
  camera.enableAps(false);
  camera.enableImu(false);
  camera.setDvsTimeInterval(0);
  camera.setDvsEventsPerPacket(256); // Limit of 256 events (size of RX transfers)

  ev::Vector events;

  ev::EventHistogram3b evhist(camera.getSensorSize());

  camera.start();

  while(1) {

    events.clear();
    evhist.clear();

    camera.getEventRaw((uint64_t *)args->dma_src_buffer);

    kill (getpid(), EVENTS_PACK_RECEIVED);

    ret_val = ioctl(dma_file_handler, IOCTL_MY_DMA_START_MM2S, 1); 
    
    if (ret_val < 0) {
        perror("ioctl failed");
        pthread_exit(nullptr);
    }
  }

  return nullptr;
}

