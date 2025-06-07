/**
 * @file camera_emulator.cpp
 * @brief Thread function that emulates camera event data transmission via DMA.
 *
 * This thread reads pre-recorded event data from a file and writes it to the DMA buffer,
 * simulating a real-time event stream as if coming from a hardware sensor.
 * 
 * @author Rodrigo Gordillo Durán
 */

#include "camera_emulator.hpp"

/** @cond DOXYGEN_IGNORE */
extern int dma_file_handler;
/** @endcond */

/**
 * @brief Camera emulator thread for simulating event-based data transmission.
 *
 * This thread:
 * - Opens a file containing pre-recorded event data
 * - Fills the DMA buffer with 256 events per iteration
 * - Triggers a signal to notify that new data is ready
 * - Initiates a MM2S DMA transfer for each packet
 *
 * Terminates early if end of file is reached before filling the buffer.
 *
 * @param arg Pointer to a thread_arg_camera_emulator structure containing the DMA buffer pointer.
 * @return Always returns nullptr (thread exit).
 */
void* thrd_camera_emulator(void* arg) {

  int ret_val = 0;
  size_t i = 0;

    thread_arg_camera_emulator *args = (thread_arg_camera_emulator *)arg;
    std::vector<std::string> event;
    std::string line;
    const size_t transfer_size = 256;

    std::ifstream data_events("../data_files/data_events.txt");

    if (!data_events.is_open()) {
        std::cerr << "No se pudo abrir el archivo." << std::endl;
        return nullptr;
    }

    while (1) {

        for (i = 0; i < transfer_size && std::getline(data_events, line); ++i) {
            args->dma_src_buffer[i] = std::stoull(line);
        }

        if (i < transfer_size) {
            break;
        }

        kill(getpid(), EVENTS_PACK_RECEIVED);

        ret_val = ioctl(dma_file_handler, IOCTL_MY_DMA_START_MM2S, 1);
        if (ret_val < 0) {
            perror("ioctl failed");
            pthread_exit(nullptr);
        }

        usleep(1000);
    }

    data_events.close();

  return nullptr;
}

