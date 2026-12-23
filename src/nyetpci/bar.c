/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <inttypes.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <nyetpci.h>
#include <internal/debug.h>

/*
 * Get the physical address of a BAR
 *
 * Returns:
 *   0 - Error
 *  >0 - Address
 *
 * Takes and writes to a pointer to a length variable.
 * If the pointer is NULL, do not size the BAR.
 */
uint64_t
nyetpci_bar_get_phys(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	uint64_t *len
	)
{
	uint32_t tmp;
	uint64_t bar_base;
	int is_64;

	/* Need a different mask for 0x30 (ROM BAR) */
	uint32_t base_mask = ((reg == 0x30) ? ~0x7FF : ~0xF);
	uint64_t size_mask = 0;

	if (len != NULL) {
		*len = 0;
	}

	if (!nyetpci_is_bar_reg(reg)) {
		return (0);
	}

	uint32_t bar_save, cmd_save, upper_save = 0;
	if (nyetpci_cfg_get(plat, sel, reg, 4, &bar_save) < 0) {
		return (0);
	}

	if (bar_save == 0 || bar_save == UINT32_MAX) {
		return (0);
	}

	is_64 = nyetpci_is_bar_64bit(bar_save);

	if (is_64 && reg == 0x30) {
		DEBUG_PRINTF("ROM BAR is never 64-bit\n");
		return (0);
	}

	if (is_64) {
		if (nyetpci_cfg_get(plat, sel, reg + 4, 4, &upper_save) < 0) {
			return (0);
		}
		bar_base = ((uint64_t)upper_save << 32) | (uint64_t)(bar_save & base_mask);
	} else {
		bar_base = bar_save & base_mask;
	}

	/* Bail early and don't measure the BAR if len is not with us */
	if (len == NULL) {
		return (bar_base);
	}

	DEBUG_PRINTF("Disabling BAR IO\n");
	if (nyetpci_cfg_get(plat, sel, 0x04, 4, &cmd_save) < 0) {
		return (0);
	}

	tmp = cmd_save & ~0x03;
	if (nyetpci_cfg_set(plat, sel, 0x04, 4, &tmp) < 0) {
		return (0);
	}

	/*
	 * Writing all ones and reading back gives the BAR's size mask
	 * It is important that IO decoding is disabled when doing this, else
	 *   the BAR just gets put at a different spot.
	 */
	tmp = UINT32_MAX;
	if (0
		|| nyetpci_cfg_set(plat, sel, reg, 4, &tmp)               < 0
		|| (is_64 && nyetpci_cfg_set(plat, sel, reg + 4, 4, &tmp) < 0)
		|| nyetpci_cfg_get(plat, sel, reg, 4, &tmp)               < 0
	) {
		goto restore;
	}

	tmp &= base_mask;
	size_mask = (uint64_t)tmp;

	if (is_64) {
		if (nyetpci_cfg_get(plat, sel, reg + 4, 4, &tmp) < 0) {
			size_mask = 0;
			goto restore;
		}
		size_mask |= ((uint64_t)tmp << 32);
	}

restore:
	if (0
		|| nyetpci_cfg_set(plat, sel, reg, 4, &bar_save)                 < 0
		|| (is_64 && nyetpci_cfg_set(plat, sel, reg + 4, 4, &upper_save) < 0)
	) {
		bar_base = 0;
	}

	DEBUG_PRINTF("Enabling BAR IO\n");
	if (nyetpci_cfg_set(plat, sel, 0x04, 4, &cmd_save) < 0) {
		return (0);
	}

	if (size_mask == 0 || bar_base == 0) {
		DEBUG_PRINTF("Could not measure the BAR\n");
		return (0);
	}

	uint64_t len_calc = (~size_mask) + 1;
	*len = (is_64 ? len_calc : (len_calc & UINT32_MAX));
	return (bar_base);
}

/*
 * Map a memory BAR into the address space
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t bflags,
	nyetpci_bar_map_t *map
	)
{
	memset(map, 0, sizeof(nyetpci_bar_map_t));

	uint32_t bar;
	if (0
		|| !nyetpci_is_device(plat, sel)
		|| nyetpci_cfg_get(plat, sel, reg, 4, &bar) <  0
		|| bar                                      == 0
		|| bar                                      == UINT32_MAX
		|| (reg != 0x30 && nyetpci_is_bar_ioport(bar))
	) {
		DEBUG_PRINTF("Died early\n");
		return (-1);
	}

	return (nyetpci_plat_bar_map(plat, sel, reg, bflags, map));
}

/*
 * Unmap a BAR mapped with nyetpci_bar_map()
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_bar_unmap(
	nyetpci_plat_t *plat,
	nyetpci_bar_map_t *map
	)
{
	return (nyetpci_plat_bar_unmap(plat, map));
}
