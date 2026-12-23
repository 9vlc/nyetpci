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

#ifndef NYETPCI_LINUX_FDCACHE_SIZE
#  define NYETPCI_LINUX_FDCACHE_SIZE	10
#endif

#ifndef NYETPCI_DOMAIN_SLICES_MAX
#  define NYETPCI_DOMAIN_SLICES_MAX	32
#endif

/* ============================================================================
 * Structures: Generic
 * ==========================================================================*/

struct nyetpci_sel {
	uint16_t domain;
	uint8_t bus;
	uint8_t device;
	uint8_t function;
};
typedef struct nyetpci_sel nyetpci_sel_t;

struct nyetpci_desc {
	uint16_t vendor;
	uint16_t device;
	uint16_t subsystem_vendor;
	uint16_t subsystem_device;
	uint8_t class;
	uint8_t subclass;
	uint8_t header_type;
	uint8_t revision_id;
};
typedef struct nyetpci_desc nyetpci_desc_t;

struct nyetpci_domain_slice {
	uint16_t domain;
	uint8_t bus_start;
	uint8_t bus_end;
};
typedef struct nyetpci_domain_slice nyetpci_domain_slice_t;

struct nyetpci_bar_map {
	void *maddr;
	size_t length;
	void *real_maddr;
	size_t real_length;
};
typedef struct nyetpci_bar_map nyetpci_bar_map_t;

#define NYETPCI_HDR_BITMASK		(0x7Fu << 0)
#define NYETPCI_HDR_NORMAL		(0x00u << 0)
#define NYETPCI_HDR_BRIDGE		(0x01u << 0)
#define NYETPCI_HDR_CARDBUS		(0x02u << 0)
#define NYETPCI_HDR_MULTIFUNC		(0x01u << 7)
typedef uint8_t nyetpci_hdrtype_t;

#define NYETPCI_CLASS_UNCLASSIFIED	0x00u
#define NYETPCI_CLASS_MASS_STORAGE	0x01u
#define NYETPCI_CLASS_NETWORK		0x02u
#define NYETPCI_CLASS_DISPLAY		0x03u
#define NYETPCI_CLASS_MULTIMEDIA	0x04u
#define NYETPCI_CLASS_MEMORY		0x05u
#define NYETPCI_CLASS_BRIDGE		0x06u
#define NYETPCI_CLASS_SIMPLE_COMMS	0x07u
#define NYETPCI_CLASS_BASE_PERIPHERAL	0x08u
#define NYETPCI_CLASS_INPUT		0x09u
#define NYETPCI_CLASS_DOCK		0x0Au
#define NYETPCI_CLASS_PROCESSOR		0x0Bu
#define NYETPCI_CLASS_SERIAL		0x0Cu
#define NYETPCI_CLASS_WIRELESS		0x0Du
#define NYETPCI_CLASS_INTELLIGENT_IO	0x0Eu
#define NYETPCI_CLASS_SATELLITE_COMMS	0x0Fu
#define NYETPCI_CLASS_CRYPTOGRAPY	0x10u
#define NYETPCI_CLASS_SIGNAL_PROCESSOR	0x11u
#define NYETPCI_CLASS_ACCELERATOR	0x12u
#define NYETPCI_CLASS_INSTRUMENTATION	0x13u
#define NYETPCI_CLASS_UNASSIGNED	0xFFu
typedef uint8_t nyetpci_class_t;

/* For nyetpci_find() */
#define NYETPCI_FIND_ANYTHING		(1u << 0)
#define NYETPCI_FIND_VENDOR		(1u << 1)
#define NYETPCI_FIND_DEVICE		(1u << 2)
#define NYETPCI_FIND_SUBSYSTEM_VENDOR	(1u << 3)
#define NYETPCI_FIND_SUBSYSTEM_DEVICE	(1u << 4)
#define NYETPCI_FIND_CLASS		(1u << 5)
#define NYETPCI_FIND_SUBCLASS		(1u << 6)
#define NYETPCI_FIND_HEADER_TYPE	(1u << 7)
#define NYETPCI_FIND_REVISION_ID	(1u << 8)
typedef uint32_t nyetpci_fflags_t;

/* For nyetpci_bar_map() */
#define NYETPCI_BAR_RO			(1u << 0)
#define NYETPCI_BAR_VOLATILE		(1u << 1)
#define NYETPCI_BAR_CACHED		(1u << 2)
typedef uint32_t nyetpci_bflags_t;

/* ============================================================================
 * Structures: Platform-specific
 * ==========================================================================*/

struct nyetpci_plat_linux_fdmap {
	nyetpci_sel_t sel;
	int fd;
};
typedef struct nyetpci_plat_linux_fdmap nyetpci_plat_linux_fdmap_t;

struct nyetpci_plat {
	nyetpci_domain_slice_t slices[NYETPCI_DOMAIN_SLICES_MAX];
	size_t num_slices;
#if defined(NYETPCI_PLAT_METAL_ECAM)
	uintptr_t slice_bases[NYETPCI_DOMAIN_SLICES_MAX];

#elif defined(NYETPCI_PLAT_FREEBSD)
	int pcifd;

#elif defined(NYETPCI_PLAT_LINUX)
	nyetpci_plat_linux_fdmap_t fdcache[NYETPCI_LINUX_FDCACHE_SIZE];

#else
	int _dummy;
#endif
};
typedef struct nyetpci_plat nyetpci_plat_t;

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
 * Get an index into the slices / slice_bases array for the selector
 *
 * Returns:
 *   N - Index
 *  -1 - Not found
 */
int
nyetpci_find_slice_idx(
	const nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel
	);

/*
 * Parse a PCI selector string like "pciA:B:C:D"
 * Adapted from FreeBSD's /usr/src/usr.sbin/pciconf/pciconf.c
 *
 * Returns:
 *   0 - Success
 *  -1 - Failure
 */
int
nyetpci_parse_sel(
	const char *str,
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
 *  -1 - Error
 *   0 - Success
 */
int
nyetpci_plat_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	nyetpci_bar_map_t *map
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
	nyetpci_bar_map_t *map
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
nyetpci_cfg_get(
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
nyetpci_cfg_set(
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
		|| reg == 0x30
	);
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
nyetpci_bar_get_phys(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	size_t *len
	);

/*
 * Map a memory BAR into the address space
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_bar_map(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	nyetpci_bflags_t flags,
	nyetpci_bar_map_t *map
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
	nyetpci_bar_map_t *map
	);

#undef DEF

#endif /* _NYETPCI_H */
