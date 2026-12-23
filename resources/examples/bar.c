#include <err.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <nyetpci.h>

#define XDUMP_LENGTH 128

_Noreturn void
usage(
	void
	)
{
	const char *pn = getprogname();
	fprintf(stderr,
		"usage: %s pciA:B:C:D reg\n"
		"example: %s pci0:43:0:0 0x10\n",
		pn, pn);
	exit(1);
}

int
main(
	int ARGC,
	char *ARGV[]
	)
{
	int ret = EXIT_FAILURE;

	setprogname(ARGV[0]);

	if (ARGC < 3) {
		usage();
	}

	const char *a_sel = ARGV[1];
	const char *a_reg = ARGV[2];

	nyetpci_sel_t sel;
	if (nyetpci_parse_sel(ARGV[1], &sel) < 0) {
		warnx("Could not parse selector string");
		goto exit_no_free;
	}

	char *ep;
	int reg = strtol(a_reg, &ep, 16);
	if (0
		|| *ep != '\0'
		|| !nyetpci_is_bar_reg(reg)
	) {
		warnx("Could not parse register string");
		goto exit_no_free;
	}

	/*
	 * Initialize the nyetpci platform
	 */
	nyetpci_plat_t plat = {0};
	if (nyetpci_plat_init(&plat) < 0) {
		warn("nyetpci_plat_init()");
		goto exit_no_free;
	}

	nyetpci_bar_map_t map = {0};
	nyetpci_bflags_t bflags = 0
		| NYETPCI_BAR_RO
		| NYETPCI_BAR_VOLATILE;
	if (nyetpci_bar_map(&plat, &sel, reg, bflags, &map) < 0) {
		warn("nyetpci_bar_map()");
		goto exit;
	}

	if (map.length < XDUMP_LENGTH) {
		warnx("Bar (%zub) smaller than needed hexdump length (%ub)",
			map.length, XDUMP_LENGTH);
	}

	printf("%04X: ", 0);
	const volatile uint8_t *data = map.maddr;
	for (size_t i = 0; i < 100; i++) {
		printf("%02X", data[i]);

		if ((i + 1) % 16 == 0 && i != 0) {
			putchar('\n');
			printf("%04zX: ", i);
		} else {
			putchar(' ');
		}
	}
	putchar('\n');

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
