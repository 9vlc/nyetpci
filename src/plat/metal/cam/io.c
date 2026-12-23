/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#include <assert.h>
#include <stdint.h>

#include <nyetpci.h>

#define A_PCI_CAM_CA	0xCF8u /* _out to select address */
#define A_PCI_CAM_CD	0xCFCu /* _in / _out to access it */

#define DEF(T) static inline T __attribute__((always_inline))

DEF(uint32_t)
cam_query(
	bool enable,
	uint8_t bus,
	uint8_t dev,
	uint8_t func,
	uint8_t reg
	)
{
	return (0
		| (uint32_t)enable << 31
		| (bus  & 0xFF)    << 16
		| (dev  & 0x1F)    << 11
		| (func & 0x1F)    <<  8
		| (reg  & 0xFC)
	);
}

DEF(uint8_t)
_inb(
	uint16_t port
	)
{
	uint8_t ret;
	__asm__ __volatile__("inb %w1, %0" : "=a"(ret) : "Nd"(port));
	return (ret);
}

DEF(void)
_outb(
	uint16_t port,
	uint8_t byte
	)
{
	__asm__ __volatile__("outb %0, %w1" :: "a"(byte), "Nd"(port));
}

DEF(uint16_t)
_inw(
	uint16_t port
	)
{
	uint16_t ret;
	__asm__ __volatile__("inw %w1, %0" : "=a"(ret) : "Nd"(port));
	return (ret);
}

DEF(void)
_outw(
	uint16_t port,
	uint16_t word
	)
{
	__asm__ __volatile__("outw %0, %w1" :: "a"(word), "Nd"(port));
}

DEF(uint32_t)
_inl(
	uint16_t port
	)
{
	uint32_t ret;
	__asm__ __volatile__("inl %w1, %0" : "=a"(ret) : "Nd"(port));
	return (ret);
}

DEF(void)
_outl(
	uint16_t port,
	uint32_t dword
	)
{
	__asm__ __volatile__("outl %0, %w1" :: "a"(dword), "Nd"(port));
}

/*
 * Read from the config space
 * The requested register must be aligned to requested byte width
 * The width must be one of: 1, 2, 4
 * This platform cannot use domains other than 0
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_cfg_get(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	int width,
	void *val
	)
{
	(void)plat;

	assert(width == 1 || width == 2 || width == 4);
	assert(reg % width == 0);
	assert(sel->domain == 0);

	_outl(A_PCI_CAM_CA, cam_query(
		1, sel->bus, sel->device, sel->function, reg
	));

	switch (width) {
	case 1:
		*(uint8_t *)val = (_inb(A_PCI_CAM_CD + (reg & 3)));
		break;

	case 2:
		*(uint16_t *)val = (_inw(A_PCI_CAM_CD + (reg & 2)));
		break;

	case 4:
		*(uint32_t *)val = (_inl(A_PCI_CAM_CD));
		break;

	default:
		return (-1);
	}

	return (0);
}

/*
 * Write to the config space
 * The requested register must be aligned to requested byte width
 * The width must be one of: 1, 2, 4
 * This platform cannot use domains other than 0
 *
 * Returns:
 *   0 - Success
 *  -1 - Error
 */
int
nyetpci_cfg_set(
	nyetpci_plat_t *plat,
	const nyetpci_sel_t *sel,
	int reg,
	int width,
	const void *val
	)
{
	(void)plat;

	assert((width == 1 || width == 2 || width == 4));
	assert((reg % width) == 0);
	assert(sel->domain == 0);

	_outl(A_PCI_CAM_CA, cam_query(
		1, sel->bus, sel->device, sel->function, reg
	));

	switch (width) {
	case 1:
		_outb(A_PCI_CAM_CD + (reg & 3), *(const uint8_t *)val);
		break;

	case 2:
		_outw(A_PCI_CAM_CD + (reg & 2), *(const uint16_t *)val);
		break;

	case 4:
		_outl(A_PCI_CAM_CD, *(const uint32_t *)val);
		break;

	default:
		return (-1);
	}

	return (0);
}
