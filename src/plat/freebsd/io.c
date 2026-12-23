/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 *
 * Dummy platform implementation
 */

#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/pciio.h>

#include <assert.h>
#include <stdint.h>

#include <nyetpci.h>

/*
 * Read from the config space
 * The requested register must be aligned to requested byte width
 * The width must be one of: 1, 2, 4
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

	struct pci_io io = {
		.pi_sel = {
			.pc_domain = sel->domain,
			.pc_bus    = sel->bus,
			.pc_dev    = sel->device,
			.pc_func   = sel->function
		},
		.pi_reg   = reg,
		.pi_width = width
	};

	if (ioctl(plat->pcifd, PCIOCREAD, &io) < 0) {
		return (-1);
	}

	switch (width) {
	case 1:
		*(uint8_t *)val = io.pi_data;
		break;

	case 2:
		*(uint16_t *)val = io.pi_data;
		break;

	case 4:
		*(uint32_t *)val = io.pi_data;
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
	assert(width == 1 || width == 2 || width == 4);
	assert(reg % width == 0);

	struct pci_io io = {
		.pi_sel = {
			.pc_domain = sel->domain,
			.pc_bus    = sel->bus,
			.pc_dev    = sel->device,
			.pc_func   = sel->function
		},
		.pi_reg   = reg,
		.pi_width = width
	};

	switch (width) {
	case 1:
		io.pi_data = *(const uint8_t *)val;
		break;

	case 2:
		io.pi_data = *(const uint16_t *)val;
		break;

	case 4:
		io.pi_data = *(const uint32_t *)val;
		break;

	default:
		return (-1);
	}

	if (ioctl(plat->pcifd, PCIOCWRITE, &io) < 0) {
		return (-1);
	}

	return (0);
}
