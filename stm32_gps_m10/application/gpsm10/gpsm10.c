/*
 * gpsm10.c
 *
 *  Created on: Jun 27, 2026
 *      Author: nguye
 */

#include "stm32f4xx.h"
#include "usart.h"
#include "gpsuart.h"
#include "gpsm10.h"
#include "stdbool.h"
#include "stdint.h"
#include <stdlib.h>

#define GPS_USART_PORT	huart1

static gps_decode_t g_gps;

static gps_uart_drv_t uart_drv[] = {
		{
				.huart = &GPS_USART_PORT,
		},
};


uint8_t gps_init(){
	gps_uart_init(uart_drv);
	return 0;
}

uint8_t gps_GNRMC_buffer(uint8_t buffer,uint8_t index, uint8_t len){
	g_gps.GNRMC.buff_lenght = len;
	g_gps.GNRMC.index = index;
	g_gps.GNRMC.buffer[index] = buffer;
	if(index == len){
		g_gps.GNRMC.isReadyforRead = true;
	}
	else{
		g_gps.GNRMC.isReadyforRead = false;
	}
	return 0;
}

uint8_t gps_GNVTG_buffer(uint8_t buffer,uint8_t index, uint8_t len){
	g_gps.GNVTG.buff_lenght = len;
	g_gps.GNVTG.index = index;
	g_gps.GNVTG.buffer[index] = buffer;
	if(index == len){
		g_gps.GNVTG.isReadyforRead = true;
	}
	else{
		g_gps.GNVTG.isReadyforRead = false;
	}
	return 0;
}

uint8_t gps_GNGGA_buffer(uint8_t buffer,uint8_t index, uint8_t len){
	g_gps.GNGGA.buff_lenght = len;
	g_gps.GNGGA.index = index;
	g_gps.GNGGA.buffer[index] = buffer;
	if(index == len){
		g_gps.GNGGA.isReadyforRead = true;
	}
	else{
		g_gps.GNGGA.isReadyforRead = false;
	}
	return 0;
}


uint8_t gps_GNRMC_decode(uint8_t *buf, gps_GNRMC_decode_t *rmc)
{
    char *p;

    /* Time */
    p = strchr((char *)buf, ',') + 1;
    rmc->time.hours        = (p[0]-'0')*10 + (p[1]-'0');
    rmc->time.minutes      = (p[2]-'0')*10 + (p[3]-'0');
    rmc->time.seconds      = (p[4]-'0')*10 + (p[5]-'0');
    rmc->time.miniseconds  = (p[7]-'0')*100 + (p[8]-'0')*10 + (p[9]-'0');

    /* Status */
    p = strchr(p, ',') + 1;
    rmc->status = (*p == 'A');

    /* Latitude */
    p = strchr(p, ',') + 1;
    rmc->location.latitude = atof(p);

    /* N/S */
    p = strchr(p, ',') + 1;
    rmc->location.NS = *p;

    /* Longitude */
    p = strchr(p, ',') + 1;
    rmc->location.longitude = atof(p);

    /* E/W */
    p = strchr(p, ',') + 1;
    rmc->location.EW = *p;

    /* Speed */
    p = strchr(p, ',') + 1;
    rmc->speed = atof(p);

    /* Course */
    p = strchr(p, ',') + 1;
    rmc->course = atof(p);

    /* Date */
    p = strchr(p, ',') + 1;
    rmc->time.day   = (p[0]-'0')*10 + (p[1]-'0');
    rmc->time.month = (p[2]-'0')*10 + (p[3]-'0');
    rmc->time.years = (p[4]-'0')*10 + (p[5]-'0');

    /* Magnetic variation */
    p = strchr(p, ',') + 1;
    if (*p != ',')
        rmc->mag = atof(p);
    else
        rmc->mag = 0.0f;

    /* Magnetic variation direction */
    p = strchr(p, ',') + 1;
    if (*p != ',')
        rmc->mag_dir = *p;
    else
        rmc->mag_dir = '\0';

    /* Mode */
    p = strchr(p, ',') + 1;
    rmc->mode = *p;

    /* Navigation Status */
    p = strchr(p, ',') + 1;
    rmc->navStatus = *p;

    /* Checksum */
    p = strchr(p, '*');
    if (p)
    {
        rmc->CS[0] = p[1];
        rmc->CS[1] = p[2];
        rmc->CS[2] = '\0';
    }

    return 0;
}

