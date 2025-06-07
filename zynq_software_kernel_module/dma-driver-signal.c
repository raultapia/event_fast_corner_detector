/**
 * @file my-axi-dma-driver.c
 * @brief Loadable Linux kernel module for interfacing with AXI DMA.
 *
 * This driver allows user-space interaction with AXI DMA channels (MM2S and S2MM)
 * using IOCTL calls and character device interfaces. It handles buffer allocation,
 * interrupt processing, and DMA register manipulation.
 *
 * @author Rodrigo Gordillo Durán
 */

#include <linux/module.h>  
#include <linux/kernel.h> 
#include <linux/types.h>
#include <linux/ioport.h>
#include <linux/interrupt.h>
#include <linux/fcntl.h>
#include <linux/init.h>
#include <linux/poll.h>
#include <linux/proc_fs.h>
#include <linux/mutex.h>
#include <linux/sysctl.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/uaccess.h>
#include <linux/dma-mapping.h>

#include <linux/of_address.h>
#include <linux/of_device.h>
#include <linux/of_platform.h>

#include "my-axi-dma-driver.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rodrigo Gordillo Durán");
MODULE_DESCRIPTION("my-axi-dma - loadable module for AXI DMA - trigger signal when a data stream is received");

//#define PRINT_ISR_DEBUG_MESSAGES 1

/**
 * @struct my_axi_dma_local
 * @brief Internal structure to manage a single instance of an AXI DMA device.
 */
struct my_axi_dma_local {
	int irq_mm2s;
	int irq_s2mm;
	unsigned long mem_start;
	unsigned long mem_end;
	void __iomem *base_addr;
	
	dma_addr_t dma_buffer_physical_address_mm2s[DRIVER_DMA_NUMBER_OF_BUFFERS_MM2S];
	void * dma_buffer_virtual_address_mm2s[DRIVER_DMA_NUMBER_OF_BUFFERS_MM2S];
	
	dma_addr_t dma_buffer_physical_address_s2mm[DRIVER_DMA_NUMBER_OF_BUFFERS_S2MM];
	void * dma_buffer_virtual_address_s2mm[DRIVER_DMA_NUMBER_OF_BUFFERS_S2MM];
	
	struct device *dev;
	struct cdev cdev;	/* Char device structure */
	dev_t devt;
	struct class *driver_class;
	
	unsigned int s2mm_pointer; 				// buffer pointer for s2mm transfers 
	unsigned int mm2s_pointer;				// buffer pointer for mm2s transfers
	
	unsigned int total_blocks_to_s2mm; 			// total number of blocks to transfer in each s2mm transfer task
	unsigned int total_blocks_to_mm2s; 			// total number of blocks to transfer in each mm2s transfer task
	
	unsigned int driver_dma_size_of_one_buffer; 		// size of one transfer buffer. max value is 4 mbytes
	unsigned int driver_dma_size_of_tx_buffer;	// size of tx tranfer buffer
	unsigned int driver_dma_size_of_rx_buffer;	// size of rx tranfer buffer
	
	unsigned int set_s2mm_mmap; 				// when 1, do mmap for s2mm buffers 
	unsigned int set_mm2s_mmap;				// when 1, do mmap for mm2s buffers
	unsigned int set_buffer_no_mmap; 			// which buffer number mmap should use for mapping?
	
	unsigned int dma_device_number; 			// device number for dma.
	unsigned int print_isr_messages;			// should we do debug printks when any of the 2 interrups happen?
	unsigned int number_of_buffers_mm2s; 			// total number of buffers that we allocate from dram memory to mm2s channel 
	unsigned int number_of_buffers_s2mm;			// total number of buffers that we allocate from dram memory to s2mm channel 
};

//static struct class *driver_class;
static int probe_counter = 0; 

/**
 * @brief Prints the current status of the DMA engine (MM2S or S2MM).
 *
 * This diagnostic function reads the status register of either the MM2S (Memory-Mapped to Stream)
 * or S2MM (Stream to Memory-Mapped) DMA channel and decodes the bit flags to human-readable
 * status messages via `printk()`. 
 *
 * @param[in] channel Channel selector: 
 *                    - `0` for MM2S
 *                    - `1` for S2MM
 * @param[in] base_addr Base I/O memory address of the DMA engine (already ioremap-ed).
 *
 * @return Always returns 0.
 *
 * @note This function does not modify the DMA configuration — it is read-only and intended
 *       solely for diagnostics.
 */
static int dma_status(unsigned int channel, void __iomem *base_addr){

unsigned int status = 0;

	if( channel == 0) status = ioread32 ( base_addr  + MM2S_DMA_SR );
	else status = ioread32 ( base_addr  + S2MM_DMA_SR );

	if (status & STATUS_HALTED) {
		printk("\tHalted.\n");
	} else {
		printk("\tRunning.\n");
	}

    if (status & STATUS_IDLE) {
		printk("\tIdle.\n");
	}

    if (status & STATUS_SG_INCLDED) {
		printk("\tSG is included.\n");
	}

    if (status & STATUS_DMA_INTERNAL_ERR) {
		printk("\tDMA internal error.\n");
	}

    if (status & STATUS_DMA_SLAVE_ERR) {
		printk("\tDMA slave error.\n");
	}

    if (status & STATUS_DMA_DECODE_ERR) {
		printk("\tDMA decode error.\n");
	}

    if (status & STATUS_SG_INTERNAL_ERR) {
		printk("\tSG internal error.\n");
	}

    if (status & STATUS_SG_SLAVE_ERR) {
		printk("\tSG slave error.\n");
	}

    if (status & STATUS_SG_DECODE_ERR) {
		printk("\tSG decode error.\n");
	}

    if (status & STATUS_IOC_IRQ) {
		printk("\tIOC interrupt occurred.\n");
	}

    if (status & STATUS_DELAY_IRQ) {
		printk("\tInterrupt on delay occurred.\n");
	}

    if (status & STATUS_ERR_IRQ) {
		printk("\tError interrupt occurred.\n");
	}
	return 0;
}


