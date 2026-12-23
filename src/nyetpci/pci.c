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
	desc->subsystem_vendor = 0;
	desc->subsystem_device = 0;
	if (0
		|| nyetpci_cfg_get(plat, sel, 0x00, 2, &desc->vendor)      < 0
		|| nyetpci_cfg_get(plat, sel, 0x02, 2, &desc->device)      < 0
		|| nyetpci_cfg_get(plat, sel, 0x0B, 1, &desc->class)       < 0
		|| nyetpci_cfg_get(plat, sel, 0x0A, 1, &desc->subclass)    < 0
		|| nyetpci_cfg_get(plat, sel, 0x0E, 1, &desc->header_type) < 0
		|| nyetpci_cfg_get(plat, sel, 0x08, 1, &desc->revision_id) < 0
		|| (((desc->header_type & NYETPCI_HDR_BITMASK) == NYETPCI_HDR_NORMAL) && (0
			|| nyetpci_cfg_get(plat, sel, 0x2C, 2, &desc->subsystem_vendor) < 0
			|| nyetpci_cfg_get(plat, sel, 0x2E, 2, &desc->subsystem_device) < 0
		))

	) {
		return (-1);
	}

	return (0);
}

/*
 * Get an index into the slices / slice_bases array for the selector
 *
 * Returns:
 *   N - Index
 *  -1 - Not found
 */
int
nyetpci_find_slice_idx(
	const nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel
	)
{
	for (uint32_t i = 0; i < plat->num_slices; i++) {
		const nyetpci_domain_slice_t *slice = &plat->slices[i];
		if (1
			&& slice->domain == sel->domain
			&& sel->bus      >= slice->bus_start
			&& sel->bus      <= slice->bus_end
		) {
			return (i);
		}
	}

	return (-1);
}
