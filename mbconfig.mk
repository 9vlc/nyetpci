#
# Platform
#
.if defined(NYETPCI_PLAT)
NYETPCI_PLAT_REAL:= ${NYETPCI_PLAT:tu}
.else
NYETPCI_PLAT_REAL:= ${.MAKE.OS:tu}
.endif

NYETPCI_PIC?= 1

#
# Toolchain flags
#
CFLAGS:= -DNYETPCI_PLAT_${NYETPCI_PLAT_REAL} -I${INCDIR}

# Directly specify ECAM base
.if defined(NYETPCI_ECAM_BASE)
CFLAGS+= -DNYETPCI_ECAM_BASE=${NYETPCI_ECAM_BASE}
.endif

# Or use ACPI to search for it
.if defined(NYETPCI_RSDP_BASE)
CFLAGS+= -DNYETPCI_RSDP_BASE=${NYETPCI_RSDP_BASE}
.endif

# If RSDP base is not known, it's probed, so it's *fiiiiine*

CFLAGS+= -Wall -Wextra -pedantic -Wcast-qual -Wundef -std=c99 -Os ${CFLAGS_ADD}
LDFLAGS:= -L${OBJDIR} -s ${LDFLAGS_ADD}

.if ${NYETPCI_PIC} == 1
CFLAGS+= -fPIC
.else
CFLAGS+= -fno-pic
.endif
