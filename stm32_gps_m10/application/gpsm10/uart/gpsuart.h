/*
 * gpsuart.h
 *
 *  Created on: Jun 27, 2026
 *      Author: nguye
 */

#ifndef GPSM10_UART_GPSUART_H_
#define GPSM10_UART_GPSUART_H_

#include "gpsbuff.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "usart.h"


/* UART DEFINE */
#define GPS_RX_DMA_BUF_SIZE						1024
#define GPS_RX_BUF_SIZE 						128

typedef struct{
	UART_HandleTypeDef* huart;
	uint8_t rx_dma_buffer[GPS_RX_DMA_BUF_SIZE];
//	gps_buf_t rx_RMC_gbuf_handle;
	uint8_t rx_RMC_buf[GPS_RX_BUF_SIZE];
//	gps_buf_t rx_VTG_gbuf_handle;
	uint8_t rx_VTG_buf[GPS_RX_BUF_SIZE];
//	gps_buf_t rx_GGA_gbuf_handle;
	uint8_t rx_GGA_buf[GPS_RX_BUF_SIZE];
	bool rx_completed;
	uint16_t receive_lenght;
	uint8_t RMClenght;
	uint8_t VTGlenght;
	uint8_t GGAlenght;
}gps_uart_drv_t;

int gps_uart_init(gps_uart_drv_t* gps_uart_drv);

#endif /* GPSM10_UART_GPSUART_H_ */
