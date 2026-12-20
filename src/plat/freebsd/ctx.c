/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
*/

#include <unistd.h>
#include <fcntl.h>

#include <nyetpci.h>

/*
 * Initialize the platform context
 * Must be called before any other nyetpci function!
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_plat_init(
	nyetpci_plat_t *plat
	)
{
	if ((plat->pcifd = open("/dev/pci", O_RDWR)) < 0) {
		return (-1);
	}
	return (0);
}

/*
 * Deinitialize the platform context
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_plat_free(
	nyetpci_plat_t *plat
	)
{
	if (plat->pcifd > 0) {
		if (close(plat->pcifd) < 0) {
			return (-1);
		}
		plat->pcifd = -1;
	}
	return (0);
}
