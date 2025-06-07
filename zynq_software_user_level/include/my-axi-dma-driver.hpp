/**
 * @file my-axi-dma-driver.hpp
 * @brief Constants, IOCTL definitions, and DMA register mappings for the AXI DMA driver.
 *
 * This header provides all necessary macros and configuration values used by both
 * kernel and user-space code to interface with the custom AXI DMA Linux driver.
 * 
 * @author Rodrigo Gordillo Durán
 */

#ifndef MY_AXI_DMA_DRIVER_HPP
#define MY_AXI_DMA_DRIVER_HPP

/** @def MY_SIGRTMIN
 *  @brief Real-time signal number sent to user-space process on S2MM interrupt.
 */
#define MY_SIGRTMIN 34


/** @def DRIVER_NAME
 *  @brief Base name used for registering the driver and character device.
 */
#define DRIVER_NAME "my-axi-dma-driver"

//#define DRIVER_DMA_SIZE_OF_ONE_BUFFER		( 4*1024*1024 )			// this is the max value. user can set it to smaller numbers using ioctl

/** @def DRIVER_DMA_SIZE_OF_ONE_BUFFER
 *  @brief Default DMA buffer size in bytes (4 KB).
 *  This value can be overridden via IOCTL from user-space.
 */
#define DRIVER_DMA_SIZE_OF_ONE_BUFFER		(4 * 1024)

/**
 * @def DRIVER_DMA_TX_TRANSFER_SIZE
 * @brief Default size in bytes for a single MM2S (transmit) DMA transfer.
 */
#define DRIVER_DMA_TX_TRANSFER_SIZE (2 * 4 * 256) // 256 words of 64 bits

/**
 * @def DRIVER_DMA_RX_TRANSFER_SIZE
 * @brief Default size in bytes for a single S2MM (receive) DMA transfer.
 */
#define DRIVER_DMA_RX_TRANSFER_SIZE (4 * 256) // 256 words of 32 bits

/** @def DRIVER_DMA_NUMBER_OF_BUFFERS_S2MM
 *  @brief Maximum number of S2MM (receive) buffers that can be allocated.
 */
#define DRIVER_DMA_NUMBER_OF_BUFFERS_S2MM	1024

/** @def DRIVER_DMA_NUMBER_OF_BUFFERS_MM2S
 *  @brief Maximum number of MM2S (send) buffers that can be allocated.
 */
#define DRIVER_DMA_NUMBER_OF_BUFFERS_MM2S	1024

/** @name IOCTL Commands
 *  @brief Control interface between user-space and the AXI DMA driver.
 *
 *  These macros define the ioctl commands supported by the driver. They allow
 *  user-space applications to configure DMA transfer parameters, allocate or
 *  release memory, trigger transfers, and query internal driver state.
 *
 *  All commands use the IOCTL magic character `'r'`.
 *  @{
 */

/// Magic number used for all IOCTLs for this driver.
#define IOCTL_MY_DMA_MAGIC 'r'

/// Set the size of each DMA transfer block.
#define IOCTL_MY_DMA_SET_TRANSFER_BLOCK_SIZE \
    _IOW(IOCTL_MY_DMA_MAGIC, 0, int)

/// Allocate coherent memory for MM2S and S2MM buffers.
#define IOCTL_MY_DMA_ALLOCATE_COHERENT_MEMORY \
    _IOW(IOCTL_MY_DMA_MAGIC, 1, int)

/// Set number of blocks per MM2S transfer task.
#define IOCTL_MY_DMA_SET_NUMBER_OF_BLOCKS_TO_MM2S \
    _IOW(IOCTL_MY_DMA_MAGIC, 2, int)

/// Set number of blocks per S2MM transfer task.
#define IOCTL_MY_DMA_SET_NUMBER_OF_BLOCKS_TO_S2MM \
    _IOW(IOCTL_MY_DMA_MAGIC, 3, int)

/// Start a DMA transfer on the S2MM (receive) channel.
#define IOCTL_MY_DMA_START_S2MM \
    _IOW(IOCTL_MY_DMA_MAGIC, 4, int)

/// Start a DMA transfer on the MM2S (transmit) channel.
#define IOCTL_MY_DMA_START_MM2S \
    _IOW(IOCTL_MY_DMA_MAGIC, 5, int)

/// Get the current S2MM buffer pointer index.
#define IOCTL_MY_DMA_GET_S2MM_POINTER \
    _IOR(IOCTL_MY_DMA_MAGIC, 6, int)

/// Get the current MM2S buffer pointer index.
#define IOCTL_MY_DMA_GET_MM2S_POINTER \
    _IOR(IOCTL_MY_DMA_MAGIC, 7, int)

/// Indicate that mmap should target an S2MM buffer.
#define IOCTL_MY_DMA_SET_S2MM_MMAP \
    _IOW(IOCTL_MY_DMA_MAGIC, 8, int)

/// Indicate that mmap should target an MM2S buffer.
#define IOCTL_MY_DMA_SET_MM2S_MMAP \
    _IOW(IOCTL_MY_DMA_MAGIC, 9, int)

/// Set the specific buffer number to be used with mmap.
#define IOCLT_MY_DMA_SET_BUFFER_NO_MMAP \
    _IOW(IOCTL_MY_DMA_MAGIC, 10, int)

