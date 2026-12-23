/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <stddef.h>
#include <stdint.h>

#include <nyetpci.h>

/*
 * Map a BAR using a platform-specific method
 *
 * Returns:
 *  -1 - Error
 *   0 - Success
 */
int
nyetpci_plat_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	nyetpci_bar_map_t *map
	)
{
	(void)flags; /* :/ */

	uint64_t paddr = nyetpci_bar_get_phys(plat, sel, reg, &map->real_length);
	if (paddr == 0 || map->real_length == 0) {
		return (-1);
	}
	map->real_maddr = (void *)(uintptr_t)paddr;

	map->maddr  = map->real_maddr;
	map->length = map->real_length;

	return (0);
}

/*
 * Unmap a BAR using a platform-specific method
 *
 * Returns:
 *  -1 - Error
 *   0 - Success
 */
int
nyetpci_plat_bar_unmap(
	nyetpci_plat_t *plat,
	nyetpci_bar_map_t *map
	)
{
	(void)plat;
	(void)map;
	return (0);
}