/**
 * @brief Write operation for the AXI DMA character device.
 *
 * This function is called when a user-space application writes to the device file
 * using the `write()` system call. Currently, it does not perform any data transfer
 * or validation — it simply returns the number of bytes requested, effectively acting
 * as a stub or placeholder for future implementation.
 *
 * @param[in] file Pointer to the file structure representing the open device.
 * @param[in] buf Pointer to the user-space buffer containing data to write.
 * @param[in] count Number of bytes requested to be written.
 * @param[in,out] ppos File position pointer (unused in this implementation).
 *
 * @return The number of bytes requested to be written (count).
 */
static ssize_t my_dma_driver_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos)  {
	return count;
}

/**
 * @brief Read operation for the AXI DMA character device.
 *
 * This function is invoked when a user-space application reads from the device file
 * using the `read()` system call. Currently, it does not perform any actual data transfer
 * from the DMA buffer to user space. It simply returns the requested byte count, acting
 * as a placeholder for future read logic.
 *
 * @param[in] file Pointer to the file structure representing the open device.
 * @param[out] buf Pointer to the user-space buffer where data should be copied.
 * @param[in] count Number of bytes the user wants to read.
 * @param[in,out] ppos File position pointer (unused in this implementation).
 *
 * @return The number of bytes requested to be read (count).
 */
static ssize_t my_dma_driver_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)  {
	return count;
}

/**
 * @brief Opens the DMA device file.
 *
 * This function is called when a user-space process opens the character device
 * associated with the DMA driver. It retrieves the internal device structure 
 * from the inode and stores it in the file's private data for use in future 
 * file operations.
 *
 * @param[in] inode Pointer to the inode structure that represents the device.
 * @param[in] file Pointer to the file structure used to access the device.
 *
 * @return 0 on success.
 */
static int my_dma_driver_open(struct inode *inode, struct file *file)  {
	
	struct my_axi_dma_local *lp;
	
	// printk ("my-axi-dma : my_dma_driver_open \n");
	
	// Retrieve the my_axi_dma_local structure from the inode's cdev field
    lp = container_of(inode->i_cdev, struct my_axi_dma_local, cdev);
	
	// Store the pointer to the local structure in the file's private data field
    file->private_data = lp;
	
	return 0; 
}

/**
 * @brief Release operation for the AXI DMA character device.
 *
 * This function is called when a user-space application closes the device file.
 * It serves as the counterpart to the `open()` function. In this implementation,
 * no cleanup is necessary, so the function simply returns 0.
 *
 * @param[in] inode Pointer to the inode structure associated with the device.
 * @param[in] file Pointer to the file structure representing the open device.
 *
 * @return Always returns 0.
 *
 * @see my_dma_driver_open()
 */
static int my_dma_driver_release(struct inode *inode, struct file *file)  {
	// 
	return 0;
}

/**
 * @brief Handles IOCTL commands from user-space.
 *
 * This function is called when a user-space application invokes an ioctl system call
 * on the DMA device file. It supports a wide variety of commands for configuring and
 * controlling the DMA engine, including setting buffer sizes, allocating and freeing
 * memory, initiating transfers, retrieving pointers, enabling mmap, disabling ISR messages,
 * dumping register contents, and resetting the hardware.
 *
 * @param[in] filep Pointer to the file structure associated with the device.
 * @param[in] cmd The IOCTL command identifier.
 * @param[in] arg An optional argument passed from user-space, meaning varies by command.
 *
 * @return 0 on success, or a negative error code on failure.
 *
 * @see IOCTL_MY_DMA_SET_TRANSFER_BLOCK_SIZE
 * @see IOCTL_MY_DMA_ALLOCATE_COHERENT_MEMORY
 * @see IOCTL_MY_DMA_START_MM2S
 * @see IOCTL_MY_DMA_DUMP_REGS
 * @see IOCTL_MY_DMA_RESET
 */
