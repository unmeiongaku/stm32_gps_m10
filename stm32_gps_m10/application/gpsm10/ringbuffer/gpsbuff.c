/*
 * gpsbuff.c
 *
 *  Created on: Jun 27, 2026
 *      Author: nguye
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "main.h"
#include "gpsbuff.h"

void gbuf_init(gps_buf_t *gbuf, uint8_t *buf, size_t size)
{
	gbuf->buffer = buf;
	gbuf->size = size;
	gbuf_reset(gbuf);
}

void gbuf_reset(gps_buf_t  *gbuf)
{
    gbuf->head = 0;
    gbuf->tail = 0;
    gbuf->full = false;
}

int gbuf_put(gps_buf_t* gbuf, uint8_t data)
{
    if(!gbuf_full(gbuf))
    {
        gbuf->buffer[gbuf->head] = data;
        gbuf->head = (gbuf->head + 1) % gbuf->size;
        gbuf->full = (gbuf->head == gbuf->tail);
        return 0;
    }
    return -1;
}

int gbuf_get(gps_buf_t *gbuf, uint8_t *data)
{
    if(!gbuf_empty(gbuf))
    {
        *data = gbuf->buffer[gbuf->tail];
    	gbuf->tail = (gbuf->tail + 1) % gbuf->size;
    	gbuf->full = false;
        return 0;
    }
    return -1;
}

bool gbuf_empty(gps_buf_t* gbuf)
{
    return (!gbuf->full && (gbuf->head == gbuf->tail));
}

bool gbuf_full(gps_buf_t *gbuf)
{
    return gbuf->full;
}

size_t gbuf_size(gps_buf_t* gbuf)
{
	size_t size = gbuf->size;

	if(!gbuf->full)
	{
		if(gbuf->head >= gbuf->tail)
		{
			size = (gbuf->head - gbuf->tail);
		}
		else
		{
			size = (gbuf->size + gbuf->head - gbuf->tail);
		}

	}

	return size;
}
