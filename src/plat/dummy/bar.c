/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <stddef.h>
#include <stdint.h>

#include <nyetpci.h>

int
nyetpci_plat_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	nyetpci_bar_map_t *map
	)
{
	(void)plat;
	(void)sel;
	(void)reg;
	(void)flags;
	(void)map;
	return (0);
}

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
