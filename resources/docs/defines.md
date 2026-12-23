# Compile-time defines
nyetpci and some of its platforms can be configured with compile-time make and cpp defines.

## Base
### CFLAGS_ADD
Additional CC flags

### LDFLAGS_ADD
Additional LD flags

### NYETPCI_PIC
Whether to compile the library with PIC and generate a ".so" file. Enabled by default (1).

### NYETPCI_DEBUG *(-DNYETPCI_DEBUG)*
Whether to compile the library with debug logging and functionality.

### NYETPCI_PLAT *(-DNYETPCI_PLAT_*)*
Platform to compile nyetpci for. It can be one of the following:
- METAL_CAM
- METAL_ECAM
- LINUX
- FREEBSD
- DUMMY

Caveats:
- The "METAL_*" platforms are meant to be used on bare metal, with currently only X86 being supported.
- The "METAL_CAM" platform only supports domain 0
- The "FREEBSD" platform requires `/dev/mem` access for mapping the 0x30 BAR.

### NYETPCI_DOMAIN_SLICES_MAX *(-DNYETPCI_DOMAIN_SLICES_MAX=N)*
Size of the platform's domain slices array, determines the maximum amount of domains. Default is 32.

## LINUX
### NYETPCI_LINUX_FDCACHE_SIZE *(-DNYETPCI_LINUX_FDCACHE_SIZE=N)*
Size of the file descriptor cache used for config space I/O. Default is 10.

## METAL_ECAM

### NYETPCI_ECAM_BASE *(-DNYETPCI_ECAM_BASE=PADDR)*
Slice 0 base. ACPI scanning is skipped if set, but only domain 0 will be available.

### NYETPCI_ECAM_RSDP_BASE *(-DNYETPCI_ECAM_RSDP_BASE=PADDR)*
ACPI RSDP base. Used to scan for the ECAM slices.

If both "NYETPCI_ECAM_RSDP_BASE" and "NYETPCI_ECAM_BASE" are unset, on platform init nyetpci scans for RSDP.
