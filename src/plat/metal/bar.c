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
 *   NULL - Error
 *   Addr - Address to mapping
 */
void *
nyetpci_plat_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	size_t *len
	)
{
	(void)flags;

	uint64_t bar_len = 0;
	uint64_t paddr = nyetpci_get_bar_phys(plat, sel, reg, &bar_len);
	if (paddr == 0 || bar_len == 0) {
		return (NULL);
	}

	if (len != NULL) {
		*len = bar_len;
	}

	return ((void *)(uintptr_t)paddr);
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
	const nyetpci_sel_t *sel,
	void *addr,
	size_t len
	)
{
	(void)plat;
	(void)sel;
	(void)addr;
	(void)len;
	return (0);
}
