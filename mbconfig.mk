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
CFLAGS+= -Wall -Wextra -pedantic -Wcast-qual -Wundef -std=c99 -Os
LDFLAGS:= -L${OBJDIR} -s

.if ${NYETPCI_PIC} == 1
CFLAGS+= -fPIC
.else
CFLAGS+= -fno-pic
.endif

_defs:= DEBUG DOMAIN_SLICES_MAX LINUX_FDCACHE_SIZE ECAM_BASE ECAM_RSDP_BASE
.for _def in ${_defs}
.  if defined(NYETPCI_${_def})
CFLAGS+= -DNYETPCI_${_def}="${NYETPCI_${_def}}"
.  endif
.endfor

CFLAGS+= ${CFLAGS_ADD}
LDFLAGS+= ${LDFLAGS_ADD}
