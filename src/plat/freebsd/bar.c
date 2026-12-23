/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <sys/types.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/pciio.h>
#include <vm/vm.h>

#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#include <nyetpci.h>
#include <internal/debug.h>

static int
map_direct(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	nyetpci_bar_map_t *map
	)
{
	uint64_t paddr = nyetpci_bar_get_phys(plat, sel, reg, &map->real_length);
	if (paddr == 0 || map->real_length == 0) {
		return (-1);
	}

	if (1
		&& (flags & NYETPCI_BAR_VOLATILE)
		&& (flags & NYETPCI_BAR_CACHED)
	) {
		DEBUG_PRINTF("Cannot have both BAR_VOLATILE and BAR_CACHED, using BAR_VOLATILE\n");
		flags ^= NYETPCI_BAR_CACHED;
	}

	int oflags = 0
		| ((flags & NYETPCI_BAR_RO)       ? O_RDONLY : O_RDWR)
		| ((flags & NYETPCI_BAR_VOLATILE) ? O_SYNC   : 0);

	int fd = open("/dev/mem", oflags);
	if (fd < 0) {
		return (-1);
	}

	map->real_maddr = mmap(NULL, map->real_length,
		((flags & NYETPCI_BAR_RO) ? PROT_READ : (PROT_READ | PROT_WRITE)),
		MAP_SHARED, fd, (off_t)paddr);

	if (close(fd) < 0) {
		if (map->real_maddr != MAP_FAILED) {
			munmap(map->real_maddr, map->real_length);
		}
		return (-1);
	}

	if (map->real_maddr == MAP_FAILED) {
		return (-1);
	}

	map->maddr  = map->real_maddr;
	map->length = map->real_length;

	return (0);
}

static int
map_ioctl(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	nyetpci_bar_map_t *map
	)
{
	struct pci_bar_mmap pbm = {
		.pbm_sel = {
			.pc_domain = sel->domain,
			.pc_bus    = sel->bus,
			.pc_dev    = sel->device,
			.pc_func   = sel->function
		},
		.pbm_reg     = reg,
		.pbm_flags   = (flags & NYETPCI_BAR_RO ? 0 : PCIIO_BAR_MMAP_RW),
		.pbm_memattr = 0
			| (flags & NYETPCI_BAR_VOLATILE ? VM_MEMATTR_UNCACHEABLE     : 0)
			| (flags & NYETPCI_BAR_CACHED   ? VM_MEMATTR_WRITE_COMBINING : 0)
	};

	if (ioctl(plat->pcifd, PCIOCBARMMAP, &pbm) < 0) {
		return (-1);
	}

	map->real_maddr  = pbm.pbm_map_base;
	map->real_length = pbm.pbm_map_length;
	map->maddr       = (uint8_t *)pbm.pbm_map_base + pbm.pbm_bar_off;
	map->length      = pbm.pbm_bar_length;

	return (0);
}

/*
 * Map a BAR using a platform-specific method
 * Do it directly through /dev/mem to avoid having to still do that
 *   but only for 0x30 because FreeBSD does not think that is a valid BAR
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_plat_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	nyetpci_bar_map_t *map
	)
{
	if (reg == 0x30) {
		if (map_direct(plat, sel, reg, flags, map) < 0) {
			return (-1);
		}
	} else {
		if (map_ioctl(plat, sel, reg, flags, map) < 0) {
			return (-1);
		}
	}

	return (0);
}

/*
 * Unmap a BAR using a platform-specific method
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_plat_bar_unmap(
	nyetpci_plat_t *plat,
	nyetpci_bar_map_t *map
	)
{
	(void)plat;

	if (munmap(map->real_maddr, map->real_length) < 0) {
		return (-1);
	}

	return (0);
}
