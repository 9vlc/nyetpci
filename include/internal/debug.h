/*
 * SPDX-License-Identifier: BSD-2-Clause
 * Copyright (c) 2026 Alexey Laurentsyeu <alex@paidbsd.org>
 */

#ifndef _NYETPCI_INTERNAL_DEBUG_H
#define _NYETPCI_INTERNAL_DEBUG_H

#ifdef NYETPCI_DEBUG
#  include <stdio.h>
#  define DEBUG_PRINTF(...) fprintf(stderr, "nyetpci: " __VA_ARGS__)
#else
#  define DEBUG_PRINTF(...) (void)0
#endif

#endif /* _NYETPCI_INTERNAL_DEBUG_H */