static long my_dma_driver_ioctl(struct file *filep, unsigned int cmd, unsigned long arg)  {
	
	struct my_axi_dma_local *lp = filep->private_data;
	int buffer_counter = 0; 
 	unsigned int tmpVal; 

	switch (cmd) {

		case IOCTL_MY_DMA_SET_TRANSFER_BLOCK_SIZE:
			lp->driver_dma_size_of_one_buffer = arg; 
			// printk ("my_dma_driver_ioctl: set buffer size to %d\n", lp->driver_dma_size_of_one_buffer );
			break; 

		case IOCTL_MY_DMA_SET_TX_TRANSFER_SIZE: // MM2S buffer
			lp->driver_dma_size_of_tx_buffer = arg; 
			 printk ("IOCTL_MY_DMA_SET_TX_TRANSFER_SIZE: set tx size to %d\n", lp->driver_dma_size_of_tx_buffer );
			break; 
		
		case IOCTL_MY_DMA_SET_RX_TRANSFER_SIZE: // S2MM buffer
			lp->driver_dma_size_of_rx_buffer = arg; 
			 printk ("IOCTL_MY_DMA_SET_RX_TRANSFER_SIZE: set rx size to %d\n", lp->driver_dma_size_of_rx_buffer );
			break; 
		
		case IOCTL_MY_DMA_SET_NUMBER_OF_BUFFERS_MM2S:		// set how many buffers to allocate in memory 
			if ( arg > DRIVER_DMA_NUMBER_OF_BUFFERS_MM2S )  {
				printk ("IOCTL_MY_DMA_SET_NUMBER_OF_BUFFERS_MM2S: set number of MM2S buffers. Value is bigger than max possible. setting number of mm2s buffers to %d\n", DRIVER_DMA_NUMBER_OF_BUFFERS_MM2S );
				tmpVal = DRIVER_DMA_NUMBER_OF_BUFFERS_MM2S;
			}
			else {
				//printk ("my_dma_driver_ioctl: set number of MM2S buffers to allocate to %d\n", arg ); 
				tmpVal = arg; 
			}
			
			lp->number_of_buffers_mm2s = tmpVal; 
			
			break; 
		
		case IOCTL_MY_DMA_SET_NUMBER_OF_BUFFERS_S2MM:		// set how many buffers to allocate in memory 
			if ( arg > DRIVER_DMA_NUMBER_OF_BUFFERS_S2MM )  {
				printk ("IOCTL_MY_DMA_SET_NUMBER_OF_BUFFERS_S2MM: set number of S2MM buffers. Value is bigger than max possible. setting number of S2MM buffers to %d\n", DRIVER_DMA_NUMBER_OF_BUFFERS_S2MM );
				tmpVal = DRIVER_DMA_NUMBER_OF_BUFFERS_S2MM;
			}
			else {
				//printk ("my_dma_driver_ioctl: set number of S2MM buffers to allocate to %d\n", arg );
				tmpVal = arg;
			}
			
			lp->number_of_buffers_s2mm = tmpVal; 
			
			break; 
		
		case IOCTL_MY_DMA_ALLOCATE_COHERENT_MEMORY:
			
			printk ("IOCTL_MY_DMA_ALLOCATE_COHERENT_MEMORY: running mem allocation...\n");
			/* allocate DMA buffers in DRAM memory */

			/* allocate s2mm buffer */ 
			for ( buffer_counter = 0; buffer_counter < lp->number_of_buffers_s2mm; buffer_counter++ )  {
				// lp->dma_buffer_virtual_address_s2mm[buffer_counter] = dma_alloc_coherent ( lp->dev, lp->driver_dma_size_of_rx_buffer , &lp->dma_buffer_physical_address_s2mm[buffer_counter] , GFP_KERNEL ); 
				lp->dma_buffer_virtual_address_s2mm[buffer_counter] = dma_alloc_coherent ( lp->dev, PAGE_SIZE , &lp->dma_buffer_physical_address_s2mm[buffer_counter] , GFP_KERNEL ); 

				printk ("IOCTL_MY_DMA_ALLOCATE_COHERENT_MEMORY: my-axi-dma s2mm buffer %d physical address: %llx, virtual address: %px\n",
					buffer_counter,
					lp->dma_buffer_physical_address_s2mm[buffer_counter],
					lp->dma_buffer_virtual_address_s2mm[buffer_counter]
				);
			}

			/* allocate mm2s buffer */
			for ( buffer_counter = 0; buffer_counter < lp->number_of_buffers_mm2s; buffer_counter++ )  {
				// lp->dma_buffer_virtual_address_mm2s[buffer_counter] = dma_alloc_coherent ( lp->dev ,lp->driver_dma_size_of_tx_buffer , &lp->dma_buffer_physical_address_mm2s[buffer_counter] , GFP_KERNEL ); 
				lp->dma_buffer_virtual_address_mm2s[buffer_counter] = dma_alloc_coherent ( lp->dev ,PAGE_SIZE , &lp->dma_buffer_physical_address_mm2s[buffer_counter] , GFP_KERNEL ); 
				printk("IOCTL_MY_DMA_ALLOCATE_COHERENT_MEMORY: my-axi-dma mm2s buffer %d physical address: %llx, virtual address: %p\n",
					buffer_counter, 
					lp->dma_buffer_physical_address_mm2s[buffer_counter],
					lp->dma_buffer_virtual_address_mm2s[buffer_counter] ); 
			}
			
			break; 
		
		case IOCTL_MY_DMA_RELEASE_COHERENT_MEMORY:
			/* allocate mm2s buffer */ 
			printk ("IOCTL_MY_DMA_RELEASE_COHERENT_MEMORY: running mem free...\n");

			for ( buffer_counter = 0; buffer_counter < lp->number_of_buffers_mm2s; buffer_counter++ )  {
				// dma_free_coherent ( lp->dev ,lp->driver_dma_size_of_tx_buffer , lp->dma_buffer_virtual_address_mm2s[buffer_counter], lp->dma_buffer_physical_address_mm2s[buffer_counter] ); 
				dma_free_coherent ( lp->dev , PAGE_SIZE , lp->dma_buffer_virtual_address_mm2s[buffer_counter], lp->dma_buffer_physical_address_mm2s[buffer_counter] ); 
			}
			
			/* allocate s2mm buffer */ 
			for ( buffer_counter = 0; buffer_counter < lp->number_of_buffers_s2mm; buffer_counter++ )  {
				// dma_free_coherent ( lp->dev, lp->driver_dma_size_of_rx_buffer , lp->dma_buffer_virtual_address_s2mm[buffer_counter] , lp->dma_buffer_physical_address_s2mm[buffer_counter] ); 
				dma_free_coherent ( lp->dev, PAGE_SIZE , lp->dma_buffer_virtual_address_s2mm[buffer_counter] , lp->dma_buffer_physical_address_s2mm[buffer_counter] ); 
			}
			
			printk ("IOCTL_MY_DMA_RELEASE_COHERENT_MEMORY: mem free done!\n");
			break; 
		
		case IOCTL_MY_DMA_SET_NUMBER_OF_BLOCKS_TO_MM2S:		// set how many blocks to transfer in each dma task (how many times to serve the interrupt)
			lp->total_blocks_to_mm2s = arg; 
			break;
		
		case IOCTL_MY_DMA_SET_NUMBER_OF_BLOCKS_TO_S2MM:		// set how many blocks to transfer in each dma task (how many times to serve the interrupt)
			lp->total_blocks_to_s2mm = arg; 
			break; 
		
		case IOCTL_MY_DMA_START_S2MM:
			
			lp->s2mm_pointer = 0; 

			printk ( "IOCTL_MY_DMA_START_S2MM: starting s2mm transfer length: %x source address: %llx \n", lp->driver_dma_size_of_rx_buffer, lp->dma_buffer_physical_address_s2mm[lp->s2mm_pointer] ); 
			
			//iowrite32 ( 0, lp->base_addr + S2MM_DEST_ADDRESS_MSB ); 
			//iowrite32 ( 0x4 , lp->base_addr  + S2MM_DMA_CR );
			// iowrite32  ( 0x1001, lp->base_addr  + S2MM_DMA_CR );
			iowrite32 ( lp->dma_buffer_physical_address_s2mm[lp->s2mm_pointer] , lp->base_addr + S2MM_DEST_ADDRESS_LSB );
			iowrite32 ( lp->driver_dma_size_of_rx_buffer, lp->base_addr + S2MM_LENGTH );

		break;
		
		case IOCTL_MY_DMA_START_MM2S:
			
			lp->mm2s_pointer = 0;
			
			printk ( "IOCTL_MY_DMA_START_MM2S: starting mm2s transfer length: %x source address: %llx \n", lp->driver_dma_size_of_tx_buffer, lp->dma_buffer_physical_address_mm2s[lp->mm2s_pointer] ); 
			
			//iowrite32 ( 0, lp->base_addr + MM2S_SOURCE_ADDRESS_MSB ); 
			// iowrite32 ( 0x4 , lp->base_addr  + MM2S_DMA_CR );
			// iowrite32  ( 0x1001, lp->base_addr  + MM2S_DMA_CR );
			iowrite32 ( lp->dma_buffer_physical_address_mm2s[lp->mm2s_pointer], lp->base_addr + MM2S_SOURCE_ADDRESS_LSB );
			iowrite32 ( lp->driver_dma_size_of_tx_buffer, lp->base_addr + MM2S_LENGTH );

		break; 
		
		case IOCTL_MY_DMA_GET_S2MM_POINTER:
			tmpVal = lp->s2mm_pointer;
			__put_user ( tmpVal , (unsigned int __user *)arg);
			printk ( "IOCTL_MY_DMA_GET_S2MM_POINTER: s2mm_pointer is pointing to buffer no. %d \n", lp->s2mm_pointer ); 
		break; 
		
		case IOCTL_MY_DMA_GET_MM2S_POINTER:
			tmpVal = lp->mm2s_pointer;
			__put_user ( tmpVal , (unsigned int __user *)arg);
			printk ( "IOCTL_MY_DMA_GET_MM2S_POINTER: mm2s_pointer is pointing to buffer no. %d \n", lp->mm2s_pointer ); 
		break;
		
		case IOCTL_MY_DMA_SET_S2MM_MMAP:
			lp->set_s2mm_mmap = arg;
		break; 
		
		case IOCTL_MY_DMA_SET_MM2S_MMAP:
			lp->set_mm2s_mmap = arg; 
		break; 
		
		case IOCLT_MY_DMA_SET_BUFFER_NO_MMAP:
			lp->set_buffer_no_mmap = arg;
		break; 
		
		case IOCTL_MY_DMA_DISABLE_ISR_MESSAGES:
			lp->print_isr_messages = 0; 
		break; 
		
		case IOCTL_MY_DMA_DUMP_REGS: 
			printk ( "IOCTL_MY_DMA_DUMP_REGS: mm2s cr: %x\n", ioread32(lp->base_addr + MM2S_DMA_CR) ); 
			printk ( "IOCTL_MY_DMA_DUMP_REGS: mm2s addr lsb: %x\n", ioread32(lp->base_addr + MM2S_SOURCE_ADDRESS_LSB) ); 
			printk ( "IOCTL_MY_DMA_DUMP_REGS: mm2s addr msb: %x\n", ioread32(lp->base_addr + MM2S_SOURCE_ADDRESS_MSB) ); 
			printk ( "IOCTL_MY_DMA_DUMP_REGS: mm2s length: %x\n", ioread32(lp->base_addr + MM2S_LENGTH )); 
			printk ( "IOCTL_MY_DMA_DUMP_REGS: mm2s status: %x\n", ioread32(lp->base_addr + MM2S_DMA_SR) );
			printk ( "MM2S status:\n" );
			dma_status(0, lp->base_addr);
			
			printk ( "IOCTL_MY_DMA_DUMP_REGS: s2mm cr: %x\n", ioread32(lp->base_addr + S2MM_DMA_CR) );  
			printk ( "IOCTL_MY_DMA_DUMP_REGS: s2mm addr lsb: %x\n", ioread32(lp->base_addr + S2MM_DEST_ADDRESS_LSB) ); 
			printk ( "IOCTL_MY_DMA_DUMP_REGS: s2mm addr msb: %x\n", ioread32(lp->base_addr + S2MM_DEST_ADDRESS_MSB) ); 
			printk ( "IOCTL_MY_DMA_DUMP_REGS: s2mm length: %x\n", ioread32(lp->base_addr + S2MM_LENGTH )); 
			printk ( "IOCTL_MY_DMA_DUMP_REGS: s2mm status: %x\n", ioread32(lp->base_addr + S2MM_DMA_SR) );
			printk ( "S2MM status:\n" );
			dma_status(1, lp->base_addr);
		break; 
	
		case IOCTL_MY_DMA_RESET:

			/* put both of the mm2s and s2mm channels in reset. */
			iowrite32 ( 0x4 , lp->base_addr  + S2MM_DMA_CR );
			iowrite32 ( 0x4 , lp->base_addr  + MM2S_DMA_CR );
			
			printk ( "IOCTL_MY_DMA_RESET: dma reset is done! \n"); 
			printk ( "IOCTL_MY_DMA_RESET: previous mm2s cr: %x\n", ioread32(lp->base_addr + MM2S_DMA_CR) ); 
			printk ( "IOCTL_MY_DMA_RESET: previous s2mm cr: %x\n", ioread32(lp->base_addr + S2MM_DMA_CR) ); 
			
			/* setup s2mm channel */
			tmpVal = ioread32 ( lp->base_addr + S2MM_DMA_CR ); 
			tmpVal = tmpVal | 0x1001;
			// tmpVal = 0x1001;
			iowrite32  ( tmpVal, lp->base_addr  + S2MM_DMA_CR );
			
			/* double check if the value is set */
			tmpVal = ioread32 ( lp->base_addr  + S2MM_DMA_CR ); 
			printk ( "IOCTL_MY_DMA_RESET: value for dma config reg for s2mm is %x\n", tmpVal ); 
			
			/* setup mm2s channel */
			tmpVal = ioread32 ( lp->base_addr + MM2S_DMA_CR ); 
			tmpVal = tmpVal | 0x1001; 
			// tmpVal = 0x1001;
			iowrite32 ( tmpVal, lp->base_addr + MM2S_DMA_CR ); 
					
			/* double check if the value is set */
			tmpVal = ioread32 ( lp->base_addr + MM2S_DMA_CR ); 
					
			printk ( "IOCTL_MY_DMA_RESET: value for dma config reg for mm2s is %x\n", tmpVal ); 
			
		break;
		default:
			printk ("my-axi-dma : ioctl default case! should never happen!\n" );
		break;
	}

	return 0;
}

