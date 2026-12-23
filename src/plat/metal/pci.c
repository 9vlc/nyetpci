/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <stdbool.h>

#include <nyetpci.h>

bool
nyetpci_is_device(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel
	)
{
	uint32_t val;
	if (0
		|| nyetpci_cfg_get(plat, sel, 0x00, 4, &val)  < 0
		|| val                                       == 0
		|| val                                       == UINT32_MAX
	) {
		return (0);
	}

	return (1);
}
