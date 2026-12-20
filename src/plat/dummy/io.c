/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 *
 * Dummy platform implementation
 */

#include <nyetpci.h>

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
nyetpci_get_cfg(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	int width,
	void *val
	)
{
	(void)plat;
	(void)sel;
	(void)reg;
	(void)width;
	(void)val;
	return (-1);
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
nyetpci_set_cfg(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	int width,
	const void *val
	)
{
	(void)plat;
	(void)sel;
	(void)reg;
	(void)width;
	(void)val;
	return (-1);
}
