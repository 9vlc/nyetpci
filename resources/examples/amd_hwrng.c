#include <err.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#include <nyetpci.h>

#define AMD_PSP_VENDOR		0x1022
#define AMD_PSP_DEVICE		0x1486
#define AMD_PSP_MMIO_BAR	0x18
#define AMD_PSP_TRNG_REG	0x00C

static volatile int working = 1;
static void int_stop(int _unused) { (void)_unused; working = 0; }

int
main(
	void
	)
{
	int ret = EXIT_FAILURE;

	signal(SIGINT, int_stop);

	nyetpci_plat_t plat = {0};
	if (nyetpci_plat_init(&plat) < 0) {
		warn("nyetpci_plat_init()");
		goto exit_no_free;
	}

	uint32_t num;
	nyetpci_sel_t match;
	nyetpci_desc_t psp_desc = {
		.vendor = AMD_PSP_VENDOR,
		.device = AMD_PSP_DEVICE
	};
	nyetpci_fflags_t fflags = 0
		| NYETPCI_FIND_VENDOR
		| NYETPCI_FIND_DEVICE;
	if (nyetpci_find(&plat, &psp_desc, fflags, &match, 1, &num) < 0) {
		warn("nyetpci_find()");
		goto exit;
	}

	nyetpci_bar_map_t map = {0};
	nyetpci_bflags_t bflags = 0
		| NYETPCI_BAR_RO
		| NYETPCI_BAR_VOLATILE;
	if (nyetpci_bar_map(&plat, &match, AMD_PSP_MMIO_BAR, bflags, &map) < 0) {
		warn("nyetpci_bar_map()");
		goto exit;
	}

	if (map.length < AMD_PSP_TRNG_REG) {
		warnx("MMIO BAR too small for TRNG register");
		goto exit;
	}

	while (working) {
		uint32_t r = *((volatile uint32_t *)((uint8_t *)map.maddr + AMD_PSP_TRNG_REG));
		for (size_t i = 0; i < sizeof(uint32_t); i++) {
			putchar(*((uint8_t *)&r + i));
		}
	}

	ret = EXIT_SUCCESS;
exit:
	if (map.real_maddr != NULL) {
		if (nyetpci_bar_unmap(&plat, &map) < 0) {
			warn("nyetpci_bar_unmap()");
			ret = EXIT_FAILURE;
		}
	}

	if (nyetpci_plat_free(&plat) < 0) {
		warn("nyetpci_plat_free()");
		ret = EXIT_FAILURE;
	}
exit_no_free:
	return (ret);
}
