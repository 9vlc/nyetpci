/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
*/

#include <assert.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#include <nyetpci.h>
#include <internal/mmio.h>
#include <internal/debug.h>

/* If we don't know the ECAM base, we need to find it through ACPI */
#ifndef NYETPCI_ECAM_BASE

static uint8_t
acpi_sum(
	const uint8_t *data,
	size_t len
	)
{
	uint8_t sum = 0;
	while (len--) {
		sum += *data++;
	}

	return (sum);
}

static void *
acpi_parse_sdp(
	const uint8_t *sdp,
	size_t max
	)
{
	const char *magic = "RSD PTR ";

	if (0
		|| sdp                   == NULL
		|| max                    < 0x14
		|| memcmp(sdp, magic, 8) != 0
		|| acpi_sum(sdp, 0x14)   != 0
	) {
		return (NULL);
	}

	/* XSDT */
	if (sdp[0x0F] >= 2) {
		if (max < 0x24) {
			return (NULL);
		}

		uint32_t len = uread32(sdp + 0x14);
		if (0
			|| len                 < 0x24
			|| len                 > max
			|| acpi_sum(sdp, len) != 0
		) {
			return (NULL);
		}

		uint64_t xsdt_phys = uread64(sdp + 0x18);
		if (xsdt_phys != 0 && xsdt_phys <= UINTPTR_MAX) {
			return ((void *)(uintptr_t)xsdt_phys);
		} /* Fall back to RSDT */
	}

	/* RSDT */
	return ((void *)(uintptr_t)uread32(sdp + 0x10));
}

static void *
acpi_find_sdt(
	void
	)
{
#ifdef NYETPCI_ECAM_RSDP_BASE
	DEBUG_PRINTF("Using compiled-in RSDP base\n");
	return (acpi_parse_sdp(ADDR(NYETPCI_ECAM_RSDP_BASE), 0x100));
	/* If we don't know the ACPI *SDP base, we need to probe for it */
#else
	DEBUG_PRINTF("Probing for RSDP\n");
	uintptr_t start, end;
	start = MMIO16(0x40E) << 4;
	end   = start + 1024;

	if (start == 0x00) {
		goto scan2;
	}

	for (uintptr_t i = start; i < end; i += 16) {
		void *sdt = acpi_parse_sdp(ADDR(i), end - i);
		if (sdt) {
			return (sdt);
		}
	}
scan2:
	start = 0xE0000;
	end   = 0x100000;
	for (uintptr_t i = start; i < end; i += 16) {
		void *sdt = acpi_parse_sdp(ADDR(i), end - i);
		if (sdt) {
			return (sdt);
		}
	}

#endif /* NYETPCI_ECAM_RSDP_BASE */
	return (NULL);
}

static bool
acpi_check_table(
	const uint8_t *table
	)
{
	if (table == NULL) {
		return (false);
	}

	uint32_t len = uread32(table + 0x04);
	if (len < 0x24 || acpi_sum(table, len) != 0) {
		return (false);
	}

	return (true);
}

static const uint8_t *
acpi_find_table(
	const uint8_t *sdt,
	int width,
	const char *sig
	)
{
	uint32_t len = uread32(sdt + 0x04);

	for (uint32_t off = 0x24; off + width <= len; off += width) {
		uint64_t phys = ((width == 8) ? uread64(sdt + off) : uread32(sdt + off));
		if (phys == 0) {
			continue;
		}

		const uint8_t *table = ADDR(phys);
		if (memcmp(table, sig, 4) != 0) {
			continue;
		}

		return (table);
	}

	return (NULL);
}

#endif /* NYETPCI_ECAM_BASE */

static int
populate_slices(
	nyetpci_plat_t *plat
	)
{
	assert(NYETPCI_DOMAIN_SLICES_MAX > 0);

	/* Nice! Although, we can only do one domain confidently...:w*/
#ifdef NYETPCI_ECAM_BASE
	DEBUG_PRINTF("Using compiled-in ECAM base\n");
	plat->num_slices          = 1;
	plat->slice_bases[0]      = NYETPCI_ECAM_BASE;
	plat->slices[0].domain    = 0;
	plat->slices[0].bus_start = 0;
	plat->slices[0].bus_end   = 0xFF;

	return (1);

	/* Parse ACPI for the most correct layout */
#else
	DEBUG_PRINTF("Using ACPI for ECAM\n");
	const uint8_t *sdt = acpi_find_sdt();
	if (sdt == NULL) {
		return (-1);
	}

	int width;
	if (memcmp(sdt, "XSDT", 4) == 0) {
		width = 8;
	} else if (memcmp(sdt, "RSDT", 4) == 0) { /* Legacy! */
		width = 4;
	} else {
		return (-1);
	}

	const uint8_t *mcfg;
	if (0
		|| !acpi_check_table(sdt)
		|| (mcfg = acpi_find_table(sdt, width, "MCFG")) == NULL
		|| !acpi_check_table(mcfg)
	) {
		return (-1);
	}

	uint32_t mcfg_len = uread32(mcfg + 0x04);
	int num = 0;
	for (
		uint32_t off = 0x2C;
		off + 0x10 <= mcfg_len && num < NYETPCI_DOMAIN_SLICES_MAX;
		off += 0x10
	) {
		uint64_t base = uread64(mcfg + off);

		if (base == 0) {
			continue;
		}

		plat->slice_bases[num]      = (uintptr_t)base;
		plat->slices[num].domain    = uread16(mcfg + off + 0x08);
		plat->slices[num].bus_start = mcfg[off + 0x0A];
		plat->slices[num].bus_end   = mcfg[off + 0x0B];
		num++;
	}

	plat->num_slices = num;
	return (num);
#endif /* NYETPCI_ECAM_BASE */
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
	(void)plat;
	return (0);
}