/**
 * @brief Maps DMA buffer to user-space using mmap().
 *
 * This function enables a user-space application to access a DMA buffer
 * (MM2S or S2MM) directly through memory mapping. It performs address
 * translation from physical to virtual and ensures proper memory
 * attributes (non-cached) for direct DRAM access.
 *
 * Before calling mmap from user-space, the application must indicate
 * which buffer and direction (S2MM or MM2S) to map using the appropriate
 * IOCTL (e.g., IOCTL_MY_DMA_SET_S2MM_MMAP or IOCTL_MY_DMA_SET_MM2S_MMAP).
 *
 * @param[in] filep Pointer to the file structure representing the opened device.
 * @param[in] vma Pointer to the virtual memory area structure describing the mapping.
 *
 * @return 0 on success, or -1 if the mapping fails or input is invalid.
 *
 * @note The maximum mappable region is limited to 4 MB.
 * @note The memory is marked as non-cacheable to support DMA coherence.
 */
static int my_dma_driver_mmap (struct file * filep, struct vm_area_struct * vma)  {

	int result = 0; 
	unsigned int addr = 0; 
	unsigned int size = 0; 
	
	struct my_axi_dma_local *lp = filep->private_data;
	
 	// printk ( KERN_INFO "%s:%i mmap routine.\n", __FUNCTION__, __LINE__ ); 
	// printk(KERN_INFO "vma->vm_end: %lx, vma->vm_start: %lx, requested size: %ld\n",
       // vma->vm_end, vma->vm_start, vma->vm_end - vma->vm_start);
	   
	if ( ( vma->vm_end - vma->vm_start ) > (4 * 1024 * 1024) )  { // Maximum is 4 Mb
		printk ( KERN_INFO "%s: %i requested mmap region size is bigger dma buffer. requested=%ld, max buffer=%x\n", 
			__FUNCTION__, 
			__LINE__ , 
			vma->vm_end - vma->vm_start , 
			(4 * 1024 * 1024) );
		return -1;
	}
	
	if ( lp->set_s2mm_mmap )
		addr = lp->dma_buffer_physical_address_s2mm[lp->set_buffer_no_mmap];
	else if ( lp->set_mm2s_mmap )
		addr = lp->dma_buffer_physical_address_mm2s[lp->set_buffer_no_mmap];
	else 
		printk ("my-axi-dma-driver : mmap, either one of mm2s or s2mm should have been selected in user level app before running mmap. \n");
		
	size = vma->vm_end - vma->vm_start; 
	
	addr = vma->vm_pgoff + (addr >> PAGE_SHIFT);
	
	vma->vm_flags |= (VM_DONTEXPAND | VM_DONTDUMP);
	//When user level application wants to read data from DRAM, it reads it directly, so its not cached
	//We use HP0, not HPC0
	vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);

	//Main function
	result = io_remap_pfn_range( 	vma, 
					vma->vm_start, // Virtual address in user space
					addr, //Physical address in pages
					size, vma->vm_page_prot); 
	
	if( result != 0 ){
		printk( KERN_INFO "%s: %i mmap failed.\n", __FUNCTION__, __LINE__);
		return -1;
	}

 	printk( KERN_INFO "%s: %i mmap done!, virt %lx, phys %x\n", __FUNCTION__, __LINE__,
 	vma->vm_start, addr << PAGE_SHIFT );

	return 0;
}

