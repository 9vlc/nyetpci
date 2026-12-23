.if ${NYETPCI_PLAT_REAL} == "METAL_CAM"
SRCS:= metal/cam/io.c metal/pci.c metal/bar.c metal/cam/ctx.c

.elif ${NYETPCI_PLAT_REAL} == "METAL_ECAM"
SRCS:= metal/ecam/io.c metal/pci.c metal/bar.c metal/ecam/ctx.c

.elif ${NYETPCI_PLAT_REAL} == "FREEBSD"
SRCS:= freebsd/io.c freebsd/pci.c freebsd/bar.c freebsd/ctx.c

.elif ${NYETPCI_PLAT_REAL} == "LINUX"
.error "Linux currently not supported"
SRCS:= linux/io.c linux/pci.c linux/bar.c linux/ctx.c

.elif ${NYETPCI_PLAT_REAL} == "DUMMY"
SRCS:= dummy/io.c dummy/pci.c dummy/bar.c dummy/ctx.c

.else
.  error "Unknown platform: ${NYETPCI_PLAT_REAL}"
.endif

.include "${MBDIR}/gen.mk"
