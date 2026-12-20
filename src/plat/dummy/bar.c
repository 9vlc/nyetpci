/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <stddef.h>
#include <stdint.h>

#include <nyetpci.h>

void *
nyetpci_plat_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	size_t *len
	)
{
	(void)plat;
	(void)sel;
	(void)reg;
	(void)flags;
	*len = 0;
	return (NULL);
}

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