/**
 * @brief File operations structure for the my-axi-dma character device.
 *
 * This structure defines the callback functions that the kernel will use
 * when user-space interacts with the character device through standard file
 * operations (e.g., open, read, write, ioctl, mmap).
 *
 * These callbacks form the core interface between user-space and the driver.
 */
static const struct file_operations driver_fops = {
	.owner = THIS_MODULE,
	.write 		= my_dma_driver_write,
	.read 		= my_dma_driver_read,
	.open 		= my_dma_driver_open,
	.release 	= my_dma_driver_release,
	.unlocked_ioctl = my_dma_driver_ioctl, 
	.mmap 		= my_dma_driver_mmap,
};

/**
 * @brief Interrupt Service Routine (ISR) for MM2S (Memory-Mapped to Stream) DMA channel.
 *
 * This function is invoked when an MM2S DMA interrupt occurs. It clears the interrupt
 * status register and optionally logs debug information if ISR message printing is enabled.
 *
 * @param[in] irq IRQ number that triggered the interrupt.
 * @param[in] lp Pointer to the driver's internal structure (my_axi_dma_local).
 *
 * @return IRQ_HANDLED to indicate the interrupt was successfully handled.
 *
 * @note This ISR is typically registered during the driver's probe phase if the MM2S channel
 * is enabled and has a corresponding interrupt line.
 */
