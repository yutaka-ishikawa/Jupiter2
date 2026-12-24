/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef KEYSTONE_EPM_POOL_H
#define KEYSTONE_EPM_POOL_H
#include <sbi/sbi_types.h>

#ifdef KEYSTONE_QEMU_EPM_POOL
/* Only for the 2 GiB K3 QEMU guest with boot-pmp16-utm.dtb. */
#define POOL_BASE 0x150000000UL
#define POOL_BLOCK (4UL << 20)
#define POOL_BYTES (64 * POOL_BLOCK)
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
