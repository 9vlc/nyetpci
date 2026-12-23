#include <err.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <nyetpci.h>

int
main(
	void
	)
{
	int ret = EXIT_FAILURE;

	/*
	 * Create the platform context in the top of your program.
	 * You can also use "struct nyetpci_plat".
	 * Only initialize it once!
	 */
	nyetpci_plat_t plat = {0};
	if (nyetpci_plat_init(&plat) < 0) {
		warn("nyetpci_plat_init()");
		goto exit_no_free;
	}

	/*
	 * We can use nyetpci now!
	 * Let's find graphics adapters (devices of class 3)
	 */
	nyetpci_desc_t gpu_class_desc = { .class = 0x03 };
	nyetpci_sel_t matches[10];
	uint32_t num_gpus_found;
	if (nyetpci_find(
		&plat,
		&gpu_class_desc,
		NYETPCI_FIND_CLASS,
		matches,
		sizeof(matches) / sizeof(nyetpci_sel_t),
		&num_gpus_found
	) < 0) {
		warn("nyetpci_find()");
		goto exit;
	}

	printf("Found %u GPU(s):\n", num_gpus_found);
	for (uint32_t i = 0; i < num_gpus_found; i++) {
		nyetpci_sel_t *gpu = &matches[i];
		nyetpci_desc_t gpu_desc;

		if (nyetpci_get_desc(&plat, gpu, &gpu_desc) < 0) {
			printf("\t pci%u:%u:%u:%u: ?\n",
				gpu->domain, gpu->bus, gpu->device, gpu->function
			);
		} else {
			printf("\t pci%u:%u:%u:%u: class=0x%02X subclass=0x%02X vendor=0x%04X device=0x%04X "
				"subsystem_vendor=0x%04X subsystem_device=0x%04X\n",
				gpu->domain, gpu->bus, gpu->device, gpu->function,
				gpu_desc.class, gpu_desc.subclass, gpu_desc.vendor, gpu_desc.device,
				gpu_desc.subsystem_vendor, gpu_desc.subsystem_device
			);
		}
	}

	ret = EXIT_SUCCESS;
exit:
	/*
	 * After you're done using nyetpci, deinitialize the platform.
	 */
	if (nyetpci_plat_free(&plat) < 0) {
		warn("nyetpci_plat_free()");
		ret = EXIT_FAILURE;
	}
exit_no_free:
	return (ret);
}
