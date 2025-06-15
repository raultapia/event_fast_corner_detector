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

#define DRIVER_DMA_SIZE_OF_ONE_BUFFER		(4 * 1024)
#define DRIVER_DMA_TX_TRANSFER_SIZE     (2 * 4 * 256) // 256 words of 64 bits
#define DRIVER_DMA_RX_TRANSFER_SIZE     (2 * 4 * 256) // 256 words of 64 bits
#define DRIVER_DMA_NUMBER_OF_BUFFERS_S2MM	1024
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

#define IOCTL_MY_DMA_MAGIC				'r'
#define IOCTL_MY_DMA_SET_TRANSFER_BLOCK_SIZE		_IOW ( IOCTL_MY_DMA_MAGIC, 0, int )
#define IOCTL_MY_DMA_ALLOCATE_COHERENT_MEMORY		_IOW ( IOCTL_MY_DMA_MAGIC, 1, int )
#define IOCTL_MY_DMA_SET_NUMBER_OF_BLOCKS_TO_MM2S	_IOW ( IOCTL_MY_DMA_MAGIC, 2, int )
#define IOCTL_MY_DMA_SET_NUMBER_OF_BLOCKS_TO_S2MM	_IOW ( IOCTL_MY_DMA_MAGIC, 3, int )
#define IOCTL_MY_DMA_START_S2MM				_IOW ( IOCTL_MY_DMA_MAGIC, 4, int )
#define IOCTL_MY_DMA_START_MM2S				_IOW ( IOCTL_MY_DMA_MAGIC, 5, int )
#define IOCTL_MY_DMA_GET_S2MM_POINTER			_IOR ( IOCTL_MY_DMA_MAGIC, 6, int )
#define IOCTL_MY_DMA_GET_MM2S_POINTER			_IOR ( IOCTL_MY_DMA_MAGIC, 7, int )
#define IOCTL_MY_DMA_SET_S2MM_MMAP			_IOW ( IOCTL_MY_DMA_MAGIC, 8, int ) 
#define IOCTL_MY_DMA_SET_MM2S_MMAP			_IOW ( IOCTL_MY_DMA_MAGIC, 9, int ) 
#define IOCLT_MY_DMA_SET_BUFFER_NO_MMAP			_IOW ( IOCTL_MY_DMA_MAGIC,10, int )
#define IOCTL_MY_DMA_RELEASE_COHERENT_MEMORY 		_IOW ( IOCTL_MY_DMA_MAGIC,11, int ) 
#define IOCTL_MY_DMA_DISABLE_ISR_MESSAGES		_IOW ( IOCTL_MY_DMA_MAGIC,12, int ) 
#define IOCTL_MY_DMA_SET_NUMBER_OF_BUFFERS_MM2S		_IOW ( IOCTL_MY_DMA_MAGIC,13, int )
#define IOCTL_MY_DMA_SET_NUMBER_OF_BUFFERS_S2MM		_IOW ( IOCTL_MY_DMA_MAGIC,14, int )
#define IOCTL_MY_DMA_DUMP_REGS				_IOW ( IOCTL_MY_DMA_MAGIC,15, int )
#define IOCTL_MY_DMA_RESET				_IOW ( IOCTL_MY_DMA_MAGIC,16, int )
#define IOCTL_MY_DMA_SET_TX_TRANSFER_SIZE        _IOW ( IOCTL_MY_DMA_MAGIC,17, int )
#define IOCTL_MY_DMA_SET_RX_TRANSFER_SIZE        _IOW ( IOCTL_MY_DMA_MAGIC,18, int )
#define IOCTL_MY_DMA_CHECK_SOURCE_ADDRESS       _IOW ( IOCTL_MY_DMA_MAGIC,19, int )
#define IOCTL_MY_DMA_CHECK_DESTINATION_ADDRESS       _IOW ( IOCTL_MY_DMA_MAGIC,20, int )
/** @} */  // End of IOCTL Commands group

/** @name DMA Register Offsets
 *  @brief Memory-mapped register offsets for AXI DMA control and status.
 *  @{
 */
#define MM2S_DMA_CR 			0x0
#define MM2S_DMA_SR 			0x4

#define S2MM_DMA_CR 			0x30
#define S2MM_DMA_SR 			0x34

#define MM2S_SOURCE_ADDRESS_LSB 	0x18
#define MM2S_SOURCE_ADDRESS_MSB		0x1C

#define S2MM_DEST_ADDRESS_LSB 		0x48
#define S2MM_DEST_ADDRESS_MSB		0x4C 

#define MM2S_LENGTH			0x28
#define S2MM_LENGTH			0x58 
/** @} */

/** @name DMA Status Flags
 *  @brief Bitmask flags used in the MM2S and S2MM status registers.
 *  @{
 */
#define STATUS_HALTED               0x00000001
#define STATUS_IDLE                 0x00000002
#define STATUS_SG_INCLDED           0x00000008
#define STATUS_DMA_INTERNAL_ERR     0x00000010
#define STATUS_DMA_SLAVE_ERR        0x00000020
#define STATUS_DMA_DECODE_ERR       0x00000040
#define STATUS_SG_INTERNAL_ERR      0x00000100
#define STATUS_SG_SLAVE_ERR         0x00000200
#define STATUS_SG_DECODE_ERR        0x00000400
#define STATUS_IOC_IRQ              0x00001000
#define STATUS_DELAY_IRQ            0x00002000
#define STATUS_ERR_IRQ              0x00004000
/** @} */

/** @name DMA Control Flags
 *  @brief Control values for the DMA control register (CR).
 *  @{
 */
#define HALT_DMA                    0x00000000
#define RUN_DMA                     0x00000001
#define RESET_DMA                   0x00000004
#define ENABLE_IOC_IRQ              0x00001000
#define ENABLE_DELAY_IRQ            0x00002000
#define ENABLE_ERR_IRQ              0x00004000
#define ENABLE_ALL_IRQ              0x00007000
/** @} */

#endif // MY_AXI_DMA_DRIVER_HPP