static irqreturn_t my_axi_dma_irq_mm2s(int irq, void *lp)
{
	struct my_axi_dma_local *lp_in_function = lp;
	
	/* clear interrupt */
	iowrite32 ( 0x1000, lp_in_function->base_addr + MM2S_DMA_SR );
	
	if ( lp_in_function->print_isr_messages )
		printk ("%s:%i dma %d received mm2s INTERRUPT. current mm2s pointer: %d \n", __FUNCTION__, __LINE__, lp_in_function->dma_device_number, lp_in_function->mm2s_pointer ); 

	
		
	return IRQ_HANDLED;
}

/**
 * @brief Name of the user-space process to signal upon S2MM interrupt.
 *
 * This module parameter allows users to specify (at load time) the name of the
 * process that should receive a signal when an S2MM DMA interrupt occurs.
 *
 * Default: "corner_detector"
 */
static char *process_name = "corner_detector"; // process to send signal
module_param(process_name, charp, 0000); // can be a parameter
MODULE_PARM_DESC(process_name, "The name of the process that will receive the signal");

/**
 * @brief Interrupt Service Routine (ISR) for S2MM (Stream to Memory-Mapped) DMA channel.
 *
 * This function is called when an S2MM DMA interrupt is triggered. It clears the interrupt
 * and, if the process name matches a running task, sends a real-time signal (SIGRTMIN) to it.
 * This enables synchronization between the DMA engine and user-space applications.
 *
 * @param[in] irq IRQ number that triggered the interrupt.
 * @param[in] lp Pointer to the driver's internal structure (my_axi_dma_local).
 *
 * @return IRQ_HANDLED if the interrupt was successfully handled.
 *
 * @note The user-space application must match the name given by the `process_name` parameter.
 *       Only the first matching process will receive the signal.
 */
static irqreturn_t my_axi_dma_irq_s2mm(int irq, void *lp)
{
	struct my_axi_dma_local *lp_in_function = lp;
	struct task_struct *task;
	
	/* clear interrupt */ 
	iowrite32 ( 0x1000, lp_in_function->base_addr + S2MM_DMA_SR );
	
	if ( lp_in_function->print_isr_messages )
		printk ("%s:%i dma %d received s2mm INTERRUPT. current s2mm pointer: %d\n", __FUNCTION__, __LINE__, lp_in_function->dma_device_number, lp_in_function->s2mm_pointer ); 
	
	for_each_process(task) {
        if (strcmp(task->comm, process_name) == 0) {
			// To see the value of the SIGRTMIN signal do kill -l SIGRTMIN. kill -l tho see available signals (may appear without "SIG" -> RTMIN)
			// In my case, SIGRTMIN was nos available for superuser, so I manually set the number of the signal. 
            printk(KERN_ALERT "Sending signal %d to process %s (PID %d)\n", MY_SIGRTMIN, process_name, task->pid); //Sends signal with number 34
            send_sig(MY_SIGRTMIN, task, 1);
            return IRQ_HANDLED; // Finish search
        }
    }
	return IRQ_HANDLED;
}


/**
 * @brief Probe function called when the platform driver matches a device.
 *
 * This function is invoked when a device described in the device tree
 * matches the driver's `of_match_table`. It performs all necessary setup,
 * including:
 *  - Mapping I/O memory
 *  - Requesting IRQs
 *  - Allocating and initializing the driver's local data structure
 *  - Registering a character device for user-space interaction
 *
 * It also initializes DMA control and configuration fields to default values
 * and enables interrupt support for MM2S and/or S2MM channels.
 *
 * @param[in] pdev Pointer to the platform_device structure.
 *
 * @return 0 on success, or a negative error code on failure.
 *
 * @note If any step fails, the function ensures that previously allocated
 *       resources are freed before returning.
 */
