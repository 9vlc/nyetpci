/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <sys/types.h>
#include <sys/mman.h>

#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#include <nyetpci.h>

/*
 * Map a BAR using a platform-specific method
 * Do it directly through /dev/mem to avoid having to still do that
 *   but only for 0x30 because FreeBSD does not think that is a valid BAR
 *
 * Returns:
 *  NULL - Error
 *  Addr - Address of the mapping
 */
void *
nyetpci_plat_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	size_t *len
	)
{
	size_t bar_len = 0;
	uint64_t paddr = nyetpci_get_bar_phys(plat, sel, reg, &bar_len);
	if (paddr == 0 || bar_len == 0) {
		return (NULL);
	}

	int fd = open("/dev/mem", ((flags & NYETPCI_BAR_RO) ? O_RDONLY : O_RDWR));
	if (fd < 0) {
		return (NULL);
	}

	void *maddr = mmap(NULL, bar_len,
		((flags & NYETPCI_BAR_RO) ? PROT_READ : (PROT_READ | PROT_WRITE)),
		MAP_SHARED, fd, (off_t)paddr);

	if (maddr == MAP_FAILED) {
		maddr = NULL;
	}

	if (maddr != NULL && len != NULL) {
		*len = bar_len;
	}

	/* Good enough */
	(void)close(fd);

	return (maddr);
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
	const nyetpci_sel_t *sel,
	void *addr,
	size_t len
	)
{
	(void)plat;
	(void)sel;

	if (munmap(addr, len) < 0) {
		return (-1);
	}

	return (0);
}
