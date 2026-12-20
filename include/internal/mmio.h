/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#ifndef _NYETPCI_INTERNAL_MMIO_H
#define _NYETPCI_INTERNAL_MMIO_H

#include <string.h>
#include <stdint.h>

#define DEF(T) static inline T __attribute__((always_inline))

#define ADDR(A)		((void *)(A))
#define ADDR8(A)	((uint8_t *)(A))
#define ADDR16(A)	((uint16_t *)(A))
#define ADDR32(A)	((uint32_t *)(A))
#define ADDR64(A)	((uint64_t *)(A))

#define MMIO8(A)	(*ADDR8(A))
#define MMIO16(A)	(*ADDR16(A))
#define MMIO32(A)	(*ADDR32(A))
#define MMIO64(A)	(*ADDR64(A))

#define VADDR(A)	((volatile void *)(A))
#define VADDR8(A)	((volatile uint8_t *)(A))
#define VADDR16(A)	((volatile uint16_t *)(A))
#define VADDR32(A)	((volatile uint32_t *)(A))
#define VADDR64(A)	((volatile uint64_t *)(A))

#define VMMIO8(A)	(*VADDR8(A))
#define VMMIO16(A)	(*VADDR16(A))
#define VMMIO32(A)	(*VADDR32(A))
#define VMMIO64(A)	(*VADDR64(A))

/*
 * Unaligned RW
 */

#define URW(WIDTH) \
DEF(uint##WIDTH##_t) uread##WIDTH(const void *d) { \
	uint##WIDTH##_t v; \
	memcpy(&v, d, sizeof(v)); \
	return (v); \
} \
DEF(void) uwrite##WIDTH(void *d, uint##WIDTH##_t v) { \
	memcpy(d, &v, sizeof(v)); \
}

URW(8)
URW(16)
URW(32)
URW(64)

#undef URW

#endif /* _NYETPCI_INTERNAL_MMIO_H */
