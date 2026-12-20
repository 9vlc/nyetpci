/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/pciio.h>

#include <stdbool.h>
#include <stdint.h>

#include <nyetpci.h>

/*
 * Check if this is a real PCI device
 */
bool
nyetpci_is_device(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel
	)
{
	uint32_t n;

	if (nyetpci_get_cfg(plat, sel, 0, 4, &n) < 0) {
		return (false);
	}

	return (true);
}
