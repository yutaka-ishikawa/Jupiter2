/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef KEYSTONE_EPM_POOL_H
#define KEYSTONE_EPM_POOL_H
#include <sbi/sbi_types.h>

#ifdef KEYSTONE_EPM_POOL
/* Shared by K3 QEMU and the 32 GiB Pico-ITX firmware and Linux DTBs. */
#ifdef KEYSTONE_JUPITER2_EPM_POOL
#define POOL_BASE 0x160000000UL
#define POOL_NODE "/reserved-memory/epm@160000000"
#else
#define POOL_BASE 0x150000000UL
#define POOL_NODE "/reserved-memory/epm@150000000"
#endif
#define POOL_BLOCK (4UL << 20)
#define POOL_BYTES (64 * POOL_BLOCK)
#ifdef KEYSTONE_JUPITER2_EPM_POOL
/* The FIT builder distinguishes hardware and QEMU via the linked symbol. */
#define pool_boot jupiter2_pool_boot
#endif
extern int pool_boot(void);
extern int k3_pool_admit(void);
extern bool k3_pool_matches(unsigned long, unsigned long, unsigned long);
extern int pool_deny(void);
extern bool pool_host_ram(uintptr_t addr, size_t size);
extern int pool_reserve(unsigned int eid, size_t bytes, uintptr_t *base,
			size_t *size);
extern void pool_release(unsigned int eid);
extern int pool_pmp_region(uintptr_t base, size_t size, int *rid);
#endif
#endif
