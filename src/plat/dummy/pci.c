/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <stdbool.h>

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
	(void)plat;
	(void)sel;
	return (0);
}
