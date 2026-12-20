/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#ifndef _NYETPCI_H
#define _NYETPCI_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define DEF(T) static inline T __attribute__((always_inline))

#define NYETPCI_LINUX_FDCACHE_SIZE	5

/* ============================================================================
 * Structures
 * ==========================================================================*/

#if defined(NYETPCI_PLAT_METAL_ECAM)
struct nyetpci_ecam_slice {
	uintptr_t base;
	uint16_t dom;
	uint8_t bus_start;
	uint8_t bus_end;
};
typedef struct nyetpci_ecam_slice nyetpci_ecam_slice_t;
#endif

/* Platform-specific info */
struct nyetpci_plat {
#if defined(NYETPCI_PLAT_METAL_ECAM)
	struct nyetpci_ecam_slice *slices;
	size_t num_slices;

#elif defined(NYETPCI_PLAT_FREEBSD)
	int pcifd;

#elif defined(NYETPCI_PLAT_LINUX)
	/* Cache FDs to last opened PCI devices */
	int fdcache[NYETPCI_LINUX_FDCACHE_SIZE];

#else
	int _dummy;
#endif
};
typedef struct nyetpci_plat nyetpci_plat_t;

struct nyetpci_sel {
	uint16_t dom;
	uint8_t bus;
	uint8_t dev;
	uint8_t func;
};
typedef struct nyetpci_sel nyetpci_sel_t;

struct nyetpci_desc {
	uint16_t vendor;
	uint16_t device;
	uint16_t subsystem_vendor;
	uint16_t subsystem_device;
	uint8_t class;
	uint8_t subclass;
};
typedef struct nyetpci_desc nyetpci_desc_t;

/* For nyetpci_find() */
enum nyetpci_fflags {
	NYETPCI_FIND_VENDOR		= 1u << 0,
	NYETPCI_FIND_DEVICE		= 1u << 1,
	NYETPCI_FIND_SUBSYSTEM_VENDOR	= 1u << 2,
	NYETPCI_FIND_SUBSYSTEM_DEVICE	= 1u << 3,
	NYETPCI_FIND_CLASS		= 1u << 4,
	NYETPCI_FIND_SUBCLASS		= 1u << 5,
	NYETPCI_FIND_ANYTHING		= 1u << 6
};
typedef enum nyetpci_fflags nyetpci_fflags_t;

/* For nyetpci_bar_map() */
enum nyetpci_bflags {
	NYETPCI_BAR_RO			= 1u << 0
};
typedef enum nyetpci_bflags nyetpci_bflags_t;

/* ============================================================================
 * Functions: Generic
 * ==========================================================================*/

/*
 * Check if this is a real PCI device
 */
bool
nyetpci_is_device(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel
	);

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
	);

/*
 * Get the vendor, device, subvendor, subdevice
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_get_desc(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	nyetpci_desc_t *desc
	);

/*
 * Parse a PCI selector string
 * Adapted from FreeBSD's /usr/src/usr.sbin/pciconf/pciconf.c
 *
 * Returns:
 *   0 - Success
 *  -1 - Failure
 */
int
nyetpci_parse_sel(
	const char * restrict str,
	nyetpci_sel_t *sel
	);

/* ============================================================================
 * Functions: Platform-provided
 * ==========================================================================*/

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
	);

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
	);

/*
 * Map a BAR using a platform-specific method
 *
 * Returns:
 *   NULL - Error
 *   Addr - Address to mapping
 */
void *
nyetpci_plat_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	size_t *len
	);

/*
 * Unmap a BAR using a platform-specific method
 *
 * Returns:
 *  -1 - Error
 *   0 - Success
 */
int
nyetpci_plat_bar_unmap(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	void *addr,
	size_t len
	);

/* ============================================================================
 * Functions: Config space I/O
 * ==========================================================================*/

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
	);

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
	);

/* ============================================================================
 * Functions: BARs
 * ==========================================================================*/

/*
 * Check is this a valid BAR register
 */
DEF(bool)
nyetpci_is_bar_reg(
	int reg
	)
{
	return (0
		|| reg == 0x10
		|| reg == 0x14
		|| reg == 0x18
		|| reg == 0x1C
		|| reg == 0x20
		|| reg == 0x24
		|| reg == 0x30);
}

/*
 * Check if a BAR (register value) is an I/O port
 */
DEF(bool)
nyetpci_is_bar_ioport(
	uint32_t bar
	)
{
	return (bar & 0x01);
}

/*
 * Check if a BAR (register value) is 64-bit
 */
DEF(bool)
nyetpci_is_bar_64bit(
	uint32_t bar
	)
{
	return ((bar & 0x06) == 0x04);
}

/*
 * Check if a BAR is prefetchable
 */
DEF(bool)
nyetpci_is_bar_prefetchable(
	uint32_t bar
	)
{
	if (nyetpci_is_bar_ioport(bar)) {
		return (false);
	}

	return (bar & 0x08);
}

/*
 * Get the physical address of a BAR
 *
 * Returns:
 *   0 - Error
 *  >0 - Address
 *
 * Takes and writes to a pointer to a length variable.
 * If the pointer is NULL, do not size the BAR.
 * On error the length is set to 0 if the pointer is not NULL.
 */
uint64_t
nyetpci_get_bar_phys(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	size_t *len
	);

/*
 * Map a memory BAR into the address space
 *
 * Returns:
 *  NULL - Error
 *  Addr - Address of the mapping
 */
void *
nyetpci_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	size_t *len
	);

/*
 * Unmap a BAR mapped with nyetpci_bar_map()
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_bar_unmap(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	void *addr,
	size_t len
	);

#undef DEF

#endif /* _NYETPCI_H */