uint8_t gps_GNGGA_decode(uint8_t *buf, gps_GNGGA_decode_t *gga)
{
    char *p;

    /* Time */
    p = strchr((char *)buf, ',') + 1;

    gga->hours = (p[0]-'0')*10 + (p[1]-'0');
    gga->minutes = (p[2]-'0')*10 + (p[3]-'0');
    gga->seconds = (p[4]-'0')*10 + (p[5]-'0');
    gga->miniseconds = (p[7]-'0')*100 +
                       (p[8]-'0')*10 +
                       (p[9]-'0');

    /* Latitude */
    p = strchr(p, ',') + 1;
    gga->location.latitude = atof(p);

    /* N/S */
    p = strchr(p, ',') + 1;
    gga->location.NS = *p;

    /* Longitude */
    p = strchr(p, ',') + 1;
    gga->location.longitude = atof(p);

    /* E/W */
    p = strchr(p, ',') + 1;
    gga->location.EW = *p;

    /* Fix Quality */
    p = strchr(p, ',') + 1;
    gga->fix_quality = atoi(p);

    /* Satellites */
    p = strchr(p, ',') + 1;
    gga->satellites = atoi(p);

    /* HDOP */
    p = strchr(p, ',') + 1;
    gga->HDOP = atof(p);

    /* Altitude */
    p = strchr(p, ',') + 1;
    gga->altitude.altitude = atof(p);

    /* Altitude Unit */
    p = strchr(p, ',') + 1;
    gga->altitude.altitude_unit = *p;

    /* Geoid Separation */
    p = strchr(p, ',') + 1;
    gga->altitude.geoid = atof(p);

    /* Geoid Unit */
    p = strchr(p, ',') + 1;
    gga->altitude.geoid_unit = *p;

    /* Age of DGPS */
    p = strchr(p, ',') + 1;
    if (*p != ',' && *p != '*')
        gga->lastDGPS = atof(p);
    else
        gga->lastDGPS = 0.0f;

    /* Checksum */
    p = strchr(p, '*');
    if (p)
    {
        gga->CS[0] = p[1];
        gga->CS[1] = p[2];
        gga->CS[2] = '\0';
    }

    return 0;
}

uint8_t gps_GNVTG_decode(uint8_t *buf, gps_GNVTG_decode_t *vtg)
{
    char *p;

    /* Course True */
    p = strchr((char *)buf, ',') + 1;
    vtg->course_true = atof(p);

    /* True Direction (T) */
    p = strchr(p, ',') + 1;
    vtg->trueDir = *p;

    /* Magnetic Track */
    p = strchr(p, ',') + 1;
    if (*p != ',')
        vtg->magnetic_track = atof(p);
    else
        vtg->magnetic_track = 0.0f;

    /* Magnetic Direction (M) */
    p = strchr(p, ',') + 1;
    vtg->MagDir = *p;

    /* Speed (Knots) */
    p = strchr(p, ',') + 1;
    vtg->speed_knots = atof(p);

    /* Unit (N) */
    p = strchr(p, ',') + 1;

    /* Speed (km/h) */
    p = strchr(p, ',') + 1;
    vtg->speed_kmh = atof(p);

    /* Unit (K) */
    p = strchr(p, ',') + 1;

    /* Mode */
    p = strchr(p, ',') + 1;
    vtg->mode = *p;

    /* Checksum */
    p = strchr(p, '*');
    if (p)
    {
        vtg->CS[0] = p[1];
        vtg->CS[1] = p[2];
        vtg->CS[2] = '\0';
    }

    return 0;
}


void is_GPS_ready_for_read(bool gps){
	g_gps.isGPSReady = gps;
}

void gps_decode(){
		gps_GNRMC_decode(g_gps.GNRMC.buffer,&g_gps.GNRMC);
		gps_GNGGA_decode(g_gps.GNGGA.buffer,&g_gps.GNGGA);
		gps_GNVTG_decode(g_gps.GNVTG.buffer,&g_gps.GNVTG);
}