/// Free previously allocated coherent memory buffers.
#define IOCTL_MY_DMA_RELEASE_COHERENT_MEMORY \
    _IOW(IOCTL_MY_DMA_MAGIC, 11, int)

/// Disable interrupt debug messages from ISRs.
#define IOCTL_MY_DMA_DISABLE_ISR_MESSAGES \
    _IOW(IOCTL_MY_DMA_MAGIC, 12, int)

/// Set the number of MM2S buffers to allocate.
#define IOCTL_MY_DMA_SET_NUMBER_OF_BUFFERS_MM2S \
    _IOW(IOCTL_MY_DMA_MAGIC, 13, int)

/// Set the number of S2MM buffers to allocate.
#define IOCTL_MY_DMA_SET_NUMBER_OF_BUFFERS_S2MM \
    _IOW(IOCTL_MY_DMA_MAGIC, 14, int)

/// Print all current DMA register values (for debugging).
#define IOCTL_MY_DMA_DUMP_REGS \
    _IOW(IOCTL_MY_DMA_MAGIC, 15, int)

/// Reset the DMA engine and control registers.
#define IOCTL_MY_DMA_RESET \
    _IOW(IOCTL_MY_DMA_MAGIC, 16, int)

/// Set the TX transfer size in bytes.
#define IOCTL_MY_DMA_SET_TX_TRANSFER_SIZE \
    _IOW(IOCTL_MY_DMA_MAGIC, 17, int)

/// Set the RX transfer size in bytes.
#define IOCTL_MY_DMA_SET_RX_TRANSFER_SIZE \
    _IOW(IOCTL_MY_DMA_MAGIC, 18, int)

/// Check the configured source address (for debugging).
#define IOCTL_MY_DMA_CHECK_SOURCE_ADDRESS \
    _IOW(IOCTL_MY_DMA_MAGIC, 19, int)

/// Check the configured destination address (for debugging).
#define IOCTL_MY_DMA_CHECK_DESTINATION_ADDRESS \
    _IOW(IOCTL_MY_DMA_MAGIC, 20, int)

/** @} */  // End of IOCTL Commands group


/** @name DMA Register Offsets
 *  @brief Memory-mapped register offsets for AXI DMA control and status.
 *  @{
 */

/// MM2S (Memory-Mapped to Stream) DMA control register.
#define MM2S_DMA_CR 0x00

/// MM2S status register.
#define MM2S_DMA_SR 0x04

/// S2MM (Stream to Memory-Mapped) DMA control register.
#define S2MM_DMA_CR 0x30

/// S2MM status register.
#define S2MM_DMA_SR 0x34

/// MM2S source address (lower 32 bits).
#define MM2S_SOURCE_ADDRESS_LSB 0x18

/// MM2S source address (upper 32 bits).
#define MM2S_SOURCE_ADDRESS_MSB 0x1C

/// S2MM destination address (lower 32 bits).
#define S2MM_DEST_ADDRESS_LSB 0x48

/// S2MM destination address (upper 32 bits).
#define S2MM_DEST_ADDRESS_MSB 0x4C

/// MM2S transfer length register.
#define MM2S_LENGTH 0x28

/// S2MM transfer length register.
#define S2MM_LENGTH 0x58

/** @} */


/** @name DMA Status Flags
 *  @brief Bitmask flags used in the MM2S and S2MM status registers.
 *  @{
 */

/// DMA is halted (CR.RS is 0).
#define STATUS_HALTED 0x00000001

/// DMA is idle (no active transfers).
#define STATUS_IDLE 0x00000002

/// Scatter-Gather is enabled.
#define STATUS_SG_INCLDED 0x00000008

/// Internal DMA error.
#define STATUS_DMA_INTERNAL_ERR 0x00000010

/// Slave interface error on DMA.
#define STATUS_DMA_SLAVE_ERR 0x00000020

/// Decode error on DMA interface.
#define STATUS_DMA_DECODE_ERR 0x00000040

/// Internal error in Scatter-Gather logic.
#define STATUS_SG_INTERNAL_ERR 0x00000100

/// Slave error in Scatter-Gather logic.
#define STATUS_SG_SLAVE_ERR 0x00000200

/// Decode error in Scatter-Gather logic.
#define STATUS_SG_DECODE_ERR 0x00000400

/// Interrupt on Complete (IOC) was triggered.
#define STATUS_IOC_IRQ 0x00001000

/// Interrupt on delay occurred.
#define STATUS_DELAY_IRQ 0x00002000

/// Error interrupt occurred.
#define STATUS_ERR_IRQ 0x00004000

/** @} */


/** @name DMA Control Flags
 *  @brief Control values for the DMA control register (CR).
 *  @{
 */

/// Halt the DMA engine.
#define HALT_DMA 0x00000000

/// Run the DMA engine.
#define RUN_DMA 0x00000001

/// Reset the DMA engine.
#define RESET_DMA 0x00000004

/// Enable Interrupt on Complete (IOC).
#define ENABLE_IOC_IRQ 0x00001000

/// Enable interrupt on delay.
#define ENABLE_DELAY_IRQ 0x00002000

/// Enable error interrupt.
#define ENABLE_ERR_IRQ 0x00004000

/// Enable all interrupts (IOC, delay, error).
#define ENABLE_ALL_IRQ 0x00007000

/** @} */

#endif // MY_AXI_DMA_DRIVER_HPP
