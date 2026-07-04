/*
 * gpsbuff.h
 *
 *  Created on: Jun 27, 2026
 *      Author: nguye
 */

#ifndef GPSM10_RINGBUFFER_GPSBUFF_H_
#define GPSM10_RINGBUFFER_GPSBUFF_H_

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct{
	uint8_t *buffer;
	size_t  size;
	size_t  head;
	size_t  tail;
	bool    full;
}gps_buf_t;

void gbuf_init(gps_buf_t *gbuf, uint8_t *buf, size_t size);
void gbuf_reset(gps_buf_t  *gbuf);

int gbuf_put(gps_buf_t* gbuf, uint8_t data);
int gbuf_get(gps_buf_t* gbuf, uint8_t *data);

bool gbuf_empty(gps_buf_t *gbuf);
bool gbuf_full(gps_buf_t *gbuf);
size_t gbuf_size(gps_buf_t* gbuf);

#endif /* GPSM10_RINGBUFFER_GPSBUFF_H_ */
