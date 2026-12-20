/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <stdint.h>

#include <nyetpci.h>

/*
 * Get the vendor, device, subvendor, subdevice
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_get_desc(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	nyetpci_desc_t *desc
	)
{
	uint8_t hdr_type;
	if (0
		|| nyetpci_get_cfg(plat, sel, 0x00, 2, &desc->vendor)   < 0
		|| nyetpci_get_cfg(plat, sel, 0x02, 2, &desc->device)   < 0
		|| nyetpci_get_cfg(plat, sel, 0x0B, 1, &desc->class)    < 0
		|| nyetpci_get_cfg(plat, sel, 0x0A, 1, &desc->subclass) < 0
		|| nyetpci_get_cfg(plat, sel, 0x0E, 1, &hdr_type)       < 0
		|| (((hdr_type & 0x7F) == 0x00) && (0
			|| nyetpci_get_cfg(plat, sel, 0x2C, 2, &desc->subsystem_vendor) < 0
			|| nyetpci_get_cfg(plat, sel, 0x2E, 2, &desc->subsystem_device) < 0
		))

	) {
		return (-1);
	}

	return (0);
}
