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
#include <internal/debug.h>

/*
 * Check if this is a real PCI device
 */
bool
nyetpci_is_device(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel
	)
{
	struct pci_conf match;
	struct pci_match_conf pattern = {
		.pc_sel = {
			.pc_domain = sel->domain,
			.pc_bus    = sel->bus,
			.pc_dev    = sel->device,
			.pc_func   = sel->function
		},
		.flags = 0
			| PCI_GETCONF_MATCH_DOMAIN
			| PCI_GETCONF_MATCH_BUS
			| PCI_GETCONF_MATCH_DEV
			| PCI_GETCONF_MATCH_FUNC
	};
	struct pci_conf_io pc = {
		.matches       = &match,
		.match_buf_len = sizeof(match),
		.patterns      = &pattern,
		.pat_buf_len   = sizeof(pattern),
		.num_patterns  = 1,
		.offset        = 0,
		.generation    = 0
	};

	if (0
		|| ioctl(plat->pcifd, PCIOCGETCONF, &pc)  < 0
		|| pc.num_matches                        != 1
	) {
		return (false);
	}

	return (true);
}
