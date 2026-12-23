/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
*/

#include <sys/types.h>
#include <sys/pciio.h>

#include <unistd.h>
#include <fcntl.h>

#include <nyetpci.h>
#include <internal/debug.h>

/*
 * Populate the domain slices array with domains that contain devices
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
static int
populate_slices(
	nyetpci_plat_t *plat
	)
{
	struct pci_conf matches[64];
	struct pci_conf_io pc = {0};

	pc.matches       = matches;
	pc.match_buf_len = sizeof(matches);
	while (1) {
		if (ioctl(plat->pcifd, PCIOCGETCONF, &pc) < 0) {
			return (-1);
		}

		if (pc.status == PCI_GETCONF_LIST_CHANGED) {
			DEBUG_PRINTF("PCI list changed\n");
			pc.offset     = 0;
			pc.generation = 0;

			for (size_t i = 0; i < NYETPCI_DOMAIN_SLICES_MAX; i++) {
				plat->slices[i].domain    = 0;
				plat->slices[i].bus_start = 0;
				plat->slices[i].bus_end   = 0;
			}
			plat->num_slices = 0;

			continue;
		} else if (pc.status == PCI_GETCONF_ERROR) {
			return (-1);
		}

		for (uint32_t i = 0; i < pc.num_matches; i++) {
			struct pci_conf *match        = &matches[i];
			int domain                    = match->pc_sel.pc_domain;
			int bus                       = match->pc_sel.pc_bus;
			nyetpci_domain_slice_t *slice = NULL;

			for (size_t s = 0; s < plat->num_slices; s++) {
				if (plat->slices[s].domain == domain) {
					slice = &plat->slices[s];
					break;
				}
			}

			if (slice == NULL) {
				if (plat->num_slices >= NYETPCI_DOMAIN_SLICES_MAX) {
					DEBUG_PRINTF("Please increase NYETPCI_DOMAIN_SLICES_MAX\n");
					return (-1);
				}

				slice            = &plat->slices[plat->num_slices++];
				slice->domain    = domain;
				slice->bus_start = bus;
				slice->bus_end   = bus;
			} else {
				if (bus < slice->bus_start) {
					slice->bus_start = bus;
				} else if (bus > slice->bus_end) {
					slice->bus_end = bus;
				}
			}
		}

		if (pc.status == PCI_GETCONF_LAST_DEVICE) {
			break;
		}
	}

	return (0);
}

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

	if (populate_slices(plat) < 0) {
		return (-1);
	}
	DEBUG_PRINTF("Got %zu slice(s)\n", plat->num_slices);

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
