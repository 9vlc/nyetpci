/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <assert.h>
#include <stdint.h>

#include <nyetpci.h>
#include <internal/mmio.h>

#define DEF(T) static inline T __attribute__((always_inline))

DEF(uint32_t)
ecam_offset(
	uint8_t bus,
	uint8_t dev,
	uint8_t func,
	uint16_t reg
	)
{
	return (0
		| (bus  & 0xFF) << 20
		| (dev  & 0x1F) << 15
		| (func & 0x07) << 12
		| (reg  & 0xFFF)
	);
}

/*
 * Read from the config space
 * The requested register must be aligned to requested byte width
 * The width must be one of: 1, 2, 4
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_cfg_get(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	int width,
	void *val
	)
{
	assert(width == 1 || width == 2 || width == 4);
	assert(reg % width == 0);

	int si = nyetpci_find_slice_idx(plat, sel);
	if (si < 0) {
		return (-1);
	}

	uintptr_t paddr = plat->slice_bases[si] + ecam_offset(
		sel->bus - plat->slices[si].bus_start, sel->device, sel->function, reg
 	);

	switch (width) {
	case 1:
		*(uint8_t *)val = VMMIO8(paddr);
		break;

	case 2:
		*(uint16_t *)val = VMMIO16(paddr);
		break;

	case 4:
		*(uint32_t *)val = VMMIO32(paddr);
		break;

	default:
		return (-1);
	}

	return (0);
}

/*
 * Write to the config space
 * The requested register must be aligned to requested byte width
 * The width must be one of: 1, 2, 4
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_cfg_set(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	int width,
	const void *val
	)
{
	assert((width == 1 || width == 2 || width == 4));
	assert((reg % width) == 0);

	int si = nyetpci_find_slice_idx(plat, sel);
	if (si < 0) {
		return (-1);
	}

	uintptr_t paddr = plat->slice_bases[si] + ecam_offset(
		sel->bus - plat->slices[si].bus_start, sel->device, sel->function, reg
 	);

	switch (width) {
	case 1:
		VMMIO8(paddr) = *(const uint8_t *)val;
		break;

	case 2:
		VMMIO16(paddr) = *(const uint16_t *)val;
		break;

	case 4:
		VMMIO32(paddr) = *(const uint32_t *)val;
		break;

	default:
		return (-1);
	}

	return (0);
}