static int dma_probe_function(struct platform_device *pdev)
{
	struct resource *r_irq_0, *r_irq_1; /* Interrupt resources */
	struct resource *r_mem; /* IO mem resources */
	struct device *dev = &pdev->dev;

	struct my_axi_dma_local *lp = NULL;
	int r_irq_1_exists = 0; 
	
	int rc = 0;
	//unsigned int tmpVal;
	
	dev_t devt;
	int retval = 0;

	char *driver_name_str;
	char *driver_name_str_intr_s2mm; 
	char *driver_name_str_intr_mm2s; 

	driver_name_str = kzalloc ( 32 , GFP_KERNEL );
	driver_name_str_intr_s2mm = kzalloc ( 32 , GFP_KERNEL );
	driver_name_str_intr_mm2s = kzalloc ( 32 , GFP_KERNEL );
	
	sprintf ( driver_name_str, "%s_%d", DRIVER_NAME, probe_counter ); 
	sprintf ( driver_name_str_intr_s2mm, "%s_%d_s2mm", DRIVER_NAME, probe_counter ); 
	sprintf ( driver_name_str_intr_mm2s, "%s_%d_mm2s", DRIVER_NAME, probe_counter ); 

	printk ("******************* dma_probe_function: driver name: %s probing ******************* \n", driver_name_str );
	
	/** @name Memory Resource Setup
	 *  @{
	 *  Request memory region and remap physical memory to virtual space.
	 */
	r_mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (!r_mem) {
		printk ("dma_probe_function: invalid address...\n");
		return -ENODEV;
	}
	
	lp = (struct my_axi_dma_local *) kmalloc(sizeof(struct my_axi_dma_local), GFP_KERNEL);
	if (!lp) {
		printk ("dma_probe_function: Cound not allocate my-axi-dma device\n");
		return -ENOMEM;
	}
	dev_set_drvdata(dev, lp);
	lp->mem_start = r_mem->start;
	lp->mem_end = r_mem->end;

	if (!request_mem_region(lp->mem_start,
				lp->mem_end - lp->mem_start + 1,
				driver_name_str)) {
		printk ("dma_probe_function: Couldn't lock memory region at %p\n",
			(void *)lp->mem_start);
		rc = -EBUSY;
		goto error1;
	}

	lp->base_addr = ioremap(lp->mem_start, lp->mem_end - lp->mem_start + 1);
	if (!lp->base_addr) {
		printk ("dma_probe_function: Could not allocate iomem\n");
		rc = -EIO;
		goto error2;
	}

	/** @name IRQ Initialization
	 *  @{
	 *  Request S2MM and MM2S IRQs based on the device tree.
	 */
	lp->irq_mm2s = 0; 
	lp->irq_s2mm = 0; 

	r_irq_0 = platform_get_resource(pdev, IORESOURCE_IRQ, 0);
	r_irq_1 = platform_get_resource(pdev, IORESOURCE_IRQ, 1);
	
	/* check s2mm, second irq resource on device tree */ 
	if (!r_irq_1) {
		printk ("dma_probe_function: no IRQ 1 found. either there is no irq or only one dma channel is enabled.\n");
	}
	else {
		lp->irq_s2mm = r_irq_1->start;

		rc = request_irq(lp->irq_s2mm, my_axi_dma_irq_s2mm, 0, driver_name_str_intr_s2mm, lp);

		if (rc) {
			printk ("dma_probe_function: testmodule: Could not allocate interrupt %d.\n",
				lp->irq_s2mm);
			goto error3;
		}
		
		r_irq_1_exists = 1;
	}
	
	/* first irq resource, when dma has two irqs, this is mm2s, when only one, this is s2mm */
	if (!r_irq_0) {
		printk ("dma_probe_function: no IRQ found\n");
		printk ("dma_probe_function: my-axi-dma at 0x%08x mapped to 0x%08x\n",
			(unsigned int __force)lp->mem_start,
			(unsigned int __force)lp->base_addr);
		return 0;
	}
	
	if ( r_irq_1_exists == 0 ) {
		lp->irq_s2mm = r_irq_0->start;
		rc = request_irq(lp->irq_s2mm, &my_axi_dma_irq_s2mm, 0, driver_name_str_intr_s2mm, lp);
	}
	else {
		lp->irq_mm2s = r_irq_0->start;
		rc = request_irq(lp->irq_mm2s, &my_axi_dma_irq_mm2s, 0, driver_name_str_intr_mm2s, lp);
	}
	
	if (rc) {
		printk ("dma_probe_function: testmodule: Could not allocate interrupt %d.\n",
			lp->irq_mm2s);
		goto error3;
	}

	printk ("dma_probe_function: my-axi-dma at 0x%08x mapped to 0x%08x, irq_mm2s=%d, irq_s2mm=%d\n",
		(unsigned int __force)lp->mem_start,
		(unsigned int __force)lp->base_addr,
		lp->irq_mm2s,
		lp->irq_s2mm
		);
		

	/** @name Character Device Registration
	 *  @{
	 *  Allocate device numbers, initialize cdev, and create device node.
	 */

	printk ("my-axi-dma-driver-probe: register character device...\n");
	
	// devt = MKDEV(DRIVER_MAJOR, DRIVER_MINOR + 0);
	alloc_chrdev_region ( &devt, 0, 0, driver_name_str );
	
	lp->devt = devt;
	
	cdev_init(&lp->cdev, &driver_fops);
	
	lp->cdev.owner = THIS_MODULE;
	
	retval = cdev_add(&lp->cdev, devt, 1); //  probe_counter + 1);
	if (retval) {
		printk ("dma_probe_function: cdev_add() failed\n");
		goto error3;
	}
	
	lp->driver_class = class_create(THIS_MODULE, driver_name_str );
	device_create(lp->driver_class, dev, devt, NULL, "%s%d", driver_name_str, 0);
	printk ("dma_probe_function: probe no %d , done creating character device: major : %d...\n", probe_counter, MAJOR(lp->devt) );

	// inside the main structure of the device, i want to keep the device number and use it for print messages for better debugging. 
	lp->dma_device_number = probe_counter;
	
	probe_counter++;
	
	/** @name Driver Initialization
	 *  @{
	 *  Initialize control fields, buffer counts, and default values.
	 */
	lp->dev = dev; 
	lp->s2mm_pointer = 0; 
	lp->mm2s_pointer = 0; 
	lp->driver_dma_size_of_one_buffer = DRIVER_DMA_SIZE_OF_ONE_BUFFER; 
	lp->number_of_buffers_mm2s = 1;
	lp->number_of_buffers_s2mm = 1; 
	lp->total_blocks_to_mm2s = 1; 
	lp->total_blocks_to_s2mm = 1; 
	lp->set_s2mm_mmap = 0; 
	lp->set_mm2s_mmap = 0; 
	lp->set_buffer_no_mmap = 0;
	lp->print_isr_messages = 1; 

	/** @} */		

	return 0;
error3:
	free_irq(lp->irq_mm2s, lp);
	free_irq(lp->irq_s2mm, lp);
error2:
	release_mem_region(lp->mem_start, lp->mem_end - lp->mem_start + 1);
error1:
	kfree(lp);
	dev_set_drvdata(dev, NULL);
	return rc;
}

