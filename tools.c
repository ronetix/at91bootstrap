/*
 * tools.c
 *
 *  Created on: Feb 21, 2025
 *      Author: Ilko Iliev
 */
#include "autoconf.h"
#include "common.h"
#include "hardware.h"
#include "pmc.h"
#include "debug.h"
#include "gpio.h"
#include "string.h"
#include "arch/at91_pio.h"
#include "include/tools.h"

#define MEMTEST_PREFIX		"MEM-TEST: "

extern uint32_t crc32 (uint32_t crc, const uint8_t *p, int len);

/*!
 * @brief Test memory
 * @param addr
 * @param len
 * @return
 */
bool mem_test(uint8_t *addr, int len)
{
	int i, l = len;
	uint32_t *p = (uint32_t *)addr;
	uint32_t crc1, crc2;

	dbg_info(MEMTEST_PREFIX"start %x, length %x ... ", (uint32_t)addr, len);

	len /= 4;		/* convert to double words */

	for (i = 0; i < len; i++)
		*p++ = i;

	crc1 = crc32(0, (const uint8_t *)addr, l);

	p = (uint32_t *)addr;
	for (i = 0; i < len; i++)
		if (*p++ != i)
		{
			dbg_info("failed at %x\n", (uint32_t)p);
			return true;
		}

	crc2 = crc32(0, (const uint8_t *)addr, l);
	if (crc1 != crc2)
	{
		dbg_info("CRC32 check failed (1)\n");
		return true;
	}

	p = (uint32_t *)addr;
	for (i = 0; i < len; i++)
		*p++ = 0xFFFFFFFF - i;

	crc1 = crc32(0, (const uint8_t *)addr, l);

	p = (uint32_t *)addr;
	for (i = 0; i < len; i++)
	{
		if (*p++ != 0xFFFFFFFF - i)
		{
			dbg_info("failed at %x\n", (uint32_t)p);
			return 1;
		}
	}

	crc2 = crc32(0, (const uint8_t *)addr, l);
	if (crc1 != crc2)
	{
		dbg_info("CRC32 check failed (2)\n");
		return 1;
	}

	dbg_info("done\n");
	return false;
}
