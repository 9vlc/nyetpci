# Odds and Quirks

## FREEBSD
- Empty domains are not grabbed, even if they exist.
  This could be fixed by querying ECAM instead of the native PCI IOCTLs during platform init, but
  would also require `/dev/mem` at all times.
- Mapping BAR 0x30 requires access to `/dev/mem` as PCIOCBARMAP fails to map it.
