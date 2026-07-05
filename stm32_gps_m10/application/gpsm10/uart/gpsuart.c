/*
 * gpsuart.c
 *
 *  Created on: Jun 27, 2026
 *      Author: nguye
 */

#include <string.h>

#include "gpsuart.h"
#include "gpsbuff.h"
#include "usart.h"
#include "gpsm10.h"
/*--------------------------------------------------------------------
 * Private
 *-------------------------------------------------------------------*/

static gps_uart_drv_t *s_gps_uart_drv = NULL;

/*--------------------------------------------------------------------
 * Public
 *-------------------------------------------------------------------*/

int gps_uart_init(gps_uart_drv_t *drv)
{
    if (drv == NULL)
        return -1;

    s_gps_uart_drv = drv;

    drv->rx_completed = false;

//    /* Init circular buffer */
//    gbuf_init(&drv->rx_RMC_gbuf_handle,
//              drv->rx_RMC_buf,
//              sizeof(drv->rx_RMC_buf));
//
//    gbuf_init(&drv->rx_VTG_gbuf_handle,
//              drv->rx_VTG_buf,
//              sizeof(drv->rx_VTG_buf));
//
//    gbuf_init(&drv->rx_GGA_gbuf_handle,
//              drv->rx_GGA_buf,
//              sizeof(drv->rx_GGA_buf));

    /* UART must already be initialized by MX_USART6_UART_Init()
       or HAL_UART_Init() */

    if (drv->huart->hdmarx == NULL)
        return -2;

    /* Disable Half Transfer interrupt */
    __HAL_DMA_DISABLE_IT(drv->huart->hdmarx, DMA_IT_HT);

    if (HAL_UARTEx_ReceiveToIdle_DMA(
            drv->huart,
            drv->rx_dma_buffer,
            sizeof(drv->rx_dma_buffer)) != HAL_OK)
    {
        return -3;
    }

    return 0;
}

bool is_gps_uart_ready(){
    char *p = strchr((char *)s_gps_uart_drv->rx_dma_buffer, ',');

    if (p) p = strchr(p + 1, ',');

    return (p && *(p + 1) == 'A');
}

void gps_uart_put_buffer(UART_HandleTypeDef *huart){

		HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
		//is_GPS_ready_for_read(true);
		s_gps_uart_drv->receive_lenght = 1024 - huart->hdmarx->Instance->NDTR;
		/* Copy DMA buffer -> Circular buffer */
		char *start;
		char *end;
		uint16_t len;
		/*Is GPS ready ?*/
		/* GNRMC */
		start = strstr((char *)s_gps_uart_drv->rx_dma_buffer, "$GNRMC");
		if (start)
		{
			end = strstr(start, "\r\n");
			if (end)
			{
				len = end - start;
				s_gps_uart_drv->RMClenght = len;
				memcpy(s_gps_uart_drv->rx_RMC_buf, start, len);
				s_gps_uart_drv->rx_RMC_buf[len] = '\0';
			}
		}

		/*using for checking*/


		/* GNVTG */
		start = strstr((char *)s_gps_uart_drv->rx_dma_buffer, "$GNVTG");
		if (start)
		{
			end = strstr(start, "\r\n");
			if (end)
			{
				len = end - start;
				s_gps_uart_drv->VTGlenght = len;
				memcpy(s_gps_uart_drv->rx_VTG_buf, start, len);
				s_gps_uart_drv->rx_VTG_buf[len] = '\0';
			}
		}

		/* GNGGA */
		start = strstr((char *)s_gps_uart_drv->rx_dma_buffer, "$GNGGA");
		if (start)
		{
			end = strstr(start, "\r\n");
			if (end)
			{
				len = end - start;
				s_gps_uart_drv->GGAlenght = len;
				memcpy(s_gps_uart_drv->rx_GGA_buf, start, len);
				s_gps_uart_drv->rx_GGA_buf[len] = '\0';
			}
		}
		/*Send to gps_decode*/
		for(uint8_t i =0;i<=s_gps_uart_drv->RMClenght;i++){
			gps_GNRMC_buffer(s_gps_uart_drv->rx_RMC_buf[i], i, s_gps_uart_drv->RMClenght);
		}
		for(uint8_t i =0;i<=s_gps_uart_drv->GGAlenght;i++){
			gps_GNGGA_buffer(s_gps_uart_drv->rx_GGA_buf[i], i, s_gps_uart_drv->GGAlenght);
		}
		for(uint8_t i =0;i<=s_gps_uart_drv->VTGlenght;i++){
			gps_GNVTG_buffer(s_gps_uart_drv->rx_VTG_buf[i], i, s_gps_uart_drv->VTGlenght);
		}
		memset(s_gps_uart_drv->rx_dma_buffer, 0, sizeof(s_gps_uart_drv->rx_dma_buffer));
		/* Restart DMA */
		HAL_UARTEx_ReceiveToIdle_DMA(
				s_gps_uart_drv->huart,
				s_gps_uart_drv->rx_dma_buffer,
				sizeof(s_gps_uart_drv->rx_dma_buffer));
}

/*--------------------------------------------------------------------
 * UART Callback
 *-------------------------------------------------------------------*/

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
	HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart,
                                uint16_t Size)
{
	if(huart == s_gps_uart_drv->huart && s_gps_uart_drv != NULL){
		gps_uart_put_buffer(huart);
	}
}
