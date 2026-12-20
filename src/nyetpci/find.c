/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <stdbool.h>
#include <stdint.h>

#include <nyetpci.h>
#include <internal/debug.h>

/*
 * Find PCI devices
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_find(
	nyetpci_plat_t *plat,
	const nyetpci_desc_t *filt,
	nyetpci_fflags_t flags,
	nyetpci_sel_t matches[],
	uint32_t matches_max,
	uint32_t *matches_num
	)
{
	nyetpci_sel_t sel = {0};

	*matches_num = 0;
	int bus_num = 1;
	uint8_t bus_queue[256] = {0};

	for (int bus = 0; bus < bus_num; bus++) {
		sel.bus = bus_queue[bus];

		for (sel.dev = 0; sel.dev < 32; sel.dev++) {
			sel.func = 0;

			if (!nyetpci_is_device(plat, &sel)) {
				continue;
			}

			uint8_t hdr_type;
			if (nyetpci_get_cfg(plat, &sel, 0x0E, 1, &hdr_type) < 0) {
				return (-1);
			}
			uint8_t func_max = ((hdr_type & 0x80) ? 8 : 1);

			for (sel.func = 0; sel.func < func_max; sel.func++) {
				int ok = 1;
				nyetpci_desc_t desc;

				if (!nyetpci_is_device(plat, &sel)) {
					continue;
				}

				if (0
					|| nyetpci_get_desc(plat, &sel, &desc)             < 0
					|| nyetpci_get_cfg(plat, &sel, 0x0E, 1, &hdr_type) < 0
				) {
					return (-1);
				}

#define NO(FLAG, WHAT) (flags & NYETPCI_FIND_##FLAG && desc.WHAT != filt->WHAT)
				if (flags & NYETPCI_FIND_ANYTHING) {
					ok = 1;
				} else if (0
					|| NO(VENDOR,     vendor)
					|| NO(DEVICE,     device)
					|| NO(CLASS,       class)
					|| NO(SUBCLASS, subclass)
					|| (((hdr_type & 0x7F) == 0x00) && (0
						|| NO(SUBSYSTEM_VENDOR, subsystem_vendor)
						|| NO(SUBSYSTEM_DEVICE, subsystem_device)
					))
				) {
					ok = 0;
				}

				if ((hdr_type & 0x7F) == 0x01) {
					uint8_t b;
					int seen = 0;

					if (nyetpci_get_cfg(plat, &sel, 0x19, 1, &b) < 0) {
						return (-1);
					}

					for (int i = 0; b != 0 && i < bus_num; i++) {
						if (bus_queue[i] == b) {
							seen = 1;
							break;
						}
					}

					if (b != 0 && !seen && bus_num < 256) {
						bus_queue[bus_num++] = (uint8_t)b;
					}
				}

				if (ok) {
					if (*matches_num < matches_max) {
						matches[*matches_num] = sel;
					} else {
						(*matches_num)++;
						return (0);
					}
					(*matches_num)++;
				}
			}
		}
	}

	return (0);
}