/**
 * @brief Remove function for the AXI DMA platform device.
 *
 * This function is called when the device is removed (e.g., during driver unload
 * or device unbinding). It performs cleanup operations by releasing all resources
 * that were allocated in the probe function, including:
 *  - IRQ lines
 *  - IO memory mapping
 *  - Reserved memory regions
 *  - Driver's local data structure
 *
 * @param[in] pdev Pointer to the platform_device being removed.
 *
 * @return Always returns 0.
 *
 * @see dma_probe_function()
 */
static int dma_remove_function(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct my_axi_dma_local *lp = dev_get_drvdata(dev);
	free_irq(lp->irq_mm2s, lp);
	free_irq(lp->irq_s2mm, lp);
	iounmap(lp->base_addr);
	release_mem_region(lp->mem_start, lp->mem_end - lp->mem_start + 1);
	kfree(lp);
	dev_set_drvdata(dev, NULL);
	return 0;
}

/**
 * @brief Device Tree match table for AXI DMA platform driver.
 *
 * This table allows the Linux kernel to match devices described in the
 * Device Tree with this driver. The `.compatible` string must match the
 * `compatible` property in the Device Tree node for the AXI DMA peripheral.
 *
 * The driver will bind to any device node with the compatible string
 * `"xlnx,axi-dma-wrapper-1.0"`.
 *
 * @see dma_probe_function()
 */
static struct of_device_id dma_match_function[] = {
	{ .compatible = "xlnx,axi-dma-wrapper-1.0", },
	{ /* end of list */ },
};

/**
 * @brief Registers the match table with the kernel for Device Tree autoloading.
 */
MODULE_DEVICE_TABLE(of, dma_match_function);

/**
 * @brief Platform driver structure for the AXI DMA driver.
 *
 * This structure defines the core callbacks and metadata for the platform driver,
 * allowing the kernel to bind this driver to devices declared in the Device Tree
 * (or other platform mechanisms).
 *
 * - `probe` is called when a matching device is found (see @ref dma_probe_function).
 * - `remove` is called when the device is removed or the driver is unloaded.
 * - `of_match_table` connects the driver to compatible entries in the Device Tree.
 *
 * @see dma_probe_function()
 * @see dma_remove_function()
 * @see dma_match_function
 */
static struct platform_driver dma_driver = {
	.driver = {
		.name = DRIVER_NAME,
		.owner = THIS_MODULE,
		.of_match_table	= dma_match_function,
	},
	.probe		= dma_probe_function,
	.remove		= dma_remove_function,
};

/**
 * @brief Module initialization function for the AXI DMA driver.
 *
 * This function is executed when the module is loaded into the kernel.
 * It registers the platform driver, which will trigger the probe function
 * if a matching device is found via the Device Tree.
 *
 * @return 0 on successful registration, or a negative error code on failure.
 *
 * @see dma_driver
 * @see dma_probe_function()
 */
static int __init my_axi_dma_init(void)
{
	printk("my-axi-dma-driver: init.\n");

	return platform_driver_register(&dma_driver);
}

/**
 * @brief Module cleanup function for the AXI DMA driver.
 *
 * This function is called when the module is unloaded from the kernel.
 * It unregisters the platform driver, which triggers the remove function
 * for each bound device, freeing all associated resources.
 *
 * @see dma_remove_function()
 */
static void __exit my_axi_dma_exit(void)
{
	platform_driver_unregister(&dma_driver);
	printk(KERN_ALERT "my-axi-dma-driver: exit.\n");
}

/**
 * @brief Specifies the function to be called at module load time.
 */
module_init(my_axi_dma_init);

/**
 * @brief Specifies the function to be called at module unload time.
 */
module_exit(my_axi_dma_exit);
