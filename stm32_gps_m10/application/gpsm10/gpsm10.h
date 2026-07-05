/*
 * gpsm10.h
 *
 *  Created on: Jun 27, 2026
 *      Author: nguye
 */

#ifndef GPSM10_GPSM10_H_
#define GPSM10_GPSM10_H_

#include "stdbool.h"

typedef struct{
	uint8_t hours;
	uint8_t minutes;
	uint8_t seconds;
	uint16_t miniseconds;
	uint8_t day;
	uint8_t month;
	uint8_t years;
}gps_time_t;

typedef struct{
	float latitude;
	char NS;
	float longitude;
	char EW;
}gps_location_t;

typedef struct
{
    float altitude;
    char altitude_unit;

    float geoid;
    char geoid_unit;
} gps_altitude_t;


typedef struct{
    uint8_t buffer[128];
    uint8_t buff_lenght;
    uint8_t index;

    gps_time_t time;

    bool status;

    gps_location_t location;

    float speed;        // knot
    float course;       // COG

    float mag;          // Magnetic variation
    char  mag_dir;      // E/W

    char mode;          // A,D,E,N...
    char navStatus;     // A,V,C,U...

    char CS[3];         // "0C"

    bool isReadyforRead;

}gps_GNRMC_decode_t;

typedef struct{
	uint8_t buffer[128];
	uint8_t buff_lenght;
	uint8_t index;
	float course_true;
    float true_track;          // degree
    char trueDir;
    float magnetic_track;      // degree
    char MagDir;
    float speed_knots;
    float speed_kmh;
    char mode;                 // A,D,E,N...
    char CS[2];
    bool isReadyforRead;
}gps_GNVTG_decode_t;

typedef struct{
	uint8_t buffer[128];
	uint8_t buff_lenght;
	uint8_t index;
	uint8_t hours;
	uint8_t minutes;
	uint8_t seconds;
	uint16_t miniseconds;
	gps_location_t location;
	gps_altitude_t altitude;
	uint8_t fix_quality;
	uint8_t satellites;
	float HDOP;
	char CS[3];
	float lastDGPS;
	bool isReadyforRead;
}gps_GNGGA_decode_t;

typedef struct{
	gps_GNRMC_decode_t GNRMC;
	gps_GNVTG_decode_t GNVTG;
	gps_GNGGA_decode_t GNGGA;
	bool isGPSReady;
}gps_decode_t;

uint8_t gps_init();
void gps_decode();
void is_GPS_ready_for_read(bool gps);
uint8_t gps_GNRMC_decode(uint8_t *buf, gps_GNRMC_decode_t *rmc);
uint8_t gps_GNVTG_decode(uint8_t *buf, gps_GNVTG_decode_t *vtg);
uint8_t gps_GNGGA_decode(uint8_t *buf, gps_GNGGA_decode_t *gga);
uint8_t gps_GNRMC_buffer(uint8_t buffer,uint8_t index, uint8_t len);
uint8_t gps_GNVTG_buffer(uint8_t buffer,uint8_t index, uint8_t len);
uint8_t gps_GNGGA_buffer(uint8_t buffer,uint8_t index, uint8_t len);
#endif /* GPSM10_GPSM10_H_ */
